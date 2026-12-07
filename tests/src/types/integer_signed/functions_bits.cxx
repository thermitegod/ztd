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

TEST_SUITE("signed integer<T>")
{
    using namespace ztd::literals::type_literals;

    TEST_CASE_TEMPLATE("count_ones ",
                       TestType,
                       //
                       ztd::i8,
                       ztd::i16,
                       ztd::i32,
                       ztd::i64,
                       ztd::isize)
    {
        using Integer = TestType;

        // using type = typename Integer::value_type;

        SUBCASE("basic") {}

        SUBCASE("max")
        {
            CHECK(Integer::MAX().count_ones() == Integer::BITS() - 1_u32);
        }

        SUBCASE("min")
        {
            CHECK(Integer::MIN().count_ones() == 1);
        }
    }

    TEST_CASE_TEMPLATE("count_zeros ",
                       TestType,
                       //
                       ztd::i8,
                       ztd::i16,
                       ztd::i32,
                       ztd::i64,
                       ztd::isize)
    {
        using Integer = TestType;

        // using type = typename Integer::value_type;

        SUBCASE("basic") {}

        SUBCASE("max")
        {
            CHECK(Integer::MAX().count_zeros() == 1);
        }

        SUBCASE("min")
        {
            CHECK(Integer::MIN().count_zeros() == Integer::BITS() - 1_u32);
        }
    }

    TEST_CASE_TEMPLATE("leading_ones ",
                       TestType,
                       //
                       ztd::i8,
                       ztd::i16,
                       ztd::i32,
                       ztd::i64,
                       ztd::isize)
    {
        using Integer = TestType;

        // using type = typename Integer::value_type;

        SUBCASE("basic") {}

        SUBCASE("max")
        {
            CHECK(Integer::MAX().leading_ones() == 0);
        }

        SUBCASE("min")
        {
            CHECK(Integer::MIN().leading_ones() == 1);
        }
    }

    TEST_CASE_TEMPLATE("leading_zeros ",
                       TestType,
                       //
                       ztd::i8,
                       ztd::i16,
                       ztd::i32,
                       ztd::i64,
                       ztd::isize)
    {
        using Integer = TestType;

        // using type = typename Integer::value_type;

        SUBCASE("basic") {}

        SUBCASE("max")
        {
            CHECK(Integer::MAX().leading_zeros() == 1);
        }

        SUBCASE("min")
        {
            CHECK(Integer::MIN().leading_zeros() == 0);
        }
    }

    TEST_CASE_TEMPLATE("trailing_ones ",
                       TestType,
                       //
                       ztd::i8,
                       ztd::i16,
                       ztd::i32,
                       ztd::i64,
                       ztd::isize)
    {
        using Integer = TestType;

        // using type = typename Integer::value_type;

        SUBCASE("basic") {}

        SUBCASE("max")
        {
            CHECK(Integer::MAX().trailing_ones() == Integer::BITS() - 1_u32);
        }

        SUBCASE("min")
        {
            CHECK(Integer::MIN().trailing_ones() == 0);
        }
    }

    TEST_CASE_TEMPLATE("trailing_zeros ",
                       TestType,
                       //
                       ztd::i8,
                       ztd::i16,
                       ztd::i32,
                       ztd::i64,
                       ztd::isize)
    {
        using Integer = TestType;

        // using type = typename Integer::value_type;

        SUBCASE("basic") {}

        SUBCASE("max")
        {
            CHECK(Integer::MAX().trailing_zeros() == 0);
        }

        SUBCASE("min")
        {
            CHECK(Integer::MIN().trailing_zeros() == Integer::BITS() - 1_u32);
        }
    }

    TEST_CASE_TEMPLATE("rotate_right ",
                       TestType,
                       //
                       ztd::i8,
                       ztd::i16,
                       ztd::i32,
                       ztd::i64,
                       ztd::isize)
    {
        using Integer = TestType;
        using type = Integer::value_type;

        SUBCASE("compile only")
        {
            auto x = Integer(type(0b10101));

            [[maybe_unused]] auto z = x.rotate_right(0_u32);
        }
    }

    TEST_CASE_TEMPLATE("rotate_left ",
                       TestType,
                       //
                       ztd::i8,
                       ztd::i16,
                       ztd::i32,
                       ztd::i64,
                       ztd::isize)
    {
        using Integer = TestType;
        using type = Integer::value_type;

        SUBCASE("compile only")
        {
            auto x = Integer(type(0b10101));

            [[maybe_unused]] auto z = x.rotate_left(0_u32);
        }
    }

    TEST_CASE_TEMPLATE("swap_bytes ",
                       TestType,
                       //
                       ztd::i8,
                       ztd::i16,
                       ztd::i32,
                       ztd::i64,
                       ztd::isize)
    {
        using Integer = TestType;
        using type = Integer::value_type;

        SUBCASE("compile only")
        {
            auto x = Integer(type(0b10101));

            [[maybe_unused]] auto z = x.swap_bytes();
        }
    }
}
