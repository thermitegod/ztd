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

namespace
{
struct expected
{
    std::string_view str;
    bool alnum{false};
    bool alpha{false};
    bool decimal{false};
    bool lower{false};
    bool upper{false};
    bool title{false};
    bool space{false};
};
} // namespace

TEST_CASE("predicates", "[string]")
{
    const auto e = GENERATE(values<expected>({
        {.str = ""},
        {.str = "string", .alnum = true, .alpha = true, .lower = true},
        {.str = "STRING", .alnum = true, .alpha = true, .upper = true},
        {.str = "1234567890", .alnum = true, .decimal = true},
        {.str = "abc123", .alnum = true, .lower = true},
        {.str = "!@#$%^&*()"},
        {.str = "a b!", .lower = true},
        {.str = "A B!", .upper = true, .title = true},
        {.str = "A String A", .title = true},
        {.str = "A string"},
        {.str = "They'Re Bill'S", .title = true},
        {.str = " \t\r\n\f", .space = true},
        {.str = " a ", .lower = true},
        {.str = "ß"},
    }));
    CAPTURE(e.str);

    CHECK(ztd::isalnum(e.str) == e.alnum);
    CHECK(ztd::isalpha(e.str) == e.alpha);
    CHECK(ztd::isdecimal(e.str) == e.decimal);
    CHECK(ztd::isdigit(e.str) == e.decimal);
    CHECK(ztd::isnumeric(e.str) == e.decimal);
    CHECK(ztd::islower(e.str) == e.lower);
    CHECK(ztd::isupper(e.str) == e.upper);
    CHECK(ztd::istitle(e.str) == e.title);
    CHECK(ztd::isspace(e.str) == e.space);
}

TEST_CASE("isascii", "[string]")
{
    for (int i = 0; i < 256; ++i)
    {
        const char c = static_cast<char>(i);
        CAPTURE(i);
        CHECK(ztd::isascii({&c, 1}) == (i < 128));
    }
    CHECK(ztd::isascii(""));
}
