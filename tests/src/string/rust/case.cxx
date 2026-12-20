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

#include <string>
#include <string_view>

#include "ztd/detail/string/rust.hxx"

#include <catch2/catch_test_macros.hpp>
#include <catch2/generators/catch_generators.hpp>

TEST_CASE("case conversion", "[rust][string]")
{
    const auto [str, lower, upper, titled] =
        GENERATE(table<std::string_view, std::string_view, std::string_view, std::string_view>({
            {"", "", "", ""},
            {"StRiNg 123", "string 123", "STRING 123", "String 123"},
            {"they're", "they're", "THEY'RE", "They'Re"},
            {"화장실", "화장실", "화장실", "화장실"},
        }));
    CAPTURE(str);

    CHECK(ztd::rust::to_lowercase(str) == lower);
    CHECK(ztd::rust::to_uppercase(str) == upper);
    CHECK(ztd::rust::word_to_titlecase(str) == titled);

    std::string copy(str);
    ztd::rust::make_ascii_lowercase(copy);
    CHECK(copy == lower);
    ztd::rust::make_ascii_uppercase(copy);
    CHECK(copy == upper);
}

TEST_CASE("ascii", "[rust][string]")
{
    CHECK(ztd::rust::is_ascii(""));
    CHECK(ztd::rust::is_ascii("abc\x7f"));
    CHECK_FALSE(ztd::rust::is_ascii("é"));
    CHECK(ztd::rust::eq_ignore_ascii_case("AbC", "aBc"));
    CHECK_FALSE(ztd::rust::eq_ignore_ascii_case("abc", "ab"));
    CHECK_FALSE(ztd::rust::eq_ignore_case_unnormalized("É", "é"));
}

TEST_CASE("is_char_boundary", "[rust][string]")
{
    const auto [str, pos, wanted] = GENERATE(table<std::string_view, std::size_t, bool>({
        {"", 0, true},      {"", 1, false},    {"abc", 0, true},   {"abc", 2, true},
        {"abc", 3, true},   {"abc", 4, false}, {"é", 0, true},     {"é", 1, false},
        {"é", 2, true},     {"화", 1, false},  {"화", 2, false},   {"화", 3, true},
        {"🍑", 1, false},   {"🍑", 2, false},  {"🍑", 3, false},   {"🍑", 4, true},
        {"aé화", 1, true},  {"aé화", 3, true}, {"aé화", 4, false}, {"a\x80", 1, false},
        {"a\xFF", 1, true},
    }));
    CAPTURE(str, pos);

    CHECK(ztd::rust::is_char_boundary(str, pos) == wanted);
}

TEST_CASE("constexpr support", "[rust][string]")
{
    STATIC_CHECK(ztd::rust::to_uppercase("abc") == "ABC");
    STATIC_CHECK(ztd::rust::views::trim(" a ") == "a");
    STATIC_CHECK(ztd::rust::views::split("a,b", ',').size() == 2);
}
