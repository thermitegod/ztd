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

#include <filesystem>
#include <system_error>

#include "utils.hxx"

#include "ztd/detail/sys/statvfs.hxx"

#include <catch2/catch_test_macros.hpp>
#include <catch2/generators/catch_generators.hpp>

namespace test
{
static void
check_matches(const ztd::statvfs& result, const std::filesystem::path& path) noexcept
{
    struct ::statvfs expected{};
    REQUIRE(::statvfs(path.c_str(), &expected) == 0);

    CHECK(result.bsize() == expected.f_bsize);
    CHECK(result.frsize() == expected.f_frsize);
    CHECK(result.blocks() == expected.f_blocks);
    CHECK(result.files() == expected.f_files);
    CHECK(result.fsid() == expected.f_fsid);
    CHECK(result.flag() == expected.f_flag);
    CHECK(result.namemax() == expected.f_namemax);
    CHECK(result.type() == expected.f_type);

    CHECK(result.bfree() <= result.blocks());
    CHECK(result.bavail() <= result.bfree());
    CHECK(result.ffree() <= result.files());
    CHECK(result.favail() <= result.ffree());
}
} // namespace test

TEST_CASE("statvfs", "[statvfs]")
{
    const auto path = GENERATE(as<std::filesystem::path>{}, "/", "/tmp", "/dev", "/proc");
    CAPTURE(path);

    const auto result = ztd::statvfs::create(path);
    REQUIRE(result.has_value());
    test::check_matches(*result, path);
}

TEST_CASE("statvfs current path", "[statvfs]")
{
    const auto result = ztd::statvfs::create(std::filesystem::current_path());
    REQUIRE(result.has_value());
    test::check_matches(*result, std::filesystem::current_path());
}

TEST_CASE("statvfs relative path", "[statvfs]")
{
    const test::fixture fixture;
    const test::cwd_guard guard(fixture.path());

    const auto result = ztd::statvfs::create(".");
    REQUIRE(result.has_value());
    test::check_matches(*result, fixture.path());

    CHECK(ztd::statvfs::create("file").has_value());
}

TEST_CASE("statvfs sizes", "[statvfs]")
{
    const auto result = ztd::statvfs::create("/");
    REQUIRE(result.has_value());

    CHECK(result->bsize() > 0);
    CHECK(result->frsize() > 0);
    CHECK(result->namemax() >= 14);
}

TEST_CASE("statvfs errors", "[statvfs]")
{
    const auto [path, error] = GENERATE(table<std::filesystem::path, std::errc>({
        {"/nonexistent/path/", std::errc::no_such_file_or_directory},
        {"", std::errc::no_such_file_or_directory},
        {std::string(5000, 'a'), std::errc::filename_too_long},
    }));
    CAPTURE(path.string().substr(0, 20));

    const auto result = ztd::statvfs::create(path);
    REQUIRE_FALSE(result.has_value());
    CHECK(result.error() == error);
}

TEST_CASE("statvfs loop", "[statvfs]")
{
    const test::fixture fixture;

    const auto result = ztd::statvfs::create(fixture / "loop");
    REQUIRE_FALSE(result.has_value());
    CHECK(result.error() == std::errc::too_many_symbolic_link_levels);
}
