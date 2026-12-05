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
#include <expected>
#include <string>
#include <string_view>
#include <system_error>
#include <thread>

#include <cstddef>

#include <pthread.h>

namespace ztd::thread
{
inline constexpr std::size_t max_name_length = 16;

[[nodiscard]] inline std::expected<std::string, std::error_code>
get_name() noexcept
{
    std::array<char, max_name_length> buffer{};
    const auto ret = pthread_getname_np(pthread_self(), buffer.data(), buffer.size());
    if (ret != 0)
    {
        return std::unexpected(std::error_code(ret, std::generic_category()));
    }
    return std::string(buffer.data());
}

inline std::error_code
set_name(std::thread::native_handle_type handle, std::string_view name) noexcept
{
    if (name.size() >= max_name_length)
    {
        return std::make_error_code(std::errc::invalid_argument);
    }

    std::array<char, max_name_length> buffer{};
    std::ranges::copy(name, buffer.begin());

    const auto ret = pthread_setname_np(handle, buffer.data());
    return {ret, std::generic_category()};
}

inline std::error_code
set_name(std::string_view name) noexcept
{
    return set_name(pthread_self(), name);
}
} // namespace ztd::thread
