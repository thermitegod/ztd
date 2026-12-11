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

TEST_SUITE("ztd::iec_size constructor")
{
    TEST_CASE("default init")
    {
        const ztd::iec_size x;
        CHECK(x.bytes() == 0);
    }

    TEST_CASE("init")
    {
        const auto value = ztd::iec_size{1024ull};
        const ztd::iec_size original = value;

        CHECK(value == original);
        CHECK(ztd::iec_size(value) == original);
        CHECK(value.bytes() == 1024ull);
    }
}
