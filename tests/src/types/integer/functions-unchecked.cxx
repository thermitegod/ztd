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

#include "ztd/detail/types.hxx"

#include <catch2/catch_template_test_macros.hpp>
#include <catch2/catch_test_macros.hpp>

TEMPLATE_LIST_TEST_CASE("unchecked_add", "[integer][unchecked]", test::integers)
{
    test::check_binary<test::panics, TestType>([](auto x, auto y) { return x.unchecked_add(y); },
                                               test::ov_add);
}

TEMPLATE_LIST_TEST_CASE("unchecked_sub", "[integer][unchecked]", test::integers)
{
    test::check_binary<test::panics, TestType>([](auto x, auto y) { return x.unchecked_sub(y); },
                                               test::ov_sub);
}

TEMPLATE_LIST_TEST_CASE("unchecked_mul", "[integer][unchecked]", test::integers)
{
    test::check_binary<test::panics, TestType>([](auto x, auto y) { return x.unchecked_mul(y); },
                                               test::ov_mul);
}

TEMPLATE_LIST_TEST_CASE("unchecked_neg", "[integer][unchecked]", test::integer_signed)
{
    test::check_unary<test::panics, TestType>([](auto x) { return x.unchecked_neg(); },
                                              test::ov_neg);
}

TEMPLATE_LIST_TEST_CASE("unchecked_shl", "[integer][unchecked]", test::integers)
{
    test::check_shift<test::panics, TestType>([](auto x, auto s) { return x.unchecked_shl(s); },
                                              test::ov_shl);
}

TEMPLATE_LIST_TEST_CASE("unchecked_shr", "[integer][unchecked]", test::integers)
{
    test::check_shift<test::panics, TestType>([](auto x, auto s) { return x.unchecked_shr(s); },
                                              test::ov_shr);
}

TEMPLATE_LIST_TEST_CASE("unchecked_div_exact", "[integer][unchecked]", test::integers)
{
    using Integer = TestType;
    using V = Integer::value_type;

    for (const auto& row : test::div_rows)
    {
        if (!test::fits<V>(row) || row.rem != 0)
        {
            continue;
        }

        CAPTURE(row.x, row.y);
        CHECK(Integer(static_cast<V>(row.x)).unchecked_div_exact(Integer(static_cast<V>(row.y))) ==
              Integer(static_cast<V>(row.down)));
    }
}

TEMPLATE_LIST_TEST_CASE("unchecked exact shifts", "[integer][unchecked]", test::integers)
{
    using Integer = TestType;

    for (const auto a : test::pattern_values<Integer>())
    {
        for (const auto s : test::shift_values<Integer>())
        {
            CAPTURE(+a, s);
            const auto x = Integer(a);
            const auto n = ztd::u32(s);

            if (const auto expected = x.shl_exact(n))
            {
                CHECK(x.unchecked_shl_exact(n) == *expected);
            }
            if (const auto expected = x.shr_exact(n))
            {
                CHECK(x.unchecked_shr_exact(n) == *expected);
            }
        }
    }
}
