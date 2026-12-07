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

#include "types/integer.hxx"
#include "types/integer_type.hxx"

namespace ztd::inline v2
{
using i8 = ztd::integer<detail::i8>;
using i16 = ztd::integer<detail::i16>;
using i32 = ztd::integer<detail::i32>;
using i64 = ztd::integer<detail::i64>;
using isize = ztd::integer<detail::isize>;

using u8 = ztd::integer<detail::u8>;
using u16 = ztd::integer<detail::u16>;
using u32 = ztd::integer<detail::u32>;
using u64 = ztd::integer<detail::u64>;
using usize = ztd::integer<detail::usize>;

using f32 = std::float_t;
using f64 = std::double_t;

namespace literals::type_literals
{
// clang-format off
consteval i8    operator""_i8(unsigned long long v) { return ztd::i8::strict_create(v); }
consteval i16   operator""_i16(unsigned long long v) { return ztd::i16::strict_create(v); }
consteval i32   operator""_i32(unsigned long long v) { return ztd::i32::strict_create(v); }
consteval i64   operator""_i64(unsigned long long v) { return ztd::i64::strict_create(v); }
consteval isize operator""_isize(unsigned long long v) { return ztd::isize::strict_create(v); }

consteval u8    operator""_u8(unsigned long long v) { return ztd::u8::strict_create(v); }
consteval u16   operator""_u16(unsigned long long v) { return ztd::u16::strict_create(v); }
consteval u32   operator""_u32(unsigned long long v) { return ztd::u32::strict_create(v); }
consteval u64   operator""_u64(unsigned long long v) { return ztd::u64::strict_create(v); }
consteval usize operator""_usize(unsigned long long v) { return ztd::usize::strict_create(v); }

consteval ztd::f32   operator""_f32(long double v) { return ztd::v2::f32{static_cast<std::float_t>(v)}; }
consteval ztd::f64   operator""_f64(long double v) { return ztd::v2::f64{static_cast<std::double_t>(v)}; }
// clang-format on
} // namespace literals::type_literals

// clang-format off

template<typename T>
struct integer_traits
{
    static constexpr bool is_arithmetic          = false;
    static constexpr bool is_integer             = false;
    static constexpr bool is_floating            = false;
    static constexpr bool is_signed_integer      = false;
    static constexpr bool is_unsigned_integer    = false;
};

template<typename T> concept is_arithmetic       = integer_traits<T>::is_arithmetic;
template<typename T> concept is_integer          = integer_traits<T>::is_integer;
template<typename T> concept is_floating         = integer_traits<T>::is_floating;
template<typename T> concept is_signed_integer   = integer_traits<T>::is_signed_integer;
template<typename T> concept is_unsigned_integer = integer_traits<T>::is_unsigned_integer;

template<integer_tag Tag> struct integer_traits<integer<Tag>>
{
    static constexpr bool is_arithmetic = true;
    static constexpr bool is_integer = true;
    static constexpr bool is_floating = false;
    static constexpr bool is_signed_integer = Tag::is_signed;
    static constexpr bool is_unsigned_integer = Tag::is_unsigned;
};
}

#ifndef ZTD_DISABLE_GLOBAL_TYPES

using ztd::i16;
using ztd::i32;
using ztd::i64;
using ztd::i8;
using ztd::isize;

using ztd::u16;
using ztd::u32;
using ztd::u64;
using ztd::u8;
using ztd::usize;

using ztd::f32;
using ztd::f64;

using namespace ztd::literals::type_literals;

#endif
