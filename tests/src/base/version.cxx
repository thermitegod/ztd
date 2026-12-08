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

#include <compare>
#include <tuple>
#include <type_traits>

#include "ztd/detail/version.hxx"

#include <catch2/catch_test_macros.hpp>
#include <catch2/generators/catch_generators.hpp>

using ztd::detail::version_t;

TEST_CASE("version", "[version]")
{
    STATIC_CHECK(ztd::version == version_t{});
    STATIC_CHECK(ztd::version > version_t{0, 0, 0});
    STATIC_CHECK(std::is_const_v<decltype(ztd::version)>);
    STATIC_CHECK(std::is_aggregate_v<version_t>);
    STATIC_CHECK(std::is_same_v<std::compare_three_way_result_t<version_t>, std::strong_ordering>);
}

TEST_CASE("version ordering", "[version]")
{
    const auto [lower, higher] = GENERATE(table<version_t, version_t>({
        {{0, 0, 0}, {0, 0, 1}},
        {{0, 0, 255}, {0, 1, 0}},
        {{0, 255, 255}, {1, 0, 0}},
        {{1, 2, 3}, {1, 2, 4}},
        {{1, 2, 3}, {1, 3, 0}},
        {{1, 9, 9}, {2, 0, 0}},
    }));

    CHECK(lower < higher);
    CHECK(lower <= higher);
    CHECK(higher > lower);
    CHECK(higher >= lower);
    CHECK(lower != higher);
    CHECK(lower == version_t{lower});
}
