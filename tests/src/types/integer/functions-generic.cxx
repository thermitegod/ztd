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

#include <optional>

#include "utils/arith.hxx"
#include "utils/printing.hxx"
#include "utils/types.hxx"

#include <catch2/catch_template_test_macros.hpp>
#include <catch2/catch_test_macros.hpp>

TEMPLATE_LIST_TEST_CASE("abs", "[integer][math]", test::integer_signed)
{
    test::check_unary<test::panics, TestType>([](auto x) { return x.abs(); }, test::ov_abs);
}

TEMPLATE_LIST_TEST_CASE("add", "[integer][math]", test::integers)
{
    test::check_binary<test::panics, TestType>([](auto x, auto y) { return x.add(y); },
                                               test::ov_add);
}

TEMPLATE_LIST_TEST_CASE("add other signedness", "[integer][math]", test::integers)
{
    test::check_mixed<test::panics, TestType>([](auto x, auto y) { return x.add_unsigned(y); },
                                              [](auto x, auto y) { return x.add_signed(y); },
                                              test::ov_add);
}

TEMPLATE_LIST_TEST_CASE("sub", "[integer][math]", test::integers)
{
    test::check_binary<test::panics, TestType>([](auto x, auto y) { return x.sub(y); },
                                               test::ov_sub);
}

TEMPLATE_LIST_TEST_CASE("sub other signedness", "[integer][math]", test::integers)
{
    test::check_mixed<test::panics, TestType>([](auto x, auto y) { return x.sub_unsigned(y); },
                                              [](auto x, auto y) { return x.sub_signed(y); },
                                              test::ov_sub);
}

TEMPLATE_LIST_TEST_CASE("mul", "[integer][math]", test::integers)
{
    test::check_binary<test::panics, TestType>([](auto x, auto y) { return x.mul(y); },
                                               test::ov_mul);
}

TEMPLATE_LIST_TEST_CASE("div", "[integer][math]", test::integers)
{
    const auto op = [](auto x, auto y) { return x.div(y); };

    SECTION("table")
    {
        test::check_div<test::panics, TestType>(op, &test::div_row::down);
    }
}

TEMPLATE_LIST_TEST_CASE("div_down", "[integer][math]", test::integers)
{
    const auto op = [](auto x, auto y) { return x.div_down(y); };

    SECTION("table")
    {
        test::check_div<test::panics, TestType>(op, &test::div_row::down);
    }
}

TEMPLATE_LIST_TEST_CASE("div_up", "[integer][math]", test::integers)
{
    const auto op = [](auto x, auto y) { return x.div_up(y); };

    SECTION("table")
    {
        test::check_div<test::panics, TestType>(op, &test::div_row::up);
    }
}

TEMPLATE_LIST_TEST_CASE("div_floor", "[integer][math]", test::integers)
{
    const auto op = [](auto x, auto y) { return x.div_floor(y); };

    SECTION("table")
    {
        test::check_div<test::panics, TestType>(op, &test::div_row::floor);
    }
}

TEMPLATE_LIST_TEST_CASE("div_ceil", "[integer][math]", test::integers)
{
    const auto op = [](auto x, auto y) { return x.div_ceil(y); };

    SECTION("table")
    {
        test::check_div<test::panics, TestType>(op, &test::div_row::ceil);
    }
}

TEMPLATE_LIST_TEST_CASE("div_euclid", "[integer][math]", test::integers)
{
    const auto op = [](auto x, auto y) { return x.div_euclid(y); };

    SECTION("table")
    {
        test::check_div<test::panics, TestType>(op, &test::div_row::euclid);
    }
}

TEMPLATE_LIST_TEST_CASE("div_exact", "[integer][math]", test::integers)
{
    using Integer = TestType;
    using V = Integer::value_type;

    for (const auto& row : test::div_rows)
    {
        if (!test::fits<V>(row))
        {
            continue;
        }

        CAPTURE(row.x, row.y);
        const auto result =
            Integer(static_cast<V>(row.x)).div_exact(Integer(static_cast<V>(row.y)));

        if (row.rem == 0)
        {
            REQUIRE(result.has_value());
            CHECK(*result == Integer(static_cast<V>(row.down)));
        }
        else
        {
            CHECK_FALSE(result.has_value());
        }
    }
}

TEMPLATE_LIST_TEST_CASE("rem", "[integer][math]", test::integers)
{
    const auto op = [](auto x, auto y) { return x.rem(y); };

    SECTION("table")
    {
        test::check_div<test::panics, TestType>(op, &test::div_row::rem);
    }
}

TEMPLATE_LIST_TEST_CASE("rem_euclid", "[integer][math]", test::integers)
{
    const auto op = [](auto x, auto y) { return x.rem_euclid(y); };

    SECTION("table")
    {
        test::check_div<test::panics, TestType>(op, &test::div_row::rem_euclid);
    }
}

TEMPLATE_LIST_TEST_CASE("divmod", "[integer][math]", test::integers)
{
    const auto op = [](auto x, auto y) { return x.divmod(y); };

    SECTION("table")
    {
        test::check_divmod<test::panics, TestType>(op);
    }
}

TEMPLATE_LIST_TEST_CASE("neg", "[integer][math]", test::integers)
{
    test::check_unary<test::panics, TestType>([](auto x) { return x.neg(); }, test::ov_neg);
}

TEMPLATE_LIST_TEST_CASE("pow", "[integer][math]", test::integers)
{
    test::check_pow<test::panics, TestType>([](auto x, auto e) { return x.pow(e); });
}

TEMPLATE_LIST_TEST_CASE("shl", "[integer][math]", test::integers)
{
    test::check_shift<test::panics, TestType>([](auto x, auto s) { return x.shl(s); },
                                              test::ov_shl);
}

TEMPLATE_LIST_TEST_CASE("shr", "[integer][math]", test::integers)
{
    test::check_shift<test::panics, TestType>([](auto x, auto s) { return x.shr(s); },
                                              test::ov_shr);
}
