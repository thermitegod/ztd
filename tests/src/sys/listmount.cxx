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
#include <limits>
#include <unordered_set>
#include <vector>

#include <cstddef>
#include <cstdint>

#include "ztd/detail/sys/listmount.hxx"

#include <catch2/catch_test_macros.hpp>
#include <catch2/generators/catch_generators.hpp>

namespace test
{
[[nodiscard]] static std::vector<std::uint64_t>
sorted(const ztd::listmount& mounts) noexcept
{
    std::vector<std::uint64_t> ids(mounts.begin(), mounts.end());
    std::ranges::sort(ids);
    return ids;
}
} // namespace test

TEST_CASE("listmount", "[listmount]")
{
    const auto result = ztd::listmount::create();
    REQUIRE(result.has_value());

    CHECK_FALSE(result->empty());
    CHECK(result->size() > 0uz);
    CHECK(result->size() == static_cast<std::size_t>(std::ranges::distance(*result)));
    CHECK(result->front() == *result->begin());
    CHECK(result->back() == *std::prev(result->end()));
}

TEST_CASE("listmount unique ids", "[listmount]")
{
    const auto result = ztd::listmount::create();
    REQUIRE(result.has_value());

    std::unordered_set<std::uint64_t> unique_ids;
    for (const auto mount_id : *result)
    {
        CHECK(mount_id != 0);
        CHECK(unique_ids.insert(mount_id).second);
    }
}

TEST_CASE("listmount parent", "[listmount]")
{
    const auto all = ztd::listmount::create();
    REQUIRE(all.has_value());

    SECTION("children are a subset")
    {
        for (const auto parent : *all)
        {
            const auto children = ztd::listmount::create(parent);
            if (!children.has_value())
            {
                continue;
            }

            CAPTURE(parent);
            CHECK(children->size() <= all->size());
            for (const auto child : *children)
            {
                CHECK(std::ranges::contains(*all, child));
                CHECK(child != parent);
            }
        }
    }

    SECTION("invalid parent mount ID")
    {
        const auto result = ztd::listmount::create(std::numeric_limits<std::uint64_t>::max() - 1);

        REQUIRE_FALSE(result.has_value());
        CHECK(result.error());
    }
}

TEST_CASE("listmount statmounts", "[listmount]")
{
    const auto mounts = ztd::listmount::create();
    REQUIRE(mounts.has_value());
    REQUIRE_FALSE(mounts->empty());

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wdeprecated-declarations"
    const auto statmounts = mounts->statmounts();
#pragma GCC diagnostic pop

    CHECK(statmounts.size() <= mounts->size());
    CHECK(statmounts.size() + 2uz >= mounts->size());
    for (const auto& statmount : statmounts)
    {
        CHECK(std::ranges::contains(*mounts, statmount.mount_id()));
    }
}

TEST_CASE("listmount copy", "[listmount]")
{
    const auto result = ztd::listmount::create();
    REQUIRE(result.has_value());

    auto copy = *result;
    CHECK(test::sorted(copy) == test::sorted(*result));

    copy = ztd::listmount(*result);
    CHECK(copy.size() == result->size());
}
