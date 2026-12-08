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

#include <limits>
#include <type_traits>

#include "utils/arith.hxx"
#include "utils/printing.hxx"
#include "utils/types.hxx"

#include "ztd/detail/types.hxx"

#include <catch2/catch_template_test_macros.hpp>
#include <catch2/catch_test_macros.hpp>

namespace test
{
template<typename Integer>
void
check_compound(auto assign, auto ref) noexcept
{
    for (const auto a : arithmetic_values<Integer>())
    {
        for (const auto b : arithmetic_values<Integer>())
        {
            const auto expected = ref(a, b);
            if (expected.overflow)
            {
                continue;
            }

            CAPTURE(+a, +b);
            auto x = Integer(a);
            auto& r = assign(x, Integer(b));

            CHECK(&r == &x);
            CHECK(x == Integer(expected.wrapped));
        }
    }
}
} // namespace test

TEMPLATE_LIST_TEST_CASE("operator+", "[integer][arithmetic]", test::integers)
{
    using Integer = TestType;
    using V = Integer::value_type;

    SECTION("reference")
    {
        test::check_binary<test::panics, Integer>([](auto a, auto b) { return a + b; },
                                                  test::ov_add);
    }

    SECTION("known values")
    {
        CHECK(Integer(5) + Integer(10) == Integer(15));
        CHECK(Integer(10) + Integer(5) == Integer(15));
        CHECK((Integer::MAX() - Integer(2)) + Integer(1) == Integer::MAX() - Integer(1));

        if constexpr (std::is_signed_v<V>)
        {
            CHECK(Integer(5) + Integer(-10) == Integer(-5));
            CHECK(Integer(-5) + Integer(10) == Integer(5));
            CHECK(Integer(-5) + Integer(-10) == Integer(-15));
        }
    }

    SECTION("constexpr support")
    {
        STATIC_REQUIRE(Integer(5) + Integer(10) == Integer(15));
    }
}

TEMPLATE_LIST_TEST_CASE("operator+=", "[integer][arithmetic]", test::integers)
{
    using Integer = TestType;

    SECTION("reference")
    {
        test::check_compound<Integer>([](auto& a, auto b) -> auto& { return a += b; },
                                      test::ov_add);
    }

    SECTION("known values")
    {
        auto x = Integer(5);
        CHECK((x += Integer(10)) == Integer(15));

        auto y = Integer(10);
        CHECK((y += y) == Integer(20));
    }
}

TEMPLATE_LIST_TEST_CASE("operator-", "[integer][arithmetic]", test::integers)
{
    using Integer = TestType;
    using V = Integer::value_type;

    SECTION("reference")
    {
        test::check_binary<test::panics, Integer>([](auto a, auto b) { return a - b; },
                                                  test::ov_sub);
    }

    SECTION("known values")
    {
        CHECK(Integer(10) - Integer(5) == Integer(5));
        CHECK(Integer(10) - Integer(10) == Integer(0));
        CHECK(Integer::MAX() - Integer(1) ==
              Integer(static_cast<V>(std::numeric_limits<V>::max() - 1)));

        if constexpr (std::is_signed_v<V>)
        {
            CHECK(Integer(5) - Integer(10) == Integer(-5));
            CHECK(Integer(5) - Integer(-10) == Integer(15));
            CHECK(Integer(-5) - Integer(10) == Integer(-15));
            CHECK(Integer(-5) - Integer(-10) == Integer(5));
        }
    }

    SECTION("constexpr support")
    {
        STATIC_REQUIRE(Integer(10) - Integer(5) == Integer(5));
    }
}

TEMPLATE_LIST_TEST_CASE("operator-=", "[integer][arithmetic]", test::integers)
{
    using Integer = TestType;
    using V = Integer::value_type;

    SECTION("reference")
    {
        test::check_compound<Integer>([](auto& a, auto b) -> auto& { return a -= b; },
                                      test::ov_sub);
    }

    SECTION("known values")
    {
        auto x = Integer(10);
        CHECK((x -= Integer(5)) == Integer(5));

        auto y = Integer(10);
        CHECK((y -= y) == Integer(0));

        if constexpr (std::is_signed_v<V>)
        {
            auto z = Integer(5);
            CHECK((z -= Integer(10)) == Integer(-5));
        }
    }
}

TEMPLATE_LIST_TEST_CASE("operator*", "[integer][arithmetic]", test::integers)
{
    using Integer = TestType;
    using V = Integer::value_type;

    SECTION("reference")
    {
        test::check_binary<test::panics, Integer>([](auto a, auto b) { return a * b; },
                                                  test::ov_mul);
    }

    SECTION("known values")
    {
        CHECK(Integer(5) * Integer(2) == Integer(10));
        CHECK(Integer(5) * Integer(5) == Integer(25));
        CHECK(Integer(10) * Integer(1) == Integer(10));
        CHECK(Integer(0) * Integer::MAX() == Integer(0));
        CHECK(Integer::MAX() * Integer(0) == Integer(0));

        if constexpr (std::is_signed_v<V>)
        {
            CHECK(Integer(2) * Integer(-3) == Integer(-6));
            CHECK(Integer(-2) * Integer(3) == Integer(-6));
            CHECK(Integer(-2) * Integer(-3) == Integer(6));
            CHECK(Integer(0) * Integer::MIN() == Integer(0));
            CHECK(Integer::MIN() * Integer(0) == Integer(0));
        }
    }

    SECTION("constexpr support")
    {
        STATIC_REQUIRE(Integer(5) * Integer(2) == Integer(10));
    }
}

TEMPLATE_LIST_TEST_CASE("operator*=", "[integer][arithmetic]", test::integers)
{
    using Integer = TestType;
    using V = Integer::value_type;

    SECTION("reference")
    {
        test::check_compound<Integer>([](auto& a, auto b) -> auto& { return a *= b; },
                                      test::ov_mul);
    }

    SECTION("known values")
    {
        auto x = Integer(5);
        CHECK((x *= Integer(2)) == Integer(10));

        auto y = Integer(5);
        CHECK((y *= y) == Integer(25));

        if constexpr (std::is_signed_v<V>)
        {
            auto z = Integer(-2);
            CHECK((z *= Integer(3)) == Integer(-6));
        }
    }
}

TEMPLATE_LIST_TEST_CASE("operator/", "[integer][arithmetic]", test::integers)
{
    using Integer = TestType;
    using V = Integer::value_type;

    SECTION("reference")
    {
        test::check_binary<test::panics, Integer>([](auto a, auto b) { return a / b; },
                                                  test::ov_div);
    }

    SECTION("known values")
    {
        CHECK(Integer(100) / Integer(5) == Integer(20));
        CHECK(Integer(10) / Integer(100) == Integer(0));
        CHECK(Integer(64) / Integer(2) == Integer(32));

        if constexpr (std::is_signed_v<V>)
        {
            CHECK(Integer(100) / Integer(-5) == Integer(-20));
            CHECK(Integer(-100) / Integer(5) == Integer(-20));
            CHECK(Integer(-100) / Integer(-5) == Integer(20));
        }
    }

    SECTION("constexpr support")
    {
        STATIC_REQUIRE(Integer(100) / Integer(5) == Integer(20));
    }
}

TEMPLATE_LIST_TEST_CASE("operator/=", "[integer][arithmetic]", test::integers)
{
    using Integer = TestType;
    using V = Integer::value_type;

    SECTION("reference")
    {
        test::check_compound<Integer>([](auto& a, auto b) -> auto& { return a /= b; },
                                      test::ov_div);
    }

    SECTION("known values")
    {
        auto x = Integer(100);
        CHECK((x /= Integer(5)) == Integer(20));

        auto y = Integer(10);
        CHECK((y /= y) == Integer(1));

        if constexpr (std::is_signed_v<V>)
        {
            auto z = Integer(100);
            CHECK((z /= Integer(-5)) == Integer(-20));
        }
    }
}

TEMPLATE_LIST_TEST_CASE("operator%", "[integer][arithmetic]", test::integers)
{
    using Integer = TestType;
    using V = Integer::value_type;

    SECTION("reference")
    {
        test::check_binary<test::panics, Integer>([](auto a, auto b) { return a % b; },
                                                  test::ov_rem);
    }

    SECTION("known values")
    {
        CHECK(Integer(10) % Integer(3) == Integer(1));
        CHECK(Integer(9) % Integer(3) == Integer(0));

        if constexpr (std::is_signed_v<V>)
        {
            CHECK(Integer(10) % Integer(-3) == Integer(1));
            CHECK(Integer(-10) % Integer(3) == Integer(-1));
            CHECK(Integer(-10) % Integer(-3) == Integer(-1));
        }
    }

    SECTION("constexpr support")
    {
        STATIC_REQUIRE(Integer(10) % Integer(3) == Integer(1));
    }
}

TEMPLATE_LIST_TEST_CASE("operator%=", "[integer][arithmetic]", test::integers)
{
    using Integer = TestType;
    using V = Integer::value_type;

    SECTION("reference")
    {
        test::check_compound<Integer>([](auto& a, auto b) -> auto& { return a %= b; },
                                      test::ov_rem);
    }

    SECTION("known values")
    {
        auto x = Integer(10);
        CHECK((x %= Integer(3)) == Integer(1));

        if constexpr (std::is_signed_v<V>)
        {
            auto y = Integer(-10);
            CHECK((y %= Integer(3)) == Integer(-1));
        }
    }
}
