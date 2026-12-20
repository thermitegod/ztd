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
#include <vector>

#include "utils/string.hxx"

#include <catch2/catch_template_test_macros.hpp>
#include <catch2/generators/catch_generators.hpp>
#include <catch2/matchers/catch_matchers_range_equals.hpp>

using Catch::Matchers::RangeEquals;

TEMPLATE_TEST_CASE("split", "[rust][string]", test::rust::owning, test::rust::viewing)
{
    const auto [str, sep, left, right] =
        GENERATE(table<std::string_view, std::string_view, test::rust::parts, test::rust::parts>({
            {"", ",", {""}, {""}},
            {"a,b,c", ",", {"a", "b", "c"}, {"c", "b", "a"}},
            {",a,", ",", {"", "a", ""}, {"", "a", ""}},
            {"a<>b", "<>", {"a", "b"}, {"b", "a"}},
            {"aaa", "aa", {"", "a"}, {"", "a"}},
            {"abc", "", {"", "a", "b", "c", ""}, {"", "c", "b", "a", ""}},
            {"", "", {"", ""}, {"", ""}},
        }));
    CAPTURE(str, sep);

    CHECK_THAT(TestType::split(str, sep), RangeEquals(left));
    CHECK_THAT(TestType::rsplit(str, sep), RangeEquals(right));
    if (sep.size() == 1)
    {
        CHECK_THAT(TestType::split(str, sep[0]), RangeEquals(left));
        CHECK_THAT(TestType::rsplit(str, sep[0]), RangeEquals(right));
    }
}

TEMPLATE_TEST_CASE("splitn", "[rust][string]", test::rust::owning, test::rust::viewing)
{
    const auto [n, left, right] =
        GENERATE(table<std::size_t, test::rust::parts, test::rust::parts>({
            {0, {}, {}},
            {1, {"a,b,c"}, {"a,b,c"}},
            {2, {"a", "b,c"}, {"c", "a,b"}},
            {3, {"a", "b", "c"}, {"c", "b", "a"}},
            {500, {"a", "b", "c"}, {"c", "b", "a"}},
        }));
    CAPTURE(n);

    CHECK_THAT(TestType::splitn("a,b,c", n, ','), RangeEquals(left));
    CHECK_THAT(TestType::rsplitn("a,b,c", n, ","), RangeEquals(right));
}

TEMPLATE_TEST_CASE("split terminator", "[rust][string]", test::rust::owning, test::rust::viewing)
{
    const auto [str, inclusive, left, right] =
        GENERATE(table<std::string_view, test::rust::parts, test::rust::parts, test::rust::parts>({
            {"", {}, {}, {}},
            {"a.b", {"a.", "b"}, {"a", "b"}, {"b", "a"}},
            {"a.b.", {"a.", "b."}, {"a", "b"}, {"b", "a"}},
            {"a..", {"a.", "."}, {"a", ""}, {"", "a"}},
        }));
    CAPTURE(str);

    CHECK_THAT(TestType::split_inclusive(str, '.'), RangeEquals(inclusive));
    CHECK_THAT(TestType::split_terminator(str, '.'), RangeEquals(left));
    CHECK_THAT(TestType::rsplit_terminator(str, '.'), RangeEquals(right));
}

TEMPLATE_TEST_CASE("split once", "[rust][string]", test::rust::owning, test::rust::viewing)
{
    using test::rust::pair;
    using test::rust::view;

    CHECK(view(TestType::split_once("a=b=c", '=')) == pair{"a", "b=c"});
    CHECK(view(TestType::rsplit_once("a=b=c", "=")) == pair{"a=b", "c"});
    CHECK_FALSE(TestType::split_once("abc", '='));
    CHECK_FALSE(TestType::rsplit_once("", "="));
}

TEMPLATE_TEST_CASE("split at", "[rust][string]", test::rust::owning, test::rust::viewing)
{
    using test::rust::pair;
    using test::rust::view;

    CHECK(view(TestType::split_at_checked("abc", 0)) == pair{"", "abc"});
    CHECK(view(TestType::split_at_checked("abc", 3)) == pair{"abc", ""});
    CHECK_FALSE(TestType::split_at_checked("abc", 4));
    CHECK_FALSE(TestType::split_at_checked("é", 1));
    CHECK_THROWS_AS(TestType::split_at("abc", 4), std::out_of_range);
}

TEST_CASE("split at mut", "[rust][string]")
{
    std::string str = "abc";
    const auto [first, second] = ztd::rust::split_at_mut(str, 1);
    first[0] = 'A';
    second[0] = 'B';

    CHECK(str == "ABc");
    CHECK_FALSE(ztd::rust::split_at_mut_checked(str, 4));
    CHECK_THROWS_AS(ztd::rust::split_at_mut(str, 4), std::out_of_range);
}

TEMPLATE_TEST_CASE("split whitespace", "[rust][string]", test::rust::owning, test::rust::viewing)
{
    const auto [str, unicode, ascii] =
        GENERATE(table<std::string_view, test::rust::parts, test::rust::parts>({
            {"", {}, {}},
            {" \t\r\n ", {}, {}},
            {" a  b\n", {"a", "b"}, {"a", "b"}},
            {"a\vb", {"a", "b"}, {"a\vb"}},
            {"é\u3000화", {"é", "화"}, {"é\u3000화"}},
        }));
    CAPTURE(str);

    CHECK_THAT(TestType::split_whitespace(str), RangeEquals(unicode));
    CHECK_THAT(TestType::split_ascii_whitespace(str), RangeEquals(ascii));
}

TEMPLATE_TEST_CASE("split empty pattern", "[rust][string]", test::rust::owning, test::rust::viewing)
{
    CHECK_THAT(TestType::splitn("é화a", 3, ""), RangeEquals(test::rust::parts{"", "é", "화a"}));
    CHECK_THAT(TestType::rsplitn("é화a", 3, ""), RangeEquals(test::rust::parts{"", "a", "é화"}));
    CHECK_THAT(TestType::split_inclusive("é화", ""), RangeEquals(test::rust::parts{"", "é", "화"}));
    CHECK_THAT(TestType::split_inclusive("", ""), RangeEquals(test::rust::parts{""}));
    CHECK_THAT(TestType::split_terminator("ab", ""), RangeEquals(test::rust::parts{"", "a", "b"}));
    CHECK_THAT(TestType::rsplit_terminator("ab", ""), RangeEquals(test::rust::parts{"b", "a", ""}));
}
