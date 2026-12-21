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
#include <format>
#include <string_view>

#include "utils/string.hxx"

#include <catch2/catch_template_test_macros.hpp>
#include <catch2/generators/catch_generators.hpp>
#include <catch2/matchers/catch_matchers_range_equals.hpp>

using Catch::Matchers::RangeEquals;

TEMPLATE_TEST_CASE("partition", "[python][string]", test::python::owning, test::python::viewing)
{
    using triple = std::array<std::string_view, 3>;

    const auto [str, sep, first, last] =
        GENERATE(table<std::string_view, std::string_view, triple, triple>({
            {"a$b$c", "$", {"a", "$", "b$c"}, {"a$b", "$", "c"}},
            {"", "$", {"", "", ""}, {"", "", ""}},
            {"a$b", "^", {"a$b", "", ""}, {"", "", "a$b"}},
            {"test.tar.tar.test",
             ".tar.",
             {"test", ".tar.", "tar.test"},
             {"test.tar", ".tar.", "test"}},
        }));
    CAPTURE(str, sep);

    const auto left = TestType::partition(str, sep);
    const auto right = TestType::rpartition(str, sep);
    CHECK_THAT(left, RangeEquals(first));
    CHECK_THAT(right, RangeEquals(last));
    CHECK(std::format("{}{}{}", left[0], left[1], left[2]) == str);
    CHECK(std::format("{}{}{}", right[0], right[1], right[2]) == str);

    if (sep.size() == 1)
    {
        CHECK_THAT(TestType::partition(str, sep[0]), RangeEquals(first));
        CHECK_THAT(TestType::rpartition(str, sep[0]), RangeEquals(last));
    }
}

TEMPLATE_TEST_CASE("partition empty sep", "[python][string]", test::python::owning,
                   test::python::viewing)
{
    CHECK_THROWS_AS(TestType::partition("a$b", ""), std::invalid_argument);
    CHECK_THROWS_AS(TestType::rpartition("a$b", ""), std::invalid_argument);
}
