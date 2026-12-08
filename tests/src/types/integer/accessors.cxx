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

namespace test
{
template<typename T>
concept has_rvalue_ptr = requires(T a) { std::move(a).ptr(); };
} // namespace test

TEMPLATE_LIST_TEST_CASE("data", "[integer][accessors]", test::integers)
{
    using Integer = TestType;
    using V = Integer::value_type;

    SECTION("edge values")
    {
        for (const auto v : test::edge_values<Integer>())
        {
            CAPTURE(+v);
            const auto x = Integer(v);

            CHECK(x.data() == v);
        }
    }

    SECTION("return type")
    {
        STATIC_REQUIRE(std::same_as<decltype(std::declval<const Integer&>().data()), V>);
        STATIC_REQUIRE(noexcept(std::declval<const Integer&>().data()));
    }

    SECTION("constexpr support")
    {
        STATIC_REQUIRE(Integer(100).data() == V{100});
    }
}

TEMPLATE_LIST_TEST_CASE("ptr", "[integer][accessors]", test::integers)
{
    using Integer = TestType;
    using V = Integer::value_type;

    SECTION("read")
    {
        for (const auto v : test::edge_values<Integer>())
        {
            CAPTURE(+v);
            const auto x = Integer(v);

            CHECK(*x.ptr() == v);
        }
    }

    SECTION("write")
    {
        auto x = Integer(1);
        *x.ptr() = V{9};

        CHECK(x == 9);
    }

    SECTION("stable address")
    {
        auto x = Integer(1);

        CHECK(x.ptr() == std::as_const(x).ptr());
        CHECK(static_cast<const void*>(x.ptr()) == static_cast<const void*>(&x));
    }

    SECTION("return types")
    {
        STATIC_REQUIRE(std::same_as<decltype(std::declval<Integer&>().ptr()), V*>);
        STATIC_REQUIRE(std::same_as<decltype(std::declval<const Integer&>().ptr()), const V*>);
        STATIC_REQUIRE(noexcept(std::declval<Integer&>().ptr()));
        STATIC_REQUIRE_FALSE(test::has_rvalue_ptr<Integer>);
    }

    SECTION("constexpr support")
    {
        STATIC_REQUIRE(
            []
            {
                auto x = Integer(1);
                *x.ptr() = V{9};
                return x.data();
            }() == V{9});
    }
}
