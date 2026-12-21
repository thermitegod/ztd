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

#include <array>
#include <string>
#include <string_view>
#include <vector>

#include <cstdint>

#include "ztd/detail/string/python.hxx"

#include <catch2/catch_template_test_macros.hpp>
#include <catch2/generators/catch_generators.hpp>

TEMPLATE_TEST_CASE("join", "[python][string]", std::string, std::string_view)
{
    const std::vector<TestType> vec{"a", "b", "c"};

    CHECK(ztd::python::join(vec, " | ") == "a | b | c");
    CHECK(ztd::python::join(vec, "") == "abc");
    CHECK(ztd::python::join(std::vector<TestType>{}, ",").empty());
    CHECK(ztd::python::join(std::vector<TestType>{"a"}, ",") == "a");
}

TEST_CASE("join ranges", "[python][string]")
{
    CHECK(ztd::python::join({"a", "b"}, ",") == "a,b");
    CHECK(ztd::python::join(std::array{"a", "b"}, ",") == "a,b");
}

TEST_CASE("replace", "[python][string]")
{
    const auto [str, from, to, count, wanted] = GENERATE(
        table<std::string_view, std::string_view, std::string_view, std::int32_t, std::string_view>(
            {
                {"foo foo foo", "foo", "baz", -1, "baz baz baz"},
                {"foo foo foo", "foo", "baz", -5, "baz baz baz"},
                {"foo foo foo", "foo", "baz", 0, "foo foo foo"},
                {"foo foo foo", "foo", "baz", 1, "baz foo foo"},
                {"foo foo foo", "foo", "baz", 2, "baz baz foo"},
                {"foo foo foo", "foo", "baz", 500, "baz baz baz"},
                {"foo foo foo", "foo", "", -1, "  "},
                {"foo", "fooo", "baz", -1, "foo"},
                {"foo", "", "baz", -1, "bazfbazobazobaz"},
                {"abc", "", "-", 2, "-a-bc"},
                {"abc", "", "-", 0, "abc"},
                {"", "", "-", -1, "-"},
                {"", "foo", "baz", -1, ""},
            }));
    CAPTURE(str, from, to, count);

    CHECK(ztd::python::replace(str, from, to, ztd::i32{count}) == wanted);
}

TEST_CASE("expandtabs", "[python][string]")
{
    const auto [str, tabsize, wanted] =
        GENERATE(table<std::string_view, std::uint32_t, std::string_view>({
            {"01\t012\t0123\t01234", 4, "01  012 0123    01234"},
            {"01\t012\t0123", 8, "01      012     0123"},
            {"01\t0\n012345\t0", 8, "01      0\n012345  0"},
            {"01\t0\r012345\t0", 8, "01      0\r012345  0"},
            {"01\t0\r\n012345\t0", 8, "01      0\r\n012345  0"},
            {"a\tb", 0, "ab"},
        }));
    CAPTURE(str, tabsize);

    CHECK(ztd::python::expandtabs(str, ztd::u32{tabsize}) == wanted);
}
