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

#include <algorithm>
#include <optional>
#include <ranges>
#include <stdexcept>
#include <string_view>
#include <utility>
#include <vector>

#include <cstddef>
#include <cstdint>

#include "../types.hxx"
#include "ascii.hxx"
#include "pattern.hxx"

// TODO
//  - split,rsplit lazy iterators?
//  - use a real unicode library

namespace ztd::detail
{
struct utf8_codepoint final
{
    char32_t value{};
    std::size_t size{};
    bool valid{};
};

[[nodiscard]] constexpr utf8_codepoint
decode_utf8(const std::string_view str) noexcept
{
    if (str.empty())
    {
        return {};
    }

    const auto first = static_cast<std::uint8_t>(str.front());
    if (first <= 0x7F)
    {
        return {first, 1, true};
    }

    const utf8_codepoint invalid{first, 1, false};
    const std::size_t size = first >= 0xC2 && first <= 0xDF   ? 2
                             : first >= 0xE0 && first <= 0xEF ? 3
                             : first >= 0xF0 && first <= 0xF4 ? 4
                                                              : 0;
    if (size == 0 || str.size() < size)
    {
        return invalid;
    }

    char32_t value = first & (0x7F >> size);
    for (std::size_t i = 1; i < size; ++i)
    {
        const auto byte = static_cast<std::uint8_t>(str[i]);
        if ((byte & 0xC0) != 0x80)
        {
            return invalid;
        }
        value = (value << 6) | (byte & 0x3F);
    }

    if ((size == 3 && (value < 0x800 || (value >= 0xD800 && value <= 0xDFFF))) ||
        (size == 4 && (value < 0x10000 || value > 0x10FFFF)))
    {
        return invalid;
    }

    return {value, size, true};
}

[[nodiscard]] constexpr bool
is_unicode_whitespace(const char32_t c) noexcept
{
    return (c >= U'\u0009' && c <= U'\u000D') || c == U'\u0020' || c == U'\u0085' ||
           c == U'\u00A0' || c == U'\u1680' || (c >= U'\u2000' && c <= U'\u200A') ||
           c == U'\u2028' || c == U'\u2029' || c == U'\u202F' || c == U'\u205F' || c == U'\u3000';
}

[[nodiscard]] constexpr bool
is_char_boundary(const std::string_view str, const ztd::usize pos) noexcept
{
    return pos == str.size() ||
           (pos < str.size() && (static_cast<std::uint8_t>(str[pos.data()]) & 0xC0) != 0x80);
}

[[nodiscard]] constexpr utf8_codepoint
decode_last_utf8(const std::string_view str) noexcept
{
    std::size_t start = str.size() - 1;
    while (start > 0 && str.size() - start < 4 && !is_char_boundary(str, start))
    {
        --start;
    }
    const auto decoded = decode_utf8(str.substr(start));
    if (decoded.size != str.size() - start)
    {
        return {static_cast<std::uint8_t>(str.back()), 1, false};
    }
    return decoded;
}

[[nodiscard]] constexpr std::size_t
leading_space(const std::string_view str, const auto is_space) noexcept
{
    const auto decoded = decode_utf8(str);
    return decoded.valid && is_space(decoded.value) ? decoded.size : 0;
}

[[nodiscard]] constexpr std::size_t
trailing_space(const std::string_view str, const auto is_space) noexcept
{
    if (str.empty())
    {
        return 0;
    }
    const auto decoded = decode_last_utf8(str);
    return decoded.valid && is_space(decoded.value) ? decoded.size : 0;
}

[[nodiscard]] constexpr std::string_view
lstrip_space(std::string_view str, const auto is_space) noexcept
{
    while (const auto size = leading_space(str, is_space))
    {
        str.remove_prefix(size);
    }
    return str;
}

[[nodiscard]] constexpr std::string_view
rstrip_space(std::string_view str, const auto is_space) noexcept
{
    while (const auto size = trailing_space(str, is_space))
    {
        str.remove_suffix(size);
    }
    return str;
}

[[nodiscard]] constexpr std::size_t
word_end(const std::string_view str, const auto is_space) noexcept
{
    std::size_t pos = 0;
    while (pos < str.size() && leading_space(str.substr(pos), is_space) == 0)
    {
        pos += decode_utf8(str.substr(pos)).size;
    }
    return pos;
}

[[nodiscard]] constexpr std::size_t
word_begin(const std::string_view str, const auto is_space) noexcept
{
    std::size_t end = str.size();
    while (end > 0 && trailing_space(str.substr(0, end), is_space) == 0)
    {
        end -= decode_last_utf8(str.substr(0, end)).size;
    }
    return end;
}

[[nodiscard]] constexpr std::vector<std::string_view>
split_space(std::string_view str, const std::size_t limit, const auto is_space) noexcept
{
    std::vector<std::string_view> result;
    for (str = lstrip_space(str, is_space); !str.empty(); str = lstrip_space(str, is_space))
    {
        const auto end = result.size() < limit ? word_end(str, is_space) : str.size();
        result.push_back(str.substr(0, end));
        str.remove_prefix(end);
    }
    return result;
}

[[nodiscard]] constexpr std::vector<std::string_view>
rsplit_space(std::string_view str, const std::size_t limit, const auto is_space) noexcept
{
    std::vector<std::string_view> result;
    for (str = rstrip_space(str, is_space); !str.empty(); str = rstrip_space(str, is_space))
    {
        const auto begin = result.size() < limit ? word_begin(str, is_space) : 0;
        result.push_back(str.substr(begin));
        str = str.substr(0, begin);
    }
    std::ranges::reverse(result);
    return result;
}

struct pattern_match final
{
    std::size_t pos{std::string_view::npos};
    std::size_t size{};
};

template<match_pattern P>
[[nodiscard]] constexpr bool
is_empty_pattern(const P& pattern) noexcept
{
    if constexpr (string_pattern<P>)
    {
        return pattern_size(pattern) == 0;
    }
    else
    {
        return false;
    }
}

template<match_pattern P>
[[nodiscard]] constexpr pattern_match
find_match(const std::string_view str, const P& pattern) noexcept
{
    if constexpr (string_pattern<P>)
    {
        return {str.find(as_pattern(pattern)), pattern_size(pattern)};
    }
    else
    {
        for (std::size_t pos = 0; pos < str.size();)
        {
            const auto size = decode_utf8(str.substr(pos)).size;
            if (matches_char(pattern, str[pos]))
            {
                return {pos, size};
            }
            pos += size;
        }
        return {};
    }
}

template<match_pattern P>
[[nodiscard]] constexpr pattern_match
rfind_match(const std::string_view str, const P& pattern) noexcept
{
    if constexpr (string_pattern<P>)
    {
        return {str.rfind(as_pattern(pattern)), pattern_size(pattern)};
    }
    else
    {
        for (auto end = str.size(); end > 0;)
        {
            const auto size = decode_last_utf8(str.substr(0, end)).size;
            end -= size;
            if (matches_char(pattern, str[end]))
            {
                return {end, size};
            }
        }
        return {};
    }
}

template<match_pattern P>
[[nodiscard]] constexpr std::size_t
prefix_match(const std::string_view str, const P& pattern) noexcept
{
    if constexpr (string_pattern<P>)
    {
        return str.starts_with(as_pattern(pattern)) ? pattern_size(pattern)
                                                    : std::string_view::npos;
    }
    else
    {
        return !str.empty() && matches_char(pattern, str.front()) ? decode_utf8(str).size
                                                                  : std::string_view::npos;
    }
}

template<match_pattern P>
[[nodiscard]] constexpr std::size_t
suffix_match(const std::string_view str, const P& pattern) noexcept
{
    if constexpr (string_pattern<P>)
    {
        return str.ends_with(as_pattern(pattern)) ? pattern_size(pattern) : std::string_view::npos;
    }
    else
    {
        if (str.empty())
        {
            return std::string_view::npos;
        }
        const auto size = decode_last_utf8(str).size;
        return matches_char(pattern, str[str.size() - size]) ? size : std::string_view::npos;
    }
}
} // namespace ztd::detail

namespace ztd::rust::views
{
/**
 * @brief split_at_checked
 *
 * Like split_at(), without throwing.
 *
 * @param[in] str The string to be split
 * @param[in] mid byte index to split at
 *
 * @return A pair containing the parts before and after mid, or std::nullopt if
 * mid is past the end or not on a UTF-8 character boundary.
 */
[[nodiscard]] constexpr std::optional<std::pair<std::string_view, std::string_view>>
split_at_checked(const std::string_view str, const ztd::usize mid) noexcept
{
    if (!is_char_boundary(str, mid))
    {
        return std::nullopt;
    }
    return std::pair{str.substr(0, mid.data()), str.substr(mid.data())};
}

/**
 * @brief split_at
 *
 * Split the string at a byte index. Throws std::out_of_range if mid is past
 * the end or not on a UTF-8 character boundary.
 *
 * @param[in] str The string to be split
 * @param[in] mid byte index to split at
 *
 * @return A pair containing the parts before and after mid.
 */
[[nodiscard]] constexpr std::pair<std::string_view, std::string_view>
split_at(const std::string_view str, const ztd::usize mid)
{
    const auto parts = split_at_checked(str, mid);
    if (!parts)
    {
        throw std::out_of_range("split_at: index out of range or not a char boundary");
    }
    return *parts;
}

/**
 * @brief splitn
 *
 * Like split(), returning at most n parts. The final part holds the unsplit
 * remainder.
 *
 * @param[in] str The string to be split
 * @param[in] n The max number of parts to return
 * @param[in] pat The char, string, char set or predicate to split on
 *
 * @return A list of at most n parts, left to right. Empty if n is 0.
 */
template<detail::match_pattern P>
[[nodiscard]] constexpr std::vector<std::string_view>
splitn(std::string_view str, const ztd::usize n, const P& pat) noexcept
{
    std::vector<std::string_view> result;
    if (n == 0)
    {
        return result;
    }

    const bool empty = detail::is_empty_pattern(pat);
    if (empty && n > 1)
    {
        result.push_back(str.substr(0, 0));
    }
    while (result.size() + 1 < n)
    {
        if (empty)
        {
            if (str.empty())
            {
                break;
            }
            const auto len = detail::decode_utf8(str).size;
            result.push_back(str.substr(0, len));
            str.remove_prefix(len);
        }
        else
        {
            const auto found = detail::find_match(str, pat);
            if (found.pos == std::string_view::npos)
            {
                break;
            }
            result.push_back(str.substr(0, found.pos));
            str.remove_prefix(found.pos + found.size);
        }
    }
    result.push_back(str);
    return result;
}

/**
 * @brief rsplitn
 *
 * Like rsplit(), returning at most n parts. The final part holds the unsplit
 * remainder.
 *
 * @param[in] str The string to be split
 * @param[in] n The max number of parts to return
 * @param[in] pat The char, string, char set or predicate to split on
 *
 * @return A list of at most n parts, last to first. Empty if n is 0.
 */
template<detail::match_pattern P>
[[nodiscard]] constexpr std::vector<std::string_view>
rsplitn(std::string_view str, const ztd::usize n, const P& pat) noexcept
{
    std::vector<std::string_view> result;
    if (n == 0)
    {
        return result;
    }

    const bool empty = detail::is_empty_pattern(pat);
    if (empty && n > 1)
    {
        result.push_back(str.substr(str.size()));
    }
    while (result.size() + 1 < n)
    {
        if (empty)
        {
            if (str.empty())
            {
                break;
            }
            const auto len = detail::decode_last_utf8(str).size;
            result.push_back(str.substr(str.size() - len));
            str.remove_suffix(len);
        }
        else
        {
            const auto found = detail::rfind_match(str, pat);
            if (found.pos == std::string_view::npos)
            {
                break;
            }
            result.push_back(str.substr(found.pos + found.size));
            str = str.substr(0, found.pos);
        }
    }
    result.push_back(str);
    return result;
}

/**
 * @brief split
 *
 * Split the string at every occurrence of pat, from the left. Consecutive
 * patterns delimit empty strings. An empty pattern matches at every
 * character boundary.
 *
 * @param[in] str The string to be split
 * @param[in] pat The char, string, char set or predicate to split on
 *
 * @return A list of the parts, left to right.
 */
template<detail::match_pattern P>
[[nodiscard]] constexpr std::vector<std::string_view>
split(const std::string_view str, const P& pat) noexcept
{
    return splitn(str, std::string_view::npos, pat);
}

/**
 * @brief rsplit
 *
 * Split the string at every occurrence of pat, from the right. An empty pattern matches at every
 * character boundary.
 *
 * @param[in] str The string to be split
 * @param[in] pat The char, string, char set or predicate to split on
 *
 * @return A list of the parts, last to first.
 */
template<detail::match_pattern P>
[[nodiscard]] constexpr std::vector<std::string_view>
rsplit(const std::string_view str, const P& pat) noexcept
{
    return rsplitn(str, std::string_view::npos, pat);
}

/**
 * @brief split_inclusive
 *
 * Like split(), each part keeps its trailing pattern.
 *
 * @param[in] str The string to be split
 * @param[in] pat The char, string, char set or predicate to split on
 *
 * @return A list of the parts, left to right. Empty if str is empty.
 */
template<detail::match_pattern P>
[[nodiscard]] constexpr std::vector<std::string_view>
split_inclusive(std::string_view str, const P& pat) noexcept
{
    std::vector<std::string_view> result;
    const bool empty = detail::is_empty_pattern(pat);
    if (empty)
    {
        result.push_back(str.substr(0, 0));
    }
    while (!str.empty())
    {
        auto end = str.size();
        if (empty)
        {
            end = detail::decode_utf8(str).size;
        }
        else if (const auto found = detail::find_match(str, pat);
                 found.pos != std::string_view::npos)
        {
            end = found.pos + found.size;
        }
        result.push_back(str.substr(0, end));
        str.remove_prefix(end);
    }
    return result;
}

/**
 * @brief split_terminator
 *
 * Like split(), treating pat as a terminator: a trailing empty part is
 * skipped.
 *
 * @param[in] str The string to be split
 * @param[in] pat The char, string, char set or predicate to split on
 *
 * @return A list of the parts, left to right.
 */
template<detail::match_pattern P>
[[nodiscard]] constexpr std::vector<std::string_view>
split_terminator(const std::string_view str, const P& pat) noexcept
{
    auto result = split(str, pat);
    if (result.back().empty())
    {
        result.pop_back();
    }
    return result;
}

/**
 * @brief rsplit_terminator
 *
 * Like split_terminator(), from the right.
 *
 * @param[in] str The string to be split
 * @param[in] pat The char, string, char set or predicate to split on
 *
 * @return A list of the parts, last to first.
 */
template<detail::match_pattern P>
[[nodiscard]] constexpr std::vector<std::string_view>
rsplit_terminator(const std::string_view str, const P& pat) noexcept
{
    auto result = rsplit(str, pat);
    if (result.front().empty())
    {
        result.erase(result.begin());
    }
    return result;
}

/**
 * @brief split_once
 *
 * Split the string at the first occurrence of the delimiter.
 *
 * @param[in] str The string to be split
 * @param[in] delimiter The char, string, char set or predicate to split at
 *
 * @return A pair containing the parts before and after the delimiter, or
 * std::nullopt if it is not found.
 */
template<detail::match_pattern P>
[[nodiscard]] constexpr std::optional<std::pair<std::string_view, std::string_view>>
split_once(const std::string_view str, const P& delimiter) noexcept
{
    const auto found = detail::find_match(str, delimiter);
    if (found.pos == std::string_view::npos)
    {
        return std::nullopt;
    }
    return std::pair{str.substr(0, found.pos), str.substr(found.pos + found.size)};
}

/**
 * @brief rsplit_once
 *
 * Split the string at the last occurrence of the delimiter.
 *
 * @param[in] str The string to be split
 * @param[in] delimiter The char, string, char set or predicate to split at
 *
 * @return A pair containing the parts before and after the delimiter, or
 * std::nullopt if it is not found.
 */
template<detail::match_pattern P>
[[nodiscard]] constexpr std::optional<std::pair<std::string_view, std::string_view>>
rsplit_once(const std::string_view str, const P& delimiter) noexcept
{
    const auto found = detail::rfind_match(str, delimiter);
    if (found.pos == std::string_view::npos)
    {
        return std::nullopt;
    }
    return std::pair{str.substr(0, found.pos), str.substr(found.pos + found.size)};
}

/**
 * @brief trim_start
 *
 * Remove leading Unicode whitespace.
 *
 * @param[in] str The string to trim
 *
 * @return The string with leading whitespace removed.
 */
[[nodiscard]] constexpr std::string_view
trim_start(const std::string_view str) noexcept
{
    return detail::lstrip_space(str, detail::is_unicode_whitespace);
}

/**
 * @brief trim_end
 *
 * Remove trailing Unicode whitespace.
 *
 * @param[in] str The string to trim
 *
 * @return The string with trailing whitespace removed.
 */
[[nodiscard]] constexpr std::string_view
trim_end(const std::string_view str) noexcept
{
    return detail::rstrip_space(str, detail::is_unicode_whitespace);
}

/**
 * @brief trim
 *
 * Remove leading and trailing Unicode whitespace.
 *
 * @param[in] str The string to trim
 *
 * @return The string with leading and trailing whitespace removed.
 */
[[nodiscard]] constexpr std::string_view
trim(const std::string_view str) noexcept
{
    return trim_end(trim_start(str));
}

/**
 * @brief split_whitespace
 *
 * Split the string on runs of Unicode whitespace.
 *
 * @param[in] str The string to be split
 *
 * @return A list of the words, without empty strings.
 */
[[nodiscard]] constexpr std::vector<std::string_view>
split_whitespace(const std::string_view str) noexcept
{
    return detail::split_space(str, std::string_view::npos, detail::is_unicode_whitespace);
}

/**
 * @brief trim_ascii_start
 *
 * Remove leading ASCII whitespace.
 *
 * @param[in] str The string to trim
 *
 * @return The string with leading whitespace removed.
 */
[[nodiscard]] constexpr std::string_view
trim_ascii_start(std::string_view str) noexcept
{
    while (!str.empty() && ztd::is_ascii_whitespace(str.front()))
    {
        str.remove_prefix(1);
    }
    return str;
}

/**
 * @brief trim_ascii_end
 *
 * Remove trailing ASCII whitespace.
 *
 * @param[in] str The string to trim
 *
 * @return The string with trailing whitespace removed.
 */
[[nodiscard]] constexpr std::string_view
trim_ascii_end(std::string_view str) noexcept
{
    while (!str.empty() && ztd::is_ascii_whitespace(str.back()))
    {
        str.remove_suffix(1);
    }
    return str;
}

/**
 * @brief trim_ascii
 *
 * Remove leading and trailing ASCII whitespace.
 *
 * @param[in] str The string to trim
 *
 * @return The string with leading and trailing whitespace removed.
 */
[[nodiscard]] constexpr std::string_view
trim_ascii(const std::string_view str) noexcept
{
    return trim_ascii_end(trim_ascii_start(str));
}

/**
 * @brief split_ascii_whitespace
 *
 * Split the string on runs of ASCII whitespace.
 *
 * @param[in] str The string to be split
 *
 * @return A list of the words, without empty strings.
 */
[[nodiscard]] constexpr std::vector<std::string_view>
split_ascii_whitespace(std::string_view str) noexcept
{
    auto result = split(str, ztd::is_ascii_whitespace);
    std::erase_if(result, [](const auto part) { return part.empty(); });
    return result;
}

/**
 * @brief strip_prefix
 *
 * Remove the prefix, once.
 *
 * @param[in] str The string to use
 * @param[in] prefix The prefix to remove
 *
 * @return The string without the prefix, or std::nullopt if it does not start
 * with it.
 */
template<detail::match_pattern P>
[[nodiscard]] constexpr std::optional<std::string_view>
strip_prefix(const std::string_view str, const P& prefix) noexcept
{
    const auto size = detail::prefix_match(str, prefix);
    if (size == std::string_view::npos)
    {
        return std::nullopt;
    }
    return str.substr(size);
}

/**
 * @brief strip_suffix
 *
 * Remove the suffix, once.
 *
 * @param[in] str The string to use
 * @param[in] suffix The suffix to remove
 *
 * @return The string without the suffix, or std::nullopt if it does not end
 * with it.
 */
template<detail::match_pattern P>
[[nodiscard]] constexpr std::optional<std::string_view>
strip_suffix(const std::string_view str, const P& suffix) noexcept
{
    const auto size = detail::suffix_match(str, suffix);
    if (size == std::string_view::npos)
    {
        return std::nullopt;
    }
    return str.substr(0, str.size() - size);
}

/**
 * @brief strip_circumfix
 *
 * Remove both the prefix and the suffix, once.
 *
 * @param[in] str The string to use
 * @param[in] prefix The prefix to remove
 * @param[in] suffix The suffix to remove
 *
 * @return The string without both, or std::nullopt if either does not match.
 */
template<detail::match_pattern P, detail::match_pattern S>
[[nodiscard]] constexpr std::optional<std::string_view>
strip_circumfix(const std::string_view str, const P& prefix, const S& suffix) noexcept
{
    if (const auto inner = strip_prefix(str, prefix))
    {
        return strip_suffix(*inner, suffix);
    }
    return std::nullopt;
}

/**
 * @brief trim_prefix
 *
 * Remove the prefix, once.
 *
 * @param[in] str The string to use
 * @param[in] prefix The prefix to remove
 *
 * @return The string without the prefix if it matches; otherwise, the original
 * string.
 */
template<detail::match_pattern P>
[[nodiscard]] constexpr std::string_view
trim_prefix(const std::string_view str, const P& prefix) noexcept
{
    return strip_prefix(str, prefix).value_or(str);
}

/**
 * @brief trim_suffix
 *
 * Remove the suffix, once.
 *
 * @param[in] str The string to use
 * @param[in] suffix The suffix to remove
 *
 * @return The string without the suffix if it matches; otherwise, the original
 * string.
 */
template<detail::match_pattern P>
[[nodiscard]] constexpr std::string_view
trim_suffix(const std::string_view str, const P& suffix) noexcept
{
    return strip_suffix(str, suffix).value_or(str);
}

/**
 * @brief trim_start_matches
 *
 * Repeatedly remove leading occurrences of pat.
 *
 * @param[in] str The string to trim
 * @param[in] pat The char, string, char set or predicate to be trimmed
 *
 * @return The string with all leading matches removed.
 */
template<detail::match_pattern P>
[[nodiscard]] constexpr std::string_view
trim_start_matches(std::string_view str, const P& pat) noexcept
{
    if (detail::is_empty_pattern(pat))
    {
        return str;
    }
    for (auto size = detail::prefix_match(str, pat); size != std::string_view::npos;
         size = detail::prefix_match(str, pat))
    {
        str.remove_prefix(size);
    }
    return str;
}

/**
 * @brief trim_end_matches
 *
 * Repeatedly remove trailing occurrences of pat.
 *
 * @param[in] str The string to trim
 * @param[in] pat The char, string, char set or predicate to be trimmed
 *
 * @return The string with all trailing matches removed.
 */
template<detail::match_pattern P>
[[nodiscard]] constexpr std::string_view
trim_end_matches(std::string_view str, const P& pat) noexcept
{
    if (detail::is_empty_pattern(pat))
    {
        return str;
    }
    for (auto size = detail::suffix_match(str, pat); size != std::string_view::npos;
         size = detail::suffix_match(str, pat))
    {
        str.remove_suffix(size);
    }
    return str;
}

/**
 * @brief trim_matches
 *
 * Repeatedly remove leading and trailing occurrences of pat.
 *
 * @param[in] str The string to trim
 * @param[in] pat The char, string, char set or predicate to be trimmed
 *
 * @return The string with all leading and trailing matches removed.
 */
template<detail::match_pattern P>
[[nodiscard]] constexpr std::string_view
trim_matches(const std::string_view str, const P& pat) noexcept
{
    return trim_end_matches(trim_start_matches(str, pat), pat);
}

/**
 * @brief lines
 *
 * Split the string into lines ending in '\n' or '\r\n'. The final line ending
 * is optional, a lone '\r' is kept.
 *
 * @param[in] str The string to be split
 *
 * @return A list of the lines, without line endings.
 */
[[nodiscard]] constexpr std::vector<std::string_view>
lines(const std::string_view str) noexcept
{
    auto result = split_inclusive(str, '\n');
    for (auto& line : result)
    {
        if (const auto stripped = strip_suffix(line, '\n'))
        {
            line = trim_suffix(*stripped, '\r');
        }
    }
    return result;
}

/**
 * @brief match_indices
 *
 * Find the non overlapping matches of pat, from the left. An empty pattern
 * matches at every character boundary.
 *
 * @param[in] str The string to search
 * @param[in] pat The char, string, char set or predicate
 * to match
 *
 * @return A list of (byte index, match) pairs, left to right.
 */
template<detail::match_pattern P>
[[nodiscard]] constexpr std::vector<std::pair<ztd::usize, std::string_view>>
match_indices(const std::string_view str, const P& pat) noexcept
{
    std::vector<std::pair<ztd::usize, std::string_view>> result;
    if (detail::is_empty_pattern(pat))
    {
        for (std::size_t pos = 0;; pos += detail::decode_utf8(str.substr(pos)).size)
        {
            result.emplace_back(pos, str.substr(pos, 0));
            if (pos == str.size())
            {
                return result;
            }
        }
    }
    for (std::size_t pos = 0;;)
    {
        const auto found = detail::find_match(str.substr(pos), pat);
        if (found.pos == std::string_view::npos)
        {
            break;
        }
        result.emplace_back(pos + found.pos, str.substr(pos + found.pos, found.size));
        pos += found.pos + found.size;
    }
    return result;
}

/**
 * @brief rmatch_indices
 *
 * Like match_indices(), searching from the right.
 *
 * @param[in] str The string to search
 * @param[in] pat The char, string, char set or predicate
 * to match
 *
 * @return A list of (byte index, match) pairs, last to first.
 */
template<detail::match_pattern P>
[[nodiscard]] constexpr std::vector<std::pair<ztd::usize, std::string_view>>
rmatch_indices(const std::string_view str, const P& pat) noexcept
{
    std::vector<std::pair<ztd::usize, std::string_view>> result;
    if (detail::is_empty_pattern(pat))
    {
        for (auto pos = str.size();; pos -= detail::decode_last_utf8(str.substr(0, pos)).size)
        {
            result.emplace_back(pos, str.substr(pos, 0));
            if (pos == 0)
            {
                return result;
            }
        }
    }
    for (auto rest = str;;)
    {
        const auto found = detail::rfind_match(rest, pat);
        if (found.pos == std::string_view::npos)
        {
            break;
        }
        result.emplace_back(found.pos, str.substr(found.pos, found.size));
        rest = rest.substr(0, found.pos);
    }
    return result;
}

/**
 * @brief matches
 *
 * Like match_indices(), without the indices.
 *
 * @param[in] str The string to search
 * @param[in] pat The char, string, char set or predicate
 * to match
 *
 * @return A list of the matches, left to right.
 */
template<detail::match_pattern P>
[[nodiscard]] constexpr std::vector<std::string_view>
matches(const std::string_view str, const P& pat) noexcept
{
    return match_indices(str, pat) | std::views::values | std::ranges::to<std::vector>();
}

/**
 * @brief rmatches
 *
 * Like rmatch_indices(), without the indices.
 *
 * @param[in] str The string to search
 * @param[in] pat The char, string, char set or predicate
 * to match
 *
 * @return A list of the matches, last to first.
 */
template<detail::match_pattern P>
[[nodiscard]] constexpr std::vector<std::string_view>
rmatches(const std::string_view str, const P& pat) noexcept
{
    return rmatch_indices(str, pat) | std::views::values | std::ranges::to<std::vector>();
}
} // namespace ztd::rust::views
