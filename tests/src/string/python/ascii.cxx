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

namespace test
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
} // namespace test

TEST_CASE("predicates", "[python][string]")
{
    const auto e = GENERATE(values<test::expected>({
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

    CHECK(ztd::python::isalnum(e.str) == e.alnum);
    CHECK(ztd::python::isalpha(e.str) == e.alpha);
    CHECK(ztd::python::isdecimal(e.str) == e.decimal);
    CHECK(ztd::python::isdigit(e.str) == e.decimal);
    CHECK(ztd::python::isnumeric(e.str) == e.decimal);
    CHECK(ztd::python::islower(e.str) == e.lower);
    CHECK(ztd::python::isupper(e.str) == e.upper);
    CHECK(ztd::python::istitle(e.str) == e.title);
    CHECK(ztd::python::isspace(e.str) == e.space);
}

TEST_CASE("isascii", "[python][string]")
{
    for (std::int32_t i = 0; i < 256; ++i)
    {
        const char c = static_cast<char>(i);
        CAPTURE(i);
        CHECK(ztd::python::isascii({&c, 1}) == (i < 128));
    }
    CHECK(ztd::python::isascii(""));
}
