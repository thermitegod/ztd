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

#include <optional>
#include <string_view>

#include "utils/string.hxx"

#include <catch2/catch_template_test_macros.hpp>
#include <catch2/generators/catch_generators.hpp>
#include <catch2/matchers/catch_matchers_range_equals.hpp>

using Catch::Matchers::RangeEquals;

TEMPLATE_TEST_CASE("split whitespace", "[python][string]", test::python::owning,
                   test::python::viewing)
{
    const auto [str, wanted] = GENERATE(table<std::string_view, test::python::parts>({
        {"", {}},
        {" \t\r\n\v\f ", {}},
        {"a,b,c", {"a,b,c"}},
        {"  a  b c  ", {"a", "b", "c"}},
        {"\u3000a\x1c"
         "b\u00A0",
         {"a", "b"}},
    }));
    CAPTURE(str);

    CHECK_THAT(TestType::split(str), RangeEquals(wanted));
    CHECK_THAT(TestType::rsplit(str), RangeEquals(wanted));
}

TEMPLATE_TEST_CASE("split whitespace maxsplit", "[python][string]", test::python::owning,
                   test::python::viewing)
{
    const auto [maxsplit, left, right] =
        GENERATE(table<std::int32_t, test::python::parts, test::python::parts>({
            {0, {"a  b c  "}, {"  a  b c"}},
            {1, {"a", "b c  "}, {"  a  b", "c"}},
            {2, {"a", "b", "c  "}, {"  a", "b", "c"}},
            {500, {"a", "b", "c"}, {"a", "b", "c"}},
        }));
    CAPTURE(maxsplit);

    CHECK_THAT(TestType::split("  a  b c  ", std::nullopt, ztd::i32{maxsplit}), RangeEquals(left));
    CHECK_THAT(TestType::rsplit("  a  b c  ", std::nullopt, ztd::i32{maxsplit}),
               RangeEquals(right));
}

TEMPLATE_TEST_CASE("strip whitespace", "[python][string]", test::python::owning,
                   test::python::viewing)
{
    const auto [str, left, right, both] =
        GENERATE(table<std::string_view, std::string_view, std::string_view, std::string_view>({
            {"", "", "", ""},
            {" \t\r\n\v\f\x1c\x1d\x1e\x1f", "", "", ""},
            {"  a  ", "a  ", "  a", "a"},
            {"\u3000é\u00A0", "é\u00A0", "\u3000é", "é"},
            {"a\x80 ", "a\x80 ", "a\x80", "a\x80"},
        }));
    CAPTURE(str);

    CHECK(TestType::lstrip(str) == left);
    CHECK(TestType::rstrip(str) == right);
    CHECK(TestType::strip(str) == both);
}

TEST_CASE("isspace", "[python][string]")
{
    CHECK(ztd::python::isspace("\v\x1c\x1f\u0085\u00A0\u3000"));
    CHECK_FALSE(ztd::python::isspace("\u200B"));
    CHECK_FALSE(ztd::python::isspace("\x85"));
}

TEST_CASE("whitespace constexpr support", "[python][string]")
{
    STATIC_CHECK(ztd::python::views::strip(" a ") == "a");
    STATIC_CHECK(ztd::python::views::split(" a b ").size() == 2);
    STATIC_CHECK(ztd::python::views::rsplit("a,b", ",").size() == 2);
}
