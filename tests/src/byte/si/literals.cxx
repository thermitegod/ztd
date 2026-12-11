/**
 * Copyright (C) 2026 Brandon Zorn <brandonzorn@cock.li>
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

#include "ztd/detail/byte_size.hxx"

TEST_SUITE("ztd::si_size literals")
{
    using namespace ztd::literals::si_size_literals;

    TEST_CASE("B")
    {
        const auto a = 1_B;
        CHECK(a.bytes() == 1);
        CHECK(a.is_byte());

        const auto b = 100_B;
        CHECK(b.bytes() == 100);
        CHECK(b.is_byte());

        const auto c = 500_B;
        CHECK(c.bytes() == 500);
        CHECK(c.is_byte());

        const auto d = 1000_B;
        CHECK(d.bytes() == 1000);
        CHECK_FALSE(d.is_byte());
    }

    TEST_CASE("kB")
    {
        const auto a = 1_kB;
        CHECK(a.bytes() == 1000);
        CHECK(a.is_kilobyte());

        const auto b = 100_kB;
        CHECK(b.bytes() == 100000);
        CHECK(b.is_kilobyte());

        const auto c = 500_kB;
        CHECK(c.bytes() == 500000);
        CHECK(c.is_kilobyte());

        const auto d = 1000_kB;
        CHECK(d.bytes() == 1000000);
        CHECK_FALSE(d.is_kilobyte());
    }

    TEST_CASE("MB")
    {
        const auto a = 1_MB;
        CHECK(a.bytes() == 1000000);
        CHECK(a.is_megabyte());

        const auto b = 100_MB;
        CHECK(b.bytes() == 100000000);
        CHECK(b.is_megabyte());

        const auto c = 500_MB;
        CHECK(c.bytes() == 500000000);
        CHECK(c.is_megabyte());

        const auto d = 1000_MB;
        CHECK(d.bytes() == 1000000000);
        CHECK_FALSE(d.is_megabyte());
    }

    TEST_CASE("GB")
    {
        const auto a = 1_GB;
        CHECK(a.bytes() == 1000000000);
        CHECK(a.is_gigabyte());

        const auto b = 100_GB;
        CHECK(b.bytes() == 100000000000);
        CHECK(b.is_gigabyte());

        const auto c = 500_GB;
        CHECK(c.bytes() == 500000000000);
        CHECK(c.is_gigabyte());

        const auto d = 1000_GB;
        CHECK(d.bytes() == 1000000000000);
        CHECK_FALSE(d.is_gigabyte());
    }

    TEST_CASE("TB")
    {
        const auto a = 1_TB;
        CHECK(a.bytes() == 1000000000000);
        CHECK(a.is_terabyte());

        const auto b = 100_TB;
        CHECK(b.bytes() == 100000000000000);
        CHECK(b.is_terabyte());

        const auto c = 500_TB;
        CHECK(c.bytes() == 500000000000000);
        CHECK(c.is_terabyte());

        const auto d = 1000_TB;
        CHECK(d.bytes() == 1000000000000000);
        CHECK_FALSE(d.is_terabyte());
    }

    TEST_CASE("PB")
    {
        const auto a = 1_PB;
        CHECK(a.bytes() == 1000000000000000);
        CHECK(a.is_petabyte());

        const auto b = 100_PB;
        CHECK(b.bytes() == 100000000000000000);
        CHECK(b.is_petabyte());

        const auto c = 500_PB;
        CHECK(c.bytes() == 500000000000000000);
        CHECK(c.is_petabyte());

        const auto d = 1000_PB;
        CHECK(d.bytes() == 1000000000000000000);
        CHECK_FALSE(d.is_petabyte());
    }

    TEST_CASE("EB")
    {
        const auto a = 1_EB;
        CHECK(a.bytes() == 1000000000000000000);
        CHECK(a.is_exabyte());

#ifdef NO_VERY_LARGE_INT_TYPE
        const auto b = 100_EB;
        CHECK(b.bytes() == 100000000000000000000);
        CHECK(b.is_exabyte());

        const auto c = 500_EB;
        CHECK(c.bytes() == 500000000000000000000);
        CHECK(c.is_exabyte());

        const auto d = 1000_EB;
        CHECK(d.bytes() == 1000000000000000000000);
        CHECK_FALSE(d.is_exabyte());
#endif
    }
}
