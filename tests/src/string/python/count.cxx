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

#include <string_view>

#include <cstddef>
#include <cstdint>

#include "ztd/detail/string/python.hxx"

#include <catch2/catch_test_macros.hpp>
#include <catch2/generators/catch_generators.hpp>

TEST_CASE("count", "[python][string]")
{
    const auto [str, find, wanted] =
        GENERATE(table<std::string_view, std::string_view, std::uint64_t>({
            {"zaaazaaaz", "a", 6},
            {"zaaazaaaz", "aaa", 2},
            {"aaaa", "aa", 2},
            {"zaaazaaaz", "w", 0},
            {"", "a", 0},
            {"abc", "", 4},
        }));
    CAPTURE(str, find);

    CHECK(ztd::python::count(str, find) == ztd::u64{wanted});
    if (find.size() == 1)
    {
        CHECK(ztd::python::count(str, find[0]) == ztd::u64{wanted});
    }
}

TEST_CASE("count range", "[python][string]")
{
    const auto [str, find, start, end, wanted] = GENERATE(
        table<std::string_view, std::string_view, std::size_t, std::size_t, std::uint64_t>({
            {"", "w", 0, 15, 0},
            {"zaaazaaaz", "a", 4, 15, 3},
            {"zaaazaaaz", "aaa", 4, 15, 1},
            {"zaaazaaaaaaaa", "a", 0, 4, 3},
            {"aaaa", "a", 1, 1, 0},
            {"aaaa", "a", 3, 2, 0},
            {"aaaa", "a", 0, 100, 4},
            {"aaaa", "a", 4, 100, 0},
            {"aaaa", "a", 10, 100, 0},
        }));
    CAPTURE(str, find, start, end);

    CHECK(ztd::python::count(str, find, ztd::usize{start}, ztd::usize{end}) == ztd::u64{wanted});
    if (find.size() == 1)
    {
        CHECK(ztd::python::count(str, find[0], ztd::usize{start}, ztd::usize{end}) ==
              ztd::u64{wanted});
    }
}

TEST_CASE("count default end", "[python][string]")
{
    CHECK(ztd::python::count("aaaa", "a", 1_usize) == 3_u64);
    CHECK(ztd::python::count("aaaa", 'a', 10_usize) == 0_u64);
}
