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

TEST_SUITE("unsigned integer<T>")
{
    TEST_CASE_TEMPLATE("as ",
                       TestType,
                       //
                       ztd::u8,
                       ztd::u16,
                       ztd::u32,
                       ztd::u64,
                       ztd::usize)
    {
        using Integer = TestType;
        using type = Integer::value_type;

        auto x = Integer(type(100));

        SUBCASE("i8")
        {
            auto y = x.template as<ztd::i8>();
            REQUIRE(std::same_as<ztd::i8::value_type, decltype(y.data())>);
            CHECK(y == 100_i8);
        }

        SUBCASE("i16")
        {
            auto y = x.template as<ztd::i16>();
            REQUIRE(std::same_as<ztd::i16::value_type, decltype(y.data())>);
            CHECK(y == 100_i16);
        }

        SUBCASE("i32")
        {
            auto y = x.template as<ztd::i32>();
            REQUIRE(std::same_as<ztd::i32::value_type, decltype(y.data())>);
            CHECK(y == 100_i32);
        }

        SUBCASE("i64")
        {
            auto y = x.template as<ztd::i64>();
            REQUIRE(std::same_as<ztd::i64::value_type, decltype(y.data())>);
            CHECK(y == 100_i64);
        }

        SUBCASE("isize")
        {
            auto y = x.template as<ztd::isize>();
            REQUIRE(std::same_as<ztd::isize::value_type, decltype(y.data())>);
            CHECK(y == 100_isize);
        }
    }

    TEST_CASE_TEMPLATE("as_saturate ",
                       TestType,
                       //
                       ztd::u8,
                       ztd::u16,
                       ztd::u32,
                       ztd::u64,
                       ztd::usize)
    {
        using Integer = TestType;
        using type = Integer::value_type;

        auto x = Integer(type(100));

        SUBCASE("i8")
        {
            auto y = x.template as_saturate<ztd::i8>();
            REQUIRE(std::same_as<ztd::i8::value_type, decltype(y.data())>);
            REQUIRE(std::same_as<decltype(y), decltype(100_i8)>);
            CHECK(y == 100_i8);
        }

        SUBCASE("i16")
        {
            auto y = x.template as_saturate<ztd::i16>();
            REQUIRE(std::same_as<ztd::i16::value_type, decltype(y.data())>);
            REQUIRE(std::same_as<decltype(y), decltype(100_i16)>);
            CHECK(y == 100_i16);
        }

        SUBCASE("i32")
        {
            auto y = x.template as_saturate<ztd::i32>();
            REQUIRE(std::same_as<ztd::i32::value_type, decltype(y.data())>);
            REQUIRE(std::same_as<decltype(y), decltype(100_i32)>);
            CHECK(y == 100_i32);
        }

        SUBCASE("i64")
        {
            auto y = x.template as_saturate<ztd::i64>();
            REQUIRE(std::same_as<ztd::i64::value_type, decltype(y.data())>);
            REQUIRE(std::same_as<decltype(y), decltype(100_i64)>);
            CHECK(y == 100_i64);
        }

        SUBCASE("isize")
        {
            auto y = x.template as_saturate<ztd::isize>();
            REQUIRE(std::same_as<ztd::isize::value_type, decltype(y.data())>);
            REQUIRE(std::same_as<decltype(y), decltype(100_isize)>);
            CHECK(y == 100_isize);
        }
    }

    TEST_CASE("cast_signed")
    {
        SUBCASE("u8")
        {
            ztd::u8 x = 100_u8;

            auto y = x.cast_signed();

            REQUIRE(std::same_as<ztd::i8::value_type, decltype(y.data())>);
            CHECK(y == 100_i8);
        }

        SUBCASE("u16")
        {
            ztd::u16 x = 100_u16;

            auto y = x.cast_signed();

            REQUIRE(std::same_as<ztd::i16::value_type, decltype(y.data())>);
            CHECK(y == 100_i16);
        }

        SUBCASE("u32")
        {
            ztd::u32 x = 100_u32;

            auto y = x.cast_signed();

            REQUIRE(std::same_as<ztd::i32::value_type, decltype(y.data())>);
            CHECK(y == 100_i32);
        }

        SUBCASE("u64")
        {
            ztd::u64 x = 100_u64;

            auto y = x.cast_signed();

            REQUIRE(std::same_as<ztd::i64::value_type, decltype(y.data())>);
            CHECK(y == 100_i64);
        }

        SUBCASE("usize")
        {
            ztd::usize x = 100_usize;

            auto y = x.cast_signed();

            REQUIRE(std::same_as<ztd::isize::value_type, decltype(y.data())>);
            CHECK(y == 100_isize);
        }
    }
}
