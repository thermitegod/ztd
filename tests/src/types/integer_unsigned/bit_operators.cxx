/**
 * Copyright (C) 2026 Brandon Zorn <brandonzorn@cock.li>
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

#include <doctest/doctest.h>

#include "ztd/detail/types.hxx"

TEST_SUITE("unsigned integer<T>")
{
    template<typename Integer> static std::array<Integer, 10> samples()
    {
        return {
            Integer(0),
            Integer(1),
            Integer(2),
            Integer(5),
            Integer(0x3a),
            Integer(0x66),
            Integer(0xac),
            (Integer::MAX() / 2) + 1,
            Integer::MAX() - 1,
            Integer::MAX(),
        };
    }

    TEST_CASE_TEMPLATE("operator&",
                       TestType,
                       //
                       ztd::v2::u8,
                       ztd::v2::u16,
                       ztd::v2::u32,
                       ztd::v2::u64,
                       ztd::v2::usize)
    {
        using Integer = TestType;

        constexpr Integer a(0b1010'1100);
        constexpr Integer b(0b0110'0110);
        constexpr Integer high = (Integer::MAX() / 2) + 1;

        SUBCASE("basic")
        {
            CHECK((a & b) == 0b0010'0100);
            CHECK((b & a) == 0b0010'0100);
        }

        SUBCASE("top bit and identities")
        {
            CHECK((high & Integer::MAX()) == high);
            CHECK((high & (high - 1)) == 0);
            CHECK((a & Integer::MAX()) == a);
            CHECK((a & 0) == 0);
            CHECK((a & a) == a);
        }

        SUBCASE("builtin operands both sides")
        {
            CHECK((a & 0b0110'0110) == 0b0010'0100);
            CHECK((0b0110'0110 & a) == 0b0010'0100);
            CHECK((a & std::uint8_t{0b0110'0110}) == 0b0010'0100);
        }

        SUBCASE("operator&=")
        {
            Integer x = a;
            auto& r = (x &= b);
            CHECK(&r == &x);
            CHECK(x == 0b0010'0100);

            x &= 0b0000'0100;
            CHECK(x == 0b0000'0100);

            x &= Integer(0);
            CHECK(x == 0);
        }
    }

    TEST_CASE_TEMPLATE("operator|",
                       TestType,
                       //
                       ztd::v2::u8,
                       ztd::v2::u16,
                       ztd::v2::u32,
                       ztd::v2::u64,
                       ztd::v2::usize)
    {
        using Integer = TestType;

        constexpr Integer a(0b1010'1100);
        constexpr Integer b(0b0110'0110);
        constexpr Integer high = (Integer::MAX() / 2) + 1;

        SUBCASE("basic")
        {
            CHECK((a | b) == 0b1110'1110);
            CHECK((b | a) == 0b1110'1110);
        }

        SUBCASE("top bit and identities")
        {
            CHECK((high | (high - 1)) == Integer::MAX());
            CHECK((a | Integer::MAX()) == Integer::MAX());
            CHECK((a | 0) == a);
            CHECK((a | a) == a);
        }

        SUBCASE("builtin operands both sides")
        {
            CHECK((a | 0b0110'0110) == 0b1110'1110);
            CHECK((0b0110'0110 | a) == 0b1110'1110);
        }

        SUBCASE("operator|=")
        {
            Integer x = a;
            auto& r = (x |= b);
            CHECK(&r == &x);
            CHECK(x == 0b1110'1110);

            x = 0;
            x |= high;
            CHECK(x == high);
        }
    }

    TEST_CASE_TEMPLATE("operator^",
                       TestType,
                       //
                       ztd::v2::u8,
                       ztd::v2::u16,
                       ztd::v2::u32,
                       ztd::v2::u64,
                       ztd::v2::usize)
    {
        using Integer = TestType;

        constexpr Integer a(0b1010'1100);
        constexpr Integer b(0b0110'0110);
        constexpr Integer high = (Integer::MAX() / 2) + 1;

        SUBCASE("basic")
        {
            CHECK((a ^ b) == 0b1100'1010);
            CHECK((b ^ a) == 0b1100'1010);
        }

        SUBCASE("top bit and identities")
        {
            CHECK((high ^ Integer::MAX()) == (Integer::MAX() >> 1));
            CHECK((a ^ Integer::MAX()) == ~a);
            CHECK((a ^ 0) == a);
            CHECK((a ^ a) == 0);
            CHECK(((a ^ b) ^ b) == a);
        }

        SUBCASE("builtin operands both sides")
        {
            CHECK((a ^ 0b0110'0110) == 0b1100'1010);
            CHECK((0b0110'0110 ^ a) == 0b1100'1010);
        }

        SUBCASE("operator^=")
        {
            Integer x = a;
            auto& r = (x ^= b);
            CHECK(&r == &x);
            CHECK(x == 0b1100'1010);

            x ^= b;
            CHECK(x == a);

            x ^= Integer::MAX();
            CHECK(x == ~a);
        }
    }

    TEST_CASE_TEMPLATE("operator~",
                       TestType,
                       //
                       ztd::v2::u8,
                       ztd::v2::u16,
                       ztd::v2::u32,
                       ztd::v2::u64,
                       ztd::v2::usize)
    {
        using Integer = TestType;

        constexpr Integer high = (Integer::MAX() / 2) + 1;

        CHECK(~Integer(0) == Integer::MAX());
        CHECK(~Integer::MAX() == 0);
        CHECK(~Integer(0xAC) == Integer::MAX() - 0xAC);
        CHECK(~high == high - 1);
        CHECK(~~Integer(0xAC) == Integer(0xAC));
    }

    TEST_CASE_TEMPLATE("operator<<",
                       TestType,
                       //
                       ztd::v2::u8,
                       ztd::v2::u16,
                       ztd::v2::u32,
                       ztd::v2::u64,
                       ztd::v2::usize)
    {
        using Integer = TestType;

        constexpr auto top = Integer::BITS().data() - 1;
        constexpr Integer high = (Integer::MAX() / 2) + 1;

        SUBCASE("basic")
        {
            CHECK((Integer(1) << 3) == 8);
            CHECK((Integer(3) << 2) == 12);
            CHECK((Integer(16) << 0) == 16);
        }

        SUBCASE("top bit")
        {
            CHECK((Integer(1) << top) == high);
            CHECK((Integer(1) << (top - 1)) == high / 2);
        }

        SUBCASE("discarded")
        {
            CHECK((Integer(3) << top) == high);
            CHECK((Integer::MAX() << 1) == Integer::MAX() - 1);
            CHECK((Integer::MAX() << top) == high);
        }

        SUBCASE("operator<<=")
        {
            Integer x = 3;
            auto& r = (x <<= 2);
            CHECK(&r == &x);
            CHECK(x == 12);

            x <<= Integer(1);
            CHECK(x == 24);
        }
    }

    TEST_CASE_TEMPLATE("operator>>",
                       TestType,
                       //
                       ztd::v2::u8,
                       ztd::v2::u16,
                       ztd::v2::u32,
                       ztd::v2::u64,
                       ztd::v2::usize)
    {
        using Integer = TestType;

        constexpr auto top = Integer::BITS().data() - 1;
        constexpr Integer high = (Integer::MAX() / 2) + 1;

        SUBCASE("basic")
        {
            CHECK((Integer(16) >> 2) == 4);
            CHECK((Integer(16) >> 0) == 16);
            CHECK((Integer(1) >> 1) == 0);
        }

        SUBCASE("zero fill")
        {
            CHECK((high >> top) == 1);
            CHECK((high >> 1) == high / 2);
            CHECK((Integer::MAX() >> top) == 1);
            CHECK((Integer::MAX() >> 1) == high - 1);
            CHECK((Integer::MAX() >> 1) == Integer::MAX() / 2);
        }

        SUBCASE("round trip")
        {
            const Integer x = 5;
            CHECK(((x << (top - 2)) >> (top - 2)) == x);
        }

        SUBCASE("operator>>=")
        {
            Integer x = 40;
            auto& r = (x >>= 3);
            CHECK(&r == &x);
            CHECK(x == 5);

            x >>= ztd::u8(1);
            CHECK(x == 2);
        }
    }

    TEST_CASE_TEMPLATE("bitwise algebra",
                       TestType,
                       //
                       ztd::v2::u8,
                       ztd::v2::u16,
                       ztd::v2::u32,
                       ztd::v2::u64,
                       ztd::v2::usize)
    {
        using Integer = TestType;

        const Integer all_ones = Integer::MAX();
        const auto values = samples<Integer>();

        for (const Integer a : values)
        {
            CAPTURE(a);

            CHECK(~~a == a);
            CHECK(~a == all_ones - a);
            CHECK((a & ~a) == 0);
            CHECK((a | ~a) == all_ones);
            CHECK((a ^ ~a) == all_ones);
            CHECK((a ^ a) == 0);
            CHECK((a & all_ones) == a);
            CHECK((a ^ all_ones) == ~a);

            for (const Integer b : values)
            {
                CAPTURE(b);

                CHECK((a & b) == (b & a));
                CHECK((a | b) == (b | a));
                CHECK((a ^ b) == (b ^ a));
                CHECK(((a ^ b) ^ b) == a);
                CHECK(~(a & b) == (~a | ~b));
                CHECK(~(a | b) == (~a & ~b));
                CHECK((a ^ b) == ((a | b) & ~(a & b)));

                Integer t = a;
                t &= b;
                CHECK(t == (a & b));
                t = a;
                t |= b;
                CHECK(t == (a | b));
                t = a;
                t ^= b;
                CHECK(t == (a ^ b));
            }
        }
    }
}
