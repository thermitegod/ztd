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
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include <cstddef>

#include "../types.hxx"
#include "ascii.hxx"
#include "rust-views.hxx"

/**
 * https://doc.rust-lang.org/std/primitive.str.html
 *
 * Implemented
 * ===========
 * eq_ignore_ascii_case        - Full
 * eq_ignore_case_unnormalized - Partial
 *                               - ASCII only
 * is_ascii                    - Full
 * is_char_boundary            - Full
 * lines                       - Full
 * make_ascii_lowercase        - Full
 * make_ascii_uppercase        - Full
 * match_indices               - Full
 * matches                     - Full
 * repeat                      - Full
 * replace                     - Full
 * replacen                    - Full
 * rmatch_indices              - Full
 * rmatches                    - Full
 * rsplit                      - Full
 * rsplit_once                 - Full
 * rsplit_terminator           - Full
 * rsplitn                     - Full
 * split                       - Full
 * split_ascii_whitespace      - Full
 * split_at                    - Full
 * split_at_checked            - Full
 * split_at_mut                - Full
 * split_at_mut_checked        - Full
 * split_inclusive             - Full
 * split_once                  - Full
 * split_terminator            - Full
 * split_whitespace            - Full
 * splitn                      - Full
 * strip_circumfix             - Full
 * strip_prefix                - Full
 * strip_suffix                - Full
 * to_ascii_lowercase          - Full
 * to_ascii_uppercase          - Full
 * to_lowercase                - Partial
 *                               - ASCII only
 * to_uppercase                - Partial
 *                               - ASCII only
 * trim                        - Full
 * trim_ascii                  - Full
 * trim_ascii_end              - Full
 * trim_ascii_start            - Full
 * trim_end                    - Full
 * trim_end_matches            - Full
 * trim_matches                - Full
 * trim_prefix                 - Full
 * trim_start                  - Full
 * trim_start_matches          - Full
 * trim_suffix                 - Full
 * word_to_titlecase           - Partial
 *                               - ASCII only
 *
 * Not implemented
 * ===============
 * as_bytes                - No use std::as_bytes
 * as_bytes_mut            - No use std::as_writable_bytes
 * as_mut_ptr              - No use std::string::data
 * as_ptr                  - No use std::string::data
 * as_str                  - No
 * bytes                   - No use range for
 * ceil_char_boundary      - No
 * char_indices            - No
 * chars                   - No
 * contains                - No use std::string::contains
 * encode_utf16            - No
 * ends_with               - No use std::string::ends_with
 * escape_debug            - No
 * escape_default          - No
 * escape_unicode          - No
 * find                    - No use std::string::find
 * floor_char_boundary     - No
 * from_utf8               - No
 * from_utf8_mut           - No
 * from_utf8_unchecked     - No
 * from_utf8_unchecked_mut - No
 * get                     - No
 * get_mut                 - No
 * get_unchecked           - No use std::string_view::substr
 * get_unchecked_mut       - No use std::span
 * into_boxed_bytes        - No
 * into_string             - No
 * is_empty                - No use std::string::empty
 * len                     - No use std::string::size
 * parse                   - No use std::from_chars
 * rfind                   - No use std::string::rfind
 * starts_with             - No use std::string::starts_with
 * substr_range            - No
 */

namespace ztd::detail
{
[[nodiscard]] constexpr std::vector<std::string>
owned(const std::vector<std::string_view>& parts) noexcept
{
    return {parts.begin(), parts.end()};
}

[[nodiscard]] constexpr std::optional<std::string>
owned(const std::optional<std::string_view>& str) noexcept
{
    if (!str)
    {
        return std::nullopt;
    }
    return std::string(*str);
}

[[nodiscard]] constexpr std::optional<std::pair<std::string, std::string>>
owned(const std::optional<std::pair<std::string_view, std::string_view>>& parts) noexcept
{
    if (!parts)
    {
        return std::nullopt;
    }
    return std::pair{std::string(parts->first), std::string(parts->second)};
}
} // namespace ztd::detail

namespace ztd::rust
{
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
[[nodiscard]] constexpr std::pair<std::string, std::string>
split_at(const std::string_view str, const ztd::usize mid)
{
    const auto [first, second] = views::split_at(str, mid);
    return {std::string(first), std::string(second)};
}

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
[[nodiscard]] constexpr std::optional<std::pair<std::string, std::string>>
split_at_checked(const std::string_view str, const ztd::usize mid) noexcept
{
    return detail::owned(views::split_at_checked(str, mid));
}

/**
 * @brief split_at_mut_checked
 *
 * Like split_at_mut(), without throwing.
 *
 * @param[in,out] str The string to be split
 * @param[in] mid byte index to split at
 *
 * @return A pair of mutable spans, or std::nullopt on an invalid mid.
 */
[[nodiscard]] constexpr std::optional<std::pair<std::span<char>, std::span<char>>>
split_at_mut_checked(std::span<char> str, const ztd::usize mid) noexcept
{
    if (!is_char_boundary(std::string_view{str}, mid))
    {
        return std::nullopt;
    }
    return std::pair{str.first(mid.data()), str.subspan(mid.data())};
}

/**
 * @brief split_at_mut
 *
 * Like split_at(), the returned spans refer directly to str and can modify it.
 * Throws std::out_of_range on an invalid mid.
 *
 * @param[in,out] str The string to be split
 * @param[in] mid byte index to split at
 *
 * @return A pair of mutable spans, before and after mid.
 */
[[nodiscard]] constexpr std::pair<std::span<char>, std::span<char>>
split_at_mut(std::span<char> str, const ztd::usize mid)
{
    const auto parts = split_at_mut_checked(str, mid);
    if (!parts)
    {
        throw std::out_of_range("split_at_mut: index out of range or not a char boundary");
    }
    return *parts;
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
[[nodiscard]] constexpr std::vector<std::string>
split(const std::string_view str, const P& pat) noexcept
{
    return detail::owned(views::split(str, pat));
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
[[nodiscard]] constexpr std::vector<std::string>
rsplit(const std::string_view str, const P& pat) noexcept
{
    return detail::owned(views::rsplit(str, pat));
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
[[nodiscard]] constexpr std::vector<std::string>
split_inclusive(const std::string_view str, const P& pat) noexcept
{
    return detail::owned(views::split_inclusive(str, pat));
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
[[nodiscard]] constexpr std::vector<std::string>
split_terminator(const std::string_view str, const P& pat) noexcept
{
    return detail::owned(views::split_terminator(str, pat));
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
[[nodiscard]] constexpr std::vector<std::string>
rsplit_terminator(const std::string_view str, const P& pat) noexcept
{
    return detail::owned(views::rsplit_terminator(str, pat));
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
[[nodiscard]] constexpr std::vector<std::string>
splitn(const std::string_view str, const ztd::usize n, const P& pat) noexcept
{
    return detail::owned(views::splitn(str, n, pat));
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
[[nodiscard]] constexpr std::vector<std::string>
rsplitn(const std::string_view str, const ztd::usize n, const P& pat) noexcept
{
    return detail::owned(views::rsplitn(str, n, pat));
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
[[nodiscard]] constexpr std::vector<std::string>
split_whitespace(const std::string_view str) noexcept
{
    return detail::owned(views::split_whitespace(str));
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
[[nodiscard]] constexpr std::vector<std::string>
split_ascii_whitespace(const std::string_view str) noexcept
{
    return detail::owned(views::split_ascii_whitespace(str));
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
[[nodiscard]] constexpr std::optional<std::pair<std::string, std::string>>
split_once(const std::string_view str, const P& delimiter) noexcept
{
    return detail::owned(views::split_once(str, delimiter));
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
[[nodiscard]] constexpr std::optional<std::pair<std::string, std::string>>
rsplit_once(const std::string_view str, const P& delimiter) noexcept
{
    return detail::owned(views::rsplit_once(str, delimiter));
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
[[nodiscard]] constexpr std::string
trim(const std::string_view str) noexcept
{
    return std::string(views::trim(str));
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
[[nodiscard]] constexpr std::string
trim_start(const std::string_view str) noexcept
{
    return std::string(views::trim_start(str));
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
[[nodiscard]] constexpr std::string
trim_end(const std::string_view str) noexcept
{
    return std::string(views::trim_end(str));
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
[[nodiscard]] constexpr std::string
trim_ascii(const std::string_view str) noexcept
{
    return std::string(views::trim_ascii(str));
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
[[nodiscard]] constexpr std::string
trim_ascii_start(const std::string_view str) noexcept
{
    return std::string(views::trim_ascii_start(str));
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
[[nodiscard]] constexpr std::string
trim_ascii_end(const std::string_view str) noexcept
{
    return std::string(views::trim_ascii_end(str));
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
[[nodiscard]] constexpr std::optional<std::string>
strip_prefix(const std::string_view str, const P& prefix) noexcept
{
    return detail::owned(views::strip_prefix(str, prefix));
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
[[nodiscard]] constexpr std::optional<std::string>
strip_suffix(const std::string_view str, const P& suffix) noexcept
{
    return detail::owned(views::strip_suffix(str, suffix));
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
[[nodiscard]] constexpr std::optional<std::string>
strip_circumfix(const std::string_view str, const P& prefix, const S& suffix) noexcept
{
    return detail::owned(views::strip_circumfix(str, prefix, suffix));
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
[[nodiscard]] constexpr std::string
trim_prefix(const std::string_view str, const P& prefix) noexcept
{
    return std::string(views::trim_prefix(str, prefix));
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
[[nodiscard]] constexpr std::string
trim_suffix(const std::string_view str, const P& suffix) noexcept
{
    return std::string(views::trim_suffix(str, suffix));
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
[[nodiscard]] constexpr std::string
trim_start_matches(const std::string_view str, const P& pat) noexcept
{
    return std::string(views::trim_start_matches(str, pat));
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
[[nodiscard]] constexpr std::string
trim_end_matches(const std::string_view str, const P& pat) noexcept
{
    return std::string(views::trim_end_matches(str, pat));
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
[[nodiscard]] constexpr std::string
trim_matches(const std::string_view str, const P& pat) noexcept
{
    return std::string(views::trim_matches(str, pat));
}

/**
 * @brief is_ascii
 *
 * Check for ASCII characters.
 *
 * @param[in] str The string to use
 *
 * @return True if the string is empty or all characters are ASCII, False
 * otherwise.
 */
[[nodiscard]] constexpr bool
is_ascii(const std::string_view str) noexcept
{
    return std::ranges::all_of(str, ztd::is_ascii);
}

/**
 * @brief is_char_boundary
 *
 * Check if a byte index is the first byte of a UTF-8 character, or the end of
 * the string.
 *
 * @param[in] str The string to use
 * @param[in] pos byte index to check
 *
 * @return True if pos is on a character boundary, False otherwise or if pos is
 * past the end.
 */
[[nodiscard]] constexpr bool
is_char_boundary(const std::string_view str, const ztd::usize pos) noexcept
{
    return detail::is_char_boundary(str, pos);
}

/**
 * @brief eq_ignore_ascii_case
 *
 * Compare two strings, ignoring ASCII case.
 *
 * @param[in] str The first string
 * @param[in] other The second string
 *
 * @return True if the strings are equal ignoring case.
 */
[[nodiscard]] constexpr bool
eq_ignore_ascii_case(const std::string_view str, const std::string_view other) noexcept
{
    return std::ranges::equal(str, other, {}, ztd::to_ascii_lowercase, ztd::to_ascii_lowercase);
}

/**
 * @brief eq_ignore_case_unnormalized
 *
 * Compare two strings, ignoring ASCII case. Unicode case folding is not
 * implemented.
 *
 * @param[in] str The first string
 * @param[in] other The second string
 *
 * @return True if the strings are equal ignoring case.
 */
[[nodiscard]] constexpr bool
eq_ignore_case_unnormalized(const std::string_view str, const std::string_view other) noexcept
{
    return eq_ignore_ascii_case(str, other);
}

/**
 * @brief make_ascii_uppercase
 *
 * Convert ASCII characters to uppercase, in place.
 *
 * @param[in,out] str The characters to modify
 */
constexpr void
make_ascii_uppercase(std::span<char> str) noexcept
{
    std::ranges::transform(str, str.begin(), ztd::to_ascii_uppercase);
}

/**
 * @brief make_ascii_lowercase
 *
 * Convert ASCII characters to lowercase, in place.
 *
 * @param[in,out] str The characters to modify
 */
constexpr void
make_ascii_lowercase(std::span<char> str) noexcept
{
    std::ranges::transform(str, str.begin(), ztd::to_ascii_lowercase);
}

/**
 * @brief to_ascii_uppercase
 *
 * Convert to uppercase. Only ASCII characters are converted.
 *
 * @param[in] str The string to use
 *
 * @return A copy of the string in uppercase.
 */
[[nodiscard]] constexpr std::string
to_ascii_uppercase(const std::string_view str) noexcept
{
    std::string result(str);
    make_ascii_uppercase(result);
    return result;
}

/**
 * @brief to_ascii_lowercase
 *
 * Convert to lowercase. Only ASCII characters are converted.
 *
 * @param[in] str The string to use
 *
 * @return A copy of the string in lowercase.
 */
[[nodiscard]] constexpr std::string
to_ascii_lowercase(const std::string_view str) noexcept
{
    std::string result(str);
    make_ascii_lowercase(result);
    return result;
}

/**
 * @brief to_lowercase
 *
 * Convert to lowercase. Only ASCII characters are converted.
 *
 * @param[in] str The string to use
 *
 * @return A copy of the string in lowercase.
 */
[[nodiscard]] constexpr std::string
to_lowercase(const std::string_view str) noexcept
{
    return to_ascii_lowercase(str);
}

/**
 * @brief to_uppercase
 *
 * Convert to uppercase. Only ASCII characters are converted.
 *
 * @param[in] str The string to use
 *
 * @return A copy of the string in uppercase.
 */
[[nodiscard]] constexpr std::string
to_uppercase(const std::string_view str) noexcept
{
    return to_ascii_uppercase(str);
}

/**
 * @brief word_to_titlecase
 *
 * Titlecase each word, a word being a run of ASCII letters.
 *
 * @param[in] str The string to use
 *
 * @return A copy of the string where words start uppercase and the remaining
 * characters are lowercase.
 */
[[nodiscard]] constexpr std::string
word_to_titlecase(const std::string_view str) noexcept
{
    std::string result(str);
    bool inside_word = false;
    for (char& c : result)
    {
        c = inside_word ? ztd::to_ascii_lowercase(c) : ztd::to_ascii_uppercase(c);
        inside_word = ztd::is_ascii_alphabetic(c);
    }
    return result;
}

/**
 * @brief replacen
 *
 * Replace the first count occurrences of pat. An empty pattern matches at every
 * character boundary.
 *
 * @param[in] str The string to do replacements in
 * @param[in] pat The char, string, char set or predicate to be replaced
 * @param[in] to The string to do the replacing
 * @param[in] count The max number of replacements to do
 *
 * @return A copy of the string with the replacements made.
 */
template<detail::match_pattern P>
[[nodiscard]] constexpr std::string
replacen(std::string_view str, const P& pat, const std::string_view to,
         const ztd::usize count) noexcept
{
    const bool empty = detail::is_empty_pattern(pat);

    std::string result;
    result.reserve(str.size());
    for (auto left = count.data(); left != 0; --left)
    {
        if (empty)
        {
            result.append(to);
            if (str.empty())
            {
                break;
            }
            const auto len = detail::decode_utf8(str).size;
            result.append(str.substr(0, len));
            str.remove_prefix(len);
        }
        else
        {
            const auto found = detail::find_match(str, pat);
            if (found.pos == std::string_view::npos)
            {
                break;
            }
            result.append(str.substr(0, found.pos)).append(to);
            str.remove_prefix(found.pos + found.size);
        }
    }
    result.append(str);
    return result;
}

/**
 * @brief replace
 *
 * Replace all occurrences of pat. An empty pattern matches at every
 * character boundary.
 *
 * @param[in] str The string to do replacements in
 * @param[in] pat The char, string, char set or predicate to be replaced
 * @param[in] to The string to do the replacing
 *
 * @return A copy of the string with the replacements made.
 */
template<detail::match_pattern P>
[[nodiscard]] constexpr std::string
replace(const std::string_view str, const P& pat, const std::string_view to) noexcept
{
    return replacen(str, pat, to, std::string_view::npos);
}

/**
 * @brief repeat
 *
 * Repeat the string. Throws std::length_error if the result would be too
 * large.
 *
 * @param[in] str The string to use
 * @param[in] n Number of repetitions
 *
 * @return A new string containing str repeated n times.
 */
[[nodiscard]] constexpr std::string
repeat(const std::string_view str, const ztd::usize n)
{
    std::string result;
    if (str.empty())
    {
        return result;
    }
    if (n > result.max_size() / str.size())
    {
        throw std::length_error("repeat: capacity overflow");
    }
    result.reserve(str.size() * n.data());
    for (auto _ : std::views::iota(0uz, n.data()))
    {
        result.append(str);
    }
    return result;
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
[[nodiscard]] constexpr std::vector<std::string>
lines(const std::string_view str) noexcept
{
    return detail::owned(views::lines(str));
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
[[nodiscard]] constexpr std::vector<std::pair<ztd::usize, std::string>>
match_indices(const std::string_view str, const P& pat) noexcept
{
    const auto found = views::match_indices(str, pat);
    return {found.begin(), found.end()};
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
[[nodiscard]] constexpr std::vector<std::pair<ztd::usize, std::string>>
rmatch_indices(const std::string_view str, const P& pat) noexcept
{
    const auto found = views::rmatch_indices(str, pat);
    return {found.begin(), found.end()};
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
[[nodiscard]] constexpr std::vector<std::string>
matches(const std::string_view str, const P& pat) noexcept
{
    return detail::owned(views::matches(str, pat));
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
[[nodiscard]] constexpr std::vector<std::string>
rmatches(const std::string_view str, const P& pat) noexcept
{
    return detail::owned(views::rmatches(str, pat));
}
} // namespace ztd::rust
