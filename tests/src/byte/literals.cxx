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

#include <cstdint>

#include "utils/byte_size.hxx"

#include <catch2/catch_test_macros.hpp>

TEST_CASE("byte_iec literals", "[size]")
{
    using namespace ztd::literals::iec_size_literals;

    STATIC_CHECK((1_B).bytes() == 1u);
    STATIC_CHECK((1_KiB).bytes() == 1024u);
    STATIC_CHECK((100_MiB).bytes() == 104857600u);
    STATIC_CHECK((500_GiB).bytes() == 536870912000u);
    STATIC_CHECK((1_TiB).bytes() == 1099511627776u);
    STATIC_CHECK((1_PiB).bytes() == 1125899906842624u);
    STATIC_CHECK((15_EiB).bytes() == 17293822569102704640u);
}

TEST_CASE("byte_si literals", "[size]")
{
    using namespace ztd::literals::si_size_literals;

    STATIC_CHECK((1_B).bytes() == 1u);
    STATIC_CHECK((1_kB).bytes() == 1000u);
    STATIC_CHECK((100_MB).bytes() == 100000000u);
    STATIC_CHECK((500_GB).bytes() == 500000000000u);
    STATIC_CHECK((1_TB).bytes() == 1000000000000u);
    STATIC_CHECK((1_PB).bytes() == 1000000000000000u);
    STATIC_CHECK((18_EB).bytes() == 18000000000000000000u);
}

TEST_CASE("size constexpr support", "[size]")
{
    using namespace ztd::literals::iec_size_literals;

    STATIC_CHECK(1_KiB + 1_KiB == 2_KiB);
    STATIC_CHECK(512_KiB * 2u == 1_MiB);
    STATIC_CHECK((1_KiB).is_kibibyte());
    STATIC_CHECK((1024_B).as_si().is_kilobyte());
}
