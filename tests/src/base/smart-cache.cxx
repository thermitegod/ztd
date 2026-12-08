/**
 * Copyright (C) 2026 Brandon Zorn
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program. If not, see <https://www.gnu.org/licenses/>.
 */

#include <memory>
#include <ranges>
#include <stdexcept>
#include <string>
#include <string_view>
#include <thread>
#include <vector>

#include <cstdint>

#include "ztd/detail/smart_cache.hxx"

#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_range_equals.hpp>

using Catch::Matchers::UnorderedRangeEquals;

namespace test
{
struct tracked final
{
    tracked(std::int32_t v, std::int32_t* d = nullptr) : value(v), destroyed(d) {}
    tracked(const tracked&) = delete;
    tracked& operator=(const tracked&) = delete;
    ~tracked()
    {
        if (destroyed)
        {
            ++*destroyed;
        }
    }

    std::int32_t value;
    std::int32_t* destroyed;
};

using cache_type = ztd::smart_cache<std::string, tracked>;

[[nodiscard]] static auto
maker(std::int32_t value, std::int32_t* destroyed = nullptr) noexcept
{
    return [=] { return std::make_shared<test::tracked>(value, destroyed); };
}
} // namespace test

TEST_CASE("smart_cache", "[smart_cache]")
{
    std::int32_t destroyed = 0;
    test::cache_type cache;

    auto a = cache.create("a", test::maker(1, &destroyed));
    auto b = cache.create("b", test::maker(2, &destroyed));

    SECTION("at")
    {
        CHECK(cache.at("a") == a);
        CHECK(cache.at("b") == b);
        CHECK(cache.at("missing") == nullptr);
    }

    SECTION("expired")
    {
        a.reset();

        CHECK(destroyed == 1);
        CHECK(cache.at("a") == nullptr);
        CHECK_FALSE(cache.contains("a"));
        CHECK(cache.count("a") == 0);
        CHECK(cache.size() == 1);
        CHECK_THAT(cache.keys(), UnorderedRangeEquals(std::vector<std::string>{"b"}));
    }

    SECTION("lookup")
    {
        CHECK(cache.contains("a"));
        CHECK(cache.count("a") == 1);
        CHECK_FALSE(cache.contains("missing"));
        CHECK(cache.count("missing") == 0);
    }

    SECTION("keys and items")
    {
        CHECK_THAT(cache.keys(), UnorderedRangeEquals(std::vector<std::string>{"a", "b"}));
        CHECK_THAT(cache.items(), UnorderedRangeEquals(std::vector{a, b}));
    }

    SECTION("existing key")
    {
        bool called = false;
        const auto again = cache.create("a",
                                        [&]
                                        {
                                            called = true;
                                            return std::make_shared<test::tracked>(9);
                                        });
        CHECK(again == a);
        CHECK_FALSE(called);
    }

    SECTION("recreate")
    {
        a.reset();
        a = cache.create("a", test::maker(3));
        CHECK(a->value == 3);
        CHECK(cache.at("a") == a);
    }

    SECTION("erase")
    {
        cache.erase("a");
        cache.erase("missing");

        CHECK_FALSE(cache.contains("a"));
        CHECK(cache.size() == 1);
        CHECK(destroyed == 0);
    }

    SECTION("clear")
    {
        cache.clear();
        CHECK(cache.empty());
        CHECK(cache.size() == 0);
    }
}

TEST_CASE("internal reference", "[smart_cache]")
{
    std::int32_t destroyed = 0;
    test::cache_type cache;

    SECTION("keeps alive")
    {
        static_cast<void>(cache.create("a", test::maker(1, &destroyed), true));
        REQUIRE(cache.contains("a"));
        CHECK(destroyed == 0);

        cache.clear();
        CHECK(destroyed == 1);
    }

    SECTION("pin existing")
    {
        auto a = cache.create("a", test::maker(1, &destroyed));
        static_cast<void>(cache.create("a", test::maker(2), true));
        a.reset();

        REQUIRE(cache.contains("a"));
        CHECK(cache.at("a")->value == 1);

        cache.erase("a");
        CHECK(destroyed == 1);
    }
}

TEST_CASE("failed creator", "[smart_cache]")
{
    test::cache_type cache;

    SECTION("throws")
    {
        const auto value =
            cache.create("a",
                         []() -> std::shared_ptr<test::tracked> { throw std::runtime_error(""); });
        CHECK(value == nullptr);
    }

    SECTION("null")
    {
        CHECK(cache.create("a", [] { return std::shared_ptr<test::tracked>{}; }, true) == nullptr);
    }

    CHECK(cache.empty());
    CHECK(cache.keys().empty());
}

TEST_CASE("reentrant destructor", "[smart_cache]")
{
    test::cache_type cache;
    std::int32_t calls = 0;

    const auto make = [&]
    {
        return std::shared_ptr<test::tracked>(new test::tracked{1},
                                              [&](test::tracked* p)
                                              {
                                                  static_cast<void>(cache.size());
                                                  ++calls;
                                                  delete p;
                                              });
    };
    static_cast<void>(cache.create("a", make, true));

    SECTION("erase")
    {
        cache.erase("a");
    }
    SECTION("clear")
    {
        cache.clear();
    }

    CHECK(calls == 1);
}

TEST_CASE("prunes expired entries", "[smart_cache]")
{
    ztd::smart_cache<std::shared_ptr<std::int32_t>, test::tracked> cache;

    const auto key = std::make_shared<std::int32_t>(0);
    static_cast<void>(cache.create(key, test::maker(0)));
    REQUIRE(key.use_count() == 2);

    for (auto i : std::views::iota(0, 100))
    {
        static_cast<void>(cache.create(std::make_shared<std::int32_t>(i), test::maker(i)));
    }

    CHECK(key.use_count() == 1);
    CHECK(cache.empty());
}

TEST_CASE("concurrent create", "[smart_cache]")
{
    test::cache_type cache;
    std::int32_t calls = 0;
    std::vector<std::shared_ptr<test::tracked>> results(8);

    {
        std::vector<std::jthread> threads;
        for (auto& result : results)
        {
            threads.emplace_back(
                [&cache, &calls, &result]
                {
                    result = cache.create("a",
                                          [&]
                                          {
                                              ++calls;
                                              return std::make_shared<test::tracked>(1);
                                          });
                });
        }
    }

    CHECK(calls == 1);
    REQUIRE(results.front() != nullptr);
    for (const auto& result : results)
    {
        CHECK(result == results.front());
    }
}
