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

#include <cstddef>
#include <cstdint>

#include "ztd/detail/string/python.hxx"

#include <catch2/catch_test_macros.hpp>
#include <catch2/generators/catch_generators.hpp>

TEST_CASE("justify", "[python][string]")
{
    const auto [str, width, left, right, centered] = GENERATE(
        table<std::string_view, std::size_t, std::string_view, std::string_view, std::string_view>({
            {"", 4, "----", "----", "----"},
            {"even", 10, "even------", "------even", "---even---"},
            {"even", 9, "even-----", "-----even", "---even--"},
            {"odd", 5, "odd--", "--odd", "-odd-"},
            {"odd", 10, "odd-------", "-------odd", "---odd----"},
            {"string", 6, "string", "string", "string"},
            {"string", 0, "string", "string", "string"},
        }));
    CAPTURE(str, width);

    CHECK(ztd::python::ljust(str, ztd::usize{width}, '-') == left);
    CHECK(ztd::python::rjust(str, ztd::usize{width}, '-') == right);
    CHECK(ztd::python::center(str, ztd::u32{static_cast<std::uint32_t>(width)}, '-') == centered);
}

TEST_CASE("zfill", "[python][string]")
{
    const auto [str, wanted] = GENERATE(table<std::string_view, std::string_view>({
        {"", "000000"},
        {"abc", "000abc"},
        {"420", "000420"},
        {"+42", "+00042"},
        {"-42", "-00042"},
        {"+", "+00000"},
        {"-", "-00000"},
        {"string", "string"},
        {"longer string", "longer string"},
    }));
    CAPTURE(str);

    CHECK(ztd::python::zfill(str, 6_usize) == wanted);
}
