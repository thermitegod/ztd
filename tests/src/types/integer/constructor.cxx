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

#include <array>
#include <format>
#include <optional>
#include <type_traits>
#include <utility>

#include <cstdint>

#include "utils/family.hxx"
#include "utils/panic.hxx"
#include "utils/printing.hxx"
#include "utils/types.hxx"
#include "utils/values.hxx"

#include "ztd/detail/types.hxx"

#include <catch2/catch_template_test_macros.hpp>
#include <catch2/catch_test_macros.hpp>

namespace test
{
__extension__ using wide = __int128;

inline constexpr auto boundary_values = std::to_array<wide>({
    // 8 bit
    -129,
    -128,
    127,
    128,
    255,
    256,
    // 16 bit
    -32769,
    -32768,
    32767,
    32768,
    65535,
    65536,
    // 32 bit
    -2147483649,
    -2147483648,
    2147483647,
    2147483648,
    4294967295,
    4294967296,
    // 64 bit
    std::numeric_limits<std::int64_t>::min(),
    std::numeric_limits<std::int64_t>::max(),
    static_cast<wide>(std::numeric_limits<std::int64_t>::max()) + 1,
    std::numeric_limits<std::uint64_t>::max(),
});

template<typename Integer>
void
check_sources(auto fn) noexcept
{
    using V = Integer::value_type;

    const auto run = [&](const auto& values)
    {
        for (const auto v : values)
        {
            CAPTURE(v);
            fn(v, static_cast<V>(v), std::in_range<V>(v));
        }
    };

    run(builtin_edge_values<std::int64_t>());
    run(builtin_edge_values<std::uint64_t>());

    for (const auto v : boundary_values)
    {
        if (v >= std::numeric_limits<std::int64_t>::min() &&
            v <= std::numeric_limits<std::int64_t>::max())
        {
            run(std::array{static_cast<std::int64_t>(v)});
        }
        if (v >= 0 && v <= std::numeric_limits<std::uint64_t>::max())
        {
            run(std::array{static_cast<std::uint64_t>(v)});
        }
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
    }

    SECTION("sources")
    {
        test::check_sources<Integer>(
            [](auto v, auto wrapped, bool fits)
            {
                if (fits)
                {
                    CHECK(Integer::create(v) == Integer(wrapped));
                }
                else if constexpr (test::is_strict)
                {
                    CHECK(test::aborts([&] { (void)Integer::create(v); }));
                }
                else
                {
                    CHECK(Integer::create(v) == Integer(wrapped));
                }
            });
    }
}

TEMPLATE_LIST_TEST_CASE("checked_create", "[integer][constructor]", test::integers)
{
    using Integer = TestType;
    using V = Integer::value_type;

    test::check_sources<Integer>(
        [](auto v, V wrapped, bool fits)
        {
            std::optional<V> expected;
            if (fits)
            {
                expected = wrapped;
            }
            test::check_optional<Integer>(Integer::checked_create(v), expected);
        });
}

TEMPLATE_LIST_TEST_CASE("strict_create", "[integer][constructor]", test::integers)
{
    using Integer = TestType;

    test::check_sources<Integer>(
        [](auto v, auto wrapped, bool fits)
        {
            if (fits)
            {
                CHECK(Integer::strict_create(v) == Integer(wrapped));
            }
            else
            {
                CHECK(test::aborts([&] { (void)Integer::strict_create(v); }));
            }
        });
}

TEMPLATE_LIST_TEST_CASE("overflowing_create", "[integer][constructor]", test::integers)
{
    using Integer = TestType;

    test::check_sources<Integer>(
        [](auto v, auto wrapped, bool fits)
        {
            const auto [value, overflow] = Integer::overflowing_create(v);

            CHECK(value == Integer(wrapped));
            CHECK(overflow == !fits);
        });
}

TEMPLATE_LIST_TEST_CASE("wrapping_create", "[integer][constructor]", test::integers)
{
    using Integer = TestType;

    test::check_sources<Integer>([](auto v, auto wrapped, bool)
                                 { CHECK(Integer::wrapping_create(v) == Integer(wrapped)); });
}

TEMPLATE_LIST_TEST_CASE("saturating_create", "[integer][constructor]", test::integers)
{
    using Integer = TestType;

    test::check_sources<Integer>(
        [](auto v, auto, bool)
        { CHECK(Integer::saturating_create(v) == Integer(test::saturate<Integer>(v))); });
}

TEMPLATE_LIST_TEST_CASE("unchecked_create", "[integer][constructor]", test::integers)
{
    using Integer = TestType;

    test::check_sources<Integer>(
        [](auto v, auto wrapped, bool fits)
        {
            if (fits)
            {
                CHECK(Integer::unchecked_create(v) == Integer(wrapped));
            }
        });
}

TEMPLATE_LIST_TEST_CASE("create constexpr support", "[integer][constructor]", test::integers)
{
    using Integer = TestType;

    STATIC_REQUIRE(Integer::create(100) == 100);
    STATIC_REQUIRE(*Integer::checked_create(100) == 100);
    STATIC_REQUIRE(Integer::strict_create(100) == 100);
    STATIC_REQUIRE(Integer::overflowing_create(100).value == 100);
    STATIC_REQUIRE(Integer::wrapping_create(100) == 100);
    STATIC_REQUIRE(Integer::unchecked_create(100) == 100);
    STATIC_REQUIRE(Integer::saturating_create(100) == 100);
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
