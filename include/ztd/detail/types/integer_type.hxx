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
#include <type_traits>

#include <cstddef>
#include <cstdint>

namespace ztd
{
namespace detail
{
struct math_strict;
struct math_wrapping;

#if !defined(ZTD_DEFAULT_MATH_MODE) || ZTD_DEFAULT_MATH_MODE == 1
using default_math = math_strict;
#elif ZTD_DEFAULT_MATH_MODE == 2
using default_math = math_wrapping;
#else
#error ZTD_DEFAULT_MATH_MODE invalid value. valid values are 1 (strict) or 2 (wrapping)
#endif
} // namespace detail

template<std::unsigned_integral U, class Group, bool Signed> struct basic_integer_tag
{
    using value_type = std::conditional_t<Signed, std::make_signed_t<U>, U>;

    using signed_tag = basic_integer_tag<U, Group, true>;
    using unsigned_tag = basic_integer_tag<U, Group, false>;

    static constexpr bool is_signed = Signed;
    static constexpr bool is_unsigned = !Signed;
};

template<typename T> inline constexpr bool is_basic_integer_tag_v = false;
template<typename U, typename F, bool S>
inline constexpr bool is_basic_integer_tag_v<basic_integer_tag<U, F, S>> = true;

template<typename T>
concept integer_tag = is_basic_integer_tag_v<T>;

template<typename A, typename B>
concept integer_tags_are_same_sign =
    integer_tag<A> && integer_tag<B> && A::is_signed == B::is_signed;

namespace detail
{
struct builtin_fixed_width;
struct builtin_pointer_size;

using i8 = basic_integer_tag<std::uint8_t, builtin_fixed_width, true>;
using i16 = basic_integer_tag<std::uint16_t, builtin_fixed_width, true>;
using i32 = basic_integer_tag<std::uint32_t, builtin_fixed_width, true>;
using i64 = basic_integer_tag<std::uint64_t, builtin_fixed_width, true>;
using isize = basic_integer_tag<std::size_t, builtin_pointer_size, true>;

using u8 = basic_integer_tag<std::uint8_t, builtin_fixed_width, false>;
using u16 = basic_integer_tag<std::uint16_t, builtin_fixed_width, false>;
using u32 = basic_integer_tag<std::uint32_t, builtin_fixed_width, false>;
using u64 = basic_integer_tag<std::uint64_t, builtin_fixed_width, false>;
using usize = basic_integer_tag<std::size_t, builtin_pointer_size, false>;
} // namespace detail
} // namespace ztd
