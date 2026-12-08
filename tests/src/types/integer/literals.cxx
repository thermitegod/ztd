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

#include <concepts>

#include "ztd/detail/types.hxx"

#include <catch2/catch_test_macros.hpp>

namespace test
{
template<typename T>
[[nodiscard]] static constexpr bool
check_literal(auto literal, std::int32_t expected) noexcept
{
    static_assert(std::same_as<T, decltype(literal)>);
    return literal == expected;
}
} // namespace test

using namespace ztd::literals::type_literals;

TEST_CASE("literals", "[integer][literals]")
{
    SECTION("i8")
    {
        STATIC_REQUIRE(test::check_literal<ztd::i8>(1_i8, 1));
        STATIC_REQUIRE(test::check_literal<ztd::i8>(-1_i8, -1));
    }

    SECTION("i16")
    {
        STATIC_REQUIRE(test::check_literal<ztd::i16>(1_i16, 1));
        STATIC_REQUIRE(test::check_literal<ztd::i16>(-1_i16, -1));
    }

    SECTION("i32")
    {
        STATIC_REQUIRE(test::check_literal<ztd::i32>(1_i32, 1));
        STATIC_REQUIRE(test::check_literal<ztd::i32>(-1_i32, -1));
    }

    SECTION("i64")
    {
        STATIC_REQUIRE(test::check_literal<ztd::i64>(1_i64, 1));
        STATIC_REQUIRE(test::check_literal<ztd::i64>(-1_i64, -1));
    }

    SECTION("isize")
    {
        STATIC_REQUIRE(test::check_literal<ztd::isize>(1_isize, 1));
        STATIC_REQUIRE(test::check_literal<ztd::isize>(-1_isize, -1));
    }

    SECTION("u8")
    {
        STATIC_REQUIRE(test::check_literal<ztd::u8>(1_u8, 1));
    }

    SECTION("u16")
    {
        STATIC_REQUIRE(test::check_literal<ztd::u16>(1_u16, 1));
    }

    SECTION("u32")
    {
        STATIC_REQUIRE(test::check_literal<ztd::u32>(1_u32, 1));
    }

    SECTION("u64")
    {
        STATIC_REQUIRE(test::check_literal<ztd::u64>(1_u64, 1));
    }

    SECTION("usize")
    {
        STATIC_REQUIRE(test::check_literal<ztd::usize>(1_usize, 1));
    }
}
