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

#include <concepts>
#include <limits>
#include <type_traits>

#include <cstdint>

namespace test
{
template<std::integral V> struct bit_constants final
{
    using unsigned_v = std::make_unsigned_t<V>;

    static constexpr std::int32_t bits = std::numeric_limits<unsigned_v>::digits;
    static constexpr std::int32_t top = bits - 1;
    static constexpr V half = static_cast<V>(unsigned_v{1} << top);
};
} // namespace test
