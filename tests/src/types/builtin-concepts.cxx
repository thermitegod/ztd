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

#include <tuple>
#include <type_traits>

#include <cstddef>
#include <cstdint>

#include "utils/types.hxx"

#include "ztd/detail/concepts.hxx"
#include "ztd/detail/types.hxx"

#include <catch2/catch_template_test_macros.hpp>

TEMPLATE_LIST_TEST_CASE("is_character", "[type_traits]", test::builtin_characters)
{
    STATIC_REQUIRE(ztd::is_character<TestType>);
}

TEMPLATE_LIST_TEST_CASE("is_boolean", "[type_traits]", test::builtin_booleans)
{
    STATIC_REQUIRE(ztd::is_boolean<TestType>);
}

TEMPLATE_LIST_TEST_CASE("is_builtin_floating_standard", "[type_traits]",
                        test::builtin_floating_standard)
{
    STATIC_REQUIRE(ztd::is_builtin_floating_standard<TestType>);
}

TEMPLATE_LIST_TEST_CASE("is_builtin_floating_extended", "[type_traits]",
                        test::builtin_floating_extended)
{
    STATIC_REQUIRE(ztd::is_builtin_floating_extended<TestType>);
}

TEMPLATE_LIST_TEST_CASE("is_builtin_floating", "[type_traits]", test::builtin_floating)
{
    STATIC_REQUIRE(ztd::is_builtin_floating<TestType>);
}

TEMPLATE_LIST_TEST_CASE("is_builtin_integer", "[type_traits]", test::builtin_integers)
{
    STATIC_REQUIRE(ztd::is_builtin_integer<TestType>);
}

TEMPLATE_LIST_TEST_CASE("is_builtin_signed_integer", "[type_traits]", test::builtin_integers)
{
    STATIC_REQUIRE(ztd::is_builtin_signed_integer<TestType> == std::is_signed_v<TestType>);
}

TEMPLATE_LIST_TEST_CASE("is_builtin_unsigned_integer", "[type_traits]", test::builtin_integers)
{
    STATIC_REQUIRE(ztd::is_builtin_unsigned_integer<TestType> == std::is_unsigned_v<TestType>);
}

TEMPLATE_LIST_TEST_CASE("builtin integer traits reject other types", "[type_traits]",
                        test::not_integers)
{
    STATIC_REQUIRE_FALSE(ztd::is_builtin_integer<TestType>);
    STATIC_REQUIRE_FALSE(ztd::is_builtin_signed_integer<TestType>);
    STATIC_REQUIRE_FALSE(ztd::is_builtin_unsigned_integer<TestType>);
}
