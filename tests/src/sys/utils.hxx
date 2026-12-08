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

#include <chrono>
#include <filesystem>
#include <fstream>
#include <optional>
#include <string>
#include <system_error>

#include <cstdint>
#include <ctime>

#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/un.h>

#include <fcntl.h>
#include <unistd.h>

#include <catch2/catch_test_macros.hpp>

namespace test
{
[[nodiscard]] inline std::chrono::system_clock::time_point
to_time_point(const timespec& ts) noexcept
{
    return std::chrono::system_clock::time_point{duration_cast<std::chrono::system_clock::duration>(
        std::chrono::seconds{ts.tv_sec} + std::chrono::nanoseconds{ts.tv_nsec})};
}

class temp_dir final
{
  public:
    temp_dir()
    {
        auto pattern = (std::filesystem::temp_directory_path() / "ztd-test-XXXXXX").string();
        REQUIRE(::mkdtemp(pattern.data()) != nullptr);
        path_ = pattern;
    }

    temp_dir(const temp_dir&) = delete;
    temp_dir& operator=(const temp_dir&) = delete;

    ~temp_dir()
    {
        std::error_code ec;
        std::filesystem::remove_all(path_, ec);
    }

    [[nodiscard]] const std::filesystem::path&
    path() const noexcept
    {
        return path_;
    }

  private:
    std::filesystem::path path_;
};

class cwd_guard final
{
  public:
    explicit cwd_guard(const std::filesystem::path& dir) : old_(std::filesystem::current_path())
    {
        std::filesystem::current_path(dir);
    }

    cwd_guard(const cwd_guard&) = delete;
    cwd_guard& operator=(const cwd_guard&) = delete;

    ~cwd_guard()
    {
        std::error_code ec;
        std::filesystem::current_path(old_, ec);
    }

  private:
    std::filesystem::path old_;
};

class fixture final
{
  public:
    static constexpr std::uintmax_t file_size = 102400;

    fixture()
    {
        const auto& root = dir_.path();

        {
            std::ofstream out(root / "file", std::ios::binary);
            out << std::string(file_size, 'x');
        }
        std::filesystem::create_hard_link(root / "file", root / "hardlink");
        std::filesystem::create_symlink("file", root / "file_link");
        std::filesystem::create_directory(root / "dir");
        std::filesystem::create_directory_symlink("dir", root / "dir_link");
        std::filesystem::create_symlink("missing", root / "broken");
        std::filesystem::create_symlink("loop", root / "loop");

        REQUIRE(::mkfifo((root / "fifo").c_str(), 0600) == 0);

        socket_ = ::socket(AF_UNIX, SOCK_STREAM, 0);
        REQUIRE(socket_ >= 0);
        sockaddr_un addr{};
        addr.sun_family = AF_UNIX;
        const auto socket_path = (root / "socket").string();
        REQUIRE(socket_path.size() < sizeof(addr.sun_path));
        socket_path.copy(addr.sun_path, socket_path.size());
        REQUIRE(::bind(socket_, reinterpret_cast<const sockaddr*>(&addr), sizeof(addr)) == 0);
    }

    fixture(const fixture&) = delete;
    fixture& operator=(const fixture&) = delete;

    ~fixture()
    {
        if (socket_ >= 0)
        {
            ::close(socket_);
        }
    }

    [[nodiscard]] const std::filesystem::path&
    path() const noexcept
    {
        return dir_.path();
    }

    [[nodiscard]] std::filesystem::path
    operator/(const std::filesystem::path& name) const
    {
        return dir_.path() / name;
    }

  private:
    temp_dir dir_;
    std::int32_t socket_ = -1;
};

[[nodiscard]] inline std::optional<std::filesystem::path>
find_block_device() noexcept
{
    std::error_code ec;
    for (const auto& entry : std::filesystem::directory_iterator("/dev", ec))
    {
        if (entry.is_block_file(ec))
        {
            return entry.path();
        }
    }
    return std::nullopt;
}
} // namespace test
