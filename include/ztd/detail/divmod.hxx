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

#pragma once

#include <concepts>

#include <cmath>

#include "concepts.hxx"
#include "types/results.hxx"

namespace ztd
{
/**
 * @brief divmod - Divide and return the quotient and remainder, like the
 * std::div() family but for every builtin integer and floating point type,
 * without -Wsign-conversion warnings.
 * @param[in] lhs The numerator
 * @param[in] rhs The denominator
 */
template<typename T>
[[nodiscard]] constexpr divmod_result<T>
divmod(const T lhs, const T rhs) noexcept
    requires(is_builtin_integer<T> || is_builtin_floating<T>)
{
    if constexpr (is_builtin_floating<T>)
    {
        const T remainder = std::fmod(lhs, rhs);
        return {std::round((lhs - remainder) / rhs), remainder};
    }
    else
    {
        return {static_cast<T>(lhs / rhs), static_cast<T>(lhs % rhs)};
    }
}
} // namespace ztd
