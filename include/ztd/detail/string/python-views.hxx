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
#include <string_view>
#include <vector>

#include <cstddef>

#include "../types.hxx"

namespace ztd::views
{
namespace detail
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
} // namespace detail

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
split(std::string_view str, std::string_view sep = "", ztd::i32 maxsplit = -1_i32) noexcept
{
    if (str.empty() || sep.empty())
    {
        return {str};
    }

    std::vector<std::string_view> result;
    for (auto left = detail::split_limit(maxsplit); left != 0; --left)
    {
        const auto pos = str.find(sep);
        if (pos == std::string_view::npos)
        {
            break;
        }
        result.push_back(str.substr(0, pos));
        str.remove_prefix(pos + sep.size());
    }
    result.push_back(str);
    return result;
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
rsplit(std::string_view str, std::string_view sep = "", ztd::i32 maxsplit = -1_i32) noexcept
{
    if (str.empty() || sep.empty())
    {
        return {str};
    }

    std::vector<std::string_view> result;
    for (auto left = detail::split_limit(maxsplit); left != 0; --left)
    {
        const auto pos = str.rfind(sep);
        if (pos == std::string_view::npos)
        {
            break;
        }
        result.push_back(str.substr(pos + sep.size()));
        str = str.substr(0, pos);
    }
    result.push_back(str);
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
lstrip(std::string_view str, std::string_view chars = " \r\n\t") noexcept
{
    const auto pos = str.find_first_not_of(chars);
    return pos == std::string_view::npos ? std::string_view{} : str.substr(pos);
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
rstrip(std::string_view str, std::string_view chars = " \r\n\t") noexcept
{
    const auto pos = str.find_last_not_of(chars);
    return pos == std::string_view::npos ? std::string_view{} : str.substr(0, pos + 1);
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
strip(std::string_view str, std::string_view chars = " \r\n\t") noexcept
{
    return rstrip(lstrip(str, chars), chars);
}

/**
 * @brief remove_prefix
 *
 * @param[in] str The string to be parsed for a given prefix
 * @param[in] prefix The string prefix
 *
 * @return If the string starts with the prefix string, return
 * the string without the prefix. Otherwise, return the original string.
 */
[[nodiscard]] constexpr std::string_view
remove_prefix(std::string_view str, std::string_view prefix) noexcept
{
    return str.starts_with(prefix) ? str.substr(prefix.size()) : str;
}

/**
 * @brief remove_prefix
 *
 * @param[in] str The string to be parsed for a given prefix
 * @param[in] prefix The string prefix
 *
 * @return If the string starts with the prefix string, return
 * the string without the prefix. Otherwise, return the original string.
 */
[[nodiscard]] constexpr std::string_view
remove_prefix(std::string_view str, char prefix) noexcept
{
    return str.starts_with(prefix) ? str.substr(1) : str;
}

/**
 * @brief remove_suffix
 *
 * @param[in] str The string to be parsed for a given suffix
 * @param[in] suffix The string suffix
 *
 * @return If the string ends with the suffix string, return
 * the string without the suffix. Otherwise, return the original string.
 */
[[nodiscard]] constexpr std::string_view
remove_suffix(std::string_view str, std::string_view suffix) noexcept
{
    return str.ends_with(suffix) ? str.substr(0, str.size() - suffix.size()) : str;
}

/**
 * @brief remove_suffix
 *
 * @param[in] str The string to be parsed for a given suffix
 * @param[in] suffix The string suffix
 *
 * @return If the string ends with the suffix string, return
 * the string without the suffix. Otherwise, return the original string.
 */
[[nodiscard]] constexpr std::string_view
remove_suffix(std::string_view str, char suffix) noexcept
{
    return str.ends_with(suffix) ? str.substr(0, str.size() - 1) : str;
}

/**
 * @brief partition, non owning view.
 *
 * - Split the string at the first occurrence of sep
 *
 * @param[in] str The string to be split
 * @param[in] sep string to be split at
 *
 * @return A 3 element array containing the part before the separator,
 * the separator itself, and the part after the separator. If the
 * separator is not found, return a 3 element array containing the string
 * itself, followed by two empty strings.
 */
[[nodiscard]] constexpr std::array<std::string_view, 3>
partition(std::string_view str, std::string_view sep) noexcept
{
    const auto pos = sep.empty() ? std::string_view::npos : str.find(sep);
    if (pos == std::string_view::npos)
    {
        return {str, {}, {}};
    }
    return {str.substr(0, pos), str.substr(pos, sep.size()), str.substr(pos + sep.size())};
}

/**
 * @brief partition, non owning view.
 *
 * - Split the string at the first occurrence of sep
 *
 * @param[in] str The string to be split
 * @param[in] sep string to be split at
 *
 * @return A 3 element array containing the part before the separator,
 * the separator itself, and the part after the separator. If the
 * separator is not found, return a 3 element array containing the string
 * itself, followed by two empty strings.
 */
[[nodiscard]] constexpr std::array<std::string_view, 3>
partition(std::string_view str, char sep) noexcept
{
    return partition(str, std::string_view{&sep, 1});
}

/**
 * @brief rpartition, non owning view.
 *
 * - Split the string at the last occurrence of sep
 *
 * @param[in] str The string to be split
 * @param[in] sep The string to be split at
 *
 * @return A 3 element array containing the part before the separator,
 * the separator itself, and the part after the separator. If the
 * separator is not found, return a 3 element array containing
 * two empty strings, followed by the string itself.
 */
[[nodiscard]] constexpr std::array<std::string_view, 3>
rpartition(std::string_view str, std::string_view sep) noexcept
{
    const auto pos = sep.empty() ? std::string_view::npos : str.rfind(sep);
    if (pos == std::string_view::npos)
    {
        return {{{}, {}, str}};
    }
    return {str.substr(0, pos), str.substr(pos, sep.size()), str.substr(pos + sep.size())};
}

/**
 * @brief rpartition, non owning view.
 *
 * - Split the string at the last occurrence of sep
 *
 * @param[in] str The string to be split
 * @param[in] sep The string to be split at
 *
 * @return A 3 element array containing the part before the separator,
 * the separator itself, and the part after the separator. If the
 * separator is not found, return a 3 element array containing
 * two empty strings, followed by the string itself.
 */
[[nodiscard]] constexpr std::array<std::string_view, 3>
rpartition(std::string_view str, char sep) noexcept
{
    return rpartition(str, std::string_view{&sep, 1});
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
} // namespace ztd::views
