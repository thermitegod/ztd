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

namespace test
{
template<typename Integer>
void
check_checked_div(auto op, std::int32_t div_row::* column) noexcept
{
    SECTION("table")
    {
        check_div<checked, Integer>(op, column);
    }

    SECTION("errors")
    {
        CHECK_FALSE(op(Integer(1), Integer(0)).has_value());
        check_min_div<checked, Integer>(op);
    }
}
} // namespace test

TEMPLATE_LIST_TEST_CASE("checked_abs", "[integer][checked]", test::integer_signed)
{
    test::check_unary<test::checked, TestType>([](auto x) { return x.checked_abs(); },
                                               test::ov_abs);
}

TEMPLATE_LIST_TEST_CASE("checked_neg", "[integer][checked]", test::integers)
{
    test::check_unary<test::checked, TestType>([](auto x) { return x.checked_neg(); },
                                               test::ov_neg);
}

TEMPLATE_LIST_TEST_CASE("checked_add", "[integer][checked]", test::integers)
{
    test::check_binary<test::checked, TestType>([](auto x, auto y) { return x.checked_add(y); },
                                                test::ov_add);
}

TEMPLATE_LIST_TEST_CASE("checked_add other signedness", "[integer][checked]", test::integers)
{
    test::check_mixed<test::checked, TestType>(
        [](auto x, auto y) { return x.checked_add_unsigned(y); },
        [](auto x, auto y) { return x.checked_add_signed(y); },
        test::ov_add);
}

TEMPLATE_LIST_TEST_CASE("checked_sub", "[integer][checked]", test::integers)
{
    test::check_binary<test::checked, TestType>([](auto x, auto y) { return x.checked_sub(y); },
                                                test::ov_sub);
}

TEMPLATE_LIST_TEST_CASE("checked_sub other signedness", "[integer][checked]", test::integers)
{
    test::check_mixed<test::checked, TestType>(
        [](auto x, auto y) { return x.checked_sub_unsigned(y); },
        [](auto x, auto y) { return x.checked_sub_signed(y); },
        test::ov_sub);
}

TEMPLATE_LIST_TEST_CASE("checked_mul", "[integer][checked]", test::integers)
{
    test::check_binary<test::checked, TestType>([](auto x, auto y) { return x.checked_mul(y); },
                                                test::ov_mul);
}

TEMPLATE_LIST_TEST_CASE("checked_pow", "[integer][checked]", test::integers)
{
    using Integer = TestType;
    using V = Integer::value_type;

    SECTION("reference")
    {
        test::check_pow<test::checked, Integer>([](auto x, auto e) { return x.checked_pow(e); });
    }

    SECTION("huge exponent")
    {
        const auto odd = ztd::u32::MAX();
        const auto even = odd - ztd::u32(1);

        test::check_optional<Integer>(Integer(0).checked_pow(odd), std::optional<V>(V{0}));
        test::check_optional<Integer>(Integer(1).checked_pow(odd), std::optional<V>(V{1}));
        test::check_optional<Integer>(Integer(2).checked_pow(odd), std::optional<V>());

        if constexpr (std::is_signed_v<V>)
        {
            test::check_optional<Integer>(Integer(-1).checked_pow(odd),
                                          std::optional<V>(static_cast<V>(-1)));
            test::check_optional<Integer>(Integer(-1).checked_pow(even), std::optional<V>(V{1}));
        }
    }
}

TEMPLATE_LIST_TEST_CASE("checked_shl", "[integer][checked]", test::integers)
{
    test::check_shift<test::checked, TestType>([](auto x, auto s) { return x.checked_shl(s); },
                                               test::ov_shl);
}

TEMPLATE_LIST_TEST_CASE("checked_shr", "[integer][checked]", test::integers)
{
    test::check_shift<test::checked, TestType>([](auto x, auto s) { return x.checked_shr(s); },
                                               test::ov_shr);
}

TEMPLATE_LIST_TEST_CASE("checked_div", "[integer][checked]", test::integers)
{
    test::check_checked_div<TestType>([](auto x, auto y) { return x.checked_div(y); },
                                      &test::div_row::down);
}

TEMPLATE_LIST_TEST_CASE("checked_div_down", "[integer][checked]", test::integers)
{
    test::check_checked_div<TestType>([](auto x, auto y) { return x.checked_div_down(y); },
                                      &test::div_row::down);
}

TEMPLATE_LIST_TEST_CASE("checked_div_up", "[integer][checked]", test::integers)
{
    test::check_checked_div<TestType>([](auto x, auto y) { return x.checked_div_up(y); },
                                      &test::div_row::up);
}

TEMPLATE_LIST_TEST_CASE("checked_div_floor", "[integer][checked]", test::integers)
{
    test::check_checked_div<TestType>([](auto x, auto y) { return x.checked_div_floor(y); },
                                      &test::div_row::floor);
}

TEMPLATE_LIST_TEST_CASE("checked_div_ceil", "[integer][checked]", test::integers)
{
    test::check_checked_div<TestType>([](auto x, auto y) { return x.checked_div_ceil(y); },
                                      &test::div_row::ceil);
}

TEMPLATE_LIST_TEST_CASE("checked_div_euclid", "[integer][checked]", test::integers)
{
    test::check_checked_div<TestType>([](auto x, auto y) { return x.checked_div_euclid(y); },
                                      &test::div_row::euclid);
}

TEMPLATE_LIST_TEST_CASE("checked_rem", "[integer][checked]", test::integers)
{
    test::check_checked_div<TestType>([](auto x, auto y) { return x.checked_rem(y); },
                                      &test::div_row::rem);
}

TEMPLATE_LIST_TEST_CASE("checked_rem_euclid", "[integer][checked]", test::integers)
{
    test::check_checked_div<TestType>([](auto x, auto y) { return x.checked_rem_euclid(y); },
                                      &test::div_row::rem_euclid);
}

TEMPLATE_LIST_TEST_CASE("checked_divmod", "[integer][checked]", test::integers)
{
    const auto op = [](auto x, auto y) { return x.checked_divmod(y); };

    SECTION("table")
    {
        test::check_divmod<test::checked, TestType>(op);
    }

    SECTION("errors")
    {
        CHECK_FALSE(op(TestType(1), TestType(0)).has_value());
        test::check_min_divmod<test::checked, TestType>(op);
    }
}

TEMPLATE_LIST_TEST_CASE("checked_div_exact", "[integer][checked]", test::integers)
{
    using Integer = TestType;
    using V = Integer::value_type;

    SECTION("table")
    {
        for (const auto& row : test::div_rows)
        {
            if (!test::fits<V>(row))
            {
                continue;
            }

            CAPTURE(row.x, row.y);
            std::optional<V> expected;
            if (row.rem == 0)
            {
                expected = static_cast<V>(row.down);
            }
            test::check_optional<Integer>(
                Integer(static_cast<V>(row.x)).checked_div_exact(Integer(static_cast<V>(row.y))),
                expected);
        }
    }

    SECTION("errors")
    {
        CHECK_FALSE(Integer(1).checked_div_exact(Integer(0)).has_value());

        if constexpr (std::is_signed_v<V>)
        {
            CHECK_FALSE(Integer::MIN().checked_div_exact(Integer(-1)).has_value());
        }
    }
}
