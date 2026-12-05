/**
 * Copyright (C) 2025 Brandon Zorn <brandonzorn@cock.li>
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

#include <concepts>
#include <format>
#include <print>
#include <source_location>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>

#include <cstdlib>

#include <unistd.h>

#include "thread.hxx"

namespace ztd
{
namespace detail
{
template<typename T>
concept condition = std::constructible_from<bool, const T&>;

template<typename... Args> struct format_with_location
{
    std::format_string<Args...> fmt;
    std::source_location loc;

    template<typename S>
        requires std::convertible_to<const S&, std::format_string<Args...>>
    consteval format_with_location(
        const S& s, std::source_location l = std::source_location::current()) noexcept
        : fmt(s), loc(l)
    {
    }
};

[[nodiscard]] inline std::string
panic_thread_name() noexcept
{
    if (auto name = ztd::thread::get_name(); name && !name->empty())
    {
        return std::move(*name);
    }
    return "<unnamed>";
}

[[noreturn, gnu::cold, gnu::noinline]] inline void
panic(const std::source_location& loc, std::string_view fmt = {},
      std::format_args args = std::make_format_args()) noexcept
{
    const std::string text = std::vformat(fmt, args);
    const std::string name = panic_thread_name();
    std::println(stderr,
                 "thread '{}' panicked at {}:{}:{}:\n{}",
                 name,
                 loc.file_name(),
                 loc.line(),
                 loc.column(),
                 text);

    // TODO stacktrace printing support
    // TODO the feature flags __cpp_lib_debugging, __cpp_lib_stacktrace
    // are set but gcc 16 still has to link with -lstdc++exp
    // std::breakpoint_if_debugging();

    std::abort();
}
} // namespace detail

/**
 * @brief abort program execution.
 */
[[noreturn]] constexpr void
panic(std::source_location loc = std::source_location::current()) noexcept
{
    detail::panic(loc);
}

/**
 * @brief print panic message and abort program execution.
 */
template<typename... Args>
[[noreturn]] constexpr void
panic(detail::format_with_location<std::type_identity_t<Args>...> f, Args&&... args) noexcept
{
    detail::panic(f.loc, f.fmt.get(), std::make_format_args(args...));
}

/**
 * @brief if condition is met, abort program execution.
 */
template<detail::condition C>
constexpr void
panic_if(const C& cond, std::source_location loc = std::source_location::current()) noexcept
{
    if (cond) [[unlikely]]
    {
        detail::panic(loc);
    }
}

/**
 * @brief if condition is met, print panic message and abort program execution.
 */
template<detail::condition C, typename... Args>
constexpr void
panic_if(const C& cond, detail::format_with_location<std::type_identity_t<Args>...> f,
         Args&&... args) noexcept
{
    if (cond) [[unlikely]]
    {
        detail::panic(f.loc, f.fmt.get(), std::make_format_args(args...));
    }
}
} // namespace ztd
