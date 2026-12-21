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

#include <stdexcept>
#include <string_view>
#include <vector>

#include "utils/string.hxx"

#include <catch2/catch_template_test_macros.hpp>
#include <catch2/generators/catch_generators.hpp>
#include <catch2/matchers/catch_matchers_range_equals.hpp>

using Catch::Matchers::RangeEquals;

TEMPLATE_TEST_CASE("split", "[python][string]", test::python::owning, test::python::viewing)
{
    const auto [str, sep, wanted] =
        GENERATE(table<std::string_view, std::string_view, test::python::parts>({
            {"foo foo foo", " ", {"foo", "foo", "foo"}},
            {"", ",", {""}},
            {",test,test", ",", {"", "test", "test"}},
            {"test,test,", ",", {"test", "test", ""}},
            {"test,,,test", ",", {"test", "", "", "test"}},
            {"test|test", ",", {"test|test"}},
            {"/home/user/download", "/", {"", "home", "user", "download"}},
        }));
    CAPTURE(str, sep);

    CHECK_THAT(TestType::split(str, sep), RangeEquals(wanted));
    CHECK_THAT(TestType::rsplit(str, sep), RangeEquals(wanted));
}

TEMPLATE_TEST_CASE("split empty sep", "[python][string]", test::python::owning,
                   test::python::viewing)
{
    CHECK_THROWS_AS(TestType::split("a,b", ""), std::invalid_argument);
    CHECK_THROWS_AS(TestType::rsplit("a,b", ""), std::invalid_argument);
}

TEMPLATE_TEST_CASE("split overlapping sep", "[python][string]", test::python::owning,
                   test::python::viewing)
{
    CHECK_THAT(TestType::split("aaa", "aa"), RangeEquals(test::python::parts{"", "a"}));
    CHECK_THAT(TestType::rsplit("aaa", "aa"), RangeEquals(test::python::parts{"a", ""}));
}

TEMPLATE_TEST_CASE("split maxsplit", "[python][string]", test::python::owning,
                   test::python::viewing)
{
    const auto sep = GENERATE(as<std::string_view>{}, ",", "<>", "<=>");
    const auto [maxsplit, left, right] =
        GENERATE(table<std::int32_t, test::python::parts, test::python::parts>({
            {-1, {"a", "b", "c", "d"}, {"a", "b", "c", "d"}},
            {0, {"a,b,c,d"}, {"a,b,c,d"}},
            {1, {"a", "b,c,d"}, {"a,b,c", "d"}},
            {2, {"a", "b", "c,d"}, {"a,b", "c", "d"}},
            {3, {"a", "b", "c", "d"}, {"a", "b", "c", "d"}},
            {500, {"a", "b", "c", "d"}, {"a", "b", "c", "d"}},
        }));
    CAPTURE(sep, maxsplit);

    const auto str = test::python::with_sep("a,b,c,d", sep);
    const std::string_view view = str;

    CHECK_THAT(TestType::split(view, sep, ztd::i32{maxsplit}),
               RangeEquals(test::python::with_sep(left, sep)));
    CHECK_THAT(TestType::rsplit(view, sep, ztd::i32{maxsplit}),
               RangeEquals(test::python::with_sep(right, sep)));
}

TEMPLATE_TEST_CASE("splitlines", "[python][string]", test::python::owning, test::python::viewing)
{
    const auto [str, keepends, wanted] =
        GENERATE(table<std::string_view, bool, test::python::parts>({
            {"", false, {}},
            {"\n", false, {""}},
            {"\r\n", true, {"\r\n"}},
            {"foo\nfoo", false, {"foo", "foo"}},
            {"ab c\n\nde fg\rkl\r\n", false, {"ab c", "", "de fg", "kl"}},
            {"ab c\n\nde fg\rkl\r\n", true, {"ab c\n", "\n", "de fg\r", "kl\r\n"}},
            {"a\r\nb\nc", true, {"a\r\n", "b\n", "c"}},
            {"é\n화장실", false, {"é", "화장실"}},
            {"a\u0085b\u2028c\u2029d", false, {"a", "b", "c", "d"}},
            {"a\u2028b", true, {"a\u2028", "b"}},
            {"a\vb\fc\x1c"
             "d\x1d"
             "e\x1e"
             "f",
             false,
             {"a", "b", "c", "d", "e", "f"}},
            {"a\x1f"
             "b",
             false,
             {"a\x1f"
              "b"}},
            {"truncated \xE2\x80", false, {"truncated \xE2\x80"}},
        }));
    CAPTURE(str, keepends);

    CHECK_THAT(TestType::splitlines(str, keepends), RangeEquals(wanted));
}
