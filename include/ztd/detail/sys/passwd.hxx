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
#include <filesystem>
#include <string_view>
#include <system_error>
#include <utility>

#include <sys/types.h>

#include <pwd.h>
#include <unistd.h>

#include "nss.hxx"

namespace ztd
{
class passwd final
{
  public:
    passwd() = delete;
    passwd(const passwd&) = delete;
    passwd& operator=(const passwd&) = delete;
    passwd(passwd&&) noexcept = default;
    passwd& operator=(passwd&&) noexcept = default;
    ~passwd() = default;

    [[nodiscard]] static std::expected<passwd, std::error_code>
    create(const uid_t uid) noexcept
    {
        return detail::nss_lookup<struct ::passwd>(
                   _SC_GETPW_R_SIZE_MAX,
                   [uid](struct ::passwd* entry,
                         char* buffer,
                         std::size_t size,
                         struct ::passwd** found)
                   { return getpwuid_r(uid, entry, buffer, size, found); })
            .transform([](auto&& data) { return passwd(std::forward<decltype(data)>(data)); });
    }

    [[nodiscard]] static std::expected<passwd, std::error_code>
    create(const std::string_view name) noexcept
    {
        return detail::nss_lookup_name<struct ::passwd>(
                   _SC_GETPW_R_SIZE_MAX,
                   name,
                   [](const char* name_c,
                      struct ::passwd* entry,
                      char* buffer,
                      std::size_t size,
                      struct ::passwd** found)
                   { return getpwnam_r(name_c, entry, buffer, size, found); })
            .transform([](auto&& data) { return passwd(std::forward<decltype(data)>(data)); });
    }

    /**
     * username
     */
    [[nodiscard]] std::string_view
    name() const noexcept
    {
        return detail::nss_view(data_.entry.pw_name);
    }

    /**
     * user password
     */
    [[nodiscard]] std::string_view
    password() const noexcept
    {
        return detail::nss_view(data_.entry.pw_passwd);
    }

    /**
     * user ID
     */
    [[nodiscard]] uid_t
    uid() const noexcept
    {
        return data_.entry.pw_uid;
    }

    /**
     * group ID
     */
    [[nodiscard]] gid_t
    gid() const noexcept
    {
        return data_.entry.pw_gid;
    }

    /**
     * user information
     */
    [[nodiscard]] std::string_view
    gecos() const noexcept
    {
        return detail::nss_view(data_.entry.pw_gecos);
    }

    /**
     * home directory
     */
    [[nodiscard]] std::filesystem::path
    home() const noexcept
    {
        return detail::nss_view(data_.entry.pw_dir);
    }

    /**
     * shell program
     */
    [[nodiscard]] std::string_view
    shell() const noexcept
    {
        return detail::nss_view(data_.entry.pw_shell);
    }

  private:
    explicit passwd(detail::nss_entry<struct ::passwd>&& data) noexcept : data_(std::move(data)) {}

    detail::nss_entry<struct ::passwd> data_;
};
} // namespace ztd
