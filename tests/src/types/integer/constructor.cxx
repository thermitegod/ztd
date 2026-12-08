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

#include <format>
#include <optional>
#include <type_traits>

#include "utils/printing.hxx"
#include "utils/types.hxx"
#include "utils/values.hxx"

#include "ztd/detail/types.hxx"

#include <catch2/catch_template_test_macros.hpp>
#include <catch2/catch_test_macros.hpp>

namespace test
{
template<typename Integer>
void
check_create(const auto& values) noexcept
{
    using V = Integer::value_type;

    for (const auto v : values)
    {
        CAPTURE(v);
        const auto x = Integer::checked_create(v);

        CHECK(x.has_value() == std::in_range<V>(v));
        if (x)
        {
            CHECK(*x == Integer(static_cast<V>(v)));
        }
        CHECK(Integer::unchecked_create(v) == Integer(static_cast<V>(v)));
        CHECK(Integer::saturating_create(v) == Integer(test::saturate<Integer>(v)));
    }
}
} // namespace test

TEMPLATE_LIST_TEST_CASE("constructor", "[integer][constructor]", test::integers)
{
    using Integer = TestType;

    SECTION("default init value")
    {
        const Integer x;
        CHECK(x == Integer(0));
    }

    SECTION("basic")
    {
        const auto x = Integer(100);
        const auto y = x;

        CHECK(x == y);
        CHECK(Integer(x) == y);
        CHECK(x == Integer(100));
    }

    SECTION("constexpr support")
    {
        STATIC_REQUIRE(Integer() == Integer(0));
        STATIC_REQUIRE(Integer(100) == Integer(100));
    }
}

TEMPLATE_LIST_TEST_CASE("create", "[integer][constructor]", test::integers)
{
    using Integer = TestType;

    SECTION("builtin")
    {
        Integer x = std::int64_t{100};
        CHECK(x == 100);
        x = std::uint8_t{7};
        CHECK(x == 7);
        CHECK(Integer::create(100) == 100);
    }

    SECTION("signed source")
    {
        test::check_create<Integer>(test::builtin_edge_values<std::int64_t>());
    }

    SECTION("unsigned source")
    {
        test::check_create<Integer>(test::builtin_edge_values<std::uint64_t>());
    }
}

TEMPLATE_LIST_TEST_CASE("checked_create", "[integer][constructor]", test::integers)
{
    using Integer = TestType;
    using V = Integer::value_type;

    SECTION("zero")
    {
        const auto x = Integer::checked_create(0);

        REQUIRE(x.has_value());
        CHECK(x.value() == Integer(0));
    }

    SECTION("basic")
    {
        const auto x = Integer::checked_create(100);

        REQUIRE(x.has_value());
        CHECK(x.value() == Integer(100));
    }

    SECTION("negative")
    {
        const auto x = Integer::checked_create(-100);

        if constexpr (std::is_signed_v<V>)
        {
            REQUIRE(x.has_value());
            CHECK(x.value() == Integer(-100));
        }
        else
        {
            CHECK(x == std::nullopt);
        }
    }
}

TEMPLATE_LIST_TEST_CASE("unchecked_create", "[integer][constructor]", test::integers)
{
    using Integer = TestType;
    using V = Integer::value_type;

    SECTION("zero")
    {
        CHECK(Integer::unchecked_create(0) == Integer(0));
    }

    SECTION("basic")
    {
        CHECK(Integer::unchecked_create(100) == Integer(100));
    }

    if constexpr (std::is_signed_v<V>)
    {
        SECTION("negative")
        {
            CHECK(Integer::unchecked_create(-100) == Integer(-100));
        }
    }
}

TEMPLATE_LIST_TEST_CASE("strict_create", "[integer][constructor]", test::integers)
{
    using Integer = TestType;

    SECTION("edge values")
    {
        for (const auto v : test::edge_values<Integer>())
        {
            CAPTURE(+v);
            CHECK(Integer::strict_create(v) == Integer(v));
        }
    }

    SECTION("constexpr support")
    {
        STATIC_REQUIRE(Integer::strict_create(100) == Integer(100));
    }
}

TEMPLATE_LIST_TEST_CASE("saturating_create", "[integer][constructor]", test::integers)
{
    using Integer = TestType;
    using V = Integer::value_type;

    SECTION("zero")
    {
        CHECK(Integer::saturating_create(0) == Integer(0));
    }

    SECTION("basic")
    {
        CHECK(Integer::saturating_create(100) == Integer(100));
    }

    SECTION("negative")
    {
        if constexpr (std::is_signed_v<V>)
        {
            CHECK(Integer::saturating_create(-100) == Integer(-100));
        }
        else
        {
            CHECK(Integer::saturating_create(-100) == Integer(0));
        }
    }
}

TEMPLATE_LIST_TEST_CASE("from_string_radix", "[integer][constructor]", test::integers)
{
    using Integer = TestType;
    using V = Integer::value_type;

    SECTION("zero")
    {
        const auto x = Integer::from_string_radix("0", 16);

        REQUIRE(x.has_value());
        CHECK(x.value() == Integer(0));
    }

    SECTION("positive")
    {
        const auto x = Integer::from_string_radix("f", 16);

        REQUIRE(x.has_value());
        CHECK(x.value() == Integer(15));
    }

    SECTION("negative")
    {
        const auto x = Integer::from_string_radix("-f", 16);

        if constexpr (std::is_signed_v<V>)
        {
            REQUIRE(x.has_value());
            CHECK(x.value() == Integer(-15));
        }
        else
        {
            CHECK_FALSE(x.has_value());
        }
    }

    SECTION("error")
    {
        CHECK_FALSE(Integer::from_string_radix("g", 16).has_value());
    }
}

TEMPLATE_LIST_TEST_CASE("from_string", "[integer][constructor]", test::integers)
{
    using Integer = TestType;
    using V = Integer::value_type;

    SECTION("zero")
    {
        const auto x = Integer::from_string("0");

        REQUIRE(x.has_value());
        CHECK(x.value() == Integer(0));
    }

    SECTION("positive")
    {
        const auto x = Integer::from_string("100");

        REQUIRE(x.has_value());
        CHECK(x.value() == Integer(100));
    }

    SECTION("negative")
    {
        const auto x = Integer::from_string("-100");

        if constexpr (std::is_signed_v<V>)
        {
            REQUIRE(x.has_value());
            CHECK(x.value() == Integer(-100));
        }
        else
        {
            CHECK_FALSE(x.has_value());
        }
    }

    SECTION("error")
    {
        CHECK_FALSE(Integer::from_string("100z").has_value());
    }

    SECTION("overflow")
    {
        CHECK_FALSE(Integer::from_string("99999999999999999999999999").has_value());
    }

    SECTION("round trip")
    {
        for (const auto v : test::edge_values<Integer>())
        {
            CAPTURE(+v);
            const auto x = Integer::from_string(std::format("{}", v));

            REQUIRE(x.has_value());
            CHECK(x.value() == Integer(v));
        }
    }

    SECTION("valid")
    {
        CHECK(Integer::from_string("+100") == Integer(100));
        CHECK(Integer::from_string_radix("1100100", 2) == Integer(100));
        CHECK(Integer::from_string_radix("2S", 36) == Integer(100));
    }

    SECTION("invalid")
    {
        for (const auto* str : {"", "+", "-", " 1", "1 ", "++1", "+-1", "0x1"})
        {
            CAPTURE(str);
            CHECK_FALSE(Integer::from_string(str).has_value());
        }
    }
}
