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

#include <type_traits>

#include "utils/types.hxx"

#include "ztd/detail/types.hxx"

#include <catch2/catch_template_test_macros.hpp>
#include <catch2/catch_test_macros.hpp>

TEMPLATE_LIST_TEST_CASE("type_traits", "[integer][type_traits]", test::integers)
{
    using V = TestType::value_type;

    STATIC_REQUIRE(ztd::is_arithmetic<TestType>);
    STATIC_REQUIRE(ztd::is_integer<TestType>);
    STATIC_REQUIRE(!ztd::is_floating<TestType>);

    STATIC_REQUIRE(ztd::is_signed_integer<TestType> == std::is_signed_v<V>);
    STATIC_REQUIRE(ztd::is_unsigned_integer<TestType> == std::is_unsigned_v<V>);
}
