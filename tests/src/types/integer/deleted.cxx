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
#include <type_traits>

#include "utils/printing.hxx"
#include "utils/types.hxx"

#include "ztd/detail/types.hxx"

#include <catch2/catch_template_test_macros.hpp>
#include <catch2/catch_test_macros.hpp>

namespace test
{
template<typename T>
concept has_unary_plus = requires(T a) { +a; };
template<typename T>
concept has_unary_minus = requires(T a) { -a; };

template<typename T, typename... From>
inline constexpr bool not_constructible = (!std::is_constructible_v<T, From> && ...);

template<typename T, typename... From>
inline constexpr bool not_assignable = (!std::is_assignable_v<T&, From> && ...);

template<typename From, typename... To>
inline constexpr bool not_convertible =
    ((!std::is_constructible_v<To, From> && !std::is_convertible_v<From, To>) && ...);
} // namespace test

TEMPLATE_LIST_TEST_CASE("deleted constructor", "[integer][deleted]", test::integers)
{
    using Integer = TestType;

    SECTION("character")
    {
        STATIC_REQUIRE(
            test::not_constructible<Integer, char, wchar_t, char8_t, char16_t, char32_t>);
    }

    SECTION("boolean")
    {
        STATIC_REQUIRE(test::not_constructible<Integer, bool>);
    }
}

TEMPLATE_LIST_TEST_CASE("deleted operator=", "[integer][deleted]", test::integers)
{
    using Integer = TestType;

    SECTION("character")
    {
        STATIC_REQUIRE(test::not_assignable<Integer, char, wchar_t, char8_t, char16_t, char32_t>);
    }

    SECTION("boolean")
    {
        STATIC_REQUIRE(test::not_assignable<Integer, bool>);
    }

    SECTION("allowed")
    {
        STATIC_REQUIRE(std::is_assignable_v<Integer&, int>);
        STATIC_REQUIRE(std::is_assignable_v<Integer&, Integer>);
    }
}

TEMPLATE_LIST_TEST_CASE("deleted conversion", "[integer][deleted]", test::integers)
{
    using Integer = TestType;

    SECTION("boolean")
    {
        STATIC_REQUIRE(test::not_convertible<Integer, bool>);
    }

    SECTION("character")
    {
        STATIC_REQUIRE(test::not_convertible<Integer, char, wchar_t, char8_t, char16_t, char32_t>);
    }

    SECTION("integer")
    {
        STATIC_REQUIRE(test::not_convertible<Integer,
                                             signed char,
                                             unsigned char,
                                             short,
                                             unsigned short,
                                             int,
                                             unsigned int,
                                             long,
                                             unsigned long,
                                             long long,
                                             unsigned long long>);
    }

    SECTION("floating")
    {
        STATIC_REQUIRE(test::not_convertible<Integer, float, double, long double>);
    }
}

TEMPLATE_LIST_TEST_CASE("deleted unary operators", "[integer][deleted]", test::integers)
{
    using Integer = TestType;
    using V = Integer::value_type;

    SECTION("plus")
    {
        STATIC_REQUIRE(test::has_unary_plus<Integer> == std::is_signed_v<V>);
    }

    SECTION("minus")
    {
        STATIC_REQUIRE(test::has_unary_minus<Integer> == std::is_signed_v<V>);
    }
}
