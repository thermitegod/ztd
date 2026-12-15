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

namespace ztd
{
/**
 * @brief Within the ASCII range, 0x00..=0x7F.
 */
[[nodiscard]] constexpr bool
is_ascii(const char c) noexcept
{
    return static_cast<unsigned char>(c) < 0x80;
}

/**
 * @brief 'A'..='Z'
 */
[[nodiscard]] constexpr bool
is_ascii_uppercase(const char c) noexcept
{
    return c >= 'A' && c <= 'Z';
}

/**
 * @brief 'a'..='z'
 */
[[nodiscard]] constexpr bool
is_ascii_lowercase(const char c) noexcept
{
    return c >= 'a' && c <= 'z';
}

/**
 * @brief 'A'..='Z' or 'a'..='z'
 */
[[nodiscard]] constexpr bool
is_ascii_alphabetic(const char c) noexcept
{
    return is_ascii_uppercase(c) || is_ascii_lowercase(c);
}

/**
 * @brief '0'..='9'
 */
[[nodiscard]] constexpr bool
is_ascii_digit(const char c) noexcept
{
    return c >= '0' && c <= '9';
}

/**
 * @brief '0'..='7'
 */
[[nodiscard]] constexpr bool
is_ascii_octdigit(const char c) noexcept
{
    return c >= '0' && c <= '7';
}

/**
 * @brief '0'..='9', 'A'..='F' or 'a'..='f'
 */
[[nodiscard]] constexpr bool
is_ascii_hexdigit(const char c) noexcept
{
    return is_ascii_digit(c) || (c >= 'A' && c <= 'F') || (c >= 'a' && c <= 'f');
}

/**
 * @brief Alphabetic or digit
 */
[[nodiscard]] constexpr bool
is_ascii_alphanumeric(const char c) noexcept
{
    return is_ascii_alphabetic(c) || is_ascii_digit(c);
}

/**
 * @brief Punctuation or symbol, not alphanumeric, whitespace or control:
 * 0x21..=0x2F, 0x3A..=0x40, 0x5B..=0x60, and 0x7B..=0x7E
 */
[[nodiscard]] constexpr bool
is_ascii_punctuation(const char c) noexcept
{
    return (c >= '!' && c <= '/') || (c >= ':' && c <= '@') || (c >= '[' && c <= '`') ||
           (c >= '{' && c <= '~');
}

/**
 * @brief Not whitespace or control, '!'..='~'
 */
[[nodiscard]] constexpr bool
is_ascii_graphic(const char c) noexcept
{
    return c >= '!' && c <= '~';
}

/**
 * @brief Space, '\t', '\n', '\f' or '\r', does NOT include '\v',
 */
[[nodiscard]] constexpr bool
is_ascii_whitespace(const char c) noexcept
{
    return c == ' ' || c == '\t' || c == '\n' || c == '\f' || c == '\r';
}

/**
 * @brief 0x00..=0x1F or 0x7F (DEL). Space is not a control character.
 */
[[nodiscard]] constexpr bool
is_ascii_control(const char c) noexcept
{
    return static_cast<unsigned char>(c) < 0x20 || c == '\x7f';
}

/**
 * @brief Copy in ASCII upper case, 'a'..='z' becomes 'A'..='Z', anything else is unchanged.
 */
[[nodiscard]] constexpr char
to_ascii_uppercase(const char c) noexcept
{
    return is_ascii_lowercase(c) ? static_cast<char>(c - 'a' + 'A') : c;
}

/**
 * @brief Copy in ASCII lower case, 'A'..='Z' becomes 'a'..='z', anything else is unchanged.
 */
[[nodiscard]] constexpr char
to_ascii_lowercase(const char c) noexcept
{
    return is_ascii_uppercase(c) ? static_cast<char>(c - 'A' + 'a') : c;
}

/**
 * @brief Same as to_ascii_lowercase(a) == to_ascii_lowercase(b)
 */
[[nodiscard]] constexpr bool
eq_ignore_ascii_case(const char a, const char b) noexcept
{
    return to_ascii_lowercase(a) == to_ascii_lowercase(b);
}

/**
 * @brief In place to_ascii_uppercase()
 */
constexpr void
make_ascii_uppercase(char& c) noexcept
{
    c = to_ascii_uppercase(c);
}

/**
 * @brief In place to_ascii_lowercase()
 */
constexpr void
make_ascii_lowercase(char& c) noexcept
{
    c = to_ascii_lowercase(c);
}
} // namespace ztd
