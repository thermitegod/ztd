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
using parts = std::vector<std::string_view>;

TEMPLATE_TEST_CASE("split", "[string]", utils::owning, utils::viewing)
{
    const auto [str, sep, wanted] = GENERATE(table<std::string_view, std::string_view, parts>({
        {"foo foo foo", " ", {"foo", "foo", "foo"}},
        {"", ",", {""}},
        {",test,test", ",", {"", "test", "test"}},
        {"test,test,", ",", {"test", "test", ""}},
        {"test,,,test", ",", {"test", "", "", "test"}},
        {"test|test", ",", {"test|test"}},
        {"a,b,c", "", {"a,b,c"}},
        {"/home/user/download", "/", {"", "home", "user", "download"}},
    }));
    CAPTURE(str, sep);

    CHECK_THAT(TestType::split(str, sep), RangeEquals(wanted));
    CHECK_THAT(TestType::rsplit(str, sep), RangeEquals(wanted));
}

TEMPLATE_TEST_CASE("split maxsplit", "[string]", utils::owning, utils::viewing)
{
    const auto sep = GENERATE(as<std::string_view>{}, ",", "<>", "<=>");
    const auto [maxsplit, left, right] = GENERATE(table<int, parts, parts>({
        {-1, {"a", "b", "c", "d"}, {"a", "b", "c", "d"}},
        {0, {"a,b,c,d"}, {"a,b,c,d"}},
        {1, {"a", "b,c,d"}, {"a,b,c", "d"}},
        {2, {"a", "b", "c,d"}, {"a,b", "c", "d"}},
        {3, {"a", "b", "c", "d"}, {"a", "b", "c", "d"}},
        {500, {"a", "b", "c", "d"}, {"a", "b", "c", "d"}},
    }));
    CAPTURE(sep, maxsplit);

    const auto str = utils::with_sep("a,b,c,d", sep);
    const std::string_view view = str;

    CHECK_THAT(TestType::split(view, sep, ztd::i32{maxsplit}),
               RangeEquals(utils::with_sep(left, sep)));
    CHECK_THAT(TestType::rsplit(view, sep, ztd::i32{maxsplit}),
               RangeEquals(utils::with_sep(right, sep)));
}

TEMPLATE_TEST_CASE("splitlines", "[string]", utils::owning, utils::viewing)
{
    const auto [str, keepends, wanted] = GENERATE(table<std::string_view, bool, parts>({
        {"", false, {}},
        {"foo\nfoo", false, {"foo", "foo"}},
        {"ab c\n\nde fg\rkl\r\n", false, {"ab c", "", "de fg", "kl"}},
        {"ab c\n\nde fg\rkl\r\n", true, {"ab c\n", "\n", "de fg\r", "kl\r\n"}},
        {"a\r\nb\nc", true, {"a\r\n", "b\n", "c"}},
        {"é\n화장실", false, {"é", "화장실"}},
        {"a\u0085b\u2028c\u2029d", false, {"a", "b", "c", "d"}},
        {"a\u2028b", true, {"a\u2028", "b"}},
        {"a\vb\fc\x1c"
         "d",
         false,
         {"a", "b", "c", "d"}},
        {"truncated \xE2\x80", false, {"truncated \xE2\x80"}},
    }));
    CAPTURE(str, keepends);

    CHECK_THAT(TestType::splitlines(str, keepends), RangeEquals(wanted));
}
