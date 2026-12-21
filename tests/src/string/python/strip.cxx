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

#include "utils/string.hxx"

#include <catch2/catch_template_test_macros.hpp>
#include <catch2/generators/catch_generators.hpp>

TEMPLATE_TEST_CASE("strip", "[python][string]", test::python::owning, test::python::viewing)
{
    const auto [str, chars, left, right, both] = GENERATE(table<std::string_view,
                                                                std::string_view,
                                                                std::string_view,
                                                                std::string_view,
                                                                std::string_view>({
        {"", " ", "", "", ""},
        {"    ", " ", "", "", ""},
        {"  a  ", " ", "a  ", "  a", "a"},
        {"\r\n\ta\t\n", " \r\n\t", "a\t\n", "\r\n\ta", "a"},
        {"z a z", "z", " a z", "z a ", " a "},
        {"a", "", "a", "a", "a"},
    }));
    CAPTURE(str, chars);

    CHECK(TestType::lstrip(str, chars) == left);
    CHECK(TestType::rstrip(str, chars) == right);
    CHECK(TestType::strip(str, chars) == both);
}

TEMPLATE_TEST_CASE("remove affix", "[python][string]", test::python::owning, test::python::viewing)
{
    const auto [str, affix, prefix, suffix] =
        GENERATE(table<std::string_view, std::string_view, std::string_view, std::string_view>({
            {"foo bar", "foo ", "bar", "foo bar"},
            {"foo bar", " bar", "foo bar", "foo"},
            {"foo bar", "zzz", "foo bar", "foo bar"},
            {"", "foo", "", ""},
            {"foo", "", "foo", "foo"},
            {"@foo@", "@", "foo@", "@foo"},
        }));
    CAPTURE(str, affix);

    CHECK(TestType::remove_prefix(str, affix) == prefix);
    CHECK(TestType::remove_suffix(str, affix) == suffix);

    if (affix.size() == 1)
    {
        CHECK(TestType::remove_prefix(str, affix[0]) == prefix);
        CHECK(TestType::remove_suffix(str, affix[0]) == suffix);
    }
}
