/**
 * Copyright (C) 2025 Brandon Zorn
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
#include <format>

#include <cstdint>

#include "integer/utils/printing.hxx"

#include "ztd/detail/types.hxx"

#include <catch2/catch_test_macros.hpp>

namespace test::custom
{
namespace detail
{
struct custom_tag;

using cint = ztd::basic_integer_tag<std::uint32_t, custom_tag, true>;
using cuint = ztd::basic_integer_tag<std::uint32_t, custom_tag, false>;
} // namespace detail

using cint = ztd::integer<detail::cint>;
using cuint = ztd::integer<detail::cuint>;

namespace literals
{
consteval cint
operator""_cint(unsigned long long v)
{
    return cint::strict_create(v);
}

consteval cuint
operator""_cuint(unsigned long long v)
{
    return cuint::strict_create(v);
}
} // namespace literals
} // namespace test::custom

TEST_CASE("custom type basic", "[integer][custom]")
{
    using namespace test::custom;
    using namespace test::custom::literals;

    STATIC_REQUIRE_FALSE(std::same_as<cint, ztd::u32>);
    STATIC_REQUIRE_FALSE(std::same_as<cuint, ztd::i32>);

    cint x;
    cuint y;

    CHECK(x.add(1_cint) == 1_cint);
    CHECK(y.add(1_cuint) == 1_cuint);
}

TEST_CASE("custom type literals", "[integer][custom]")
{
    using namespace test::custom;
    using namespace test::custom::literals;

    constexpr auto x = 42_cint;
    constexpr auto y = 42_cuint;

    STATIC_REQUIRE(std::same_as<const cint, decltype(x)>);
    STATIC_REQUIRE(std::same_as<const cuint, decltype(y)>);

    CHECK(x == 42);
    CHECK(y == 42);
}

TEST_CASE("custom type traits", "[integer][custom]")
{
    using namespace test::custom;

    STATIC_REQUIRE(ztd::is_arithmetic<cuint>);
    STATIC_REQUIRE(ztd::is_integer<cuint>);
    STATIC_REQUIRE_FALSE(ztd::is_floating<cuint>);
    STATIC_REQUIRE_FALSE(ztd::is_signed_integer<cuint>);
    STATIC_REQUIRE(ztd::is_unsigned_integer<cuint>);

    STATIC_REQUIRE(ztd::is_arithmetic<cint>);
    STATIC_REQUIRE(ztd::is_integer<cint>);
    STATIC_REQUIRE_FALSE(ztd::is_floating<cint>);
    STATIC_REQUIRE(ztd::is_signed_integer<cint>);
    STATIC_REQUIRE_FALSE(ztd::is_unsigned_integer<cint>);
}

TEST_CASE("custom type std::formatter", "[integer][custom]")
{
    using namespace test::custom;
    using namespace test::custom::literals;

    CHECK(std::format("{}", 42_cint) == "42");
    CHECK(std::format("{}", 42_cuint) == "42");
}
