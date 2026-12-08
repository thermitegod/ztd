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
#include <limits>
#include <type_traits>
#include <utility>
#include <vector>

#include <climits>
#include <cstdint>

namespace test
{
template<typename V>
[[nodiscard]] constexpr auto
builtin_edge_values() noexcept
{
    return std::array<V, 6>{std::numeric_limits<V>::min(),
                            static_cast<V>(-1),
                            static_cast<V>(0),
                            static_cast<V>(1),
                            static_cast<V>(100),
                            std::numeric_limits<V>::max()};
}

template<typename T>
[[nodiscard]] constexpr auto
edge_values() noexcept
{
    using V = T::value_type;
    return builtin_edge_values<V>();
}

template<typename T>
[[nodiscard]] constexpr auto
bit_values() noexcept
{
    using V = T::value_type;
    return std::array<V, 10>{std::numeric_limits<V>::min(),
                             std::numeric_limits<V>::max(),
                             static_cast<V>(-1),
                             static_cast<V>(-16),
                             static_cast<V>(0),
                             static_cast<V>(1),
                             static_cast<V>(2),
                             static_cast<V>(5),
                             static_cast<V>(0x3a),
                             static_cast<V>(0x6c)};
}

template<typename T>
[[nodiscard]] constexpr auto
arithmetic_values() noexcept
{
    using V = T::value_type;
    return std::array<V, 10>{std::numeric_limits<V>::min(),
                             std::numeric_limits<V>::max(),
                             static_cast<V>(-1),
                             static_cast<V>(-10),
                             static_cast<V>(0),
                             static_cast<V>(1),
                             static_cast<V>(2),
                             static_cast<V>(3),
                             static_cast<V>(10),
                             static_cast<V>(100)};
}

[[nodiscard]] constexpr auto
pow_values() noexcept
{
    return std::array<std::uint32_t, 8>{0, 1, 2, 3, 5, 7, 8, 100};
}

template<typename T>
[[nodiscard]] constexpr auto
shift_values() noexcept
{
    using V = T::value_type;
    constexpr std::uint32_t bits = sizeof(V) * CHAR_BIT;
    return std::array<std::uint32_t, 10>{0,
                                         1,
                                         2,
                                         3,
                                         bits - 1,
                                         bits,
                                         bits + 1,
                                         100,
                                         129,
                                         std::numeric_limits<std::uint32_t>::max()};
}

template<typename T>
[[nodiscard]] std::vector<typename T::value_type>
pattern_values() noexcept
{
    using V = T::value_type;
    using U = std::make_unsigned_t<V>;
    constexpr std::int32_t bits = sizeof(V) * CHAR_BIT;

    std::vector<V> values;
    for (const auto v : bit_values<T>())
    {
        values.push_back(v);
    }
    for (std::int32_t k = 0; k < bits; ++k)
    {
        const auto bit = static_cast<U>(U{1} << k);
        values.push_back(static_cast<V>(bit));
        values.push_back(static_cast<V>(~bit));
        values.push_back(static_cast<V>(bit - 1));
    }
    return values;
}

template<typename To, typename V>
[[nodiscard]] constexpr To::value_type
saturate(V v) noexcept
{
    using T = To::value_type;
    if (std::cmp_less(v, std::numeric_limits<T>::min()))
    {
        return std::numeric_limits<T>::min();
    }
    if (std::cmp_greater(v, std::numeric_limits<T>::max()))
    {
        return std::numeric_limits<T>::max();
    }
    return static_cast<T>(v);
}
} // namespace test
