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

#include <limits>

#include <doctest/doctest.h>

#include "ztd/detail/types.hxx"

TEST_SUITE("unsigned integer<T>")
{
    TEST_CASE_TEMPLATE("MAX ",
                       TestType,
                       //
                       ztd::u8,
                       ztd::u16,
                       ztd::u32,
                       ztd::u64,
                       ztd::usize)
    {
        using Integer = TestType;
        using value_type = Integer::value_type;

        CHECK(Integer::MAX() == std::numeric_limits<value_type>::max());
    }

    TEST_CASE_TEMPLATE("MIN ",
                       TestType,
                       //
                       ztd::u8,
                       ztd::u16,
                       ztd::u32,
                       ztd::u64,
                       ztd::usize)
    {
        using Integer = TestType;
        using value_type = Integer::value_type;

        CHECK(Integer::MIN() == std::numeric_limits<value_type>::min());
    }

    TEST_CASE("BITS ")
    {
        SUBCASE("u8")
        {
            CHECK(i8::BITS() == 8_u32);
        }

        SUBCASE("u16")
        {
            CHECK(u16::BITS() == 16_u32);
        }

        SUBCASE("u32")
        {
            CHECK(u32::BITS() == 32_u32);
        }

        SUBCASE("u64")
        {
            CHECK(u64::BITS() == 64_u32);
        }

        SUBCASE("usize")
        {
            CHECK(usize::BITS() == 64_u32);
        }
    }

    TEST_CASE("size ")
    {
        SUBCASE("u8")
        {
            CHECK(sizeof(ztd::u8) == sizeof(ztd::u8::value_type));
        }

        SUBCASE("u16")
        {
            CHECK(sizeof(ztd::u16) == sizeof(ztd::u16::value_type));
        }

        SUBCASE("u32")
        {
            CHECK(sizeof(ztd::u32) == sizeof(ztd::u32::value_type));
        }

        SUBCASE("u64")
        {
            CHECK(sizeof(ztd::u64) == sizeof(ztd::u64::value_type));
        }

        SUBCASE("usize")
        {
            CHECK(sizeof(ztd::usize) == sizeof(ztd::usize::value_type));
        }
    }
}
