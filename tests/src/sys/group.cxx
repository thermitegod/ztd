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
#include <string>
#include <string_view>
#include <system_error>
#include <utility>
#include <vector>

#include <grp.h>
#include <unistd.h>

#include "ztd/detail/sys/group.hxx"

#include <catch2/catch_test_macros.hpp>
#include <catch2/generators/catch_generators.hpp>
#include <catch2/matchers/catch_matchers_range_equals.hpp>

namespace test
{
static void
check_matches(const ztd::group& gr, const struct ::group& expected) noexcept
{
    CHECK(gr.name() == expected.gr_name);
    CHECK(gr.password() == expected.gr_passwd);
    CHECK(gr.gid() == expected.gr_gid);

    std::vector<std::string> members;
    for (char** member = expected.gr_mem; member != nullptr && *member != nullptr; ++member)
    {
        members.emplace_back(*member);
    }
    CHECK_THAT(gr.members(), Catch::Matchers::RangeEquals(members));
}
} // namespace test

TEST_CASE("group by gid", "[group]")
{
    const auto* expected = ::getgrgid(0);
    REQUIRE(expected != nullptr);

    const auto gr = ztd::group::create(gid_t{0});
    REQUIRE(gr.has_value());

    CHECK(gr->gid() == 0);
    test::check_matches(*gr, *expected);
}

TEST_CASE("group by name", "[group]")
{
    const auto* expected = ::getgrgid(0);
    REQUIRE(expected != nullptr);

    const auto gr = ztd::group::create(std::string_view{expected->gr_name});
    REQUIRE(gr.has_value());
    test::check_matches(*gr, *expected);
}

TEST_CASE("group current", "[group]")
{
    const auto* expected = ::getgrgid(::getgid());
    REQUIRE(expected != nullptr);

    const auto gr = ztd::group::create(::getgid());
    REQUIRE(gr.has_value());
    test::check_matches(*gr, *expected);
}

TEST_CASE("group name is not null terminated", "[group]")
{
    const auto* expected = ::getgrgid(0);
    REQUIRE(expected != nullptr);

    const std::string name = std::string{expected->gr_name} + "XXX";

    const auto gr = ztd::group::create(std::string_view{name}.substr(0, name.size() - 3));
    REQUIRE(gr.has_value());
    CHECK(gr->gid() == 0);

    CHECK_FALSE(ztd::group::create(std::string_view{name}.substr(0, name.size() - 2)).has_value());
}

TEST_CASE("group moved", "[group]")
{
    auto first = ztd::group::create(gid_t{0});
    REQUIRE(first.has_value());

    const auto moved = std::move(*first);
    CHECK(moved.name() == ::getgrgid(0)->gr_name);
}

TEST_CASE("group not found", "[group]")
{
    SECTION("name")
    {
        const auto gr = ztd::group::create("XXX");
        REQUIRE_FALSE(gr.has_value());
        CHECK(gr.error() == std::errc::no_such_file_or_directory);
    }

    SECTION("gid")
    {
        const auto gr = ztd::group::create(std::numeric_limits<gid_t>::max() - 2);
        REQUIRE_FALSE(gr.has_value());
        CHECK(gr.error() == std::errc::no_such_file_or_directory);
    }
}

TEST_CASE("group invalid name", "[group]")
{
    using namespace std::string_view_literals;

    const auto name = GENERATE(as<std::string_view>{}, ""sv, "root\0x"sv, "\0"sv);

    const auto gr = ztd::group::create(name);
    REQUIRE_FALSE(gr.has_value());
    CHECK(gr.error() == std::errc::invalid_argument);
}
