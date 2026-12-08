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

#include <ranges>
#include <vector>

#include "utils/arith.hxx"
#include "utils/printing.hxx"
#include "utils/types.hxx"

#include <catch2/catch_template_test_macros.hpp>
#include <catch2/catch_test_macros.hpp>

TEMPLATE_LIST_TEST_CASE("overflowing_abs", "[integer][overflowing]", test::integer_signed)
{
    test::check_unary<test::overflows, TestType>([](auto x) { return x.overflowing_abs(); },
                                                 test::ov_abs);
}

TEMPLATE_LIST_TEST_CASE("overflowing_add", "[integer][overflowing]", test::integers)
{
    test::check_binary<test::overflows, TestType>([](auto x, auto y)
                                                  { return x.overflowing_add(y); },
                                                  test::ov_add);
}

TEMPLATE_LIST_TEST_CASE("overflowing_add other signedness", "[integer][overflowing]",
                        test::integers)
{
    test::check_mixed<test::overflows, TestType>(
        [](auto x, auto y) { return x.overflowing_add_unsigned(y); },
        [](auto x, auto y) { return x.overflowing_add_signed(y); },
        test::ov_add);
}

TEMPLATE_LIST_TEST_CASE("overflowing_sub", "[integer][overflowing]", test::integers)
{
    test::check_binary<test::overflows, TestType>([](auto x, auto y)
                                                  { return x.overflowing_sub(y); },
                                                  test::ov_sub);
}

TEMPLATE_LIST_TEST_CASE("overflowing_sub other signedness", "[integer][overflowing]",
                        test::integers)
{
    test::check_mixed<test::overflows, TestType>(
        [](auto x, auto y) { return x.overflowing_sub_unsigned(y); },
        [](auto x, auto y) { return x.overflowing_sub_signed(y); },
        test::ov_sub);
}

TEMPLATE_LIST_TEST_CASE("overflowing_mul", "[integer][overflowing]", test::integers)
{
    test::check_binary<test::overflows, TestType>([](auto x, auto y)
                                                  { return x.overflowing_mul(y); },
                                                  test::ov_mul);
}

TEMPLATE_LIST_TEST_CASE("overflowing_div", "[integer][overflowing]", test::integers)
{
    const auto op = [](auto x, auto y) { return x.overflowing_div(y); };

    SECTION("table")
    {
        test::check_div<test::overflows, TestType>(op, &test::div_row::down);
    }

    SECTION("overflow")
    {
        test::check_min_div<test::overflows, TestType>(op);
    }
}

TEMPLATE_LIST_TEST_CASE("overflowing_div_down", "[integer][overflowing]", test::integers)
{
    const auto op = [](auto x, auto y) { return x.overflowing_div_down(y); };

    SECTION("table")
    {
        test::check_div<test::overflows, TestType>(op, &test::div_row::down);
    }

    SECTION("overflow")
    {
        test::check_min_div<test::overflows, TestType>(op);
    }
}

TEMPLATE_LIST_TEST_CASE("overflowing_div_up", "[integer][overflowing]", test::integers)
{
    const auto op = [](auto x, auto y) { return x.overflowing_div_up(y); };

    SECTION("table")
    {
        test::check_div<test::overflows, TestType>(op, &test::div_row::up);
    }

    SECTION("overflow")
    {
        test::check_min_div<test::overflows, TestType>(op);
    }
}

TEMPLATE_LIST_TEST_CASE("overflowing_div_floor", "[integer][overflowing]", test::integers)
{
    const auto op = [](auto x, auto y) { return x.overflowing_div_floor(y); };

    SECTION("table")
    {
        test::check_div<test::overflows, TestType>(op, &test::div_row::floor);
    }

    SECTION("overflow")
    {
        test::check_min_div<test::overflows, TestType>(op);
    }
}

TEMPLATE_LIST_TEST_CASE("overflowing_div_ceil", "[integer][overflowing]", test::integers)
{
    const auto op = [](auto x, auto y) { return x.overflowing_div_ceil(y); };

    SECTION("table")
    {
        test::check_div<test::overflows, TestType>(op, &test::div_row::ceil);
    }

    SECTION("overflow")
    {
        test::check_min_div<test::overflows, TestType>(op);
    }
}

TEMPLATE_LIST_TEST_CASE("overflowing_div_euclid", "[integer][overflowing]", test::integers)
{
    const auto op = [](auto x, auto y) { return x.overflowing_div_euclid(y); };

    SECTION("table")
    {
        test::check_div<test::overflows, TestType>(op, &test::div_row::euclid);
    }

    SECTION("overflow")
    {
        test::check_min_div<test::overflows, TestType>(op);
    }
}

TEMPLATE_LIST_TEST_CASE("overflowing_rem", "[integer][overflowing]", test::integers)
{
    const auto op = [](auto x, auto y) { return x.overflowing_rem(y); };

    SECTION("table")
    {
        test::check_div<test::overflows, TestType>(op, &test::div_row::rem);
    }

    SECTION("overflow")
    {
        test::check_min_rem<test::overflows, TestType>(op);
    }
}

TEMPLATE_LIST_TEST_CASE("overflowing_rem_euclid", "[integer][overflowing]", test::integers)
{
    const auto op = [](auto x, auto y) { return x.overflowing_rem_euclid(y); };

    SECTION("table")
    {
        test::check_div<test::overflows, TestType>(op, &test::div_row::rem_euclid);
    }

    SECTION("overflow")
    {
        test::check_min_rem<test::overflows, TestType>(op);
    }
}

TEMPLATE_LIST_TEST_CASE("overflowing_divmod", "[integer][overflowing]", test::integers)
{
    const auto op = [](auto x, auto y) { return x.overflowing_divmod(y); };

    SECTION("table")
    {
        test::check_divmod<test::overflows, TestType>(op);
    }

    SECTION("overflow")
    {
        test::check_min_divmod<test::overflows, TestType>(op);
    }
}

TEMPLATE_LIST_TEST_CASE("overflowing_neg", "[integer][overflowing]", test::integers)
{
    test::check_unary<test::overflows, TestType>([](auto x) { return x.overflowing_neg(); },
                                                 test::ov_neg);
}

TEMPLATE_LIST_TEST_CASE("overflowing_pow", "[integer][overflowing]", test::integers)
{
    test::check_pow<test::overflows, TestType>([](auto x, auto e) { return x.overflowing_pow(e); });
}

TEMPLATE_LIST_TEST_CASE("overflowing_shl", "[integer][overflowing]", test::integers)
{
    test::check_shift<test::overflows, TestType>([](auto x, auto s)
                                                 { return x.overflowing_shl(s); },
                                                 test::ov_shl);
}

TEMPLATE_LIST_TEST_CASE("overflowing_shr", "[integer][overflowing]", test::integers)
{
    test::check_shift<test::overflows, TestType>([](auto x, auto s)
                                                 { return x.overflowing_shr(s); },
                                                 test::ov_shr);
}

TEMPLATE_LIST_TEST_CASE("overflowing_next_multiple_of", "[integer][overflowing]", test::integers)
{
    const auto rhs = test::arithmetic_values<TestType>() |
                     std::views::filter([](auto v) { return v != 0; }) |
                     std::ranges::to<std::vector>();

    test::check_binary_over<test::overflows, TestType>(
        [](auto x, auto y) { return x.overflowing_next_multiple_of(y); },
        test::ov_next_multiple_of,
        rhs);
}
