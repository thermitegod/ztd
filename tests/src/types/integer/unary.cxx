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

#include <concepts>
#include <limits>

#include "utils/printing.hxx"
#include "utils/types.hxx"

#include "ztd/detail/types.hxx"

#include <catch2/catch_template_test_macros.hpp>
#include <catch2/catch_test_macros.hpp>

TEMPLATE_LIST_TEST_CASE("unary plus", "[integer][unary]", test::integer_signed)
{
    using Integer = TestType;
    using V = Integer::value_type;

    SECTION("zero")
    {
        auto value = Integer(0);
        CHECK(+value == Integer(0));
    }

    SECTION("positive")
    {
        auto value = Integer(100);
        CHECK(+value == Integer(100));
    }

    SECTION("negative")
    {
        auto value = Integer(-100);
        CHECK(+value == Integer(-100));
    }

    SECTION("limits")
    {
        CHECK(+Integer(std::numeric_limits<V>::min()) == Integer(std::numeric_limits<V>::min()));
        CHECK(+Integer(std::numeric_limits<V>::max()) == Integer(std::numeric_limits<V>::max()));
    }

    SECTION("constexpr support")
    {
        STATIC_REQUIRE(std::same_as<decltype(+Integer(100)), Integer>);
        STATIC_REQUIRE(+Integer(100) == Integer(100));
    }
}

TEMPLATE_LIST_TEST_CASE("unary minus", "[integer][unary]", test::integer_signed)
{
    using Integer = TestType;
    using V = Integer::value_type;

    SECTION("zero")
    {
        auto value = Integer(0);
        CHECK(-value == Integer(0));
    }

    SECTION("positive")
    {
        auto value = Integer(100);
        CHECK(-value == Integer(-100));
    }

    SECTION("negative")
    {
        auto value = Integer(-100);
        CHECK(-value == Integer(100));
    }

    SECTION("limits")
    {
        CHECK(-Integer(std::numeric_limits<V>::max()) ==
              Integer(std::numeric_limits<V>::min() + 1));
    }

    SECTION("constexpr support")
    {
        STATIC_REQUIRE(std::same_as<decltype(-Integer(100)), Integer>);
        STATIC_REQUIRE(-Integer(100) == Integer(-100));
    }
}
