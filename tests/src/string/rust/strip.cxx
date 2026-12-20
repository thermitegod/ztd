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

TEMPLATE_TEST_CASE("trim", "[rust][string]", test::rust::owning, test::rust::viewing)
{
    const auto [str, start, end, both] =
        GENERATE(table<std::string_view, std::string_view, std::string_view, std::string_view>({
            {"", "", "", ""},
            {" \r\n\t", "", "", ""},
            {"  a  ", "a  ", "  a", "a"},
            {"\u3000é\u00A0", "é\u00A0", "\u3000é", "é"},
            {"a\x80 ", "a\x80 ", "a\x80", "a\x80"},
        }));
    CAPTURE(str);

    CHECK(TestType::trim_start(str) == start);
    CHECK(TestType::trim_end(str) == end);
    CHECK(TestType::trim(str) == both);
}

TEMPLATE_TEST_CASE("trim ascii", "[rust][string]", test::rust::owning, test::rust::viewing)
{
    CHECK(TestType::trim_ascii_start(" \fa ") == "a ");
    CHECK(TestType::trim_ascii_end(" a\f ") == " a");
    CHECK(TestType::trim_ascii("\va\v") == "\va\v");
    CHECK(TestType::trim_ascii("\u3000a") == "\u3000a");
}

TEMPLATE_TEST_CASE("affix", "[rust][string]", test::rust::owning, test::rust::viewing)
{
    CHECK(TestType::strip_prefix("foobar", "foo") == "bar");
    CHECK(TestType::strip_suffix("foobar", "bar") == "foo");
    CHECK_FALSE(TestType::strip_prefix("foobar", "bar"));
    CHECK_FALSE(TestType::strip_suffix("foobar", 'z'));
    CHECK(TestType::strip_circumfix("<a>", '<', '>') == "a");
    CHECK_FALSE(TestType::strip_circumfix("<a", "<", ">"));
    CHECK(TestType::trim_prefix("@@a", '@') == "@a");
    CHECK(TestType::trim_suffix("a@@", "@") == "a@");
}

TEMPLATE_TEST_CASE("trim matches", "[rust][string]", test::rust::owning, test::rust::viewing)
{
    const auto [str, pat, start, end, both] = GENERATE(table<std::string_view,
                                                             std::string_view,
                                                             std::string_view,
                                                             std::string_view,
                                                             std::string_view>({
        {"", "a", "", "", ""},
        {"xxaxx", "x", "axx", "xxa", "a"},
        {"ababcab", "ab", "cab", "ababc", "c"},
        {"abc", "", "abc", "abc", "abc"},
    }));
    CAPTURE(str, pat);

    CHECK(TestType::trim_start_matches(str, pat) == start);
    CHECK(TestType::trim_end_matches(str, pat) == end);
    CHECK(TestType::trim_matches(str, pat) == both);
}
