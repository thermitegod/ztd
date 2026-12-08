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

#include <tuple>
#include <utility>

#include "utils/types.hxx"

#include "ztd/detail/types.hxx"

namespace test
{
inline constexpr bool is_strict = std::same_as<ztd::detail::default_math, ztd::detail::math_strict>;

using integer_signed = std::tuple<ztd::i8, ztd::i16, ztd::i32, ztd::i64, ztd::isize>;
using integer_unsigned = std::tuple<ztd::u8, ztd::u16, ztd::u32, ztd::u64, ztd::usize>;
using integers =
    decltype(std::tuple_cat(std::declval<integer_signed>(), std::declval<integer_unsigned>()));

template<typename From, typename... Tos> using pairs_from = std::tuple<std::pair<From, Tos>...>;

template<typename... Froms, typename... Tos>
auto product_impl(std::tuple<Froms...>*, std::tuple<Tos...>*)
    -> decltype(std::tuple_cat(std::declval<pairs_from<Froms, Tos...>>()...));

template<typename A, typename B>
using product_t = decltype(product_impl(static_cast<A*>(nullptr), static_cast<B*>(nullptr)));
} // namespace test
