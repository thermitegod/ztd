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

TEMPLATE_LIST_TEST_CASE("saturating_abs", "[integer][saturating]", test::integer_signed)
{
    test::check_unary<test::saturates, TestType>([](auto x) { return x.saturating_abs(); },
                                                 test::ov_abs);
}

TEMPLATE_LIST_TEST_CASE("saturating_add", "[integer][saturating]", test::integers)
{
    test::check_binary<test::saturates, TestType>([](auto x, auto y)
                                                  { return x.saturating_add(y); },
                                                  test::ov_add);
}

TEMPLATE_LIST_TEST_CASE("saturating_add other signedness", "[integer][saturating]", test::integers)
{
    test::check_mixed<test::saturates, TestType>(
        [](auto x, auto y) { return x.saturating_add_unsigned(y); },
        [](auto x, auto y) { return x.saturating_add_signed(y); },
        test::ov_add);
}

TEMPLATE_LIST_TEST_CASE("saturating_sub", "[integer][saturating]", test::integers)
{
    test::check_binary<test::saturates, TestType>([](auto x, auto y)
                                                  { return x.saturating_sub(y); },
                                                  test::ov_sub);
}

TEMPLATE_LIST_TEST_CASE("saturating_sub other signedness", "[integer][saturating]", test::integers)
{
    test::check_mixed<test::saturates, TestType>(
        [](auto x, auto y) { return x.saturating_sub_unsigned(y); },
        [](auto x, auto y) { return x.saturating_sub_signed(y); },
        test::ov_sub);
}

TEMPLATE_LIST_TEST_CASE("saturating_mul", "[integer][saturating]", test::integers)
{
    test::check_binary<test::saturates, TestType>([](auto x, auto y)
                                                  { return x.saturating_mul(y); },
                                                  test::ov_mul);
}

TEMPLATE_LIST_TEST_CASE("saturating_div", "[integer][saturating]", test::integers)
{
    const auto op = [](auto x, auto y) { return x.saturating_div(y); };

    SECTION("table")
    {
        test::check_div<test::saturates, TestType>(op, &test::div_row::down);
    }

    SECTION("overflow")
    {
        test::check_min_div<test::saturates, TestType>(op);
    }
}

TEMPLATE_LIST_TEST_CASE("saturating_div_down", "[integer][saturating]", test::integers)
{
    const auto op = [](auto x, auto y) { return x.saturating_div_down(y); };

    SECTION("table")
    {
        test::check_div<test::saturates, TestType>(op, &test::div_row::down);
    }

    SECTION("overflow")
    {
        test::check_min_div<test::saturates, TestType>(op);
    }
}

TEMPLATE_LIST_TEST_CASE("saturating_div_up", "[integer][saturating]", test::integers)
{
    const auto op = [](auto x, auto y) { return x.saturating_div_up(y); };

    SECTION("table")
    {
        test::check_div<test::saturates, TestType>(op, &test::div_row::up);
    }

    SECTION("overflow")
    {
        test::check_min_div<test::saturates, TestType>(op);
    }
}

TEMPLATE_LIST_TEST_CASE("saturating_div_floor", "[integer][saturating]", test::integers)
{
    const auto op = [](auto x, auto y) { return x.saturating_div_floor(y); };

    SECTION("table")
    {
        test::check_div<test::saturates, TestType>(op, &test::div_row::floor);
    }

    SECTION("overflow")
    {
        test::check_min_div<test::saturates, TestType>(op);
    }
}

TEMPLATE_LIST_TEST_CASE("saturating_div_ceil", "[integer][saturating]", test::integers)
{
    const auto op = [](auto x, auto y) { return x.saturating_div_ceil(y); };

    SECTION("table")
    {
        test::check_div<test::saturates, TestType>(op, &test::div_row::ceil);
    }

    SECTION("overflow")
    {
        test::check_min_div<test::saturates, TestType>(op);
    }
}

TEMPLATE_LIST_TEST_CASE("saturating_div_euclid", "[integer][saturating]", test::integers)
{
    const auto op = [](auto x, auto y) { return x.saturating_div_euclid(y); };

    SECTION("table")
    {
        test::check_div<test::saturates, TestType>(op, &test::div_row::euclid);
    }

    SECTION("overflow")
    {
        test::check_min_div<test::saturates, TestType>(op);
    }
}

TEMPLATE_LIST_TEST_CASE("saturating_neg", "[integer][saturating]", test::integer_signed)
{
    test::check_unary<test::saturates, TestType>([](auto x) { return x.saturating_neg(); },
                                                 test::ov_neg);
}

TEMPLATE_LIST_TEST_CASE("saturating_pow", "[integer][saturating]", test::integers)
{
    test::check_pow<test::saturates, TestType>([](auto x, auto e) { return x.saturating_pow(e); });
}
