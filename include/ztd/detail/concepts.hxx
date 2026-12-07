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
#include <stdfloat>
#include <type_traits>
#include <utility>

namespace ztd
{
template<typename T>
concept is_boolean = std::same_as<T, bool>;

template<typename T>
concept is_character =
    std::same_as<T, char> || std::same_as<T, wchar_t> || std::same_as<T, char8_t> ||
    std::same_as<T, char16_t> || std::same_as<T, char32_t>;

template<typename T>
concept is_builtin_floating_standard =
    std::same_as<T, float> || std::same_as<T, double> || std::same_as<T, long double>;

#if 0
// TODO supporting std::float16_t, std::float128_t would require a lot more code changes
template<typename T>
concept is_builtin_floating_extended =
    std::same_as<T, std::float16_t> || std::same_as<T, std::float32_t> ||
    std::same_as<T, std::float64_t> || std::same_as<T, std::float128_t> ||
    std::same_as<T, std::bfloat16_t>;
#else
template<typename T>
concept is_builtin_floating_extended =
    std::same_as<T, std::float32_t> || std::same_as<T, std::float64_t>;
#endif

template<typename T>
concept is_builtin_floating = is_builtin_floating_standard<T> || is_builtin_floating_extended<T>;

template<typename T>
concept is_builtin_integer =
    std::integral<T> && std::same_as<T, std::remove_cv_t<T>> && !is_boolean<T> && !is_character<T>;

template<typename T>
concept is_builtin_signed_integer = is_builtin_integer<T> && std::signed_integral<T>;

template<typename T>
concept is_builtin_unsigned_integer = is_builtin_integer<T> && std::unsigned_integral<T>;

template<typename From, typename To>
concept is_lossless_convertible =
    is_builtin_integer<From> && is_builtin_integer<To> &&
    std::cmp_greater_equal(std::numeric_limits<From>::min(), std::numeric_limits<To>::min()) &&
    std::cmp_less_equal(std::numeric_limits<From>::max(), std::numeric_limits<To>::max());
} // namespace ztd
