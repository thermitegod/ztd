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

#include <limits>

#include <climits>
#include <cstdint>

#include "utils/bits.hxx"
#include "utils/printing.hxx"
#include "utils/types.hxx"
#include "utils/values.hxx"

#include "ztd/detail/types.hxx"

#include <catch2/catch_template_test_macros.hpp>
#include <catch2/catch_test_macros.hpp>

TEMPLATE_LIST_TEST_CASE("MAX", "[integer][limits]", test::integers)
{
    using V = TestType::value_type;

    STATIC_REQUIRE(TestType::MAX() == std::numeric_limits<V>::max());
}

TEMPLATE_LIST_TEST_CASE("MIN", "[integer][limits]", test::integers)
{
    using V = TestType::value_type;

    STATIC_REQUIRE(TestType::MIN() == std::numeric_limits<V>::min());
}

TEMPLATE_LIST_TEST_CASE("BITS", "[integer][limits]", test::integers)
{
    using V = TestType::value_type;

    STATIC_REQUIRE(TestType::BITS() == test::bit_constants<V>::bits);
}

TEMPLATE_LIST_TEST_CASE("size", "[integer][limits]", test::integers)
{
    using V = TestType::value_type;

    STATIC_REQUIRE(sizeof(TestType) == sizeof(V));
    STATIC_REQUIRE(alignof(TestType) == alignof(V));
}
