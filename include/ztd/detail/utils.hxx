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

#include <type_traits>

#include <cmath>

#include "concepts.hxx"

namespace ztd
{
/**
 * @brief divmod
 *
 *  - Divide two numbers and return the quotient and remainder,
 *    similar to the std::div() family, but works with unsigned
 *    types without causing -Wsign-conversion warnings
 *
 * @param[in] lhs The numerator
 * @param[in] rhs The denominator
 *
 * @return The quotient and remainder of a division
 */
template<typename T>
[[nodiscard]] constexpr std::array<T, 2>
divmod(T lhs, T rhs) noexcept
    requires(is_builtin_integer<T>)
{
    return {T(lhs / rhs), T(lhs % rhs)};
}

/**
 * @brief divmod
 *
 *  - Divide two numbers and return the quotient and remainder,
 *    similar to the std::div() family, but works with unsigned
 *    types without causing -Wsign-conversion warnings
 *
 * @param[in] lhs The numerator
 * @param[in] rhs The denominator
 *
 * @return The quotient and remainder of a division
 */
template<typename T>
[[nodiscard]] constexpr std::array<T, 2>
divmod(T lhs, T rhs) noexcept
    requires(std::is_floating_point_v<T>)
{
    return {std::floor(lhs / rhs), std::fmod(lhs, rhs)};
}
} // namespace ztd
