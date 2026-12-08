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
#include <ranges>
#include <utility>

#include "utils/panic.hxx"
#include "utils/printing.hxx"
#include "utils/types.hxx"

#include "ztd/detail/types.hxx"

#include <catch2/catch_template_test_macros.hpp>
#include <catch2/catch_test_macros.hpp>

TEMPLATE_LIST_TEST_CASE("operator++", "[integer][increment]", test::integers)
{
    using Integer = TestType;

    SECTION("prefix")
    {
        auto x = Integer(1);
        auto& r = ++x;

        CHECK(&r == &x);
        CHECK(x == 2);
    }

    SECTION("postfix")
    {
        auto x = Integer(1);

        CHECK(x++ == 1);
        CHECK(x == 2);
    }

    SECTION("return types")
    {
        STATIC_REQUIRE(std::same_as<decltype(++std::declval<Integer&>()), Integer&>);
        STATIC_REQUIRE(std::same_as<decltype(std::declval<Integer&>()++), Integer>);
    }

    SECTION("constexpr support")
    {
        STATIC_REQUIRE(
            []
            {
                auto x = Integer(1);
                const auto old = x++;
                ++x;
                return old == 1 && x == 3;
            }());
    }

    SECTION("overflow")
    {
        if constexpr (test::is_strict)
        {
            CHECK(test::aborts(
                []
                {
                    auto x = Integer::MAX();
                    ++x;
                }));
            CHECK(test::aborts(
                []
                {
                    auto x = Integer::MAX();
                    x++;
                }));
        }
        else
        {
            auto x = Integer::MAX();
            CHECK(++x == Integer::MIN());
        }
    }
}

TEMPLATE_LIST_TEST_CASE("operator--", "[integer][increment]", test::integers)
{
    using Integer = TestType;

    SECTION("prefix")
    {
        auto x = Integer(2);
        auto& r = --x;

        CHECK(&r == &x);
        CHECK(x == 1);
    }

    SECTION("postfix")
    {
        auto x = Integer(2);

        CHECK(x-- == 2);
        CHECK(x == 1);
    }

    SECTION("return types")
    {
        STATIC_REQUIRE(std::same_as<decltype(--std::declval<Integer&>()), Integer&>);
        STATIC_REQUIRE(std::same_as<decltype(std::declval<Integer&>()--), Integer>);
    }

    SECTION("constexpr support")
    {
        STATIC_REQUIRE(
            []
            {
                auto x = Integer(3);
                const auto old = x--;
                --x;
                return old == 3 && x == 1;
            }());
    }

    SECTION("overflow")
    {
        if constexpr (test::is_strict)
        {
            CHECK(test::aborts(
                []
                {
                    auto x = Integer::MIN();
                    --x;
                }));
            CHECK(test::aborts(
                []
                {
                    auto x = Integer::MIN();
                    x--;
                }));
        }
        else
        {
            auto x = Integer::MIN();
            CHECK(--x == Integer::MAX());
        }
    }
}

TEMPLATE_LIST_TEST_CASE("iota", "[integer][increment]", test::integers)
{
    using Integer = TestType;
    using View = decltype(std::views::iota(Integer(0), Integer(5)));

    SECTION("concepts")
    {
        STATIC_REQUIRE(std::incrementable<Integer>);
        STATIC_REQUIRE(std::ranges::bidirectional_range<View>);
    }

    SECTION("forward")
    {
        std::int32_t expected = 0;
        for (const auto v : std::views::iota(Integer(0), Integer(5)))
        {
            CHECK(v == expected);
            ++expected;
        }
        CHECK(expected == 5);
    }

    SECTION("reverse")
    {
        std::int32_t expected = 5;
        for (const auto v : std::views::iota(Integer(0), Integer(5)) | std::views::reverse)
        {
            --expected;
            CHECK(v == expected);
        }
        CHECK(expected == 0);
    }
}
