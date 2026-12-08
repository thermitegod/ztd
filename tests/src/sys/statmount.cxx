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

#include <algorithm>
#include <filesystem>
#include <limits>
#include <string_view>
#include <vector>

#include <cstdint>

#include <sys/sysmacros.h>

#include "ztd/detail/sys/listmount.hxx"
#include "ztd/detail/sys/stat.hxx"
#include "ztd/detail/sys/statmount.hxx"

#include <catch2/catch_test_macros.hpp>
#include <catch2/generators/catch_generators.hpp>

namespace test
{
[[nodiscard]] static std::vector<ztd::statmount>
all_statmounts() noexcept
{
    const auto mounts = ztd::listmount::create();
    REQUIRE(mounts.has_value());

    std::vector<ztd::statmount> result;
    for (const auto id : *mounts)
    {
        if (auto statmount = ztd::statmount::create(id))
        {
            result.push_back(std::move(*statmount));
        }
    }
    REQUIRE_FALSE(result.empty());
    return result;
}
} // namespace test

TEST_CASE("statmount", "[statmount]")
{
    const auto mounts = ztd::listmount::create();
    REQUIRE(mounts.has_value());
    REQUIRE_FALSE(mounts->empty());

    const auto mount_id = mounts->front();
    const auto result = ztd::statmount::create(mount_id);
    REQUIRE(result.has_value());

    CHECK(result->mount_id() == mount_id);
    CHECK(result->mount_id_old() != 0);
    CHECK(result->mount_ns_id() != 0);
}

TEST_CASE("statmount every mount", "[statmount]")
{
    for (const auto& mount : test::all_statmounts())
    {
        CAPTURE(mount.mount_id(), mount.mount_point());

        CHECK(mount.mount_id() != 0);
        CHECK_FALSE(mount.root().empty());
        CHECK_FALSE(mount.mount_point().empty());
        CHECK_FALSE(mount.fs_type().empty());
        CHECK(mount.mount_point().starts_with('/'));
        CHECK((mount.root().starts_with('/') || mount.root().contains(":[")));

        CHECK(mount.dev() == makedev(mount.dev_major(), mount.dev_minor()));
        CHECK(mount.magic() != 0);
    }
}

TEST_CASE("statmount root mount", "[statmount]")
{
    const auto mounts = test::all_statmounts();

    const auto root =
        std::ranges::find_if(mounts, [](const auto& m) { return m.mount_point() == "/"; });
    REQUIRE(root != mounts.end());

    const auto stat = ztd::stat::create("/");
    REQUIRE(stat.has_value());

    const bool same_mount = std::ranges::any_of(
        mounts,
        [&](const auto& m) { return m.mount_point() == "/" && m.mount_id() == stat->mount_id(); });
    CHECK(same_mount);
}

TEST_CASE("statmount parent", "[statmount]")
{
    const auto mounts = test::all_statmounts();

    std::vector<std::uint64_t> ids;
    for (const auto& mount : mounts)
    {
        ids.push_back(mount.mount_id());
    }

    std::size_t with_parent = 0;
    for (const auto& mount : mounts)
    {
        if (mount.mount_parent_id() != mount.mount_id() &&
            std::ranges::contains(ids, mount.mount_parent_id()))
        {
            ++with_parent;
        }
    }
    CHECK(with_parent + 1uz >= mounts.size());
}

TEST_CASE("statmount mask", "[statmount]")
{
    const auto mounts = ztd::listmount::create();
    REQUIRE(mounts.has_value());
    REQUIRE_FALSE(mounts->empty());

    const auto mount_id = mounts->front();

    SECTION("only the requested fields")
    {
        const auto result = ztd::statmount::create(mount_id, STATMOUNT_FS_TYPE);
        REQUIRE(result.has_value());

        CHECK_FALSE(result->fs_type().empty());

        // not requested
        CHECK(result->mount_id() == 0);
        CHECK(result->mount_parent_id() == 0);
        CHECK(result->magic() == 0);
        CHECK(result->dev_major() == 0);
        CHECK(result->root().empty());
        CHECK(result->mount_point().empty());
        CHECK(result->options().empty());
        CHECK(result->source().empty());
    }

    SECTION("basic fields only")
    {
        const auto result = ztd::statmount::create(mount_id, STATMOUNT_MNT_BASIC);
        REQUIRE(result.has_value());

        CHECK(result->mount_id() == mount_id);
        CHECK(result->fs_type().empty());
        CHECK(result->mount_point().empty());
    }

    SECTION("no fields")
    {
        const auto result = ztd::statmount::create(mount_id, 0);
        REQUIRE(result.has_value());

        CHECK(result->mount_id() == 0);
        CHECK(result->fs_type().empty());
    }
}

TEST_CASE("statmount copy and move", "[statmount]")
{
    const auto mounts = ztd::listmount::create();
    REQUIRE(mounts.has_value());

    auto result = ztd::statmount::create(mounts->front());
    REQUIRE(result.has_value());

    const auto copy = *result;
    const auto moved = std::move(*result);

    CHECK(copy.mount_point() == moved.mount_point());
    CHECK(copy.mount_point().data() != moved.mount_point().data());
    CHECK_FALSE(moved.mount_point().empty());
}

TEST_CASE("statmount invalid mount ID", "[statmount]")
{
    const auto mounts = ztd::listmount::create();

    const auto result = ztd::statmount::create(std::numeric_limits<std::uint64_t>::max());

    REQUIRE_FALSE(result.has_value());
    CHECK(result.error());
}
