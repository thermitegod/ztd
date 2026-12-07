/**
 * Copyright (C) 2025 Brandon Zorn <brandonzorn@cock.li>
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

#include <doctest/doctest.h>

#include "ztd/detail/types.hxx"

// Note - can not check overflow/underflow because
//        the basic operators are implimented using
//        functions that will panic

TEST_SUITE("signed integer<T>")
{
    TEST_CASE_TEMPLATE("operator+ ",
                       TestType,
                       //
                       ztd::i8,
                       ztd::i16,
                       ztd::i32,
                       ztd::i64,
                       ztd::isize)
    {
        using Integer = TestType;

        SUBCASE("basic")
        {
            auto a = Integer(1);
            auto b = Integer(2);

            CHECK(a + a == Integer(2));
            CHECK(a + b == Integer(3));
            CHECK(b + a == Integer(3));
            CHECK(b + b == Integer(4));

            CHECK((Integer::MAX() - Integer(2)) + Integer(1) == Integer::MAX() - Integer(1));
        }

        SUBCASE("self")
        {
            const auto x = Integer(10);
            CHECK(x + x == Integer(20));
            CHECK(Integer(10) + Integer(10) == Integer(20));
        }

        SUBCASE("positive + positive")
        {
            CHECK(Integer(5) + Integer(10) == Integer(15));
        }

        SUBCASE("positive + negative")
        {
            CHECK(Integer(5) + Integer(-10) == Integer(-5));
        }

        SUBCASE("negative + positive")
        {
            CHECK(Integer(-5) + Integer(10) == Integer(5));
        }

        SUBCASE("negative + negative")
        {
            CHECK(Integer(-5) + Integer(-10) == Integer(-15));
        }

        SUBCASE("overflow")
        {
            // CHECK_THROWS_AS(Integer::MAX() + Integer(1), std::runtime_error);
        }

        SUBCASE("underflow")
        {
            // CHECK_THROWS_AS(Integer::MIN() + Integer(-1), std::runtime_error);
        }
    }

    TEST_CASE_TEMPLATE("operator+= ",
                       TestType,
                       //
                       ztd::i8,
                       ztd::i16,
                       ztd::i32,
                       ztd::i64,
                       ztd::isize)
    {
        using Integer = TestType;

        SUBCASE("basic")
        {
            auto a = Integer(1);
            auto b = Integer(2);

            CHECK((a += a) == Integer(2));
            CHECK((a += b) == Integer(4));
            CHECK((b += a) == Integer(6));
            CHECK((b += b) == Integer(12));
        }

        SUBCASE("error")
        {
            // auto max = Integer::MAX();
            // CHECK_THROWS_AS(max += Integer(1), std::runtime_error);
        }

        SUBCASE("self")
        {
            auto x = Integer(10);
            CHECK((x += x) == Integer(20));
        }

        SUBCASE("positive += positive")
        {
            auto x = Integer(5);
            CHECK((x += Integer(10)) == Integer(15));
        }

        SUBCASE("positive += negative")
        {
            auto x = Integer(5);
            CHECK((x += Integer(-10)) == Integer(-5));
        }

        SUBCASE("negative += positive")
        {
            auto x = Integer(-5);
            CHECK((x += Integer(10)) == Integer(5));
        }

        SUBCASE("negative += negative")
        {
            auto x = Integer(-5);
            CHECK((x += Integer(-10)) == Integer(-15));
        }

        SUBCASE("overflow")
        {
            // auto x = Integer::MAX();
            // CHECK_THROWS_AS(x += Integer(1), std::runtime_error);
        }

        SUBCASE("underflow")
        {
            // auto x = Integer::MIN();
            // CHECK_THROWS_AS(x += Integer(-1), std::runtime_error);
        }
    }

    TEST_CASE_TEMPLATE("operator- ",
                       TestType,
                       //
                       ztd::i8,
                       ztd::i16,
                       ztd::i32,
                       ztd::i64,
                       ztd::isize)
    {
        using Integer = TestType;

        SUBCASE("basic")
        {
            auto big = Integer::MAX();
            auto small = Integer(1);

            CHECK(small - small == Integer(0));
            CHECK(big - small == Integer::MAX() - Integer(1));
            CHECK(big - big == Integer(0));

            CHECK(Integer(1) - Integer(1) == Integer(0));
        }

        SUBCASE("self")
        {
            const auto x = Integer(10);
            CHECK(x - x == Integer(0));
            CHECK(Integer(100) - Integer(100) == Integer(0));
        }

        SUBCASE("positive - positive")
        {
            CHECK(Integer(5) - Integer(10) == Integer(-5));
        }

        SUBCASE("positive - negative")
        {
            CHECK(Integer(5) - Integer(-10) == Integer(15));
        }

        SUBCASE("negative - positive")
        {
            CHECK(Integer(-5) - Integer(10) == Integer(-15));
        }

        SUBCASE("negative - negative")
        {
            CHECK(Integer(-5) - Integer(-10) == Integer(5));
        }

        SUBCASE("underflow")
        {
            // CHECK_THROWS_AS(Integer::MIN() - Integer(1), std::runtime_error);
        }
    }

    TEST_CASE_TEMPLATE("operator-= ",
                       TestType,
                       //
                       ztd::i8,
                       ztd::i16,
                       ztd::i32,
                       ztd::i64,
                       ztd::isize)
    {
        using Integer = TestType;

        SUBCASE("basic")
        {
            auto big = Integer(100);
            auto small = Integer(10);

            CHECK((big -= small) == Integer(90));
        }

        SUBCASE("self")
        {
            auto x = Integer(10);
            CHECK((x -= x) == Integer(0));
        }

        SUBCASE("positive -= positive")
        {
            auto x = Integer(5);
            CHECK((x -= Integer(10)) == Integer(-5));
        }

        SUBCASE("positive -= negative")
        {
            auto x = Integer(5);
            CHECK((x -= Integer(-10)) == Integer(15));
        }

        SUBCASE("negative -= positive")
        {
            auto x = Integer(-5);
            CHECK((x -= Integer(10)) == Integer(-15));
        }

        SUBCASE("negative -= negative")
        {
            auto x = Integer(-5);
            CHECK((x -= Integer(-10)) == Integer(5));
        }

        SUBCASE("underflow")
        {
            // auto x = Integer::MIN();
            // CHECK_THROWS_AS(x -= Integer(1), std::runtime_error);
        }
    }

    TEST_CASE_TEMPLATE("operator* ",
                       TestType,
                       //
                       ztd::i8,
                       ztd::i16,
                       ztd::i32,
                       ztd::i64,
                       ztd::isize)
    {
        using Integer = TestType;

        SUBCASE("basic")
        {
            const auto val = Integer(10);

            CHECK(val * val == Integer(100));

            const auto zero = Integer(0);
            CHECK(val * zero == zero);
            CHECK(zero * val == zero);

            const auto one = Integer(1);
            CHECK(val * one == val);
            CHECK(one * val == val);

            CHECK(Integer(5) * Integer(1) == Integer(5));
        }

        SUBCASE("self")
        {
            const auto x = Integer(5);
            CHECK(x * x == Integer(25));
            CHECK(Integer(5) * Integer(5) == Integer(25));
        }

        SUBCASE("positive * positive - overflow")
        {
            // CHECK_THROWS_AS(Integer::MAX() * Integer(2), std::runtime_error);
        }

        SUBCASE("positive * positive - ok")
        {
            CHECK(Integer(5) * Integer(2) == Integer(10));
        }

        SUBCASE("positive * negative - underflow")
        {
            // CHECK_THROWS_AS(Integer(2) * ((Integer::MIN() / Integer(2)) - Integer(1)), std::runtime_error);
        }

        SUBCASE("positive * negative - ok")
        {
            CHECK(Integer(2) * Integer(-3) == Integer(-6));
        }

        SUBCASE("negative * positive - underflow")
        {
            // CHECK_THROWS_AS(((Integer::MIN() / Integer(2)) - Integer(1)) * Integer(2), std::runtime_error);
        }

        SUBCASE("negative * positive - ok")
        {
            CHECK(Integer(-2) * Integer(3) == Integer(-6));
        }

        SUBCASE("negative * negative - overflow")
        {
            // CHECK_THROWS_AS(Integer::MIN() * Integer(-2), std::runtime_error);
        }

        SUBCASE("negative * negative - ok")
        {
            CHECK(Integer(-2) * Integer(-3) == Integer(6));
        }

        SUBCASE("zero * positive")
        {
            CHECK(Integer(0) * Integer::MAX() == Integer(0));
        }

        SUBCASE("positive * zero")
        {
            CHECK(Integer::MAX() * Integer(0) == Integer(0));
        }

        SUBCASE("zero * negative")
        {
            CHECK(Integer(0) * Integer::MIN() == Integer(0));
        }

        SUBCASE("negative * zero")
        {
            CHECK(Integer::MIN() * Integer(0) == Integer(0));
        }
    }

    TEST_CASE_TEMPLATE("operator*= ",
                       TestType,
                       //
                       ztd::i8,
                       ztd::i16,
                       ztd::i32,
                       ztd::i64,
                       ztd::isize)
    {
        using Integer = TestType;

        SUBCASE("basic")
        {
            const auto val = Integer(10);

            CHECK(val * val == Integer(100));

            auto zero = Integer(0);
            CHECK((zero *= val) == zero);

            auto one = Integer(1);
            CHECK((one *= val) == val);
        }

        SUBCASE("self")
        {
            auto x = Integer(5);
            CHECK((x *= x) == Integer(25));
        }

        SUBCASE("positive *= positive - overflow")
        {
            // auto x = Integer::MAX();
            // CHECK_THROWS_AS(x *= Integer(2), std::runtime_error);
        }

        SUBCASE("positive *= positive - ok")
        {
            auto x = Integer(5);
            CHECK((x *= Integer(2)) == Integer(10));
        }

        SUBCASE("positive *= negative - underflow")
        {
            // auto x = Integer(2);
            // CHECK_THROWS_AS(x *= ((Integer::MIN() / Integer(2)) - Integer(1)), std::runtime_error);
        }

        SUBCASE("positive *= negative - ok")
        {
            auto x = Integer(2);
            CHECK((x *= Integer(-3)) == Integer(-6));
        }

        SUBCASE("negative *= positive - underflow")
        {
            // auto x = (Integer::MIN() / Integer(2)) - Integer(1);
            // CHECK_THROWS_AS(x *= Integer(2), std::runtime_error);
        }

        SUBCASE("negative *= positive - ok")
        {
            auto x = Integer(-2);
            CHECK((x *= Integer(3)) == Integer(-6));
        }

        SUBCASE("negative *= negative - overflow")
        {
            // auto x = Integer::MIN();
            // CHECK_THROWS_AS(x *= Integer(-2), std::runtime_error);
        }

        SUBCASE("negative *= negative - ok")
        {
            auto x = Integer(-2);
            CHECK((x *= Integer(-3)) == Integer(6));
        }

        SUBCASE("zero *= positive")
        {
            auto x = Integer(0);
            CHECK((x *= Integer::MAX()) == Integer(0));
        }

        SUBCASE("positive *= zero")
        {
            auto x = Integer::MAX();
            CHECK((x *= Integer(0)) == Integer(0));
        }

        SUBCASE("zero *= negative")
        {
            auto x = Integer(0);
            CHECK((x *= Integer::MIN()) == Integer(0));
        }

        SUBCASE("negative *= zero")
        {
            auto x = Integer::MIN();
            CHECK((x *= Integer(0)) == Integer(0));
        }
    }

    TEST_CASE_TEMPLATE("operator/ ",
                       TestType,
                       //
                       ztd::i8,
                       ztd::i16,
                       ztd::i32,
                       ztd::i64,
                       ztd::isize)
    {
        using Integer = TestType;

        SUBCASE("basic")
        {
            const auto x = Integer(100);
            const auto y = Integer(10);

            CHECK(y / y == Integer(1));
            CHECK(y / x == Integer(0));

            CHECK(x / x == Integer(1));

            CHECK(Integer(64) / Integer(2) == Integer(32));
        }

        SUBCASE("positive / positive")
        {
            CHECK(Integer(100) / Integer(5) == Integer(20));
        }

        SUBCASE("positive / negative")
        {
            CHECK(Integer(100) / Integer(-5) == Integer(-20));
        }

        SUBCASE("negative / positive")
        {
            CHECK(Integer(-100) / Integer(5) == Integer(-20));
        }

        SUBCASE("negative / negative")
        {
            CHECK(Integer(-100) / Integer(-5) == Integer(20));
        }

        SUBCASE("overflow")
        {
            // CHECK_THROWS_AS(Integer::MIN() / Integer(-1), std::runtime_error);
        }

        SUBCASE("division by zero")
        {
#if 0
            CHECK_THROWS_AS(Integer(1) / Integer(0), std::runtime_error);
#endif
        }
    }

    TEST_CASE_TEMPLATE("operator/= ",
                       TestType,
                       //
                       ztd::i8,
                       ztd::i16,
                       ztd::i32,
                       ztd::i64,
                       ztd::isize)
    {
        using Integer = TestType;

        SUBCASE("basic")
        {
            auto x = Integer(100);
            auto y = Integer(10);

            CHECK((y /= y) == Integer(1));
            CHECK((y /= x) == Integer(0));

            CHECK((x /= x) == Integer(1));
        }

        SUBCASE("positive /= positive")
        {
            auto x = Integer(100);
            CHECK((x /= Integer(5)) == Integer(20));
        }

        SUBCASE("positive /= negative")
        {
            auto x = Integer(100);
            CHECK((x /= Integer(-5)) == Integer(-20));
        }

        SUBCASE("negative /= positive")
        {
            auto x = Integer(-100);
            CHECK((x /= Integer(5)) == Integer(-20));
        }

        SUBCASE("negative /= negative")
        {
            auto x = Integer(-100);
            CHECK((x /= Integer(-5)) == Integer(20));
        }

        SUBCASE("overflow")
        {
            // auto x = Integer::MIN();
            // CHECK_THROWS_AS(x /= Integer(-1), std::runtime_error);
        }

        SUBCASE("division by zero")
        {
#if 0
            auto x = Integer(1);
            CHECK_THROWS_AS(x /= Integer(0), std::runtime_error);
#endif
        }
    }

    TEST_CASE_TEMPLATE("operator% ",
                       TestType,
                       //
                       ztd::i8,
                       ztd::i16,
                       ztd::i32,
                       ztd::i64,
                       ztd::isize)
    {
        using Integer = TestType;

        SUBCASE("basic remainder")
        {
            CHECK(Integer(10) % Integer(3) == Integer(1));
        }

        SUBCASE("basic no remainder")
        {
            CHECK(Integer(9) % Integer(3) == Integer(0));
        }

        SUBCASE("positive % positive")
        {
            CHECK(Integer(10) % Integer(3) == Integer(1));
        }

        SUBCASE("positive % negative")
        {
            CHECK(Integer(10) % Integer(-3) == Integer(1));
        }

        SUBCASE("negative % positive")
        {
            CHECK(Integer(-10) % Integer(3) == Integer(-1));
        }

        SUBCASE("negative % negative")
        {
            CHECK(Integer(-10) % Integer(-3) == Integer(-1));
        }

        SUBCASE("overflow")
        {
            // CHECK_THROWS_AS(Integer::MIN() % Integer(-1), std::runtime_error);
        }

        SUBCASE("division by zero")
        {
#if 0
            CHECK_THROWS_AS(Integer(1) % Integer(0), std::runtime_error);
#endif
        }
    }

    TEST_CASE_TEMPLATE("operator%= ",
                       TestType,
                       //
                       ztd::i8,
                       ztd::i16,
                       ztd::i32,
                       ztd::i64,
                       ztd::isize)
    {
        using Integer = TestType;

        SUBCASE("basic remainder")
        {
            auto x = Integer(10);
            CHECK((x %= Integer(3)) == Integer(1));
        }

        SUBCASE("basic no remainder")
        {
            auto x = Integer(9);
            CHECK((x %= Integer(3)) == Integer(0));
        }

        SUBCASE("positive %= positive")
        {
            auto x = Integer(10);
            CHECK((x %= Integer(3)) == Integer(1));
        }

        SUBCASE("positive %= negative")
        {
            auto x = Integer(10);
            CHECK((x %= Integer(-3)) == Integer(1));
        }

        SUBCASE("negative %= positive")
        {
            auto x = Integer(-10);
            CHECK((x %= Integer(3)) == Integer(-1));
        }

        SUBCASE("negative %= negative")
        {
            auto x = Integer(-10);
            CHECK((x %= Integer(-3)) == Integer(-1));
        }

        SUBCASE("overflow")
        {
            // auto x = Integer::MIN();
            // CHECK_THROWS_AS(x %= Integer(-1), std::runtime_error);
        }

        SUBCASE("division by zero")
        {
#if 0
            auto x = Integer(1);
            CHECK_THROWS_AS(x %= Integer(0), std::runtime_error);
#endif
        }
    }
}
