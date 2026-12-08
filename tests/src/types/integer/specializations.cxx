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

#include <format>
#include <functional>
#include <limits>

#include "utils/panic.hxx"
#include "utils/printing.hxx"
#include "utils/types.hxx"
#include "utils/values.hxx"

#include "ztd/detail/types.hxx"

#include <catch2/catch_template_test_macros.hpp>
#include <catch2/catch_test_macros.hpp>

TEMPLATE_LIST_TEST_CASE("std::hash", "[integer][std]", test::integers)
{
    using Integer = TestType;
    using V = Integer::value_type;

    for (const auto v : test::edge_values<Integer>())
    {
        CAPTURE(+v);
        CHECK(std::hash<Integer>{}(Integer(v)) == std::hash<V>{}(v));
    }
}

TEMPLATE_LIST_TEST_CASE("std::numeric_limits", "[integer][std]", test::integers)
{
    using Integer = TestType;
    using V = Integer::value_type;
    using Limits = std::numeric_limits<Integer>;

    STATIC_REQUIRE(Limits::is_specialized);
    STATIC_REQUIRE(Limits::is_modulo == !test::is_strict);
    STATIC_REQUIRE(Limits::digits == std::numeric_limits<V>::digits);
    STATIC_REQUIRE(Limits::min() == Integer::MIN());
    STATIC_REQUIRE(Limits::lowest() == Integer::MIN());
    STATIC_REQUIRE(Limits::max() == Integer::MAX());
}

TEMPLATE_LIST_TEST_CASE("std::formatter", "[integer][std]", test::integers)
{
    using Integer = TestType;

    SECTION("basic")
    {
        CHECK(std::format("{}", Integer(100)) == "100");
    }

    SECTION("padded")
    {
        CHECK(std::format("{:06}", Integer(69)) == "000069");
    }

    SECTION("edge values")
    {
        for (const auto v : test::edge_values<Integer>())
        {
            CAPTURE(+v);
            CHECK(std::format("{}", Integer(v)) == std::format("{}", v));
        }
    }
}
