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
#include <format>
#include <string_view>

#include "ztd/detail/types.hxx"

#include <catch2/catch_template_test_macros.hpp>

namespace test
{
// clang-format off
struct u8_case { using type = ztd::u8; static consteval type make() { return 100_u8; } };
struct u16_case { using type = ztd::u16; static consteval type make() { return 100_u16; } };
struct u32_case { using type = ztd::u32; static consteval type make() { return 100_u32; } };
struct u64_case { using type = ztd::u64; static consteval type make() { return 100_u64; } };
struct usize_case { using type = ztd::usize; static consteval type make() { return 100_usize; } };

struct i8_case { using type = ztd::i8; static consteval type make() { return 100_i8; } static consteval type negative() { return -100_i8; } };
struct i16_case { using type = ztd::i16; static consteval type make() { return 100_i16; } static consteval type negative() { return -100_i16; } };
struct i32_case { using type = ztd::i32; static consteval type make() { return 100_i32; } static consteval type negative() { return -100_i32; } };
struct i64_case { using type = ztd::i64; static consteval type make() { return 100_i64; } static consteval type negative() { return -100_i64; } };
struct isize_case { using type = ztd::isize; static consteval type make() { return 100_isize; } static consteval type negative() { return -100_isize; } };
// clang-format on

using signed_types = std::tuple<i8_case, i16_case, i32_case, i64_case, isize_case>;
using unsigned_types = std::tuple<u8_case, u16_case, u32_case, u64_case, usize_case>;
using all_types =
    decltype(std::tuple_cat(std::declval<signed_types>(), std::declval<unsigned_types>()));
} // namespace test

TEMPLATE_LIST_TEST_CASE("literal type", "[types]", test::all_types)
{
    using type = TestType::type;

    STATIC_CHECK(std::same_as<decltype(TestType::make()), type>);

    auto x = TestType::make();
    STATIC_CHECK(std::same_as<decltype(x), type>);

    const auto y = TestType::make();
    STATIC_CHECK(std::same_as<decltype(y), const type>);
}

TEMPLATE_LIST_TEST_CASE("literal format", "[types]", test::all_types)
{
    CHECK(std::format("{}", TestType::make()) == "100");

    const auto x = TestType::make();
    CHECK(std::format("{}", x) == "100");
}

TEMPLATE_LIST_TEST_CASE("negative literal", "[types]", test::signed_types)
{
    CHECK(std::format("{}", TestType::negative()) == "-100");
    CHECK(TestType::negative() < TestType::make());
}

TEMPLATE_LIST_TEST_CASE("numeric traits unsigned", "[types]", test::unsigned_types)
{
    using type = TestType::type;

    STATIC_CHECK(ztd::is_arithmetic<type>);
    STATIC_CHECK(ztd::is_integer<type>);
    STATIC_CHECK(ztd::is_unsigned_integer<type>);
    STATIC_CHECK_FALSE(ztd::is_signed_integer<type>);
    STATIC_CHECK_FALSE(ztd::is_floating<type>);
}

TEMPLATE_LIST_TEST_CASE("numeric traits signed", "[types]", test::signed_types)
{
    using type = TestType::type;

    STATIC_CHECK(ztd::is_arithmetic<type>);
    STATIC_CHECK(ztd::is_integer<type>);
    STATIC_CHECK(ztd::is_signed_integer<type>);
    STATIC_CHECK_FALSE(ztd::is_unsigned_integer<type>);
    STATIC_CHECK_FALSE(ztd::is_floating<type>);
}

TEST_CASE("numeric traits other types", "[types]")
{
    STATIC_CHECK_FALSE(ztd::is_arithmetic<std::int32_t>);
    STATIC_CHECK_FALSE(ztd::is_integer<std::uint32_t>);
    STATIC_CHECK_FALSE(ztd::is_floating<double>);
    STATIC_CHECK_FALSE(ztd::is_arithmetic<std::string_view>);
}

TEST_CASE("aliases are distinct types", "[types]")
{
    STATIC_CHECK_FALSE(std::same_as<ztd::u32, ztd::i32>);
    STATIC_CHECK_FALSE(std::same_as<ztd::u64, ztd::usize>);
    STATIC_CHECK_FALSE(std::same_as<ztd::i64, ztd::isize>);
}
