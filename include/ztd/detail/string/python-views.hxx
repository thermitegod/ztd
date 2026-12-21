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

#include <algorithm>
#include <array>
#include <optional>
#include <stdexcept>
#include <string_view>
#include <vector>

#include <cstddef>

#include "../types.hxx"
#include "pattern.hxx"
#include "rust-views.hxx"

namespace ztd::detail
{
[[nodiscard]] constexpr std::size_t
split_limit(ztd::i32 maxsplit) noexcept
{
    const auto value = maxsplit.data();
    return value < 0 ? std::string_view::npos : static_cast<std::size_t>(value);
}

[[nodiscard]] constexpr std::size_t
line_break_size(std::string_view str) noexcept
{
    if (str.starts_with("\r\n"))
    {
        return 2;
    }
    if (std::string_view{"\n\r\v\f\x1c\x1d\x1e"}.contains(str.front()))
    {
        return 1;
    }
    if (str.starts_with("\xC2\x85")) // U+0085
    {
        return 2;
    }
    if (str.starts_with("\xE2\x80\xA8") || str.starts_with("\xE2\x80\xA9")) // U+2028, U+2029
    {
        return 3;
    }
    return 0;
}

[[nodiscard]] constexpr std::size_t
split_parts(ztd::i32 maxsplit) noexcept
{
    const auto limit = split_limit(maxsplit);
    return limit == std::string_view::npos ? limit : limit + 1;
}

[[nodiscard]] constexpr bool
is_python_whitespace(const char32_t c) noexcept
{
    return is_unicode_whitespace(c) || (c >= U'\x1c' && c <= U'\x1f');
}
} // namespace ztd::detail

namespace ztd::inline python::views
{
/**
 * @brief split, non owning view.
 *
 * - Splits the string at occurrences of the delimiter, Except for splitting
 * from the left, split() behaves like rsplit().
 *
 * @param[in] str The string to be split
 * @param[in] sep If sep is given, consecutive delimiters
 * are not grouped together and are deemed to delimit empty strings
 * (for example, split("1,,2", ",") returns {"1", "", "2"}).
 * The sep argument may consist of multiple characters
 * (for example, split("1<>2<>3", "<>") returns {"1", "2", "3"}).
 * @param[in] maxsplit If maxsplit is given, at most maxsplit splits are
 * done (thus, the list will have at most maxsplit+1 elements). If maxsplit
 * is not specified or -1, then there is no limit on the number of
 * splits (all possible splits are made).
 *
 * @return A list of the words in the string, using sep as the delimiting string.
 */
[[nodiscard]] constexpr std::vector<std::string_view>
split(std::string_view str, const std::optional<std::string_view> sep = std::nullopt,
      ztd::i32 maxsplit = -1_i32)
{
    if (!sep)
    {
        return detail::split_space(str,
                                   detail::split_limit(maxsplit),
                                   detail::is_python_whitespace);
    }
    if (sep->empty())
    {
        throw std::invalid_argument("split: empty separator");
    }
    return rust::views::splitn(str, detail::split_parts(maxsplit), *sep);
}

/**
 * @brief rsplit, non owning view.
 *
 * - Splits the string at occurrences of the delimiter, Except for splitting
 * from the right, rsplit() behaves like split().
 *
 * @param[in] str The string to be split
 * @param[in] sep If sep is given, consecutive delimiters
 * are not grouped together and are deemed to delimit empty strings
 * (for example, split("1,,2", ",") returns {"1", "", "2"}).
 * The sep argument may consist of multiple characters
 * (for example, split("1<>2<>3", "<>") returns {"1", "2", "3"}).
 * @param[in] maxsplit If maxsplit is given, at most maxsplit splits are
 * done (thus, the list will have at most maxsplit+1 elements). If maxsplit
 * is not specified or -1, then there is no limit on the number of
 * splits (all possible splits are made).
 *
 * @return A list of the words in the string, using sep as the delimiting string.
 */
[[nodiscard]] constexpr std::vector<std::string_view>
rsplit(std::string_view str, const std::optional<std::string_view> sep = std::nullopt,
       ztd::i32 maxsplit = -1_i32)
{
    if (!sep)
    {
        return detail::rsplit_space(str,
                                    detail::split_limit(maxsplit),
                                    detail::is_python_whitespace);
    }
    if (sep->empty())
    {
        throw std::invalid_argument("rsplit: empty separator");
    }
    auto result = rust::views::rsplitn(str, detail::split_parts(maxsplit), *sep);
    std::ranges::reverse(result);
    return result;
}

/**
 * @brief lstrip
 *
 * @param[in] str The string to trim
 * @param[in] chars string of chars to be trimmed
 *
 * @return A copy of the string with leading characters removed. The
 * chars argument is a string specifying the set of characters to be
 * removed. If omitted, the chars argument defaults to removing whitespace.
 * The chars argument is not a prefix; rather, all combinations of its
 * values are stripped.
 */
[[nodiscard]] constexpr std::string_view
lstrip(std::string_view str, const std::optional<std::string_view> chars = std::nullopt) noexcept
{
    if (!chars)
    {
        return detail::lstrip_space(str, detail::is_python_whitespace);
    }
    while (!str.empty())
    {
        const auto size = detail::decode_utf8(str).size;
        if (!chars->contains(str.substr(0, size)))
        {
            break;
        }
        str.remove_prefix(size);
    }
    return str;
}

/**
 * @brief rstrip
 *
 * @param[in] str The string to trim
 * @param[in] chars string of chars to be trimmed
 *
 * @return A copy of the string with trailing characters removed. The
 * chars argument is a string specifying the set of characters to be
 * removed. If omitted, the chars argument defaults to removing whitespace.
 * The chars argument is not a suffix; rather, all combinations of its
 * values are stripped.
 */
[[nodiscard]] constexpr std::string_view
rstrip(std::string_view str, const std::optional<std::string_view> chars = std::nullopt) noexcept
{
    if (!chars)
    {
        return detail::rstrip_space(str, detail::is_python_whitespace);
    }
    while (!str.empty())
    {
        const auto size = detail::decode_last_utf8(str).size;
        if (!chars->contains(str.substr(str.size() - size)))
        {
            break;
        }
        str.remove_suffix(size);
    }
    return str;
}

/**
 * @brief strip
 *
 * @param[in] str The string to trim
 * @param[in] chars string of chars to be trimmed
 *
 * @return A copy of the string with the leading and trailing characters
 * removed. The chars argument is a string specifying the set of characters
 * to be removed. If omitted, the chars argument defaults to removing
 * whitespace. The chars argument is not a prefix or suffix; rather, all
 * combinations of its values are stripped.
 */
[[nodiscard]] constexpr std::string_view
strip(std::string_view str, const std::optional<std::string_view> chars = std::nullopt) noexcept
{
    return rstrip(lstrip(str, chars), chars);
}

/**
 * @brief remove_prefix
 *
 * @return The string without the prefix if it matches;
 * otherwise, the original string.
 */
template<detail::string_pattern P>
[[nodiscard]] constexpr std::string_view
remove_prefix(const std::string_view str, const P& prefix) noexcept
{
    return rust::views::trim_prefix(str, prefix);
}

/**
 * @brief remove_suffix
 *
 * @return The string without the suffix if it matches;
 * otherwise, the original string.
 */
template<detail::string_pattern P>
[[nodiscard]] constexpr std::string_view
remove_suffix(const std::string_view str, const P& suffix) noexcept
{
    return rust::views::trim_suffix(str, suffix);
}

/**
 * @brief partition
 *
 * Split the string at the first occurrence of sep.
 *
 * @return A 3 element array containing the part before the
 * separator, the separator itself, and the part after it.
 *
 * @throws std::invalid_argument if sep is empty.
 */
template<detail::string_pattern P>
[[nodiscard]] constexpr std::array<std::string_view, 3>
partition(const std::string_view str, const P& sep)
{
    const auto size = detail::pattern_size(sep);
    if (size == 0)
    {
        throw std::invalid_argument("partition: empty separator");
    }
    const auto parts = rust::views::split_once(str, sep);
    if (!parts)
    {
        return {str, std::string_view{}, std::string_view{}};
    }
    return {parts->first, str.substr(parts->first.size(), size), parts->second};
}

/**
 * @brief rpartition
 *
 * Split the string at the last occurrence of sep.
 *
 * @return A 3 element array containing the part before the
 * separator, the separator itself, and the part after it.
 *
 * @throws std::invalid_argument if sep is empty.
 */
template<detail::string_pattern P>
[[nodiscard]] constexpr std::array<std::string_view, 3>
rpartition(const std::string_view str, const P& sep)
{
    const auto size = detail::pattern_size(sep);
    if (size == 0)
    {
        throw std::invalid_argument("rpartition: empty separator");
    }
    const auto parts = rust::views::rsplit_once(str, sep);
    if (!parts)
    {
        return {std::string_view{}, std::string_view{}, str};
    }
    return {parts->first, str.substr(parts->first.size(), size), parts->second};
}

/**
 * @brief splitlines
 *
 * - Split the string at line boundaries
 *
 * @param[in] str The string to be split
 * @param[in] keepends keep line boundaries
 *
 * @return Return a list of the lines in the string, breaking at
 * line boundaries. Line breaks are not included in the resulting
 * list unless keepends is given and true
 */
[[nodiscard]] constexpr std::vector<std::string_view>
splitlines(std::string_view str, bool keepends = false) noexcept
{
    std::vector<std::string_view> result;
    std::size_t begin = 0;
    std::size_t index = 0;
    while (index < str.size())
    {
        const auto size = detail::line_break_size(str.substr(index));
        if (size == 0)
        {
            ++index;
            continue;
        }
        result.push_back(str.substr(begin, index - begin + (keepends ? size : 0)));
        index += size;
        begin = index;
    }
    if (begin < str.size())
    {
        result.push_back(str.substr(begin));
    }
    return result;
}
} // namespace ztd::inline python::views
