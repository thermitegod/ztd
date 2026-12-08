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

TEMPLATE_LIST_TEST_CASE("strict_abs", "[integer][strict]", test::integer_signed)
{
    test::check_unary<test::panics, TestType>([](auto x) { return x.strict_abs(); }, test::ov_abs);
}

TEMPLATE_LIST_TEST_CASE("strict_add", "[integer][strict]", test::integers)
{
    test::check_binary<test::panics, TestType>([](auto x, auto y) { return x.strict_add(y); },
                                               test::ov_add);
}

TEMPLATE_LIST_TEST_CASE("strict_add other signedness", "[integer][strict]", test::integers)
{
    test::check_mixed<test::panics, TestType>([](auto x, auto y)
                                              { return x.strict_add_unsigned(y); },
                                              [](auto x, auto y) { return x.strict_add_signed(y); },
                                              test::ov_add);
}

TEMPLATE_LIST_TEST_CASE("strict_sub", "[integer][strict]", test::integers)
{
    test::check_binary<test::panics, TestType>([](auto x, auto y) { return x.strict_sub(y); },
                                               test::ov_sub);
}

TEMPLATE_LIST_TEST_CASE("strict_sub other signedness", "[integer][strict]", test::integers)
{
    test::check_mixed<test::panics, TestType>([](auto x, auto y)
                                              { return x.strict_sub_unsigned(y); },
                                              [](auto x, auto y) { return x.strict_sub_signed(y); },
                                              test::ov_sub);
}

TEMPLATE_LIST_TEST_CASE("strict_mul", "[integer][strict]", test::integers)
{
    test::check_binary<test::panics, TestType>([](auto x, auto y) { return x.strict_mul(y); },
                                               test::ov_mul);
}

TEMPLATE_LIST_TEST_CASE("strict_div", "[integer][strict]", test::integers)
{
    const auto op = [](auto x, auto y) { return x.strict_div(y); };

    SECTION("table")
    {
        test::check_div<test::panics, TestType>(op, &test::div_row::down);
    }
}

TEMPLATE_LIST_TEST_CASE("strict_div_down", "[integer][strict]", test::integers)
{
    const auto op = [](auto x, auto y) { return x.strict_div_down(y); };

    SECTION("table")
    {
        test::check_div<test::panics, TestType>(op, &test::div_row::down);
    }
}

TEMPLATE_LIST_TEST_CASE("strict_div_up", "[integer][strict]", test::integers)
{
    const auto op = [](auto x, auto y) { return x.strict_div_up(y); };

    SECTION("table")
    {
        test::check_div<test::panics, TestType>(op, &test::div_row::up);
    }
}

TEMPLATE_LIST_TEST_CASE("strict_div_floor", "[integer][strict]", test::integers)
{
    const auto op = [](auto x, auto y) { return x.strict_div_floor(y); };

    SECTION("table")
    {
        test::check_div<test::panics, TestType>(op, &test::div_row::floor);
    }
}

TEMPLATE_LIST_TEST_CASE("strict_div_ceil", "[integer][strict]", test::integers)
{
    const auto op = [](auto x, auto y) { return x.strict_div_ceil(y); };

    SECTION("table")
    {
        test::check_div<test::panics, TestType>(op, &test::div_row::ceil);
    }
}

TEMPLATE_LIST_TEST_CASE("strict_div_euclid", "[integer][strict]", test::integers)
{
    const auto op = [](auto x, auto y) { return x.strict_div_euclid(y); };

    SECTION("table")
    {
        test::check_div<test::panics, TestType>(op, &test::div_row::euclid);
    }
}

TEMPLATE_LIST_TEST_CASE("strict_rem", "[integer][strict]", test::integers)
{
    const auto op = [](auto x, auto y) { return x.strict_rem(y); };

    SECTION("table")
    {
        test::check_div<test::panics, TestType>(op, &test::div_row::rem);
    }
}

TEMPLATE_LIST_TEST_CASE("strict_rem_euclid", "[integer][strict]", test::integers)
{
    const auto op = [](auto x, auto y) { return x.strict_rem_euclid(y); };

    SECTION("table")
    {
        test::check_div<test::panics, TestType>(op, &test::div_row::rem_euclid);
    }
}

TEMPLATE_LIST_TEST_CASE("strict_divmod", "[integer][strict]", test::integers)
{
    const auto op = [](auto x, auto y) { return x.strict_divmod(y); };

    SECTION("table")
    {
        test::check_divmod<test::panics, TestType>(op);
    }
}

TEMPLATE_LIST_TEST_CASE("strict_neg", "[integer][strict]", test::integers)
{
    test::check_unary<test::panics, TestType>([](auto x) { return x.strict_neg(); }, test::ov_neg);
}

TEMPLATE_LIST_TEST_CASE("strict_pow", "[integer][strict]", test::integers)
{
    test::check_pow<test::panics, TestType>([](auto x, auto e) { return x.strict_pow(e); });
}

TEMPLATE_LIST_TEST_CASE("strict_shl", "[integer][strict]", test::integers)
{
    test::check_shift<test::panics, TestType>([](auto x, auto s) { return x.strict_shl(s); },
                                              test::ov_shl);
}

TEMPLATE_LIST_TEST_CASE("strict_shr", "[integer][strict]", test::integers)
{
    test::check_shift<test::panics, TestType>([](auto x, auto s) { return x.strict_shr(s); },
                                              test::ov_shr);
}
