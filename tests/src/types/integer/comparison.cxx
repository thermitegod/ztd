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

#include <compare>
#include <utility>

#include "utils/printing.hxx"
#include "utils/types.hxx"
#include "utils/values.hxx"

#include "ztd/detail/types.hxx"

#include <catch2/catch_template_test_macros.hpp>
#include <catch2/catch_test_macros.hpp>

namespace test
{
using integer_pairs = product_t<integers, integers>;
using cpp_pairs = product_t<integers, builtin_integers>;

template<typename A, typename B>
concept has_equal = requires(A a, B b) { a == b; };

template<typename A, typename B>
concept has_order = requires(A a, B b) { a <=> b; };

void
check_compare(const auto& lhs, const auto& rhs, auto a, auto b) noexcept
{
    CHECK((lhs == rhs) == std::cmp_equal(a, b));
    CHECK((lhs != rhs) == std::cmp_not_equal(a, b));
    CHECK((lhs < rhs) == std::cmp_less(a, b));
    CHECK((lhs <= rhs) == std::cmp_less_equal(a, b));
    CHECK((lhs > rhs) == std::cmp_greater(a, b));
    CHECK((lhs >= rhs) == std::cmp_greater_equal(a, b));

    const auto expected = std::cmp_less(a, b)      ? std::strong_ordering::less
                          : std::cmp_greater(a, b) ? std::strong_ordering::greater
                                                   : std::strong_ordering::equal;
    CHECK(((lhs <=> rhs) == expected));
}
} // namespace test

TEMPLATE_LIST_TEST_CASE("compare integers", "[integer][compare]", test::integer_pairs)
{
    using L = TestType::first_type;
    using R = TestType::second_type;

    for (const auto a : test::arithmetic_values<L>())
    {
        for (const auto b : test::arithmetic_values<R>())
        {
            CAPTURE(+a, +b);
            test::check_compare(L(a), R(b), a, b);
            test::check_compare(R(b), L(a), b, a);
        }
    }
}

TEMPLATE_LIST_TEST_CASE("compare cpp integers", "[integer][compare]", test::cpp_pairs)
{
    using Integer = TestType::first_type;
    using B = TestType::second_type;

    for (const auto a : test::arithmetic_values<Integer>())
    {
        for (const auto b : test::builtin_edge_values<B>())
        {
            CAPTURE(+a, +b);
            test::check_compare(Integer(a), b, a, b);
            test::check_compare(b, Integer(a), b, a);
        }
    }
}

TEMPLATE_LIST_TEST_CASE("compare constexpr support", "[integer][compare]", test::integer_pairs)
{
    using L = TestType::first_type;
    using R = TestType::second_type;

    STATIC_REQUIRE(L(1) == R(1));
    STATIC_REQUIRE(L(1) != R(2));
    STATIC_REQUIRE(L(2) > R(1));
    STATIC_REQUIRE(L(2) >= R(2));
    STATIC_REQUIRE(L(1) < R(2));
    STATIC_REQUIRE(L(2) <= R(2));
    STATIC_REQUIRE((L(1) <=> R(2)) == std::strong_ordering::less);
}

TEMPLATE_LIST_TEST_CASE("compare deleted", "[integer][compare]", test::integers)
{
    using Integer = TestType;

    STATIC_REQUIRE_FALSE(test::has_equal<Integer, bool>);
    STATIC_REQUIRE_FALSE(test::has_equal<Integer, char>);
    STATIC_REQUIRE_FALSE(test::has_equal<Integer, double>);
    STATIC_REQUIRE_FALSE(test::has_order<Integer, bool>);
    STATIC_REQUIRE_FALSE(test::has_order<Integer, char>);
    STATIC_REQUIRE_FALSE(test::has_order<Integer, double>);
}
