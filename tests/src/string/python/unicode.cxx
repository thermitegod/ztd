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

#include <ranges>
#include <string>

#include "utils/string.hxx"

#include <catch2/catch_template_test_macros.hpp>

TEMPLATE_TEST_CASE("strip unicode chars", "[python][string]", test::python::owning,
                   test::python::viewing)
{
    CHECK(TestType::lstrip("éêé", "é") == "êé");
    CHECK(TestType::rstrip("éêé", "é") == "éê");
    CHECK(TestType::strip("éêé", "é") == "ê");
    CHECK(TestType::strip("화éaé화", "é화") == "a");
}

TEST_CASE("justify unicode", "[python][string]")
{
    CHECK(ztd::python::ljust("é", 3_usize, '-') == "é--");
    CHECK(ztd::python::rjust("é", 3_usize, '-') == "--é");
    CHECK(ztd::python::center("é", 4_u32, '-') == "-é--");
    CHECK(ztd::python::zfill("-é", 4_usize) == "-00é");
    CHECK(ztd::python::expandtabs("é\tx", 4_u32) == "é   x");
}

TEST_CASE("count empty", "[python][string]")
{
    CHECK(ztd::python::count("", "") == 1_u64);
    CHECK(ztd::python::count("é화", "") == 3_u64);
    CHECK(ztd::python::count("abc", "", 1_usize, 2_usize) == 2_u64);
    CHECK(ztd::python::count("abc", "", 3_usize) == 1_u64);
    CHECK(ztd::python::count("abc", "", 4_usize) == 0_u64);
}

TEST_CASE("replace unicode", "[python][string]")
{
    CHECK(ztd::python::replace("é화", "", "-") == "-é-화-");
}

TEST_CASE("case digits", "[python][string]")
{
    CHECK(ztd::python::capitalize("1aBC") == "1abc");
    CHECK(ztd::python::title("a1b") == "A1B");
}

TEST_CASE("join input range", "[python][string]")
{
    auto numbers = std::views::iota(1, 4) |
                   std::views::transform([](const std::int32_t i) { return std::to_string(i); });

    CHECK(ztd::python::join(numbers, ",") == "1,2,3");
}
