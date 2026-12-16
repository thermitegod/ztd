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
#include <expected>
#include <new>
#include <stdexcept>
#include <string>
#include <string_view>
#include <system_error>
#include <vector>

#include <cerrno>
#include <cstddef>
#include <cstdint>

#include <unistd.h>

namespace ztd::detail
{
template<typename Entry> struct nss_entry
{
    Entry entry{};
    std::vector<char> buffer;
};

[[nodiscard]] inline std::string_view
nss_view(const char* str) noexcept
{
    return str == nullptr ? std::string_view{} : std::string_view{str};
}

template<typename Entry>
[[nodiscard]] std::expected<nss_entry<Entry>, std::error_code>
nss_lookup(const std::int32_t sysconf_name, auto&& callback) noexcept
{
    constexpr std::size_t max_buffer_size = 10uz * 1024uz * 1024uz;

    const auto hint = sysconf(sysconf_name);

    try
    {
        nss_entry<Entry> result;
        result.buffer.resize(hint > 0 ? static_cast<std::size_t>(hint) : 1024uz);

        for (;;)
        {
            Entry* found = nullptr;
            const std::int32_t ret =
                callback(&result.entry, result.buffer.data(), result.buffer.size(), &found);

            if (ret == EINTR)
            {
                continue;
            }

            if (ret == ERANGE)
            {
                if (result.buffer.size() >= max_buffer_size)
                {
                    return std::unexpected(std::make_error_code(std::errc::result_out_of_range));
                }
                result.buffer.resize(std::min(result.buffer.size() * 2uz, max_buffer_size));
                continue;
            }

            if (ret != 0)
            {
                return std::unexpected(std::error_code(ret, std::generic_category()));
            }

            if (found == nullptr)
            {
                return std::unexpected(std::make_error_code(std::errc::no_such_file_or_directory));
            }

            return result;
        }
    }
    catch (const std::bad_alloc&)
    {
        return std::unexpected(std::make_error_code(std::errc::not_enough_memory));
    }
    catch (const std::length_error&)
    {
        return std::unexpected(std::make_error_code(std::errc::value_too_large));
    }
}

template<typename Entry>
[[nodiscard]] std::expected<nss_entry<Entry>, std::error_code>
nss_lookup_name(const std::int32_t sysconf_name, const std::string_view name,
                auto&& callback) noexcept
{
    if (name.empty() || name.contains('\0'))
    {
        return std::unexpected(std::make_error_code(std::errc::invalid_argument));
    }

    try
    {
        const std::string name_copy(name);
        return nss_lookup<Entry>(
            sysconf_name,
            [&](Entry* entry, char* buffer, std::size_t size, Entry** found)
            { return callback(name_copy.c_str(), entry, buffer, size, found); });
    }
    catch (const std::bad_alloc&)
    {
        return std::unexpected(std::make_error_code(std::errc::not_enough_memory));
    }
    catch (const std::length_error&)
    {
        return std::unexpected(std::make_error_code(std::errc::value_too_large));
    }
}
} // namespace ztd::detail
