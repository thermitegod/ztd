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

#include <algorithm>
#include <array>
#include <stdexcept>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>

#include <cstdint>

#include "ztd/detail/static_map.hxx"

#include <catch2/catch_template_test_macros.hpp>
#include <catch2/catch_test_macros.hpp>

namespace test
{
enum class num : std::uint8_t
{
    zero,
    one,
    two,
    three,
    four,
    five,
    six,
    seven,
    eight,
    nine,
    // not used
    eleven,
    twelve,
};

struct data final
{
    std::uint32_t d{};

    constexpr bool operator==(const data&) const noexcept = default;
};

struct int_to_name final
{
    using map_type = ztd::static_map<std::uint32_t, std::string_view, 10>;

    static constexpr std::array<std::pair<std::uint32_t, std::string_view>, 10> present{{
        {9, "nine"},
        {0, "zero"},
        {5, "five"},
        {1, "one"},
        {8, "eight"},
        {2, "two"},
        {7, "seven"},
        {3, "three"},
        {6, "six"},
        {4, "four"},
    }};
    static constexpr std::array<std::uint32_t, 3> missing{10, 11, 4000000000};

    static constexpr map_type map{present};
};

struct name_to_int final
{
    using map_type = ztd::static_map<std::string_view, std::uint32_t, 10>;

    static constexpr std::array<std::pair<std::string_view, std::uint32_t>, 10> present{{
        {"nine", 9},
        {"zero", 0},
        {"five", 5},
        {"one", 1},
        {"eight", 8},
        {"two", 2},
        {"seven", 7},
        {"three", 3},
        {"six", 6},
        {"four", 4},
    }};
    static constexpr std::array<std::string_view, 4> missing{"eleven", "twelve", "", "zer"};

    static constexpr map_type map{present};
};

struct enum_to_name final
{
    using map_type = ztd::static_map<num, std::string_view, 10>;

    static constexpr std::array<std::pair<num, std::string_view>, 10> present{{
        {num::nine, "nine"},
        {num::zero, "zero"},
        {num::five, "five"},
        {num::one, "one"},
        {num::eight, "eight"},
        {num::two, "two"},
        {num::seven, "seven"},
        {num::three, "three"},
        {num::six, "six"},
        {num::four, "four"},
    }};
    static constexpr std::array<num, 2> missing{num::eleven, num::twelve};

    static constexpr map_type map{present};
};

struct enum_to_data final
{
    using map_type = ztd::static_map<num, data, 10>;

    static constexpr std::array<std::pair<num, data>, 10> present{{
        {num::nine, {9}},
        {num::zero, {0}},
        {num::five, {5}},
        {num::one, {1}},
        {num::eight, {8}},
        {num::two, {2}},
        {num::seven, {7}},
        {num::three, {3}},
        {num::six, {6}},
        {num::four, {4}},
    }};
    static constexpr std::array<num, 2> missing{num::eleven, num::twelve};

    static constexpr map_type map{present};
};

template<typename Traits>
[[nodiscard]] static constexpr bool
lookups_correct() noexcept
{
    for (const auto& [key, value] : Traits::present)
    {
        if (!Traits::map.contains(key) || Traits::map.count(key) != 1 ||
            Traits::map.at(key) != value || Traits::map.find(key)->second != value)
        {
            return false;
        }
    }
    for (const auto& key : Traits::missing)
    {
        if (Traits::map.contains(key) || Traits::map.count(key) != 0 ||
            Traits::map.find(key) != Traits::map.end())
        {
            return false;
        }
    }
    return true;
}
} // namespace test

using map_types =
    std::tuple<test::int_to_name, test::name_to_int, test::enum_to_name, test::enum_to_data>;

TEMPLATE_LIST_TEST_CASE("static_map constexpr support", "[static_map]", map_types)
{
    STATIC_CHECK(test::lookups_correct<TestType>());
}

TEMPLATE_LIST_TEST_CASE("static_map lookup", "[static_map]", map_types)
{
    for (const auto& [key, value] : TestType::present)
    {
        CAPTURE(key);
        CHECK(TestType::map.at(key) == value);
        CHECK(TestType::map.contains(key));
        CHECK(TestType::map.count(key) == 1);
        CHECK(TestType::map.find(key)->second == value);
    }

    for (const auto& key : TestType::missing)
    {
        CAPTURE(key);
        CHECK_THROWS_AS(TestType::map.at(key), std::out_of_range);
        CHECK_FALSE(TestType::map.contains(key));
        CHECK(TestType::map.count(key) == 0);
        CHECK(TestType::map.find(key) == TestType::map.end());
    }
}

TEMPLATE_LIST_TEST_CASE("static_map iteration", "[static_map]", map_types)
{
    const auto& map = TestType::map;

    CHECK(map.size() == 10);
    CHECK_FALSE(map.empty());
    CHECK(std::ranges::distance(map) == 10);
    CHECK(std::ranges::is_sorted(map,
                                 {},
                                 &std::pair<typename TestType::map_type::key_type,
                                            typename TestType::map_type::mapped_type>::first));
}

TEST_CASE("static_map at constness", "[static_map]")
{
    using map = test::int_to_name::map_type;

    STATIC_CHECK(
        std::is_same_v<decltype(std::declval<const map&>().at(0)), const std::string_view&>);
    STATIC_CHECK(std::is_same_v<decltype(std::declval<map&>().at(0)), std::string_view&>);
    STATIC_CHECK(std::is_same_v<decltype(std::declval<map&&>().at(0)), std::string_view&&>);
}

TEST_CASE("static_map modify values", "[static_map]")
{
    auto map = test::enum_to_data::map;

    map.at(test::num::two).d = 200;
    CHECK(map.at(test::num::two).d == 200);
    CHECK(map.at(test::num::three).d == 3);

    // the constexpr original is not affected
    CHECK(test::enum_to_data::map.at(test::num::two).d == 2);
}

TEST_CASE("static_map initializer list", "[static_map]")
{
    constexpr ztd::static_map<int, int, 3> map{{{3, 30}, {1, 10}, {2, 20}}};

    STATIC_CHECK(map.at(1) == 10);
    STATIC_CHECK(map.at(2) == 20);
    STATIC_CHECK(map.at(3) == 30);
    STATIC_CHECK(map.begin()->first == 1);
    STATIC_CHECK(!map.contains(0));
}

TEST_CASE("static_map range", "[static_map]")
{
    SECTION("array")
    {
        constexpr std::array<std::pair<int, int>, 2> items{{{2, 20}, {1, 10}}};
        constexpr ztd::static_map<int, int, 2> map{items};

        STATIC_CHECK(map.at(1) == 10);
        STATIC_CHECK(map.at(2) == 20);
    }

    SECTION("vector")
    {
        const std::vector<std::pair<int, int>> items{{2, 20}, {1, 10}};
        const ztd::static_map<int, int, 2> map{items};

        CHECK(map.at(1) == 10);
        CHECK(map.at(2) == 20);
    }
}

TEST_CASE("static_map empty", "[static_map]")
{
    constexpr std::array<std::pair<int, int>, 0> items{};
    constexpr ztd::static_map<int, int, 0> map{items};

    STATIC_CHECK(map.empty());
    STATIC_CHECK(map.size() == 0);
    STATIC_CHECK(!map.contains(0));
    STATIC_CHECK(map.begin() == map.end());
    CHECK_THROWS_AS(map.at(0), std::out_of_range);
}

TEST_CASE("static_map single item", "[static_map]")
{
    constexpr ztd::static_map<int, int, 1> map{{{7, 70}}};

    STATIC_CHECK(map.at(7) == 70);
    STATIC_CHECK(!map.contains(0));
}

TEST_CASE("static_map copy", "[static_map]")
{
    using map = test::int_to_name::map_type;

    STATIC_CHECK(std::is_trivially_destructible_v<map>);
    STATIC_CHECK(std::is_copy_constructible_v<map>);
    STATIC_CHECK(!std::is_default_constructible_v<map>);

    constexpr map copy = test::int_to_name::map;
    STATIC_CHECK(copy.at(5) == "five");
}
