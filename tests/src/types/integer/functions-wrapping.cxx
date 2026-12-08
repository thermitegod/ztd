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

#include "utils/arith.hxx"
#include "utils/printing.hxx"
#include "utils/types.hxx"

#include <catch2/catch_template_test_macros.hpp>
#include <catch2/catch_test_macros.hpp>

TEMPLATE_LIST_TEST_CASE("wrapping_abs", "[integer][wrapping]", test::integer_signed)
{
    test::check_unary<test::wraps, TestType>([](auto x) { return x.wrapping_abs(); }, test::ov_abs);
}

TEMPLATE_LIST_TEST_CASE("wrapping_add", "[integer][wrapping]", test::integers)
{
    test::check_binary<test::wraps, TestType>([](auto x, auto y) { return x.wrapping_add(y); },
                                              test::ov_add);
}

TEMPLATE_LIST_TEST_CASE("wrapping_add other signedness", "[integer][wrapping]", test::integers)
{
    test::check_mixed<test::wraps, TestType>(
        [](auto x, auto y) { return x.wrapping_add_unsigned(y); },
        [](auto x, auto y) { return x.wrapping_add_signed(y); },
        test::ov_add);
}

TEMPLATE_LIST_TEST_CASE("wrapping_sub", "[integer][wrapping]", test::integers)
{
    test::check_binary<test::wraps, TestType>([](auto x, auto y) { return x.wrapping_sub(y); },
                                              test::ov_sub);
}

TEMPLATE_LIST_TEST_CASE("wrapping_sub other signedness", "[integer][wrapping]", test::integers)
{
    test::check_mixed<test::wraps, TestType>(
        [](auto x, auto y) { return x.wrapping_sub_unsigned(y); },
        [](auto x, auto y) { return x.wrapping_sub_signed(y); },
        test::ov_sub);
}

TEMPLATE_LIST_TEST_CASE("wrapping_mul", "[integer][wrapping]", test::integers)
{
    test::check_binary<test::wraps, TestType>([](auto x, auto y) { return x.wrapping_mul(y); },
                                              test::ov_mul);
}

TEMPLATE_LIST_TEST_CASE("wrapping_div", "[integer][wrapping]", test::integers)
{
    const auto op = [](auto x, auto y) { return x.wrapping_div(y); };

    SECTION("table")
    {
        test::check_div<test::wraps, TestType>(op, &test::div_row::down);
    }

    SECTION("overflow")
    {
        test::check_min_div<test::wraps, TestType>(op);
    }
}

TEMPLATE_LIST_TEST_CASE("wrapping_div_down", "[integer][wrapping]", test::integers)
{
    const auto op = [](auto x, auto y) { return x.wrapping_div_down(y); };

    SECTION("table")
    {
        test::check_div<test::wraps, TestType>(op, &test::div_row::down);
    }

    SECTION("overflow")
    {
        test::check_min_div<test::wraps, TestType>(op);
    }
}

TEMPLATE_LIST_TEST_CASE("wrapping_div_up", "[integer][wrapping]", test::integers)
{
    const auto op = [](auto x, auto y) { return x.wrapping_div_up(y); };

    SECTION("table")
    {
        test::check_div<test::wraps, TestType>(op, &test::div_row::up);
    }

    SECTION("overflow")
    {
        test::check_min_div<test::wraps, TestType>(op);
    }
}

TEMPLATE_LIST_TEST_CASE("wrapping_div_floor", "[integer][wrapping]", test::integers)
{
    const auto op = [](auto x, auto y) { return x.wrapping_div_floor(y); };

    SECTION("table")
    {
        test::check_div<test::wraps, TestType>(op, &test::div_row::floor);
    }

    SECTION("overflow")
    {
        test::check_min_div<test::wraps, TestType>(op);
    }
}

TEMPLATE_LIST_TEST_CASE("wrapping_div_ceil", "[integer][wrapping]", test::integers)
{
    const auto op = [](auto x, auto y) { return x.wrapping_div_ceil(y); };

    SECTION("table")
    {
        test::check_div<test::wraps, TestType>(op, &test::div_row::ceil);
    }

    SECTION("overflow")
    {
        test::check_min_div<test::wraps, TestType>(op);
    }
}

TEMPLATE_LIST_TEST_CASE("wrapping_div_euclid", "[integer][wrapping]", test::integers)
{
    const auto op = [](auto x, auto y) { return x.wrapping_div_euclid(y); };

    SECTION("table")
    {
        test::check_div<test::wraps, TestType>(op, &test::div_row::euclid);
    }

    SECTION("overflow")
    {
        test::check_min_div<test::wraps, TestType>(op);
    }
}

TEMPLATE_LIST_TEST_CASE("wrapping_rem", "[integer][wrapping]", test::integers)
{
    const auto op = [](auto x, auto y) { return x.wrapping_rem(y); };

    SECTION("table")
    {
        test::check_div<test::wraps, TestType>(op, &test::div_row::rem);
    }

    SECTION("overflow")
    {
        test::check_min_rem<test::wraps, TestType>(op);
    }
}

TEMPLATE_LIST_TEST_CASE("wrapping_rem_euclid", "[integer][wrapping]", test::integers)
{
    const auto op = [](auto x, auto y) { return x.wrapping_rem_euclid(y); };

    SECTION("table")
    {
        test::check_div<test::wraps, TestType>(op, &test::div_row::rem_euclid);
    }

    SECTION("overflow")
    {
        test::check_min_rem<test::wraps, TestType>(op);
    }
}

TEMPLATE_LIST_TEST_CASE("wrapping_divmod", "[integer][wrapping]", test::integers)
{
    const auto op = [](auto x, auto y) { return x.wrapping_divmod(y); };

    SECTION("table")
    {
        test::check_divmod<test::wraps, TestType>(op);
    }

    SECTION("overflow")
    {
        test::check_min_divmod<test::wraps, TestType>(op);
    }
}

TEMPLATE_LIST_TEST_CASE("wrapping_neg", "[integer][wrapping]", test::integers)
{
    test::check_unary<test::wraps, TestType>([](auto x) { return x.wrapping_neg(); }, test::ov_neg);
}

TEMPLATE_LIST_TEST_CASE("wrapping_pow", "[integer][wrapping]", test::integers)
{
    test::check_pow<test::wraps, TestType>([](auto x, auto e) { return x.wrapping_pow(e); });
}

TEMPLATE_LIST_TEST_CASE("wrapping_shl", "[integer][wrapping]", test::integers)
{
    test::check_shift<test::wraps, TestType>([](auto x, auto s) { return x.wrapping_shl(s); },
                                             test::ov_shl);
}

TEMPLATE_LIST_TEST_CASE("wrapping_shr", "[integer][wrapping]", test::integers)
{
    test::check_shift<test::wraps, TestType>([](auto x, auto s) { return x.wrapping_shr(s); },
                                             test::ov_shr);
}
