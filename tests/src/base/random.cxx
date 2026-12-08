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

#include <limits>
#include <thread>
#include <vector>

#include <cmath>
#include <cstdint>

#include "utils/random.hxx"
#include "utils/types.hxx"

#include "ztd/detail/random.hxx"

#include <catch2/catch_template_test_macros.hpp>
#include <catch2/catch_test_macros.hpp>

TEMPLATE_LIST_TEST_CASE("random integer", "[random]", test::builtin_integers)
{
    SECTION("small range")
    {
        const auto values = test::distinct([] { return ztd::random<TestType>(1, 6); });
        CHECK(values.size() == 6);
        CHECK(*values.begin() == 1);
        CHECK(*values.rbegin() == 6);
    }

    SECTION("zero range")
    {
        const auto values = test::distinct([] { return ztd::random<TestType>(69, 69); }, 20);
        CHECK(values.size() == 1);
        CHECK(*values.begin() == 69);
    }

    SECTION("whole range")
    {
        const auto values = test::distinct([] { return ztd::random<TestType>(); });
        CHECK(values.size() > 100);
    }

    SECTION("from limits")
    {
        constexpr auto min = std::numeric_limits<TestType>::min();
        constexpr auto max = std::numeric_limits<TestType>::max();

        const auto low = test::distinct([] { return ztd::random<TestType>(min, min + 1); });
        CHECK(low.size() == 2);

        const auto high = test::distinct([] { return ztd::random<TestType>(max - 1, max); });
        CHECK(high.size() == 2);
    }
}

TEMPLATE_LIST_TEST_CASE("random signed", "[random]", test::builtin_integer_signed)
{
    const auto values = test::distinct([] { return ztd::random<TestType>(-3, 3); });
    CHECK(values.size() == 7);
    CHECK(*values.begin() == -3);
    CHECK(*values.rbegin() == 3);
}

TEST_CASE("random integer deduction", "[random]")
{
    const auto value = ztd::random(1, 10);
    STATIC_CHECK(std::is_same_v<decltype(value), const int>);
    CHECK(value >= 1);
    CHECK(value <= 10);
}

TEMPLATE_LIST_TEST_CASE("random floating", "[random]", test::builtin_floating)
{
    SECTION("unit range")
    {
        const auto values = test::distinct([] { return ztd::random<TestType>(0, 1); });
        for (const auto value : values)
        {
            CHECK(value >= TestType{0});
            CHECK(value <= TestType{1});
        }
        CHECK(values.size() > 900);
    }

    SECTION("negative range")
    {
        for (const auto value : test::distinct([] { return ztd::random<TestType>(-10, -5); }))
        {
            CHECK(value >= TestType{-10});
            CHECK(value <= TestType{-5});
        }
    }

    SECTION("zero range")
    {
        constexpr auto bound = static_cast<TestType>(2.5);
        CHECK(ztd::random<TestType>(bound, bound) == bound);
    }

    SECTION("whole range")
    {
        const auto values = test::distinct([] { return ztd::random<TestType>(); });
        for (const auto value : values)
        {
            CHECK(std::isfinite(value));
            CHECK(value >= std::numeric_limits<TestType>::lowest());
            CHECK(value <= std::numeric_limits<TestType>::max());
        }
        CHECK(values.size() > 900);
    }
}

TEST_CASE("random bool", "[random]")
{
    const auto values = test::distinct([] { return ztd::random<bool>(); });
    CHECK(values.size() == 2);
}

TEST_CASE("random threads", "[random]")
{
    std::vector<std::uint64_t> results(8);
    {
        std::vector<std::jthread> threads;
        for (auto& result : results)
        {
            threads.emplace_back([&result] { result = ztd::random<std::uint64_t>(); });
        }
    }

    CHECK(std::set(results.begin(), results.end()).size() > 1);
}
