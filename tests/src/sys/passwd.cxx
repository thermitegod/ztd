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

#include <limits>
#include <string_view>
#include <system_error>
#include <utility>

#include <pwd.h>
#include <unistd.h>

#include "ztd/detail/sys/passwd.hxx"

#include <catch2/catch_test_macros.hpp>
#include <catch2/generators/catch_generators.hpp>

namespace test
{
[[nodiscard]] static const struct ::passwd*
reference(const uid_t uid) noexcept
{
    return ::getpwuid(uid);
}

static void
check_matches(const ztd::passwd& pw, const struct ::passwd& expected) noexcept
{
    CHECK(pw.name() == expected.pw_name);
    CHECK(pw.password() == expected.pw_passwd);
    CHECK(pw.uid() == expected.pw_uid);
    CHECK(pw.gid() == expected.pw_gid);
    CHECK(pw.gecos() == expected.pw_gecos);
    CHECK(pw.home() == expected.pw_dir);
    CHECK(pw.shell() == expected.pw_shell);
}
} // namespace test

TEST_CASE("passwd by uid", "[passwd]")
{
    const auto* expected = test::reference(0);
    REQUIRE(expected != nullptr);

    const auto pw = ztd::passwd::create(uid_t{0});
    REQUIRE(pw.has_value());

    CHECK(pw->name() == "root");
    CHECK(pw->uid() == 0);
    test::check_matches(*pw, *expected);
}

TEST_CASE("passwd current user", "[passwd]")
{
    const auto* expected = test::reference(::getuid());
    REQUIRE(expected != nullptr);

    const auto pw = ztd::passwd::create(::getuid());
    REQUIRE(pw.has_value());
    test::check_matches(*pw, *expected);
}

TEST_CASE("passwd by name", "[passwd]")
{
    const auto* expected = test::reference(0);
    REQUIRE(expected != nullptr);

    const auto pw = ztd::passwd::create(std::string_view{expected->pw_name});
    REQUIRE(pw.has_value());
    test::check_matches(*pw, *expected);
}

TEST_CASE("passwd name is not null terminated", "[passwd]")
{
    const std::string_view buffer = "rootXXX";

    const auto pw = ztd::passwd::create(buffer.substr(0, 4));
    REQUIRE(pw.has_value());
    CHECK(pw->name() == "root");

    CHECK_FALSE(ztd::passwd::create(buffer.substr(0, 5)).has_value());
}

TEST_CASE("passwd moved", "[passwd]")
{
    auto first = ztd::passwd::create(uid_t{0});
    REQUIRE(first.has_value());

    const auto moved = std::move(*first);
    CHECK(moved.name() == "root");
    CHECK(moved.home() == test::reference(0)->pw_dir);
}

TEST_CASE("passwd not found", "[passwd]")
{
    SECTION("name")
    {
        const auto pw = ztd::passwd::create("XXX");
        REQUIRE_FALSE(pw.has_value());
        CHECK(pw.error() == std::errc::no_such_file_or_directory);
    }

    SECTION("uid")
    {
        const auto pw = ztd::passwd::create(std::numeric_limits<uid_t>::max() - 2);
        REQUIRE_FALSE(pw.has_value());
        CHECK(pw.error() == std::errc::no_such_file_or_directory);
    }
}

TEST_CASE("passwd invalid name", "[passwd]")
{
    using namespace std::string_view_literals;

    const auto name = GENERATE(as<std::string_view>{}, ""sv, "root\0x"sv, "\0"sv);

    const auto pw = ztd::passwd::create(name);
    REQUIRE_FALSE(pw.has_value());
    CHECK(pw.error() == std::errc::invalid_argument);
}
