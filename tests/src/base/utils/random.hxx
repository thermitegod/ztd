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

#include <ranges>
#include <set>

#include <cstdint>

namespace test
{
inline constexpr std::int32_t draws = 1000;

template<typename Generator>
[[nodiscard]] auto
distinct(Generator&& generate, const std::int32_t count = draws) noexcept
{
    std::set<decltype(generate())> values;
    for (const auto _ : std::views::iota(0, count))
    {
        values.insert(generate());
    }
    return values;
}
} // namespace test
