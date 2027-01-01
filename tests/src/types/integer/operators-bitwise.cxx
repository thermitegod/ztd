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

#include <climits>

#include "utils/bits.hxx"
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
check_bit_op(auto op, auto assign) noexcept
{
    using V = Integer::value_type;

    for (const auto a : bit_values<Integer>())
    {
        for (const auto b : bit_values<Integer>())
        {
            CAPTURE(+a, +b);
            const auto expected = Integer(static_cast<V>(op(a, b)));

            CHECK(op(Integer(a), Integer(b)) == expected);
            CHECK(op(Integer(a), b) == expected);
            CHECK(op(a, Integer(b)) == expected);

            auto x = Integer(a);
            auto& r = assign(x, Integer(b));
            CHECK(&r == &x);
            CHECK(x == expected);

            x = Integer(a);
            assign(x, b);
            CHECK(x == expected);
        }
    }
}

template<typename Integer>
void
check_bit_shift(auto op, auto assign)
{
    using V = Integer::value_type;

    constexpr std::int32_t bits = bit_constants<V>::bits;

    for (const auto a : bit_values<Integer>())
    {
        for (std::int32_t s = 0; s < bits; ++s)
        {
            CAPTURE(+a, s);
            const auto expected = Integer(static_cast<V>(op(a, s)));

            CHECK(op(Integer(a), s) == expected);
            CHECK(op(Integer(a), Integer(static_cast<V>(s))) == expected);
            CHECK(op(Integer(a), ztd::u8(s)) == expected);

            auto x = Integer(a);
            auto& r = assign(x, s);
            CHECK(&r == &x);
            CHECK(x == expected);
        }
    }
}
} // namespace test

TEMPLATE_LIST_TEST_CASE("operator&", "[integer][bitwise]", test::integers)
{
    using Integer = TestType;
    using V = Integer::value_type;

    SECTION("reference")
    {
        test::check_bit_op<Integer>([](auto a, auto b) { return a & b; },
                                    [](auto& a, auto b) -> auto& { return a &= b; });
    }

    SECTION("known values")
    {
        constexpr Integer a(0b0110'1100);
        constexpr Integer b(0b0011'1010);

        CHECK((a & b) == 0b0010'1000);
        CHECK((b & a) == 0b0010'1000);
        CHECK((a & 0b0011'1010) == 0b0010'1000);
        CHECK((0b0011'1010 & a) == 0b0010'1000);

        if constexpr (std::is_signed_v<V>)
        {
            CHECK((Integer(-16) & b) == 0b0011'0000);
        }
    }

    SECTION("constexpr support")
    {
        STATIC_REQUIRE((Integer(0b0110'1100) & Integer(0b0011'1010)) == 0b0010'1000);
    }
}

TEMPLATE_LIST_TEST_CASE("operator|", "[integer][bitwise]", test::integers)
{
    using Integer = TestType;
    using V = Integer::value_type;

    SECTION("reference")
    {
        test::check_bit_op<Integer>([](auto a, auto b) { return a | b; },
                                    [](auto& a, auto b) -> auto& { return a |= b; });
    }

    SECTION("known values")
    {
        constexpr Integer a(0b0110'1100);
        constexpr Integer b(0b0011'1010);

        CHECK((a | b) == 0b0111'1110);
        CHECK((b | a) == 0b0111'1110);
        CHECK((a | 0b0011'1010) == 0b0111'1110);
        CHECK((0b0011'1010 | a) == 0b0111'1110);

        if constexpr (std::is_signed_v<V>)
        {
            CHECK((Integer(-16) | b) == -6);
        }
    }

    SECTION("constexpr support")
    {
        STATIC_REQUIRE((Integer(0b0110'1100) | Integer(0b0011'1010)) == 0b0111'1110);
    }
}

TEMPLATE_LIST_TEST_CASE("operator^", "[integer][bitwise]", test::integers)
{
    using Integer = TestType;
    using V = Integer::value_type;

    SECTION("reference")
    {
        test::check_bit_op<Integer>([](auto a, auto b) { return a ^ b; },
                                    [](auto& a, auto b) -> auto& { return a ^= b; });
    }

    SECTION("known values")
    {
        constexpr Integer a(0b0110'1100);
        constexpr Integer b(0b0011'1010);

        CHECK((a ^ b) == 0b0101'0110);
        CHECK((b ^ a) == 0b0101'0110);
        CHECK((a ^ 0b0011'1010) == 0b0101'0110);
        CHECK((0b0011'1010 ^ a) == 0b0101'0110);

        if constexpr (std::is_signed_v<V>)
        {
            CHECK((Integer(-16) ^ b) == -54);
        }
    }

    SECTION("constexpr support")
    {
        STATIC_REQUIRE((Integer(0b0110'1100) ^ Integer(0b0011'1010)) == 0b0101'0110);
    }
}

TEMPLATE_LIST_TEST_CASE("operator~", "[integer][bitwise]", test::integers)
{
    using Integer = TestType;
    using V = Integer::value_type;

    SECTION("reference")
    {
        for (const auto a : test::bit_values<Integer>())
        {
            CAPTURE(+a);
            CHECK(~Integer(a) == Integer(static_cast<V>(~a)));
            CHECK(~~Integer(a) == Integer(a));
        }
    }

    SECTION("known values")
    {
        CHECK(~Integer(0) == Integer(static_cast<V>(-1)));
        CHECK(~Integer(static_cast<V>(-1)) == Integer(0));
        CHECK(~Integer::MAX() == Integer::MIN());

        if constexpr (std::is_signed_v<V>)
        {
            CHECK(~Integer(5) == -6);
            CHECK(~Integer(-6) == 5);
            CHECK(~Integer::MIN() == Integer::MAX());
        }
    }

    SECTION("constexpr support")
    {
        STATIC_REQUIRE(~Integer(0) == Integer(static_cast<V>(-1)));
    }
}

TEMPLATE_LIST_TEST_CASE("operator<<", "[integer][bitwise]", test::integers)
{
    using Integer = TestType;
    using V = Integer::value_type;

    SECTION("reference")
    {
        test::check_bit_shift<Integer>([](auto a, auto s) { return a << s; },
                                       [](auto& a, auto s) -> auto& { return a <<= s; });
    }

    SECTION("known values")
    {
        CHECK((Integer(1) << 3) == 8);
        CHECK((Integer(3) << 2) == 12);
        CHECK((Integer(16) << 0) == 16);

        if constexpr (std::is_signed_v<V>)
        {
            CHECK((Integer(-3) << 2) == -12);
            CHECK((Integer(-1) << 1) == -2);
        }
    }

    SECTION("constexpr support")
    {
        STATIC_REQUIRE((Integer(1) << 3) == 8);
    }
}

TEMPLATE_LIST_TEST_CASE("operator>>", "[integer][bitwise]", test::integers)
{
    using Integer = TestType;
    using V = Integer::value_type;

    SECTION("reference")
    {
        test::check_bit_shift<Integer>([](auto a, auto s) { return a >> s; },
                                       [](auto& a, auto s) -> auto& { return a >>= s; });
    }

    SECTION("known values")
    {
        CHECK((Integer(16) >> 2) == 4);
        CHECK((Integer(16) >> 0) == 16);
        CHECK((Integer(1) >> 1) == 0);
        CHECK((Integer::MAX() >> 1) == Integer::MAX() / 2);

        if constexpr (std::is_signed_v<V>)
        {
            CHECK((Integer(-16) >> 2) == -4);
            CHECK((Integer(-7) >> 1) == -4);
            CHECK((Integer(-1) >> 1) == -1);
        }
    }

    SECTION("constexpr support")
    {
        STATIC_REQUIRE((Integer(16) >> 2) == 4);
    }
}

TEMPLATE_LIST_TEST_CASE("bitwise algebra", "[integer][bitwise]", test::integers)
{
    using Integer = TestType;
    using V = Integer::value_type;

    const auto all_ones = Integer(static_cast<V>(-1));

    for (const auto av : test::bit_values<Integer>())
    {
        const auto a = Integer(av);
        CAPTURE(a);

        CHECK(~~a == a);
        CHECK(~a == all_ones - a);
        CHECK((a & ~a) == 0);
        CHECK((a | ~a) == all_ones);
        CHECK((a ^ ~a) == all_ones);
        CHECK((a ^ a) == 0);
        CHECK((a & all_ones) == a);
        CHECK((a ^ all_ones) == ~a);

        for (const auto bv : test::bit_values<Integer>())
        {
            const auto b = Integer(bv);
            CAPTURE(b);

            CHECK((a & b) == (b & a));
            CHECK((a | b) == (b | a));
            CHECK((a ^ b) == (b ^ a));
            CHECK(((a ^ b) ^ b) == a);
            CHECK(~(a & b) == (~a | ~b));
            CHECK(~(a | b) == (~a & ~b));
            CHECK((a ^ b) == ((a | b) & ~(a & b)));
        }
    }
}
