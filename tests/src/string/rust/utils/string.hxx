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

#include <optional>
#include <string>
#include <string_view>
#include <utility>

#include "ztd/detail/string/rust.hxx"

namespace test::rust
{
#define UTILS_FORWARD(ns, name)                                                                    \
    static constexpr auto name(const auto&... args)                                                \
    {                                                                                              \
        return ns::name(args...);                                                                  \
    }

#define UTILS_API(type, ns)                                                                        \
    struct type                                                                                    \
    {                                                                                              \
        UTILS_FORWARD(ns, split_at)                                                                \
        UTILS_FORWARD(ns, split_at_checked)                                                        \
        UTILS_FORWARD(ns, split)                                                                   \
        UTILS_FORWARD(ns, rsplit)                                                                  \
        UTILS_FORWARD(ns, split_inclusive)                                                         \
        UTILS_FORWARD(ns, split_terminator)                                                        \
        UTILS_FORWARD(ns, rsplit_terminator)                                                       \
        UTILS_FORWARD(ns, splitn)                                                                  \
        UTILS_FORWARD(ns, rsplitn)                                                                 \
        UTILS_FORWARD(ns, split_once)                                                              \
        UTILS_FORWARD(ns, rsplit_once)                                                             \
        UTILS_FORWARD(ns, split_whitespace)                                                        \
        UTILS_FORWARD(ns, split_ascii_whitespace)                                                  \
        UTILS_FORWARD(ns, trim)                                                                    \
        UTILS_FORWARD(ns, trim_start)                                                              \
        UTILS_FORWARD(ns, trim_end)                                                                \
        UTILS_FORWARD(ns, trim_ascii)                                                              \
        UTILS_FORWARD(ns, trim_ascii_start)                                                        \
        UTILS_FORWARD(ns, trim_ascii_end)                                                          \
        UTILS_FORWARD(ns, strip_prefix)                                                            \
        UTILS_FORWARD(ns, strip_suffix)                                                            \
        UTILS_FORWARD(ns, strip_circumfix)                                                         \
        UTILS_FORWARD(ns, trim_prefix)                                                             \
        UTILS_FORWARD(ns, trim_suffix)                                                             \
        UTILS_FORWARD(ns, trim_matches)                                                            \
        UTILS_FORWARD(ns, trim_start_matches)                                                      \
        UTILS_FORWARD(ns, trim_end_matches)                                                        \
    };

UTILS_API(owning, ::ztd::rust)
UTILS_API(viewing, ::ztd::rust::views)

#undef UTILS_API
#undef UTILS_FORWARD

using pair = std::pair<std::string_view, std::string_view>;
using parts = std::vector<std::string_view>;

inline constexpr auto separators = std::array{',', ';'};
inline constexpr auto non_alpha = [](const char c) noexcept
{ return !ztd::is_ascii_alphabetic(c); };

[[nodiscard]] inline std::optional<pair>
view(const auto& result) noexcept
{
    if (!result)
    {
        return std::nullopt;
    }
    return pair{result->first, result->second};
}
} // namespace test::rust
