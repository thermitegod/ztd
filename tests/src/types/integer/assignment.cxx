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
#include <utility>

#include "utils/printing.hxx"
#include "utils/types.hxx"
#include "utils/values.hxx"

#include "ztd/detail/types.hxx"

#include <catch2/catch_template_test_macros.hpp>
#include <catch2/catch_test_macros.hpp>

TEMPLATE_LIST_TEST_CASE("assignment", "[integer][assignment]", test::integers)
{
    using Integer = TestType;

    SECTION("copy")
    {
        for (const auto v : test::edge_values<Integer>())
        {
            CAPTURE(+v);
            const auto src = Integer(v);
            auto dst = Integer(0);

            dst = src;

            CHECK(dst == src);
        }
    }

    SECTION("move")
    {
        for (const auto v : test::edge_values<Integer>())
        {
            CAPTURE(+v);
            auto src = Integer(v);
            auto dst = Integer(0);

            dst = std::move(src);

            CHECK(dst == Integer(v));
        }
    }

    SECTION("self")
    {
        auto value = Integer(100);
        auto& ref = value;

        value = ref;

        CHECK(value == Integer(100));
    }

    SECTION("chained")
    {
        auto a = Integer(0);
        auto b = Integer(0);

        a = b = Integer(100);

        CHECK(a == Integer(100));
        CHECK(b == Integer(100));
    }

    SECTION("constexpr support")
    {
        constexpr auto assign = []
        {
            auto value = Integer(0);
            value = Integer(100);
            return value;
        };

        STATIC_REQUIRE(std::same_as<decltype(std::declval<Integer&>() = Integer(0)), Integer&>);
        STATIC_REQUIRE(assign() == Integer(100));
    }
}
