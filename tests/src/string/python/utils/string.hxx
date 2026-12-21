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

#include <string>
#include <string_view>
#include <vector>

#include "ztd/detail/string/python.hxx"

namespace test::python
{
#define UTILS_FORWARD(ns, name)                                                                    \
    static constexpr auto name(auto... args)                                                       \
    {                                                                                              \
        return ns::name(args...);                                                                  \
    }

#define UTILS_API(type, ns)                                                                        \
    struct type                                                                                    \
    {                                                                                              \
        UTILS_FORWARD(ns, split)                                                                   \
        UTILS_FORWARD(ns, rsplit)                                                                  \
        UTILS_FORWARD(ns, splitlines)                                                              \
        UTILS_FORWARD(ns, partition)                                                               \
        UTILS_FORWARD(ns, rpartition)                                                              \
        UTILS_FORWARD(ns, lstrip)                                                                  \
        UTILS_FORWARD(ns, rstrip)                                                                  \
        UTILS_FORWARD(ns, strip)                                                                   \
        UTILS_FORWARD(ns, remove_prefix)                                                           \
        UTILS_FORWARD(ns, remove_suffix)                                                           \
    };

UTILS_API(owning, ::ztd::python)
UTILS_API(viewing, ::ztd::python::views)

#undef UTILS_API
#undef UTILS_FORWARD

using pair = std::pair<std::string_view, std::string_view>;
using parts = std::vector<std::string_view>;

[[nodiscard]] inline std::string
with_sep(std::string_view str, std::string_view sep) noexcept
{
    std::string result;
    for (const char c : str)
    {
        if (c == ',')
        {
            result += sep;
        }
        else
        {
            result += c;
        }
    }
    return result;
}

[[nodiscard]] inline std::vector<std::string>
with_sep(const std::vector<std::string_view>& values, std::string_view sep) noexcept
{
    std::vector<std::string> result;
    for (const auto part : values)
    {
        result.push_back(with_sep(part, sep));
    }
    return result;
}
} // namespace test::python
