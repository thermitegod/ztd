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
#include <limits>
#include <type_traits>
#include <utility>

namespace ztd::detail
{
template<typename T>
concept is_bool = std::same_as<T, bool>;

template<typename T>
concept is_char = std::same_as<T, char> || std::same_as<T, wchar_t> || std::same_as<T, char8_t> ||
                  std::same_as<T, char16_t> || std::same_as<T, char32_t>;

template<typename T>
concept is_integer =
    std::integral<T> && std::same_as<T, std::remove_cv_t<T>> && !is_bool<T> && !is_char<T>;

template<typename T>
concept is_signed_integer = is_integer<T> && std::signed_integral<T>;

template<typename T>
concept is_unsigned_integer = is_integer<T> && std::unsigned_integral<T>;

template<typename From, typename To>
concept is_lossless_convertible =
    is_integer<From> && is_integer<To> &&
    std::cmp_greater_equal(std::numeric_limits<From>::min(), std::numeric_limits<To>::min()) &&
    std::cmp_less_equal(std::numeric_limits<From>::max(), std::numeric_limits<To>::max());
} // namespace ztd::detail
