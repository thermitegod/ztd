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

TEST_SUITE("signed integer<T>")
{
    template<typename Integer> static std::array<Integer, 10> samples()
    {
        return {
            Integer(0),
            Integer(1),
            Integer(-1),
            Integer(2),
            Integer(5),
            Integer(-16),
            Integer(0x3a),
            Integer(0x6c),
            Integer::MAX(),
            Integer::MIN(),
        };
    }

    TEST_CASE_TEMPLATE("operator&",
                       TestType,
                       //
                       ztd::v2::i8,
                       ztd::v2::i16,
                       ztd::v2::i32,
                       ztd::v2::i64,
                       ztd::v2::isize)
    {
        using Integer = TestType;

        constexpr Integer a(0b0110'1100);
        constexpr Integer b(0b0011'1010);
        constexpr Integer neg(-16);

        SUBCASE("positive")
        {
            CHECK((a & b) == 0b0010'1000);
            CHECK((b & a) == 0b0010'1000);
        }

        SUBCASE("negative")
        {
            CHECK((neg & b) == 0b0011'0000);
            CHECK((neg & neg) == neg);
        }

        SUBCASE("sign bit and identities")
        {
            CHECK((Integer::MIN() & Integer::MAX()) == 0);
            CHECK((Integer::MIN() & Integer(-1)) == Integer::MIN());
            CHECK((a & Integer(-1)) == a);
            CHECK((a & 0) == 0);
            CHECK((a & a) == a);
        }

        SUBCASE("builtin operands both sides")
        {
            CHECK((a & 0b0011'1010) == 0b0010'1000);
            CHECK((0b0011'1010 & a) == 0b0010'1000);
            CHECK((a & std::uint8_t{0b0011'1010}) == 0b0010'1000);
        }

        SUBCASE("operator&=")
        {
            Integer x = a;
            auto& r = (x &= b);
            CHECK(&r == &x);
            CHECK(x == 0b0010'1000);

            x &= 0b0000'1000;
            CHECK(x == 0b0000'1000);

            x &= neg;
            CHECK(x == 0);
        }
    }

    TEST_CASE_TEMPLATE("operator|",
                       TestType,
                       //
                       ztd::v2::i8,
                       ztd::v2::i16,
                       ztd::v2::i32,
                       ztd::v2::i64,
                       ztd::v2::isize)
    {
        using Integer = TestType;

        constexpr Integer a(0b0110'1100);
        constexpr Integer b(0b0011'1010);
        constexpr Integer neg(-16);

        SUBCASE("positive")
        {
            CHECK((a | b) == 0b0111'1110);
            CHECK((b | a) == 0b0111'1110);
        }

        SUBCASE("negative operand")
        {
            CHECK((neg | b) == -6);
        }

        SUBCASE("sign bit and identities")
        {
            CHECK((Integer::MIN() | Integer::MAX()) == -1);
            CHECK((Integer::MIN() | 0) == Integer::MIN());
            CHECK((a | Integer(-1)) == -1);
            CHECK((a | 0) == a);
            CHECK((a | a) == a);
        }

        SUBCASE("builtin operands both sides")
        {
            CHECK((a | 0b0011'1010) == 0b0111'1110);
            CHECK((0b0011'1010 | a) == 0b0111'1110);
        }

        SUBCASE("operator|=")
        {
            Integer x = a;
            auto& r = (x |= b);
            CHECK(&r == &x);
            CHECK(x == 0b0111'1110);

            x |= neg;
            CHECK(x == -2);
        }
    }

    TEST_CASE_TEMPLATE("operator^",
                       TestType,
                       //
                       ztd::v2::i8,
                       ztd::v2::i16,
                       ztd::v2::i32,
                       ztd::v2::i64,
                       ztd::v2::isize)
    {
        using Integer = TestType;

        constexpr Integer a(0b0110'1100);
        constexpr Integer b(0b0011'1010);
        constexpr Integer neg(-16);

        SUBCASE("positive")
        {
            CHECK((a ^ b) == 0b0101'0110);
            CHECK((b ^ a) == 0b0101'0110);
        }

        SUBCASE("negative")
        {
            CHECK((neg ^ b) == -54);
        }

        SUBCASE("sign bit and identities")
        {
            CHECK((Integer::MIN() ^ Integer::MAX()) == -1);
            CHECK((a ^ Integer(-1)) == ~a);
            CHECK((a ^ 0) == a);
            CHECK((a ^ a) == 0);
            CHECK(((a ^ b) ^ b) == a);
        }

        SUBCASE("builtin operands both sides")
        {
            CHECK((a ^ 0b0011'1010) == 0b0101'0110);
            CHECK((0b0011'1010 ^ a) == 0b0101'0110);
        }

        SUBCASE("operator^=")
        {
            Integer x = a;
            auto& r = (x ^= b);
            CHECK(&r == &x);
            CHECK(x == 0b0101'0110);

            x ^= b;
            CHECK(x == a);

            x ^= Integer(-1);
            CHECK(x == ~a);
        }
    }

    TEST_CASE_TEMPLATE("operator~",
                       TestType,
                       //
                       ztd::v2::i8,
                       ztd::v2::i16,
                       ztd::v2::i32,
                       ztd::v2::i64,
                       ztd::v2::isize)
    {
        using Integer = TestType;

        CHECK(~Integer(0) == -1);
        CHECK(~Integer(-1) == 0);
        CHECK(~Integer(5) == -6);
        CHECK(~Integer(-6) == 5);
        CHECK(~Integer::MIN() == Integer::MAX());
        CHECK(~Integer::MAX() == Integer::MIN());
        CHECK(~~Integer(0x3A) == Integer(0x3A));
    }

    TEST_CASE_TEMPLATE("operator<<",
                       TestType,
                       //
                       ztd::v2::i8,
                       ztd::v2::i16,
                       ztd::v2::i32,
                       ztd::v2::i64,
                       ztd::v2::isize)
    {
        using Integer = TestType;

        constexpr auto top = Integer::BITS().data() - 1;

        SUBCASE("basic")
        {
            CHECK((Integer(1) << 3) == 8);
            CHECK((Integer(3) << 2) == 12);
            CHECK((Integer(-3) << 2) == -12);
            CHECK((Integer(16) << 0) == 16);
        }

        SUBCASE("sign bit")
        {
            CHECK((Integer(1) << top) == Integer::MIN());
            CHECK((Integer(1) << (top - 1)) == (Integer::MAX() / 2) + 1);
        }

        SUBCASE("discarded")
        {
            CHECK((Integer(3) << top) == Integer::MIN());
            CHECK((Integer(-1) << top) == Integer::MIN());
            CHECK((Integer(-1) << 1) == -2);
            CHECK((Integer::MAX() << 1) == -2);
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
                       ztd::v2::i8,
                       ztd::v2::i16,
                       ztd::v2::i32,
                       ztd::v2::i64,
                       ztd::v2::isize)
    {
        using Integer = TestType;

        constexpr auto top = Integer::BITS().data() - 1;

        SUBCASE("basic")
        {
            CHECK((Integer(16) >> 2) == 4);
            CHECK((Integer(16) >> 0) == 16);
            CHECK((Integer(1) >> 1) == 0);
        }

        SUBCASE("preserve sign")
        {
            CHECK((Integer(-16) >> 2) == -4);
            CHECK((Integer(-7) >> 1) == -4);
            CHECK((Integer(-1) >> 1) == -1);
            CHECK((Integer(-1) >> top) == -1);
            CHECK((Integer::MIN() >> top) == -1);
            CHECK((Integer::MIN() >> 1) == Integer::MIN() / 2);
            CHECK((Integer::MAX() >> top) == 0);
            CHECK((Integer::MAX() >> 1) == Integer::MAX() / 2);
        }

        SUBCASE("round trip")
        {
            for (const int v : {5, -5})
            {
                const Integer x = v;
                CHECK(((x << (top - 3)) >> (top - 3)) == x);
            }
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
                       ztd::v2::i8,
                       ztd::v2::i16,
                       ztd::v2::i32,
                       ztd::v2::i64,
                       ztd::v2::isize)
    {
        using Integer = TestType;

        const Integer all_ones(-1);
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
