/**
 * Copyright (C) 2024 Brandon Zorn <brandonzorn@cock.li>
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

#include <expected>
#include <string_view>
#include <system_error>
#include <utility>
#include <vector>

#include <sys/types.h>

#include <grp.h>
#include <unistd.h>

#include "nss.hxx"

namespace ztd
{
class group final
{
  public:
    group() = delete;
    group(const group&) = delete;
    group& operator=(const group&) = delete;
    group(group&&) noexcept = default;
    group& operator=(group&&) noexcept = default;
    ~group() = default;

    [[nodiscard]] static std::expected<group, std::error_code>
    create(const gid_t gid) noexcept
    {
        return detail::nss_lookup<struct ::group>(
                   _SC_GETGR_R_SIZE_MAX,
                   [gid](struct ::group* entry,
                         char* buffer,
                         std::size_t size,
                         struct ::group** found)
                   { return getgrgid_r(gid, entry, buffer, size, found); })
            .transform([](auto&& data) { return group(std::forward<decltype(data)>(data)); });
    }

    [[nodiscard]] static std::expected<group, std::error_code>
    create(const std::string_view name) noexcept
    {
        return detail::nss_lookup_name<struct ::group>(
                   _SC_GETGR_R_SIZE_MAX,
                   name,
                   [](const char* name_c,
                      struct ::group* entry,
                      char* buffer,
                      std::size_t size,
                      struct ::group** found)
                   { return getgrnam_r(name_c, entry, buffer, size, found); })
            .transform([](auto&& data) { return group(std::forward<decltype(data)>(data)); });
    }

    /**
     * group name
     */
    [[nodiscard]] std::string_view
    name() const noexcept
    {
        return detail::nss_view(data_.entry.gr_name);
    }

    /**
     * group password
     */
    [[nodiscard]] std::string_view
    password() const noexcept
    {
        return detail::nss_view(data_.entry.gr_passwd);
    }

    /**
     * group ID
     */
    [[nodiscard]] gid_t
    gid() const noexcept
    {
        return data_.entry.gr_gid;
    }

    /**
     * group members
     */
    [[nodiscard]] std::vector<std::string_view>
    members() const noexcept
    {
        std::vector<std::string_view> members;

        if (data_.entry.gr_mem == nullptr)
        {
            return members;
        }

        for (char** member = data_.entry.gr_mem; *member != nullptr; ++member)
        {
            members.emplace_back(*member);
        }
        return members;
    }

  private:
    explicit group(detail::nss_entry<struct ::group>&& data) noexcept : data_(std::move(data)) {}

    detail::nss_entry<struct ::group> data_;
};
} // namespace ztd
