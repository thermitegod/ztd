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

#include <chrono>
#include <filesystem>
#include <string>
#include <string_view>
#include <system_error>

#include <cstdint>

#include <sys/stat.h>
#include <sys/sysmacros.h>

#include <fcntl.h>
#include <unistd.h>

#include "utils.hxx"

#include "ztd/detail/sys/stat.hxx"

#include <catch2/catch_template_test_macros.hpp>
#include <catch2/generators/catch_generators.hpp>

namespace test
{
template<typename T, bool Follows, auto... Mode> struct stat_api final
{
    static constexpr bool follows = Follows;
    [[nodiscard]] static auto
    create(const auto& target) noexcept
    {
        return T::create(target, Mode...);
    }
};

using stat_apis =
    std::tuple<stat_api<ztd::stat, true>, stat_api<ztd::lstat, false>, stat_api<ztd::statx, true>,
               stat_api<ztd::statx, false, ztd::symlink_mode::no_follow>>;

enum class kind : std::uint8_t
{
    regular,
    directory,
    symlink,
    socket,
    fifo,
    block,
    character,
};

static void
check_kind(const ztd::statx& s, const kind expected) noexcept
{
    CHECK(s.is_regular_file() == (expected == kind::regular));
    CHECK(s.is_directory() == (expected == kind::directory));
    CHECK(s.is_symlink() == (expected == kind::symlink));
    CHECK(s.is_socket() == (expected == kind::socket));
    CHECK(s.is_fifo() == (expected == kind::fifo));
    CHECK(s.is_block_file() == (expected == kind::block));
    CHECK(s.is_character_file() == (expected == kind::character));

    const bool other =
        expected != kind::regular && expected != kind::directory && expected != kind::symlink;
    CHECK(s.is_other() == other);
}

static void
check_matches_libc(const ztd::statx& s, const std::filesystem::path& path,
                   const bool follows) noexcept
{
    struct ::stat expected{};
    REQUIRE((follows ? ::stat(path.c_str(), &expected) : ::lstat(path.c_str(), &expected)) == 0);

    CHECK(s.dev() == expected.st_dev);
    CHECK(s.dev_major() == major(expected.st_dev));
    CHECK(s.dev_minor() == minor(expected.st_dev));
    CHECK(s.ino() == expected.st_ino);
    CHECK(s.mode() == expected.st_mode);
    CHECK(s.nlink() == expected.st_nlink);
    CHECK(s.uid() == expected.st_uid);
    CHECK(s.gid() == expected.st_gid);
    CHECK(s.rdev() == expected.st_rdev);
    CHECK(s.rdev_major() == major(expected.st_rdev));
    CHECK(s.rdev_minor() == minor(expected.st_rdev));
    CHECK(s.size() == static_cast<std::uint64_t>(expected.st_size));
    CHECK(s.blksize() == static_cast<std::uint64_t>(expected.st_blksize));
    CHECK(s.blocks() == static_cast<std::uint64_t>(expected.st_blocks));
    CHECK(s.size_on_disk() == static_cast<std::uint64_t>(expected.st_blocks) * 512);
    CHECK(s.atime() == test::to_time_point(expected.st_atim));
    CHECK(s.mtime() == test::to_time_point(expected.st_mtim));
    CHECK(s.ctime() == test::to_time_point(expected.st_ctim));
}
} // namespace test

using namespace std::chrono_literals;

TEMPLATE_LIST_TEST_CASE("stat file types", "[stat]", test::stat_apis)
{
    const test::fixture fixture;

    const auto [name, followed, not_followed] =
        GENERATE(table<std::string_view, test::kind, test::kind>({
            {"file", test::kind::regular, test::kind::regular},
            {"hardlink", test::kind::regular, test::kind::regular},
            {"file_link", test::kind::regular, test::kind::symlink},
            {"dir", test::kind::directory, test::kind::directory},
            {"dir_link", test::kind::directory, test::kind::symlink},
            {"fifo", test::kind::fifo, test::kind::fifo},
            {"socket", test::kind::socket, test::kind::socket},
            {"/dev/null", test::kind::character, test::kind::character},
            {"/dev/zero", test::kind::character, test::kind::character},
            {"/", test::kind::directory, test::kind::directory},
        }));
    CAPTURE(name);

    const auto path = fixture / name;
    const auto result = TestType::create(path);
    REQUIRE(result.has_value());

    test::check_kind(*result, TestType::follows ? followed : not_followed);
    test::check_matches_libc(*result, path, TestType::follows);
}

TEMPLATE_LIST_TEST_CASE("stat block device", "[stat]", test::stat_apis)
{
    const auto device = test::find_block_device();
    if (!device)
    {
        SKIP("no block device in /dev");
    }
    CAPTURE(*device);

    const auto result = TestType::create(*device);
    REQUIRE(result.has_value());

    test::check_kind(*result, test::kind::block);
    CHECK(result->size() == 0);
    test::check_matches_libc(*result, *device, TestType::follows);
}

TEMPLATE_LIST_TEST_CASE("stat symlinks", "[stat]", test::stat_apis)
{
    const test::fixture fixture;

    SECTION("dangling")
    {
        const auto result = TestType::create(fixture / "broken");
        if (TestType::follows)
        {
            REQUIRE_FALSE(result.has_value());
            CHECK(result.error() == std::errc::no_such_file_or_directory);
        }
        else
        {
            REQUIRE(result.has_value());
            CHECK(result->is_symlink());
        }
    }

    SECTION("loop")
    {
        const auto result = TestType::create(fixture / "loop");
        if (TestType::follows)
        {
            REQUIRE_FALSE(result.has_value());
            CHECK(result.error() == std::errc::too_many_symbolic_link_levels);
        }
        else
        {
            REQUIRE(result.has_value());
            CHECK(result->is_symlink());
        }
    }

    SECTION("link size is the target length")
    {
        const auto result = TestType::create(fixture / "file_link");
        REQUIRE(result.has_value());
        CHECK(result->size() ==
              (TestType::follows ? fixture.file_size : std::string_view{"file"}.size()));
    }
}

TEMPLATE_LIST_TEST_CASE("stat errors", "[stat]", test::stat_apis)
{
    const test::fixture fixture;

    const auto [name, error] = GENERATE(table<std::string_view, std::errc>({
        {"does_not_exist", std::errc::no_such_file_or_directory},
        {"file/child", std::errc::not_a_directory},
        {"does_not_exist/child", std::errc::no_such_file_or_directory},
        {"", std::errc::no_such_file_or_directory},
    }));
    CAPTURE(name);

    const auto path = name.empty() ? std::filesystem::path{} : fixture / name;
    const auto result = TestType::create(path);
    REQUIRE_FALSE(result.has_value());
    CHECK(result.error() == error);
}

TEMPLATE_LIST_TEST_CASE("stat name too long", "[stat]", test::stat_apis)
{
    const test::fixture fixture;

    const auto result = TestType::create(fixture / std::string(5000, 'a'));
    REQUIRE_FALSE(result.has_value());
    CHECK(result.error() == std::errc::filename_too_long);
}

TEMPLATE_LIST_TEST_CASE("stat relative path", "[stat]", test::stat_apis)
{
    const test::fixture fixture;
    const test::cwd_guard guard(fixture.path());

    const auto [path, expected] = GENERATE(table<std::string_view, test::kind>({
        {"file", test::kind::regular},
        {"./file", test::kind::regular},
        {"dir/../file", test::kind::regular},
        {"dir", test::kind::directory},
        {".", test::kind::directory},
        {"fifo", test::kind::fifo},
    }));
    CAPTURE(path);

    const auto result = TestType::create(std::filesystem::path{path});
    REQUIRE(result.has_value());
    test::check_kind(*result, expected);
    test::check_matches_libc(*result, path, TestType::follows);
}

TEMPLATE_LIST_TEST_CASE("stat file descriptor", "[stat]", test::stat_apis)
{
    const test::fixture fixture;

    SECTION("regular file")
    {
        const auto fd = ::open((fixture / "file").c_str(), O_RDONLY | O_CLOEXEC);
        REQUIRE(fd >= 0);

        const auto result = TestType::create(fd);
        ::close(fd);
        REQUIRE(result.has_value());

        test::check_kind(*result, test::kind::regular);
        test::check_matches_libc(*result, fixture / "file", true);
    }

    SECTION("directory")
    {
        const auto fd = ::open(fixture.path().c_str(), O_RDONLY | O_DIRECTORY | O_CLOEXEC);
        REQUIRE(fd >= 0);

        const auto result = TestType::create(fd);
        ::close(fd);
        REQUIRE(result.has_value());
        test::check_kind(*result, test::kind::directory);
    }

    SECTION("symlink opened with O_PATH")
    {
        const auto fd = ::open((fixture / "file_link").c_str(), O_PATH | O_NOFOLLOW | O_CLOEXEC);
        REQUIRE(fd >= 0);

        const auto result = TestType::create(fd);
        ::close(fd);
        REQUIRE(result.has_value());
        test::check_kind(*result, test::kind::symlink);
    }

    SECTION("invalid descriptor")
    {
        const auto result = TestType::create(-1);
        REQUIRE_FALSE(result.has_value());
        CHECK(result.error() == std::errc::bad_file_descriptor);
    }
}

TEST_CASE("statx mask", "[stat]")
{
    const test::fixture fixture;

    SECTION("path")
    {
        const auto result = ztd::statx::create(fixture / "file", STATX_SIZE | STATX_MODE);
        REQUIRE(result.has_value());
        CHECK(result->size() == fixture.file_size);
        CHECK(result->is_regular_file());
    }

    SECTION("path no follow")
    {
        const auto result =
            ztd::statx::create(fixture / "file_link", STATX_TYPE, ztd::symlink_mode::no_follow);
        REQUIRE(result.has_value());
        CHECK(result->is_symlink());
    }

    SECTION("stat and lstat")
    {
        const auto followed = ztd::stat::create(fixture / "file_link", STATX_TYPE | STATX_SIZE);
        REQUIRE(followed.has_value());
        CHECK(followed->is_regular_file());

        const auto not_followed = ztd::lstat::create(fixture / "file_link", STATX_TYPE);
        REQUIRE(not_followed.has_value());
        CHECK(not_followed->is_symlink());
    }

    SECTION("file descriptor")
    {
        const auto fd = ::open((fixture / "file").c_str(), O_RDONLY | O_CLOEXEC);
        REQUIRE(fd >= 0);

        const auto result = ztd::statx::create(fd, STATX_SIZE);
        ::close(fd);
        REQUIRE(result.has_value());
        CHECK(result->size() == fixture.file_size);
    }
}

TEST_CASE("statx sizes and links", "[stat]")
{
    const test::fixture fixture;

    const auto file = ztd::statx::create(fixture / "file");
    const auto hardlink = ztd::statx::create(fixture / "hardlink");
    REQUIRE(file.has_value());
    REQUIRE(hardlink.has_value());

    CHECK(file->size() == fixture.file_size);
    CHECK(file->size_on_disk() >= 4096);
    CHECK(file->size_on_disk() % 512 == 0);

    CHECK(file->nlink() == 2);
    CHECK(file->ino() == hardlink->ino());
    CHECK(file->dev() == hardlink->dev());

    CHECK(file->uid() == ::geteuid());
    CHECK(file->blksize() > 0);

    CHECK(ztd::statx::create(fixture / "dir")->nlink() >= 2);
}

TEST_CASE("statx mount", "[stat]")
{
    const test::fixture fixture;

    const auto file = ztd::statx::create(fixture / "file");
    const auto dir = ztd::statx::create(fixture / "dir");
    REQUIRE(file.has_value());
    REQUIRE(dir.has_value());

    CHECK(file->mount_id() != 0);
    CHECK(file->mount_id() == dir->mount_id());
    CHECK(file->dev() == dir->dev());

    CHECK_FALSE(file->is_mount_root());

    const auto root = ztd::statx::create("/");
    REQUIRE(root.has_value());
    CHECK(root->is_mount_root());
}

TEST_CASE("statx attributes", "[stat]")
{
    const test::fixture fixture;

    const auto result = ztd::statx::create(fixture / "file");
    REQUIRE(result.has_value());

    CHECK_FALSE(result->is_immutable());
    CHECK_FALSE(result->is_append());
    CHECK_FALSE(result->is_nodump());
    CHECK_FALSE(result->is_encrypted());
    CHECK_FALSE(result->is_automount());
    CHECK_FALSE(result->is_verity());
    CHECK_FALSE(result->is_dax());
    CHECK_FALSE(result->is_write_atomic());
    CHECK_FALSE(result->is_mount_root());
}

TEST_CASE("statx times", "[stat]")
{
    const test::fixture fixture;
    const auto path = fixture / "file";

    const timespec times[2] = {
        {.tv_sec = 1'000'000'000, .tv_nsec = 123'456'789},
        {.tv_sec = 1'500'000'000, .tv_nsec = 987'654'321},
    };
    REQUIRE(::utimensat(AT_FDCWD, path.c_str(), times, 0) == 0);

    const auto before = std::chrono::system_clock::now();
    const auto result = ztd::statx::create(path);
    REQUIRE(result.has_value());

    CHECK(result->atime() == test::to_time_point(times[0]));
    CHECK(result->mtime() == test::to_time_point(times[1]));

    CHECK(result->ctime() > test::to_time_point(times[1]));
    CHECK(result->ctime() < before + 1h);
    CHECK(result->ctime() > before - 1h);
    CHECK(result->btime() <= before + 1h);
}

TEST_CASE("statx perms", "[stat]")
{
    const test::fixture fixture;
    const auto path = fixture / "file";

    const auto [mode, fancy] = GENERATE(table<mode_t, std::string_view>({
        {0000, "----------"},
        {0640, "-rw-r-----"},
        {0755, "-rwxr-xr-x"},
        {0777, "-rwxrwxrwx"},
        {04755, "-rwsr-xr-x"},
        {04644, "-rwSr--r--"},
        {02755, "-rwxr-sr-x"},
        {02745, "-rwxr-Sr-x"},
        {01755, "-rwxr-xr-t"},
        {01754, "-rwxr-xr-T"},
        {07777, "-rwsrwsrwt"},
        {07666, "-rwSrwSrwT"},
    }));
    CAPTURE(mode);

    REQUIRE(::chmod(path.c_str(), mode) == 0);

    const auto result = ztd::statx::create(path);
    REQUIRE(result.has_value());

    CHECK(result->perms_fancy() == fancy);
    CHECK(result->perms() == static_cast<std::filesystem::perms>(mode));
    CHECK((result->mode() & 07777) == mode);
}

TEST_CASE("statx perms file types", "[stat]")
{
    const test::fixture fixture;

    const auto [name, mode, fancy, no_follow_fancy] =
        GENERATE(table<std::string_view, mode_t, std::string_view, std::string_view>({
            {"dir", 01777, "drwxrwxrwt", "drwxrwxrwt"},
            {"dir", 02750, "drwxr-s---", "drwxr-s---"},
            {"fifo", 0600, "prw-------", "prw-------"},
            {"socket", 0600, "srw-------", "srw-------"},
            {"file_link", 0640, "-rw-r-----", "lrwxrwxrwx"},
            {"dir_link", 0700, "drwx------", "lrwxrwxrwx"},
        }));
    CAPTURE(name);

    REQUIRE(::chmod((fixture / name).c_str(), mode) == 0);

    const auto followed = ztd::stat::create(fixture / name);
    const auto not_followed = ztd::lstat::create(fixture / name);
    REQUIRE(followed.has_value());
    REQUIRE(not_followed.has_value());

    CHECK(followed->perms_fancy() == fancy);
    CHECK(not_followed->perms_fancy() == no_follow_fancy);
}

TEST_CASE("statx perms char device", "[stat]")
{
    const auto result = ztd::statx::create("/dev/null");
    REQUIRE(result.has_value());

    CHECK(result->perms_fancy().size() == 10);
    CHECK(result->perms_fancy().front() == 'c');
    CHECK(result->rdev() == makedev(1, 3));
}

TEST_CASE("statx copy", "[stat]")
{
    const test::fixture fixture;

    const auto original = ztd::statx::create(fixture / "file");
    REQUIRE(original.has_value());

    auto copy = *original;
    CHECK(copy.ino() == original->ino());

    copy = *ztd::statx::create(fixture / "dir");
    CHECK(copy.is_directory());
    CHECK(original->is_regular_file());
}
