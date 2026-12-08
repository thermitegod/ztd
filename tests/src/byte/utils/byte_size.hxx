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

#pragma once

#include <array>
#include <string>
#include <string_view>

#include <cstdint>

#include "ztd/detail/byte_size.hxx"

#include <catch2/catch_tostring.hpp>

namespace test
{
struct iec
{
    using type = ztd::iec_size;
    static constexpr std::uint64_t step = 1024;
    static constexpr std::array<std::string_view, 7> labels{
        "B",
        "KiB",
        "MiB",
        "GiB",
        "TiB",
        "PiB",
        "EiB",
        // "ZiB",
        // "YiB",
        // "RiB",
        // "QiB",
    };

    static constexpr std::array<bool, 11>
    units(const type& v)
    {
        return {
            v.is_byte(),
            v.is_kibibyte(),
            v.is_mebibyte(),
            v.is_gibibyte(),
            v.is_tebibyte(),
            v.is_pebibyte(),
            v.is_exbibyte(),
            v.is_zebibyte(),
            v.is_yobibyte(),
            v.is_robibyte(),
            v.is_quebibyte(),
        };
    }
};

struct si
{
    using type = ztd::si_size;
    static constexpr std::uint64_t step = 1000;
    static constexpr std::array<std::string_view, 7> labels{
        "B",
        "kB",
        "MB",
        "GB",
        "TB",
        "PB",
        "EB",
        // "ZB",
        // "YB",
        // "RB",
        // "QB",
    };

    static constexpr std::array<bool, 11>
    units(const type& v)
    {
        return {
            v.is_byte(),
            v.is_kilobyte(),
            v.is_megabyte(),
            v.is_gigabyte(),
            v.is_terabyte(),
            v.is_petabyte(),
            v.is_exabyte(),
            v.is_zettabyte(),
            v.is_yottabyte(),
            v.is_ronnabyte(),
            v.is_quettabyte(),
        };
    }
};
} // namespace test

template<ztd::unit_system U, std::size_t S> struct Catch::StringMaker<ztd::byte_size<U, S>>
{
    static std::string
    convert(const ztd::byte_size<U, S>& value)
    {
        return std::to_string(value.bytes()) + " bytes";
    }
};
