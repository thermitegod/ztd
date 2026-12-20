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
#include <concepts>
#include <functional>
#include <ranges>
#include <string_view>
#include <type_traits>

#include <cstddef>

namespace ztd::detail
{
template<typename P>
concept string_pattern =
    std::same_as<std::remove_cvref_t<P>, char> || std::convertible_to<P, std::string_view>;

template<typename P>
concept char_set = !string_pattern<P> && std::ranges::input_range<const P&> &&
                   std::same_as<std::ranges::range_value_t<const P&>, char>;

template<typename P>
concept char_predicate = !string_pattern<P> && std::predicate<const P&, char>;

template<typename P>
concept match_pattern = string_pattern<P> || char_set<P> || char_predicate<P>;

template<string_pattern P>
[[nodiscard]] constexpr auto
as_pattern(const P& pattern) noexcept
{
    if constexpr (std::same_as<std::remove_cvref_t<P>, char>)
    {
        return pattern;
    }
    else
    {
        return std::string_view{pattern};
    }
}

template<string_pattern P>
[[nodiscard]] constexpr std::size_t
pattern_size(const P& pattern) noexcept
{
    if constexpr (std::same_as<std::remove_cvref_t<P>, char>)
    {
        return 1;
    }
    else
    {
        return std::string_view{pattern}.size();
    }
}

template<match_pattern P>
    requires(!string_pattern<P>)
[[nodiscard]] constexpr bool
matches_char(const P& pattern, const char c) noexcept
{
    if constexpr (char_set<P>)
    {
        return std::ranges::find(pattern, c) != std::ranges::end(pattern);
    }
    else
    {
        return std::invoke(pattern, c);
    }
}
} // namespace ztd::detail
