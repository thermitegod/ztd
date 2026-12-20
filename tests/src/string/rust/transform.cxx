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

#include "ztd/detail/string/rust.hxx"

#include <catch2/catch_test_macros.hpp>
#include <catch2/generators/catch_generators.hpp>

TEST_CASE("replace", "[rust][string]")
{
    const auto [str, from, to, count, wanted] = GENERATE(
        table<std::string_view, std::string_view, std::string_view, std::size_t, std::string_view>({
            {"foo foo", "foo", "baz", 0, "foo foo"},
            {"foo foo", "foo", "baz", 1, "baz foo"},
            {"foo foo", "foo", "baz", 500, "baz baz"},
            {"foo foo", "foo", "", 2, " "},
            {"foo", "", "-", 500, "-f-o-o-"},
            {"é화", "", "-", 2, "-é-화"},
            {"", "", "-", 1, "-"},
            {"", "foo", "baz", 1, ""},
        }));
    CAPTURE(str, from, to, count);

    CHECK(ztd::rust::replacen(str, from, to, count) == wanted);
    CHECK(ztd::rust::replace("a-b-c", '-', "+") == "a+b+c");
}

TEST_CASE("repeat", "[rust][string]")
{
    CHECK(ztd::rust::repeat("ab", 3) == "ababab");
    CHECK(ztd::rust::repeat("ab", 0).empty());
    CHECK(ztd::rust::repeat("", 5).empty());
    CHECK_THROWS_AS(ztd::rust::repeat("ab", static_cast<std::size_t>(-1)), std::length_error);
}
