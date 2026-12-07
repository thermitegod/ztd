/**
 * Copyright (C) 2026 Brandon Zorn <brandonzorn@cock.li>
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

#include <charconv>
#include <concepts>
#include <expected>
#include <string_view>
#include <system_error>

#include <cstdint>

#include "panic.hxx"

namespace ztd
{
namespace detail
{
template<typename T, typename... Args>
[[nodiscard]] constexpr std::expected<T, std::error_code>
parse_exact(std::string_view str, const Args... args) noexcept
{
    if (str.starts_with('+'))
    {
        str.remove_prefix(1);
        if (str.starts_with('-'))
        {
            return std::unexpected(std::make_error_code(std::errc::invalid_argument));
        }
    }

    T value{};
    const char* const first = str.data();
    const char* const last = first + str.size();
    const auto [ptr, ec] = std::from_chars(first, last, value, args...);

    if (ec == std::errc::result_out_of_range)
    {
        return std::unexpected(std::make_error_code(ec));
    }
    if (ec != std::errc{} || ptr != last)
    {
        return std::unexpected(std::make_error_code(std::errc::invalid_argument));
    }
    return value;
}
} // namespace detail

/**
 * @brief from_string_radix - parse an integer in the given radix.
 * Accepts an optional leading '+' or '-', no whitespace, base prefix or
 * trailing characters.
 * @param[in] str The string to extract a numeric value from
 * @param[in] radix radix (2..36), will panic if radix is outside of range.
 * @return The numeric value from str, or std::errc::invalid_argument /
 * std::errc::result_out_of_range
 */
template<std::integral T>
[[nodiscard]] constexpr std::expected<T, std::error_code>
from_string_radix(const std::string_view str, const std::uint32_t radix) noexcept
{
    ztd::panic_if(radix < 2 || radix > 36, "radix must be in 2..36");
    return detail::parse_exact<T>(str, static_cast<std::int32_t>(radix));
}

/**
 * @brief from_string - Extract a base 10 integer from a string,
 * the string must only be a numeric.
 * @param[in] str The string to extract a numeric value from
 * @return The numeric value from str, or an std::error_code
 */
template<std::integral T>
[[nodiscard]] constexpr std::expected<T, std::error_code>
from_string(const std::string_view str) noexcept
{
    return detail::parse_exact<T>(str, 10);
}

/**
 * @brief from_string - Extract a floating point from a string,
 * the string must only be a numeric.
 * @param[in] str The string to extract a numeric value from
 * @param[in] fmt Accepted notation. hex does not take a "0x" prefix.
 * @return The numeric value from str, or an std::error_code
 */
template<std::floating_point T>
[[nodiscard]] constexpr std::expected<T, std::error_code>
from_string(const std::string_view str,
            const std::chars_format fmt = std::chars_format::general) noexcept
{
    return detail::parse_exact<T>(str, fmt);
}
} // namespace ztd
