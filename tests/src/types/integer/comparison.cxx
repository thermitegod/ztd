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

#include <functional>
#include <utility>

#include "utils/printing.hxx"
#include "utils/types.hxx"
#include "utils/values.hxx"

#include "ztd/detail/types.hxx"

#include <catch2/catch_template_test_macros.hpp>
#include <catch2/catch_test_macros.hpp>

namespace test
{
using cpp_pairs = test::product_t<test::integers, test::builtin_integers>;

template<typename Integer>
void
check_basic(auto op, auto ref) noexcept
{
    for (const auto a : edge_values<Integer>())
    {
        for (const auto b : edge_values<Integer>())
        {
            CAPTURE(+a, +b);
            CHECK(op(Integer(a), Integer(b)) == ref(a, b));
        }
    }
}

template<typename Pair>
void
check_cpp_integers(auto op, auto ref) noexcept
{
    using Integer = Pair::first_type;
    using B = Pair::second_type;

    for (const auto a : edge_values<Integer>())
    {
        for (const auto b : builtin_edge_values<B>())
        {
            CAPTURE(+a, +b);
            CHECK(op(Integer(a), b) == ref(a, b));
            CHECK(op(b, Integer(a)) == ref(b, a));
        }
    }
}
} // namespace test

TEMPLATE_LIST_TEST_CASE("operator==", "[integer][compare]", test::integers)
{
    test::check_basic<TestType>(std::equal_to<>{},
                                [](auto a, auto b) { return std::cmp_equal(a, b); });
}

TEMPLATE_LIST_TEST_CASE("operator== cpp integers", "[integer][compare]", test::cpp_pairs)
{
    test::check_cpp_integers<TestType>(std::equal_to<>{},
                                       [](auto a, auto b) { return std::cmp_equal(a, b); });
}

TEMPLATE_LIST_TEST_CASE("operator!=", "[integer][compare]", test::integers)
{
    test::check_basic<TestType>(std::not_equal_to<>{},
                                [](auto a, auto b) { return std::cmp_not_equal(a, b); });
}

TEMPLATE_LIST_TEST_CASE("operator!= cpp integers", "[integer][compare]", test::cpp_pairs)
{
    test::check_cpp_integers<TestType>(std::not_equal_to<>{},
                                       [](auto a, auto b) { return std::cmp_not_equal(a, b); });
}

TEMPLATE_LIST_TEST_CASE("operator>", "[integer][compare]", test::integers)
{
    test::check_basic<TestType>(std::greater<>{},
                                [](auto a, auto b) { return std::cmp_greater(a, b); });
}

TEMPLATE_LIST_TEST_CASE("operator> cpp integers", "[integer][compare]", test::cpp_pairs)
{
    test::check_cpp_integers<TestType>(std::greater<>{},
                                       [](auto a, auto b) { return std::cmp_greater(a, b); });
}

TEMPLATE_LIST_TEST_CASE("operator>=", "[integer][compare]", test::integers)
{
    test::check_basic<TestType>(std::greater_equal<>{},
                                [](auto a, auto b) { return std::cmp_greater_equal(a, b); });
}

TEMPLATE_LIST_TEST_CASE("operator>= cpp integers", "[integer][compare]", test::cpp_pairs)
{
    test::check_cpp_integers<TestType>(std::greater_equal<>{},
                                       [](auto a, auto b) { return std::cmp_greater_equal(a, b); });
}

TEMPLATE_LIST_TEST_CASE("operator<", "[integer][compare]", test::integers)
{
    test::check_basic<TestType>(std::less<>{}, [](auto a, auto b) { return std::cmp_less(a, b); });
}

TEMPLATE_LIST_TEST_CASE("operator< cpp integers", "[integer][compare]", test::cpp_pairs)
{
    test::check_cpp_integers<TestType>(std::less<>{},
                                       [](auto a, auto b) { return std::cmp_less(a, b); });
}

TEMPLATE_LIST_TEST_CASE("operator<=", "[integer][compare]", test::integers)
{
    test::check_basic<TestType>(std::less_equal<>{},
                                [](auto a, auto b) { return std::cmp_less_equal(a, b); });
}

TEMPLATE_LIST_TEST_CASE("operator<= cpp integers", "[integer][compare]", test::cpp_pairs)
{
    test::check_cpp_integers<TestType>(std::less_equal<>{},
                                       [](auto a, auto b) { return std::cmp_less_equal(a, b); });
}

TEMPLATE_LIST_TEST_CASE("compare constexpr support", "[integer][compare]", test::integers)
{
    using Integer = TestType;

    STATIC_REQUIRE(Integer(1) == Integer(1));
    STATIC_REQUIRE(Integer(1) != Integer(2));
    STATIC_REQUIRE(Integer(2) > Integer(1));
    STATIC_REQUIRE(Integer(2) >= Integer(2));
    STATIC_REQUIRE(Integer(1) < Integer(2));
    STATIC_REQUIRE(Integer(2) <= Integer(2));
}
