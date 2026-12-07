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

#include <cstddef>

#include <doctest/doctest.h>

#include "ztd/detail/types.hxx"

TEST_SUITE("integer<T>")
{
    TEST_CASE("type traits")
    {
        SUBCASE("is_builtin_integer")
        {
            CHECK(ztd::is_builtin_integer<std::uint8_t>);
            CHECK(ztd::is_builtin_integer<std::uint16_t>);
            CHECK(ztd::is_builtin_integer<std::uint32_t>);
            CHECK(ztd::is_builtin_integer<std::uint64_t>);
            CHECK(ztd::is_builtin_integer<std::size_t>);

            CHECK(ztd::is_builtin_integer<std::int8_t>);
            CHECK(ztd::is_builtin_integer<std::int16_t>);
            CHECK(ztd::is_builtin_integer<std::int32_t>);
            CHECK(ztd::is_builtin_integer<std::int64_t>);
            CHECK(ztd::is_builtin_integer<std::ptrdiff_t>);

            CHECK_FALSE(ztd::is_builtin_integer<char>);
            CHECK_FALSE(ztd::is_builtin_integer<bool>);
        }

        SUBCASE("is_signed_builtin_integer")
        {
            CHECK_FALSE(ztd::is_builtin_signed_integer<std::uint8_t>);
            CHECK_FALSE(ztd::is_builtin_signed_integer<std::uint16_t>);
            CHECK_FALSE(ztd::is_builtin_signed_integer<std::uint32_t>);
            CHECK_FALSE(ztd::is_builtin_signed_integer<std::uint64_t>);
            CHECK_FALSE(ztd::is_builtin_signed_integer<std::size_t>);

            CHECK(ztd::is_builtin_signed_integer<std::int8_t>);
            CHECK(ztd::is_builtin_signed_integer<std::int16_t>);
            CHECK(ztd::is_builtin_signed_integer<std::int32_t>);
            CHECK(ztd::is_builtin_signed_integer<std::int64_t>);
            CHECK(ztd::is_builtin_signed_integer<std::ptrdiff_t>);

            CHECK_FALSE(ztd::is_builtin_signed_integer<char>);
            CHECK_FALSE(ztd::is_builtin_signed_integer<bool>);
        }

        SUBCASE("is_unsigned_builtin_integer")
        {
            CHECK(ztd::is_builtin_unsigned_integer<std::uint8_t>);
            CHECK(ztd::is_builtin_unsigned_integer<std::uint16_t>);
            CHECK(ztd::is_builtin_unsigned_integer<std::uint32_t>);
            CHECK(ztd::is_builtin_unsigned_integer<std::uint64_t>);
            CHECK(ztd::is_builtin_unsigned_integer<std::size_t>);

            CHECK_FALSE(ztd::is_builtin_unsigned_integer<std::int8_t>);
            CHECK_FALSE(ztd::is_builtin_unsigned_integer<std::int16_t>);
            CHECK_FALSE(ztd::is_builtin_unsigned_integer<std::int32_t>);
            CHECK_FALSE(ztd::is_builtin_unsigned_integer<std::int64_t>);
            CHECK_FALSE(ztd::is_builtin_unsigned_integer<std::ptrdiff_t>);

            CHECK_FALSE(ztd::is_builtin_unsigned_integer<char>);
            CHECK_FALSE(ztd::is_builtin_unsigned_integer<bool>);
        }
    }
}
