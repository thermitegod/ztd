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

#include "ztd/detail/string/python.hxx"

#include <catch2/catch_test_macros.hpp>
#include <catch2/generators/catch_generators.hpp>

TEST_CASE("case conversion", "[python][string]")
{
    const auto [str, lower, upper, swapped] =
        GENERATE(table<std::string_view, std::string_view, std::string_view, std::string_view>({
            {"", "", "", ""},
            {"String 123", "string 123", "STRING 123", "sTRING 123"},
            {"StRiNg", "string", "STRING", "sTrInG"},
            {"@A@a@[`{", "@a@a@[`{", "@A@A@[`{", "@a@A@[`{"},
            {"化粧室はどこですか",
             "化粧室はどこですか",
             "化粧室はどこですか",
             "化粧室はどこですか"},
            {"화장실이 어디야", "화장실이 어디야", "화장실이 어디야", "화장실이 어디야"},
        }));
    CAPTURE(str);

    CHECK(ztd::python::lower(str) == lower);
    CHECK(ztd::python::upper(str) == upper);
    CHECK(ztd::python::swapcase(str) == swapped);
}

TEST_CASE("capitalize and title", "[python][string]")
{
    const auto [str, capitalized, titled] =
        GENERATE(table<std::string_view, std::string_view, std::string_view>({
            {"", "", ""},
            {" a b.", " a b.", " A B."},
            {"aAaA BbBb", "Aaaa bbbb", "Aaaa Bbbb"},
            {"they're from the UK", "They're from the uk", "They'Re From The Uk"},
        }));
    CAPTURE(str);

    CHECK(ztd::python::capitalize(str) == capitalized);
    CHECK(ztd::python::title(str) == titled);
}

TEST_CASE("case constexpr support", "[python][string]")
{
    STATIC_CHECK(ztd::python::lower("AbC") == "abc");
    STATIC_CHECK(ztd::python::upper("AbC") == "ABC");
    STATIC_CHECK(ztd::python::title("a bc") == "A Bc");
}
