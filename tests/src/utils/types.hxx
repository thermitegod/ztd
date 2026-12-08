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

#include <stdfloat>
#include <tuple>
#include <utility>

#include <cstdint>

namespace test
{
using builtin_characters = std::tuple<char, wchar_t, char8_t, char16_t, char32_t>;

using builtin_booleans = std::tuple<bool>;

using builtin_floating_standard = std::tuple<float, double, long double>;
// TODO supporting std::float16_t, std::float128_t would require a lot more code changes
// using test::builtin_floating_extended = std::tuple<std::float16_t, std::float32_t, std::float64_t, std::float128_t, std::bfloat16_t>;
using builtin_floating_extended = std::tuple<std::float32_t, std::float64_t>;

using builtin_floating = decltype(std::tuple_cat(std::declval<builtin_floating_standard>(),
                                                 std::declval<builtin_floating_extended>()));

using builtin_integer_signed =
    std::tuple<std::int8_t, std::int16_t, std::int32_t, std::int64_t, std::ptrdiff_t>;
using builtin_integer_unsigned =
    std::tuple<std::uint8_t, std::uint16_t, std::uint32_t, std::uint64_t, std::size_t>;
using builtin_integers = decltype(std::tuple_cat(std::declval<builtin_integer_signed>(),
                                                 std::declval<builtin_integer_unsigned>()));

using not_integers =
    decltype(std::tuple_cat(std::declval<builtin_characters>(), std::declval<builtin_booleans>(),
                            std::declval<builtin_floating>()));
} // namespace test
