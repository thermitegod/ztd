/**
 * Copyright (C) 2025 Brandon Zorn <brandonzorn@cock.li>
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

#include <format>

#include <cstdint>

#include <doctest/doctest.h>

#include "ztd/detail/types.hxx"

namespace custom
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
} // namespace custom

TEST_SUITE("custom types")
{
    using namespace custom;
    using namespace custom::literals;

    TEST_CASE("basic")
    {
        CHECK_FALSE(std::same_as<cint, ztd::u32>);
        CHECK_FALSE(std::same_as<cuint, ztd::i32>);

        cint x;
        cuint y;

        CHECK(x.add(1_cint) == 1_cint);
        CHECK(y.add(1_cuint) == 1_cuint);
    }

    TEST_CASE("literals")
    {
        auto x = 42_cint;
        auto y = 42_cuint;

        CHECK(x == 42);
        CHECK(y == 42);

        CHECK(std::same_as<cint, decltype(x)>);
        CHECK(std::same_as<cuint, decltype(y)>);
    }

    TEST_CASE("ztd type traits")
    {
        CHECK(ztd::is_arithmetic<cuint>);
        CHECK(ztd::is_integer<cuint>);
        CHECK_FALSE(ztd::is_floating<cuint>);
        CHECK_FALSE(ztd::is_signed_integer<cuint>);
        CHECK(ztd::is_unsigned_integer<cuint>);

        CHECK(ztd::is_arithmetic<cint>);
        CHECK(ztd::is_integer<cint>);
        CHECK_FALSE(ztd::is_floating<cint>);
        CHECK(ztd::is_signed_integer<cint>);
        CHECK_FALSE(ztd::is_unsigned_integer<cint>);
    }

    TEST_CASE("std::formatter")
    {
        auto x = 42_cint;
        auto y = 42_cuint;

        auto sx = std::format("{}", x);
        auto sy = std::format("{}", y);

        CHECK(sx == "42");
        CHECK(sy == "42");
    }
}
