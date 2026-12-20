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
#include <utility>
#include <vector>

#include "utils/string.hxx"

#include "ztd/detail/string/rust.hxx"

#include <catch2/catch_test_macros.hpp>
#include <catch2/generators/catch_generators.hpp>
#include <catch2/matchers/catch_matchers_range_equals.hpp>

using Catch::Matchers::RangeEquals;

TEST_CASE("lines", "[rust][string]")
{
    const auto [str, wanted] = GENERATE(table<std::string_view, test::rust::parts>({
        {"", {}},
        {"\n", {""}},
        {"a\r\nb\n\nc", {"a", "b", "", "c"}},
        {"a\n", {"a"}},
        {"a\rb\r", {"a\rb\r"}},
        {"\r\n", {""}},
    }));
    CAPTURE(str);

    CHECK_THAT(ztd::rust::views::lines(str), RangeEquals(wanted));
    CHECK_THAT(ztd::rust::lines(str), RangeEquals(wanted));
}

TEST_CASE("matches", "[rust][string]")
{
    CHECK_THAT(ztd::rust::views::matches("abXab", "ab"),
               RangeEquals(test::rust::parts{"ab", "ab"}));
    CHECK_THAT(ztd::rust::rmatches("aXa", 'a'), RangeEquals(test::rust::parts{"a", "a"}));
    CHECK(ztd::rust::views::matches("abc", "z").empty());
}

TEST_CASE("match indices", "[rust][string]")
{
    using found = std::vector<std::pair<ztd::usize, std::string_view>>;
    const auto [str, pat, left, right] =
        GENERATE(table<std::string_view, std::string_view, found, found>({
            {"aaa", "aa", {{0, "aa"}}, {{1, "aa"}}},
            {"é", "", {{0, ""}, {2, ""}}, {{2, ""}, {0, ""}}},
            {"", "a", {}, {}},
        }));
    CAPTURE(str, pat);

    CHECK(ztd::rust::views::match_indices(str, pat) == left);
    CHECK(ztd::rust::views::rmatch_indices(str, pat) == right);
    CHECK(ztd::rust::match_indices(str, pat).size() == left.size());
}

TEST_CASE("make ascii", "[rust][string]")
{
    std::string str = "aBcD";
    const auto [first, second] = ztd::rust::split_at_mut(str, 2);
    ztd::rust::make_ascii_uppercase(first);
    ztd::rust::make_ascii_lowercase(second);

    CHECK(str == "ABcd");
}

TEST_CASE("predicate patterns", "[rust][string]")
{
    CHECK_THAT(ztd::rust::views::split("a1b2c", ztd::is_ascii_digit),
               RangeEquals(test::rust::parts{"a", "b", "c"}));
    CHECK_THAT(ztd::rust::views::rsplit("a1b2c", ztd::is_ascii_digit),
               RangeEquals(test::rust::parts{"c", "b", "a"}));
    CHECK(ztd::rust::views::trim_matches("123abc456", ztd::is_ascii_digit) == "abc");
    CHECK(ztd::rust::replace("a1b2", ztd::is_ascii_digit, "-") == "a-b-");

    CHECK_THAT(ztd::rust::views::split("aéb화", test::rust::non_alpha),
               RangeEquals(test::rust::parts{"a", "b", ""}));
    CHECK(ztd::rust::views::trim_matches("é!a화", test::rust::non_alpha) == "a");
}

TEST_CASE("char set patterns", "[rust][string]")
{
    CHECK_THAT(ztd::rust::views::split("a,b;c", test::rust::separators),
               RangeEquals(test::rust::parts{"a", "b", "c"}));
    CHECK_THAT(ztd::rust::views::splitn("a,b;c", 2, test::rust::separators),
               RangeEquals(test::rust::parts{"a", "b;c"}));
    CHECK_THAT(ztd::rust::views::split_inclusive("a,b;", test::rust::separators),
               RangeEquals(test::rust::parts{"a,", "b;"}));
    CHECK(ztd::rust::views::trim_matches(";,a,;", test::rust::separators) == "a");
    CHECK(ztd::rust::views::strip_prefix(",a", test::rust::separators) == "a");
    CHECK(ztd::rust::views::match_indices("a;b,", test::rust::separators).size() == 2);
    STATIC_CHECK(ztd::rust::views::split("a,b", test::rust::separators).size() == 2);
}
