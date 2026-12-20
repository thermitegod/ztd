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
#include <catch2/matchers/catch_matchers_range_equals.hpp>

using Catch::Matchers::RangeEquals;

TEST_CASE("reverse patterns", "[rust][string]")
{
    CHECK_THAT(ztd::rust::views::rsplit("a,b;c", test::rust::separators),
               RangeEquals(test::rust::parts{"c", "b", "a"}));
    CHECK_THAT(ztd::rust::views::rsplitn("a,b;c", 2, test::rust::separators),
               RangeEquals(test::rust::parts{"c", "a,b"}));
    CHECK_THAT(ztd::rust::views::rmatches("a1b2", ztd::is_ascii_digit),
               RangeEquals(test::rust::parts{"2", "1"}));
}

TEST_CASE("match indices values", "[rust][string]")
{
    using found = std::vector<std::pair<ztd::usize, std::string>>;

    CHECK(ztd::rust::match_indices("a1b2", ztd::is_ascii_digit) == found{{1, "1"}, {3, "2"}});
    CHECK(ztd::rust::rmatch_indices("a;b,", test::rust::separators) == found{{3, ","}, {1, ";"}});
    CHECK(ztd::rust::matches("éa", "").size() == 3);
}

TEST_CASE("trim patterns", "[rust][string]")
{
    CHECK(ztd::rust::views::trim_start_matches("11a11", ztd::is_ascii_digit) == "a11");
    CHECK(ztd::rust::views::trim_end_matches("11a11", '1') == "11a");
    CHECK(ztd::rust::views::trim_start_matches(",;a;,", test::rust::separators) == "a;,");
    CHECK(ztd::rust::views::strip_prefix("화a", test::rust::non_alpha) == "a");
    CHECK(ztd::rust::views::strip_suffix("a화", test::rust::non_alpha) == "a");
    CHECK_FALSE(ztd::rust::views::strip_prefix("", test::rust::non_alpha));
    CHECK_FALSE(ztd::rust::views::strip_suffix("", test::rust::separators));
}

TEST_CASE("replace patterns", "[rust][string]")
{
    CHECK(ztd::rust::replacen("a,b;c", test::rust::separators, "-", 1) == "a-b;c");
    CHECK(ztd::rust::replace("a,b;c", test::rust::separators, "") == "abc");
    CHECK(ztd::rust::replace("aéb", test::rust::non_alpha, "-") == "a-b");
}

TEST_CASE("split edges", "[rust][string]")
{
    CHECK_THAT(ztd::rust::views::split_inclusive("a<>b<>", "<>"),
               RangeEquals(test::rust::parts{"a<>", "b<>"}));
    CHECK_THAT(ztd::rust::views::lines("\r\n"), RangeEquals(test::rust::parts{""}));
}

TEST_CASE("pattern constexpr support", "[rust][string]")
{
    STATIC_CHECK(ztd::rust::views::split_once("a=b", '=').has_value());
    STATIC_CHECK(ztd::rust::views::matches("abab", "ab").size() == 2);
    STATIC_CHECK(ztd::rust::views::split_ascii_whitespace(" a b ").size() == 2);
    STATIC_CHECK(ztd::rust::replace("a-b", '-', "+") == "a+b");
}
