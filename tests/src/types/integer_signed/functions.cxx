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
#include <optional>
#include <ranges>

#include <doctest/doctest.h>

#include "data/add-data.hxx"
#include "data/div-data.hxx"
#include "data/mul-data.hxx"
#include "data/pow-data.hxx"
#include "data/rem-data.hxx"
#include "data/sub-data.hxx"
#include "ztd/detail/types.hxx"

TEST_SUITE("signed integer<T>")
{
    using namespace ztd::literals::type_literals;

    TEST_CASE_TEMPLATE("std::formatter ",
                       TestType,
                       //
                       ztd::i8,
                       ztd::i16,
                       ztd::i32,
                       ztd::i64,
                       ztd::isize)
    {
        using Integer = TestType;

        SUBCASE("basic")
        {
            const auto x = Integer(100);
            CHECK(std::format("{}", x) == "100");
        }

        SUBCASE("padded")
        {
            const auto x = Integer(69);

            CHECK(std::format("{:06}", x) == "000069");
        }
    }

    TEST_CASE_TEMPLATE("abs ",
                       TestType,
                       //
                       ztd::i8,
                       ztd::i16,
                       ztd::i32,
                       ztd::i64,
                       ztd::isize)
    {
        using Integer = TestType;

        SUBCASE("zero")
        {
            const auto x = Integer(0);
            const auto result = x.abs();
            CHECK(result == Integer(0));
        }

        SUBCASE("positive")
        {
            const auto x = Integer(100);
            const auto result = x.abs();
            CHECK(result == Integer(100));
        }

        SUBCASE("negative")
        {
            const auto x = Integer(-100);
            const auto result = x.abs();
            CHECK(result == Integer(100));
        }

        SUBCASE("overflow")
        {
            // const auto x = Integer::MIN();
            // CHECK_THROWS_AS((void)x.abs(), std::runtime_error);
        }
    }

    TEST_CASE_TEMPLATE("abs_diff ",
                       TestType,
                       //
                       ztd::i8,
                       ztd::i16,
                       ztd::i32,
                       ztd::i64,
                       ztd::isize)
    {
        using Integer = TestType;

        auto x = Integer::unchecked_create(0);
        auto y = Integer::unchecked_create(0);
        auto z = Integer::unchecked_create(0).cast_unsigned();

        SUBCASE("positive, positive")
        {
            x = Integer::unchecked_create(100);
            y = Integer::unchecked_create(80);
            z = Integer::unchecked_create(20).cast_unsigned();

            CHECK(x.abs_diff(y) == z);
        }

        SUBCASE("positive, negative")
        {
            x = Integer::unchecked_create(100);
            y = Integer::unchecked_create(-80);
            z = Integer::unchecked_create(180).cast_unsigned();

            CHECK(x.abs_diff(y) == z);
        }

        SUBCASE("negative, positive")
        {
            x = Integer::unchecked_create(-100);
            y = Integer::unchecked_create(80);
            z = Integer::unchecked_create(180).cast_unsigned();

            CHECK(x.abs_diff(y) == z);
        }

        SUBCASE("negative, negative")
        {
            x = Integer::unchecked_create(-50);
            y = Integer::unchecked_create(-100);
            z = Integer::unchecked_create(50).cast_unsigned();

            CHECK(x.abs_diff(y) == z);
        }

        CHECK(Integer::MIN().abs_diff(Integer::MAX()) == decltype(z)::MAX());
    }

    TEST_CASE_TEMPLATE("unsigned_abs ",
                       TestType,
                       //
                       ztd::i8,
                       ztd::i16,
                       ztd::i32,
                       ztd::i64,
                       ztd::isize)
    {
        using Integer = TestType;

        auto x = Integer::unchecked_create(0);
        auto y = x.cast_unsigned();

        SUBCASE("zero")
        {
            x = 0;
            y = 0;

            CHECK(x.unsigned_abs() == y);
        }

        SUBCASE("positive")
        {
            x = 100;
            y = 100;

            CHECK(x.unsigned_abs() == y);
        }

        SUBCASE("negative")
        {
            x = -100;
            y = 100;

            CHECK(x.unsigned_abs() == y);
        }

        SUBCASE("overflow")
        {
            using utype = decltype(y);

            x = Integer::MIN();
            y = utype(2).pow(utype::BITS() - 1);

            CHECK(x.unsigned_abs() == y);
        }
    }

    TEST_CASE_TEMPLATE("max ",
                       TestType,
                       //
                       ztd::i8,
                       ztd::i16,
                       ztd::i32,
                       ztd::i64,
                       ztd::isize)
    {
        using Integer = TestType;

        SUBCASE("basic")
        {
            const auto a = Integer(5);
            const auto b = Integer(10);
            CHECK(a.max(b) == b);
        }

        SUBCASE("self")
        {
            const auto a = Integer(10);
            CHECK(a.max(a) == a);
        }

        SUBCASE("eq")
        {
            const auto a = Integer(10);
            const auto b = Integer(10);

            CHECK(a.max(b) == a);
            CHECK(a.max(b) == b);

            CHECK(b.max(a) == a);
            CHECK(b.max(a) == b);
        }
    }

    TEST_CASE_TEMPLATE("min ",
                       TestType,
                       //
                       ztd::i8,
                       ztd::i16,
                       ztd::i32,
                       ztd::i64,
                       ztd::isize)
    {
        using Integer = TestType;

        SUBCASE("basic")
        {
            const auto a = Integer(5);
            const auto b = Integer(10);
            CHECK(a.min(b) == a);
        }

        SUBCASE("self")
        {
            const auto a = Integer(10);
            CHECK(a.min(a) == a);
        }

        SUBCASE("eq")
        {
            const auto a = Integer(10);
            const auto b = Integer(10);

            CHECK(a.min(b) == a);
            CHECK(a.min(b) == b);

            CHECK(b.min(a) == a);
            CHECK(b.min(a) == b);
        }
    }

    TEST_CASE_TEMPLATE("clamp",
                       TestType,
                       //
                       ztd::i8,
                       ztd::i16,
                       ztd::i32,
                       ztd::i64,
                       ztd::isize)
    {
        using Integer = TestType;

        SUBCASE("inside range")
        {
            CHECK(Integer(5).clamp(Integer(1), Integer(10)) == 5);
            CHECK(Integer(-5).clamp(Integer(-10), Integer(-1)) == -5);
            CHECK(Integer(-3).clamp(Integer(-5), Integer(5)) == -3);
            CHECK(Integer(0).clamp(Integer(-5), Integer(5)) == 0);
        }

        SUBCASE("below range return min")
        {
            CHECK(Integer(0).clamp(Integer(1), Integer(10)) == 1);
            CHECK(Integer(-20).clamp(Integer(-10), Integer(-1)) == -10);
            CHECK(Integer(-9).clamp(Integer(-5), Integer(5)) == -5);
            CHECK(Integer(-1).clamp(Integer(0), Integer(10)) == 0);
        }

        SUBCASE("above range return max")
        {
            CHECK(Integer(20).clamp(Integer(1), Integer(10)) == 10);
            CHECK(Integer(0).clamp(Integer(-10), Integer(-1)) == -1);
            CHECK(Integer(9).clamp(Integer(-5), Integer(5)) == 5);
        }

        SUBCASE("range bounds")
        {
            CHECK(Integer(-10).clamp(Integer(-10), Integer(-1)) == -10);
            CHECK(Integer(-1).clamp(Integer(-10), Integer(-1)) == -1);
        }

        SUBCASE("MIN, MAX")
        {
            CHECK(Integer::MIN().clamp(Integer::MIN(), Integer::MAX()) == Integer::MIN());
            CHECK(Integer::MAX().clamp(Integer::MIN(), Integer::MAX()) == Integer::MAX());
            CHECK(Integer::MIN().clamp(Integer(0), Integer::MAX()) == 0);
            CHECK(Integer::MAX().clamp(Integer::MIN(), Integer(0)) == 0);
            CHECK(Integer::MIN().clamp(Integer::MIN() + 1, Integer::MAX()) == Integer::MIN() + 1);
            CHECK(Integer::MAX().clamp(Integer::MIN(), Integer::MAX() - 1) == Integer::MAX() - 1);
        }
    }

    TEST_CASE_TEMPLATE("midpoint",
                       TestType,
                       //
                       ztd::i8,
                       ztd::i16,
                       ztd::i32,
                       ztd::i64,
                       ztd::isize)
    {
        using Integer = TestType;

        SUBCASE("basic")
        {
            CHECK(Integer(2).midpoint(Integer(8)) == 5);
            CHECK(Integer(-8).midpoint(Integer(-2)) == -5);
            CHECK(Integer(-4).midpoint(Integer(4)) == 0);
            CHECK(Integer(-2).midpoint(Integer(8)) == 3);
            CHECK(Integer(-100).midpoint(Integer(100)) == 0);
        }

        SUBCASE("rounds toward zero")
        {
            CHECK(Integer(1).midpoint(Integer(2)) == 1);
            CHECK(Integer(-1).midpoint(Integer(-2)) == -1);
            CHECK(Integer(-1).midpoint(Integer(0)) == 0);
            CHECK(Integer(0).midpoint(Integer(-1)) == 0);
            CHECK(Integer(-3).midpoint(Integer(0)) == -1);
            CHECK(Integer(3).midpoint(Integer(0)) == 1);

            CHECK(Integer(-1).midpoint(Integer(2)) == 0);  // 0.5
            CHECK(Integer(1).midpoint(Integer(-2)) == 0);  // -0.5
            CHECK(Integer(-5).midpoint(Integer(2)) == -1); // -1.5
            CHECK(Integer(5).midpoint(Integer(-2)) == 1);  // 1.5
        }

        SUBCASE("MIN, MAX")
        {
            CHECK(Integer::MAX().midpoint(Integer::MAX()) == Integer::MAX());
            CHECK(Integer::MIN().midpoint(Integer::MIN()) == Integer::MIN());
            CHECK(Integer::MAX().midpoint(Integer::MIN()) == 0);
            CHECK(Integer::MAX().midpoint(Integer::MIN() + 1) == 0);
            CHECK((Integer::MAX() - 1).midpoint(Integer::MIN()) == -1);
            CHECK(Integer::MAX().midpoint(Integer::MAX() - 1) == Integer::MAX() - 1);
            CHECK(Integer::MIN().midpoint(Integer::MIN() + 1) == Integer::MIN() + 1);
            CHECK(Integer::MAX().midpoint(Integer(0)) == Integer::MAX() / 2);
            CHECK(Integer::MIN().midpoint(Integer(0)) == Integer::MIN() / 2);
            CHECK(Integer::MIN().midpoint(Integer(-1)) == Integer::MIN() / 2);
            CHECK((Integer::MIN() + 1).midpoint(Integer(0)) == (Integer::MIN() + 1) / 2);
        }
    }

    TEST_CASE_TEMPLATE("signum ",
                       TestType,
                       //
                       ztd::i8,
                       ztd::i16,
                       ztd::i32,
                       ztd::i64,
                       ztd::isize)
    {
        using Integer = TestType;

        SUBCASE("positive")
        {
            auto x = Integer(100);
            CHECK(x.signum() == Integer(1));
        }

        SUBCASE("zero")
        {
            auto x = Integer(0);
            CHECK(x.signum() == Integer(0));
        }

        SUBCASE("negative")
        {
            auto x = Integer(-100);
            CHECK(x.signum() == Integer(-1));
        }
    }

    TEST_CASE_TEMPLATE("is_positive ",
                       TestType,
                       //
                       ztd::i8,
                       ztd::i16,
                       ztd::i32,
                       ztd::i64,
                       ztd::isize)
    {
        using Integer = TestType;

        SUBCASE("positive")
        {
            const auto x = Integer(100);

            CHECK(x.is_positive());
        }

        SUBCASE("negative")
        {
            const auto x = Integer(-100);

            CHECK_FALSE(x.is_positive());
        }

        SUBCASE("zero")
        {
            const auto x = Integer(0);

            CHECK_FALSE(x.is_positive());
        }
    }

    TEST_CASE_TEMPLATE("is_negative ",
                       TestType,
                       //
                       ztd::i8,
                       ztd::i16,
                       ztd::i32,
                       ztd::i64,
                       ztd::isize)
    {
        using Integer = TestType;

        SUBCASE("positive")
        {
            const auto x = Integer(100);

            CHECK_FALSE(x.is_negative());
        }

        SUBCASE("negative")
        {
            const auto x = Integer(-100);

            CHECK(x.is_negative());
        }

        SUBCASE("zero")
        {
            const auto x = Integer(0);

            CHECK_FALSE(x.is_negative());
        }
    }

    TEST_CASE_TEMPLATE("is_even ",
                       TestType,
                       //
                       ztd::i8,
                       ztd::i16,
                       ztd::i32,
                       ztd::i64,
                       ztd::isize)
    {
        using Integer = TestType;

        SUBCASE("even numbers")
        {
            CHECK(Integer(0).is_even());
            CHECK(Integer(2).is_even());
            CHECK(Integer(4).is_even());
            CHECK(Integer(6).is_even());
            CHECK(Integer(8).is_even());
            CHECK(Integer(10).is_even());
            CHECK(Integer(12).is_even());
            CHECK(Integer(14).is_even());
            CHECK(Integer(16).is_even());
            CHECK(Integer(18).is_even());
            CHECK(Integer(20).is_even());
            CHECK(Integer(22).is_even());
            CHECK(Integer(24).is_even());
            CHECK(Integer(26).is_even());
            CHECK(Integer(28).is_even());
            CHECK(Integer(30).is_even());
        }

        SUBCASE("odd numbers")
        {
            CHECK_FALSE(Integer(1).is_even());
            CHECK_FALSE(Integer(3).is_even());
            CHECK_FALSE(Integer(5).is_even());
            CHECK_FALSE(Integer(7).is_even());
            CHECK_FALSE(Integer(9).is_even());
            CHECK_FALSE(Integer(11).is_even());
            CHECK_FALSE(Integer(13).is_even());
            CHECK_FALSE(Integer(15).is_even());
            CHECK_FALSE(Integer(17).is_even());
            CHECK_FALSE(Integer(19).is_even());
            CHECK_FALSE(Integer(21).is_even());
            CHECK_FALSE(Integer(23).is_even());
            CHECK_FALSE(Integer(25).is_even());
            CHECK_FALSE(Integer(27).is_even());
            CHECK_FALSE(Integer(29).is_even());
        }
    }

    TEST_CASE_TEMPLATE("is_odd ",
                       TestType,
                       //
                       ztd::i8,
                       ztd::i16,
                       ztd::i32,
                       ztd::i64,
                       ztd::isize)
    {
        using Integer = TestType;

        SUBCASE("even numbers")
        {
            CHECK_FALSE(Integer(0).is_odd());
            CHECK_FALSE(Integer(2).is_odd());
            CHECK_FALSE(Integer(4).is_odd());
            CHECK_FALSE(Integer(6).is_odd());
            CHECK_FALSE(Integer(8).is_odd());
            CHECK_FALSE(Integer(10).is_odd());
            CHECK_FALSE(Integer(12).is_odd());
            CHECK_FALSE(Integer(14).is_odd());
            CHECK_FALSE(Integer(16).is_odd());
            CHECK_FALSE(Integer(18).is_odd());
            CHECK_FALSE(Integer(20).is_odd());
            CHECK_FALSE(Integer(22).is_odd());
            CHECK_FALSE(Integer(24).is_odd());
            CHECK_FALSE(Integer(26).is_odd());
            CHECK_FALSE(Integer(28).is_odd());
            CHECK_FALSE(Integer(30).is_odd());
        }

        SUBCASE("odd numbers")
        {
            CHECK(Integer(1).is_odd());
            CHECK(Integer(3).is_odd());
            CHECK(Integer(5).is_odd());
            CHECK(Integer(7).is_odd());
            CHECK(Integer(9).is_odd());
            CHECK(Integer(11).is_odd());
            CHECK(Integer(13).is_odd());
            CHECK(Integer(15).is_odd());
            CHECK(Integer(17).is_odd());
            CHECK(Integer(19).is_odd());
            CHECK(Integer(21).is_odd());
            CHECK(Integer(23).is_odd());
            CHECK(Integer(25).is_odd());
            CHECK(Integer(27).is_odd());
            CHECK(Integer(29).is_odd());
        }
    }

    TEST_CASE_TEMPLATE("ilog ",
                       TestType,
                       //
                       ztd::i8,
                       ztd::i16,
                       ztd::i32,
                       ztd::i64,
                       ztd::isize)
    {
        using Integer = TestType;

        SUBCASE("base")
        {
            for (auto v : std::views::iota(2, 100))
            {
                CHECK(Integer(v).ilog(Integer(v)) == 1_u32);
            }
        }
    }

    TEST_CASE_TEMPLATE("ilog2 ",
                       TestType,
                       //
                       ztd::i8,
                       ztd::i16,
                       ztd::i32,
                       ztd::i64,
                       ztd::isize)
    {
        using Integer = TestType;

        CHECK(Integer(2).ilog2() == 1_u32);
        CHECK(Integer(3).ilog2() == 1_u32);
        CHECK(Integer(4).ilog2() == 2_u32);
        CHECK(Integer(5).ilog2() == 2_u32);
        CHECK(Integer(6).ilog2() == 2_u32);
        CHECK(Integer(7).ilog2() == 2_u32);
        CHECK(Integer(8).ilog2() == 3_u32);
        CHECK(Integer(9).ilog2() == 3_u32);
        CHECK(Integer(10).ilog2() == 3_u32);
        CHECK(Integer(11).ilog2() == 3_u32);
        CHECK(Integer(12).ilog2() == 3_u32);
        CHECK(Integer(13).ilog2() == 3_u32);
        CHECK(Integer(14).ilog2() == 3_u32);
        CHECK(Integer(15).ilog2() == 3_u32);
        CHECK(Integer(16).ilog2() == 4_u32);
        CHECK(Integer(17).ilog2() == 4_u32);
        CHECK(Integer(18).ilog2() == 4_u32);
        CHECK(Integer(19).ilog2() == 4_u32);
        CHECK(Integer(20).ilog2() == 4_u32);
        CHECK(Integer(21).ilog2() == 4_u32);
        CHECK(Integer(22).ilog2() == 4_u32);
        CHECK(Integer(23).ilog2() == 4_u32);
        CHECK(Integer(24).ilog2() == 4_u32);
        CHECK(Integer(25).ilog2() == 4_u32);
        CHECK(Integer(26).ilog2() == 4_u32);
        CHECK(Integer(27).ilog2() == 4_u32);
        CHECK(Integer(28).ilog2() == 4_u32);
        CHECK(Integer(29).ilog2() == 4_u32);
        CHECK(Integer(30).ilog2() == 4_u32);
        CHECK(Integer(31).ilog2() == 4_u32);
        CHECK(Integer(32).ilog2() == 5_u32);
        CHECK(Integer(33).ilog2() == 5_u32);
        CHECK(Integer(34).ilog2() == 5_u32);
        CHECK(Integer(35).ilog2() == 5_u32);
        CHECK(Integer(36).ilog2() == 5_u32);
        CHECK(Integer(37).ilog2() == 5_u32);
        CHECK(Integer(38).ilog2() == 5_u32);
        CHECK(Integer(39).ilog2() == 5_u32);
        CHECK(Integer(40).ilog2() == 5_u32);
        CHECK(Integer(41).ilog2() == 5_u32);
        CHECK(Integer(42).ilog2() == 5_u32);
        CHECK(Integer(43).ilog2() == 5_u32);
        CHECK(Integer(44).ilog2() == 5_u32);
        CHECK(Integer(45).ilog2() == 5_u32);
        CHECK(Integer(46).ilog2() == 5_u32);
        CHECK(Integer(47).ilog2() == 5_u32);
        CHECK(Integer(48).ilog2() == 5_u32);
        CHECK(Integer(49).ilog2() == 5_u32);
        CHECK(Integer(50).ilog2() == 5_u32);
        CHECK(Integer(51).ilog2() == 5_u32);
        CHECK(Integer(52).ilog2() == 5_u32);
        CHECK(Integer(53).ilog2() == 5_u32);
        CHECK(Integer(54).ilog2() == 5_u32);
        CHECK(Integer(55).ilog2() == 5_u32);
        CHECK(Integer(56).ilog2() == 5_u32);
        CHECK(Integer(57).ilog2() == 5_u32);
        CHECK(Integer(58).ilog2() == 5_u32);
        CHECK(Integer(59).ilog2() == 5_u32);
        CHECK(Integer(60).ilog2() == 5_u32);
        CHECK(Integer(61).ilog2() == 5_u32);
        CHECK(Integer(62).ilog2() == 5_u32);
        CHECK(Integer(63).ilog2() == 5_u32);
        CHECK(Integer(64).ilog2() == 6_u32);
        CHECK(Integer(65).ilog2() == 6_u32);
        CHECK(Integer(66).ilog2() == 6_u32);
        CHECK(Integer(67).ilog2() == 6_u32);
        CHECK(Integer(68).ilog2() == 6_u32);
        CHECK(Integer(69).ilog2() == 6_u32);
        CHECK(Integer(70).ilog2() == 6_u32);
        CHECK(Integer(71).ilog2() == 6_u32);
        CHECK(Integer(72).ilog2() == 6_u32);
        CHECK(Integer(73).ilog2() == 6_u32);
        CHECK(Integer(74).ilog2() == 6_u32);
        CHECK(Integer(75).ilog2() == 6_u32);
        CHECK(Integer(76).ilog2() == 6_u32);
        CHECK(Integer(77).ilog2() == 6_u32);
        CHECK(Integer(78).ilog2() == 6_u32);
        CHECK(Integer(79).ilog2() == 6_u32);
        CHECK(Integer(80).ilog2() == 6_u32);
        CHECK(Integer(81).ilog2() == 6_u32);
        CHECK(Integer(82).ilog2() == 6_u32);
        CHECK(Integer(83).ilog2() == 6_u32);
        CHECK(Integer(84).ilog2() == 6_u32);
        CHECK(Integer(85).ilog2() == 6_u32);
        CHECK(Integer(86).ilog2() == 6_u32);
        CHECK(Integer(87).ilog2() == 6_u32);
        CHECK(Integer(88).ilog2() == 6_u32);
        CHECK(Integer(89).ilog2() == 6_u32);
        CHECK(Integer(90).ilog2() == 6_u32);
        CHECK(Integer(91).ilog2() == 6_u32);
        CHECK(Integer(92).ilog2() == 6_u32);
        CHECK(Integer(93).ilog2() == 6_u32);
        CHECK(Integer(94).ilog2() == 6_u32);
        CHECK(Integer(95).ilog2() == 6_u32);
        CHECK(Integer(96).ilog2() == 6_u32);
        CHECK(Integer(97).ilog2() == 6_u32);
        CHECK(Integer(98).ilog2() == 6_u32);
        CHECK(Integer(99).ilog2() == 6_u32);
        CHECK(Integer(100).ilog2() == 6_u32);
        CHECK(Integer(101).ilog2() == 6_u32);
        CHECK(Integer(102).ilog2() == 6_u32);
        CHECK(Integer(103).ilog2() == 6_u32);
        CHECK(Integer(104).ilog2() == 6_u32);
        CHECK(Integer(105).ilog2() == 6_u32);
        CHECK(Integer(106).ilog2() == 6_u32);
        CHECK(Integer(107).ilog2() == 6_u32);
        CHECK(Integer(108).ilog2() == 6_u32);
        CHECK(Integer(109).ilog2() == 6_u32);
        CHECK(Integer(110).ilog2() == 6_u32);
        CHECK(Integer(111).ilog2() == 6_u32);
        CHECK(Integer(112).ilog2() == 6_u32);
        CHECK(Integer(113).ilog2() == 6_u32);
        CHECK(Integer(114).ilog2() == 6_u32);
        CHECK(Integer(115).ilog2() == 6_u32);
        CHECK(Integer(116).ilog2() == 6_u32);
        CHECK(Integer(117).ilog2() == 6_u32);
        CHECK(Integer(118).ilog2() == 6_u32);
        CHECK(Integer(119).ilog2() == 6_u32);
        CHECK(Integer(120).ilog2() == 6_u32);
        CHECK(Integer(121).ilog2() == 6_u32);
        CHECK(Integer(122).ilog2() == 6_u32);
        CHECK(Integer(123).ilog2() == 6_u32);
        CHECK(Integer(124).ilog2() == 6_u32);
        CHECK(Integer(125).ilog2() == 6_u32);
        CHECK(Integer(126).ilog2() == 6_u32);
        CHECK(Integer(127).ilog2() == 6_u32);
    }

    TEST_CASE_TEMPLATE("ilog10 ",
                       TestType,
                       //
                       ztd::i8,
                       ztd::i16,
                       ztd::i32,
                       ztd::i64,
                       ztd::isize)
    {
        using Integer = TestType;

        CHECK(Integer(2).ilog10() == 0_u32);
        CHECK(Integer(3).ilog10() == 0_u32);
        CHECK(Integer(4).ilog10() == 0_u32);
        CHECK(Integer(5).ilog10() == 0_u32);
        CHECK(Integer(6).ilog10() == 0_u32);
        CHECK(Integer(7).ilog10() == 0_u32);
        CHECK(Integer(8).ilog10() == 0_u32);
        CHECK(Integer(9).ilog10() == 0_u32);
        CHECK(Integer(10).ilog10() == 1_u32);
        CHECK(Integer(11).ilog10() == 1_u32);
        CHECK(Integer(12).ilog10() == 1_u32);
        CHECK(Integer(13).ilog10() == 1_u32);
        CHECK(Integer(14).ilog10() == 1_u32);
        CHECK(Integer(15).ilog10() == 1_u32);
        CHECK(Integer(16).ilog10() == 1_u32);
        CHECK(Integer(17).ilog10() == 1_u32);
        CHECK(Integer(18).ilog10() == 1_u32);
        CHECK(Integer(19).ilog10() == 1_u32);
        CHECK(Integer(20).ilog10() == 1_u32);
        CHECK(Integer(21).ilog10() == 1_u32);
        CHECK(Integer(22).ilog10() == 1_u32);
        CHECK(Integer(23).ilog10() == 1_u32);
        CHECK(Integer(24).ilog10() == 1_u32);
        CHECK(Integer(25).ilog10() == 1_u32);
        CHECK(Integer(26).ilog10() == 1_u32);
        CHECK(Integer(27).ilog10() == 1_u32);
        CHECK(Integer(28).ilog10() == 1_u32);
        CHECK(Integer(29).ilog10() == 1_u32);
        CHECK(Integer(30).ilog10() == 1_u32);
        CHECK(Integer(31).ilog10() == 1_u32);
        CHECK(Integer(32).ilog10() == 1_u32);
        CHECK(Integer(33).ilog10() == 1_u32);
        CHECK(Integer(34).ilog10() == 1_u32);
        CHECK(Integer(35).ilog10() == 1_u32);
        CHECK(Integer(36).ilog10() == 1_u32);
        CHECK(Integer(37).ilog10() == 1_u32);
        CHECK(Integer(38).ilog10() == 1_u32);
        CHECK(Integer(39).ilog10() == 1_u32);
        CHECK(Integer(40).ilog10() == 1_u32);
        CHECK(Integer(41).ilog10() == 1_u32);
        CHECK(Integer(42).ilog10() == 1_u32);
        CHECK(Integer(43).ilog10() == 1_u32);
        CHECK(Integer(44).ilog10() == 1_u32);
        CHECK(Integer(45).ilog10() == 1_u32);
        CHECK(Integer(46).ilog10() == 1_u32);
        CHECK(Integer(47).ilog10() == 1_u32);
        CHECK(Integer(48).ilog10() == 1_u32);
        CHECK(Integer(49).ilog10() == 1_u32);
        CHECK(Integer(50).ilog10() == 1_u32);
        CHECK(Integer(51).ilog10() == 1_u32);
        CHECK(Integer(52).ilog10() == 1_u32);
        CHECK(Integer(53).ilog10() == 1_u32);
        CHECK(Integer(54).ilog10() == 1_u32);
        CHECK(Integer(55).ilog10() == 1_u32);
        CHECK(Integer(56).ilog10() == 1_u32);
        CHECK(Integer(57).ilog10() == 1_u32);
        CHECK(Integer(58).ilog10() == 1_u32);
        CHECK(Integer(59).ilog10() == 1_u32);
        CHECK(Integer(60).ilog10() == 1_u32);
        CHECK(Integer(61).ilog10() == 1_u32);
        CHECK(Integer(62).ilog10() == 1_u32);
        CHECK(Integer(63).ilog10() == 1_u32);
        CHECK(Integer(64).ilog10() == 1_u32);
        CHECK(Integer(65).ilog10() == 1_u32);
        CHECK(Integer(66).ilog10() == 1_u32);
        CHECK(Integer(67).ilog10() == 1_u32);
        CHECK(Integer(68).ilog10() == 1_u32);
        CHECK(Integer(69).ilog10() == 1_u32);
        CHECK(Integer(70).ilog10() == 1_u32);
        CHECK(Integer(71).ilog10() == 1_u32);
        CHECK(Integer(72).ilog10() == 1_u32);
        CHECK(Integer(73).ilog10() == 1_u32);
        CHECK(Integer(74).ilog10() == 1_u32);
        CHECK(Integer(75).ilog10() == 1_u32);
        CHECK(Integer(76).ilog10() == 1_u32);
        CHECK(Integer(77).ilog10() == 1_u32);
        CHECK(Integer(78).ilog10() == 1_u32);
        CHECK(Integer(79).ilog10() == 1_u32);
        CHECK(Integer(80).ilog10() == 1_u32);
        CHECK(Integer(81).ilog10() == 1_u32);
        CHECK(Integer(82).ilog10() == 1_u32);
        CHECK(Integer(83).ilog10() == 1_u32);
        CHECK(Integer(84).ilog10() == 1_u32);
        CHECK(Integer(85).ilog10() == 1_u32);
        CHECK(Integer(86).ilog10() == 1_u32);
        CHECK(Integer(87).ilog10() == 1_u32);
        CHECK(Integer(88).ilog10() == 1_u32);
        CHECK(Integer(89).ilog10() == 1_u32);
        CHECK(Integer(90).ilog10() == 1_u32);
        CHECK(Integer(91).ilog10() == 1_u32);
        CHECK(Integer(92).ilog10() == 1_u32);
        CHECK(Integer(93).ilog10() == 1_u32);
        CHECK(Integer(94).ilog10() == 1_u32);
        CHECK(Integer(95).ilog10() == 1_u32);
        CHECK(Integer(96).ilog10() == 1_u32);
        CHECK(Integer(97).ilog10() == 1_u32);
        CHECK(Integer(98).ilog10() == 1_u32);
        CHECK(Integer(99).ilog10() == 1_u32);
        CHECK(Integer(100).ilog10() == 2_u32);
        CHECK(Integer(101).ilog10() == 2_u32);
        CHECK(Integer(102).ilog10() == 2_u32);
        CHECK(Integer(103).ilog10() == 2_u32);
        CHECK(Integer(104).ilog10() == 2_u32);
        CHECK(Integer(105).ilog10() == 2_u32);
        CHECK(Integer(106).ilog10() == 2_u32);
        CHECK(Integer(107).ilog10() == 2_u32);
        CHECK(Integer(108).ilog10() == 2_u32);
        CHECK(Integer(109).ilog10() == 2_u32);
        CHECK(Integer(110).ilog10() == 2_u32);
        CHECK(Integer(111).ilog10() == 2_u32);
        CHECK(Integer(112).ilog10() == 2_u32);
        CHECK(Integer(113).ilog10() == 2_u32);
        CHECK(Integer(114).ilog10() == 2_u32);
        CHECK(Integer(115).ilog10() == 2_u32);
        CHECK(Integer(116).ilog10() == 2_u32);
        CHECK(Integer(117).ilog10() == 2_u32);
        CHECK(Integer(118).ilog10() == 2_u32);
        CHECK(Integer(119).ilog10() == 2_u32);
        CHECK(Integer(120).ilog10() == 2_u32);
        CHECK(Integer(121).ilog10() == 2_u32);
        CHECK(Integer(122).ilog10() == 2_u32);
        CHECK(Integer(123).ilog10() == 2_u32);
        CHECK(Integer(124).ilog10() == 2_u32);
        CHECK(Integer(125).ilog10() == 2_u32);
        CHECK(Integer(126).ilog10() == 2_u32);
        CHECK(Integer(127).ilog10() == 2_u32);
    }

    TEST_CASE_TEMPLATE("checked_ilog ",
                       TestType,
                       //
                       ztd::i8,
                       ztd::i16,
                       ztd::i32,
                       ztd::i64,
                       ztd::isize)
    {
        using Integer = TestType;

        SUBCASE("base")
        {
            for (auto v : std::views::iota(2, 100))
            {
                CHECK(Integer(v).checked_ilog(Integer(v)) == 1_u32);
            }
        }

        SUBCASE("negative")
        {
            CHECK(Integer(-2).checked_ilog(Integer(2)) == std::nullopt);
            CHECK(Integer(2).checked_ilog(Integer(-2)) == std::nullopt);
        }
    }

    TEST_CASE_TEMPLATE("checked_ilog2 ",
                       TestType,
                       //
                       ztd::i8,
                       ztd::i16,
                       ztd::i32,
                       ztd::i64,
                       ztd::isize)
    {
        using Integer = TestType;

        SUBCASE("negative")
        {
            CHECK(Integer(-2).checked_ilog2() == std::nullopt);
        }
    }

    TEST_CASE_TEMPLATE("checked_ilog10 ",
                       TestType,
                       //
                       ztd::i8,
                       ztd::i16,
                       ztd::i32,
                       ztd::i64,
                       ztd::isize)
    {
        using Integer = TestType;

        SUBCASE("negative")
        {
            CHECK(Integer(-2).checked_ilog10() == std::nullopt);
        }
    }

    TEST_CASE_TEMPLATE("isqrt ",
                       TestType,
                       //
                       ztd::i8,
                       ztd::i16,
                       ztd::i32,
                       ztd::i64,
                       ztd::isize)
    {
        using Integer = TestType;

        CHECK(Integer(0).isqrt() == Integer(0));
        CHECK(Integer(1).isqrt() == Integer(1));
        CHECK(Integer(2).isqrt() == Integer(1));
        CHECK(Integer(3).isqrt() == Integer(1));
        CHECK(Integer(4).isqrt() == Integer(2));
        CHECK(Integer(5).isqrt() == Integer(2));
        CHECK(Integer(6).isqrt() == Integer(2));
        CHECK(Integer(7).isqrt() == Integer(2));
        CHECK(Integer(8).isqrt() == Integer(2));
        CHECK(Integer(9).isqrt() == Integer(3));
        CHECK(Integer(10).isqrt() == Integer(3));
        CHECK(Integer(11).isqrt() == Integer(3));
        CHECK(Integer(12).isqrt() == Integer(3));
        CHECK(Integer(13).isqrt() == Integer(3));
        CHECK(Integer(14).isqrt() == Integer(3));
        CHECK(Integer(15).isqrt() == Integer(3));
        CHECK(Integer(16).isqrt() == Integer(4));
        CHECK(Integer(17).isqrt() == Integer(4));
        CHECK(Integer(18).isqrt() == Integer(4));
        CHECK(Integer(19).isqrt() == Integer(4));
        CHECK(Integer(20).isqrt() == Integer(4));
        CHECK(Integer(21).isqrt() == Integer(4));
        CHECK(Integer(22).isqrt() == Integer(4));
        CHECK(Integer(23).isqrt() == Integer(4));
        CHECK(Integer(24).isqrt() == Integer(4));
        CHECK(Integer(25).isqrt() == Integer(5));
        CHECK(Integer(26).isqrt() == Integer(5));
        CHECK(Integer(27).isqrt() == Integer(5));
        CHECK(Integer(28).isqrt() == Integer(5));
        CHECK(Integer(29).isqrt() == Integer(5));
        CHECK(Integer(30).isqrt() == Integer(5));
        CHECK(Integer(31).isqrt() == Integer(5));
        CHECK(Integer(32).isqrt() == Integer(5));
        CHECK(Integer(33).isqrt() == Integer(5));
        CHECK(Integer(34).isqrt() == Integer(5));
        CHECK(Integer(35).isqrt() == Integer(5));
        CHECK(Integer(36).isqrt() == Integer(6));
        CHECK(Integer(37).isqrt() == Integer(6));
        CHECK(Integer(38).isqrt() == Integer(6));
        CHECK(Integer(39).isqrt() == Integer(6));
        CHECK(Integer(40).isqrt() == Integer(6));
        CHECK(Integer(41).isqrt() == Integer(6));
        CHECK(Integer(42).isqrt() == Integer(6));
        CHECK(Integer(43).isqrt() == Integer(6));
        CHECK(Integer(44).isqrt() == Integer(6));
        CHECK(Integer(45).isqrt() == Integer(6));
        CHECK(Integer(46).isqrt() == Integer(6));
        CHECK(Integer(47).isqrt() == Integer(6));
        CHECK(Integer(48).isqrt() == Integer(6));
        CHECK(Integer(49).isqrt() == Integer(7));
        CHECK(Integer(50).isqrt() == Integer(7));
        CHECK(Integer(51).isqrt() == Integer(7));
        CHECK(Integer(52).isqrt() == Integer(7));
        CHECK(Integer(53).isqrt() == Integer(7));
        CHECK(Integer(54).isqrt() == Integer(7));
        CHECK(Integer(55).isqrt() == Integer(7));
        CHECK(Integer(56).isqrt() == Integer(7));
        CHECK(Integer(57).isqrt() == Integer(7));
        CHECK(Integer(58).isqrt() == Integer(7));
        CHECK(Integer(59).isqrt() == Integer(7));
        CHECK(Integer(60).isqrt() == Integer(7));
        CHECK(Integer(61).isqrt() == Integer(7));
        CHECK(Integer(62).isqrt() == Integer(7));
        CHECK(Integer(63).isqrt() == Integer(7));
        CHECK(Integer(64).isqrt() == Integer(8));
        CHECK(Integer(65).isqrt() == Integer(8));
        CHECK(Integer(66).isqrt() == Integer(8));
        CHECK(Integer(67).isqrt() == Integer(8));
        CHECK(Integer(68).isqrt() == Integer(8));
        CHECK(Integer(69).isqrt() == Integer(8));
        CHECK(Integer(70).isqrt() == Integer(8));
        CHECK(Integer(71).isqrt() == Integer(8));
        CHECK(Integer(72).isqrt() == Integer(8));
        CHECK(Integer(73).isqrt() == Integer(8));
        CHECK(Integer(74).isqrt() == Integer(8));
        CHECK(Integer(75).isqrt() == Integer(8));
        CHECK(Integer(76).isqrt() == Integer(8));
        CHECK(Integer(77).isqrt() == Integer(8));
        CHECK(Integer(78).isqrt() == Integer(8));
        CHECK(Integer(79).isqrt() == Integer(8));
        CHECK(Integer(80).isqrt() == Integer(8));
        CHECK(Integer(81).isqrt() == Integer(9));
        CHECK(Integer(82).isqrt() == Integer(9));
        CHECK(Integer(83).isqrt() == Integer(9));
        CHECK(Integer(84).isqrt() == Integer(9));
        CHECK(Integer(85).isqrt() == Integer(9));
        CHECK(Integer(86).isqrt() == Integer(9));
        CHECK(Integer(87).isqrt() == Integer(9));
        CHECK(Integer(88).isqrt() == Integer(9));
        CHECK(Integer(89).isqrt() == Integer(9));
        CHECK(Integer(90).isqrt() == Integer(9));
        CHECK(Integer(91).isqrt() == Integer(9));
        CHECK(Integer(92).isqrt() == Integer(9));
        CHECK(Integer(93).isqrt() == Integer(9));
        CHECK(Integer(94).isqrt() == Integer(9));
        CHECK(Integer(95).isqrt() == Integer(9));
        CHECK(Integer(96).isqrt() == Integer(9));
        CHECK(Integer(97).isqrt() == Integer(9));
        CHECK(Integer(98).isqrt() == Integer(9));
        CHECK(Integer(99).isqrt() == Integer(9));
        CHECK(Integer(100).isqrt() == Integer(10));
        CHECK(Integer(101).isqrt() == Integer(10));
        CHECK(Integer(102).isqrt() == Integer(10));
        CHECK(Integer(103).isqrt() == Integer(10));
        CHECK(Integer(104).isqrt() == Integer(10));
        CHECK(Integer(105).isqrt() == Integer(10));
        CHECK(Integer(106).isqrt() == Integer(10));
        CHECK(Integer(107).isqrt() == Integer(10));
        CHECK(Integer(108).isqrt() == Integer(10));
        CHECK(Integer(109).isqrt() == Integer(10));
        CHECK(Integer(110).isqrt() == Integer(10));
        CHECK(Integer(111).isqrt() == Integer(10));
        CHECK(Integer(112).isqrt() == Integer(10));
        CHECK(Integer(113).isqrt() == Integer(10));
        CHECK(Integer(114).isqrt() == Integer(10));
        CHECK(Integer(115).isqrt() == Integer(10));
        CHECK(Integer(116).isqrt() == Integer(10));
        CHECK(Integer(117).isqrt() == Integer(10));
        CHECK(Integer(118).isqrt() == Integer(10));
        CHECK(Integer(119).isqrt() == Integer(10));
        CHECK(Integer(120).isqrt() == Integer(10));
        CHECK(Integer(121).isqrt() == Integer(11));
        CHECK(Integer(122).isqrt() == Integer(11));
        CHECK(Integer(123).isqrt() == Integer(11));
        CHECK(Integer(124).isqrt() == Integer(11));
        CHECK(Integer(125).isqrt() == Integer(11));
        CHECK(Integer(126).isqrt() == Integer(11));
        CHECK(Integer(127).isqrt() == Integer(11));
    }

    TEST_CASE_TEMPLATE("checked_isqrt ",
                       TestType,
                       //
                       ztd::i8,
                       ztd::i16,
                       ztd::i32,
                       ztd::i64,
                       ztd::isize)
    {
        using Integer = TestType;

        CHECK(Integer::MIN().checked_isqrt() == std::nullopt);
        CHECK(Integer(-10).checked_isqrt() == std::nullopt);
        CHECK(Integer(-9).checked_isqrt() == std::nullopt);
        CHECK(Integer(-8).checked_isqrt() == std::nullopt);
        CHECK(Integer(-7).checked_isqrt() == std::nullopt);
        CHECK(Integer(-6).checked_isqrt() == std::nullopt);
        CHECK(Integer(-5).checked_isqrt() == std::nullopt);
        CHECK(Integer(-4).checked_isqrt() == std::nullopt);
        CHECK(Integer(-3).checked_isqrt() == std::nullopt);
        CHECK(Integer(-2).checked_isqrt() == std::nullopt);
        CHECK(Integer(-1).checked_isqrt() == std::nullopt);

        CHECK(Integer(0).checked_isqrt() == Integer(0));
        CHECK(Integer(1).checked_isqrt() == Integer(1));
        CHECK(Integer(2).checked_isqrt() == Integer(1));
        CHECK(Integer(3).checked_isqrt() == Integer(1));
        CHECK(Integer(4).checked_isqrt() == Integer(2));
        CHECK(Integer(5).checked_isqrt() == Integer(2));
        CHECK(Integer(6).checked_isqrt() == Integer(2));
        CHECK(Integer(7).checked_isqrt() == Integer(2));
        CHECK(Integer(8).checked_isqrt() == Integer(2));
        CHECK(Integer(9).checked_isqrt() == Integer(3));
        CHECK(Integer(10).checked_isqrt() == Integer(3));
        CHECK(Integer(11).checked_isqrt() == Integer(3));
        CHECK(Integer(12).checked_isqrt() == Integer(3));
        CHECK(Integer(13).checked_isqrt() == Integer(3));
        CHECK(Integer(14).checked_isqrt() == Integer(3));
        CHECK(Integer(15).checked_isqrt() == Integer(3));
        CHECK(Integer(16).checked_isqrt() == Integer(4));
        CHECK(Integer(17).checked_isqrt() == Integer(4));
        CHECK(Integer(18).checked_isqrt() == Integer(4));
        CHECK(Integer(19).checked_isqrt() == Integer(4));
        CHECK(Integer(20).checked_isqrt() == Integer(4));
        CHECK(Integer(21).checked_isqrt() == Integer(4));
        CHECK(Integer(22).checked_isqrt() == Integer(4));
        CHECK(Integer(23).checked_isqrt() == Integer(4));
        CHECK(Integer(24).checked_isqrt() == Integer(4));
        CHECK(Integer(25).checked_isqrt() == Integer(5));
        CHECK(Integer(26).checked_isqrt() == Integer(5));
        CHECK(Integer(27).checked_isqrt() == Integer(5));
        CHECK(Integer(28).checked_isqrt() == Integer(5));
        CHECK(Integer(29).checked_isqrt() == Integer(5));
        CHECK(Integer(30).checked_isqrt() == Integer(5));
        CHECK(Integer(31).checked_isqrt() == Integer(5));
        CHECK(Integer(32).checked_isqrt() == Integer(5));
        CHECK(Integer(33).checked_isqrt() == Integer(5));
        CHECK(Integer(34).checked_isqrt() == Integer(5));
        CHECK(Integer(35).checked_isqrt() == Integer(5));
        CHECK(Integer(36).checked_isqrt() == Integer(6));
        CHECK(Integer(37).checked_isqrt() == Integer(6));
        CHECK(Integer(38).checked_isqrt() == Integer(6));
        CHECK(Integer(39).checked_isqrt() == Integer(6));
        CHECK(Integer(40).checked_isqrt() == Integer(6));
        CHECK(Integer(41).checked_isqrt() == Integer(6));
        CHECK(Integer(42).checked_isqrt() == Integer(6));
        CHECK(Integer(43).checked_isqrt() == Integer(6));
        CHECK(Integer(44).checked_isqrt() == Integer(6));
        CHECK(Integer(45).checked_isqrt() == Integer(6));
        CHECK(Integer(46).checked_isqrt() == Integer(6));
        CHECK(Integer(47).checked_isqrt() == Integer(6));
        CHECK(Integer(48).checked_isqrt() == Integer(6));
        CHECK(Integer(49).checked_isqrt() == Integer(7));
        CHECK(Integer(50).checked_isqrt() == Integer(7));
        CHECK(Integer(51).checked_isqrt() == Integer(7));
        CHECK(Integer(52).checked_isqrt() == Integer(7));
        CHECK(Integer(53).checked_isqrt() == Integer(7));
        CHECK(Integer(54).checked_isqrt() == Integer(7));
        CHECK(Integer(55).checked_isqrt() == Integer(7));
        CHECK(Integer(56).checked_isqrt() == Integer(7));
        CHECK(Integer(57).checked_isqrt() == Integer(7));
        CHECK(Integer(58).checked_isqrt() == Integer(7));
        CHECK(Integer(59).checked_isqrt() == Integer(7));
        CHECK(Integer(60).checked_isqrt() == Integer(7));
        CHECK(Integer(61).checked_isqrt() == Integer(7));
        CHECK(Integer(62).checked_isqrt() == Integer(7));
        CHECK(Integer(63).checked_isqrt() == Integer(7));
        CHECK(Integer(64).checked_isqrt() == Integer(8));
        CHECK(Integer(65).checked_isqrt() == Integer(8));
        CHECK(Integer(66).checked_isqrt() == Integer(8));
        CHECK(Integer(67).checked_isqrt() == Integer(8));
        CHECK(Integer(68).checked_isqrt() == Integer(8));
        CHECK(Integer(69).checked_isqrt() == Integer(8));
        CHECK(Integer(70).checked_isqrt() == Integer(8));
        CHECK(Integer(71).checked_isqrt() == Integer(8));
        CHECK(Integer(72).checked_isqrt() == Integer(8));
        CHECK(Integer(73).checked_isqrt() == Integer(8));
        CHECK(Integer(74).checked_isqrt() == Integer(8));
        CHECK(Integer(75).checked_isqrt() == Integer(8));
        CHECK(Integer(76).checked_isqrt() == Integer(8));
        CHECK(Integer(77).checked_isqrt() == Integer(8));
        CHECK(Integer(78).checked_isqrt() == Integer(8));
        CHECK(Integer(79).checked_isqrt() == Integer(8));
        CHECK(Integer(80).checked_isqrt() == Integer(8));
        CHECK(Integer(81).checked_isqrt() == Integer(9));
        CHECK(Integer(82).checked_isqrt() == Integer(9));
        CHECK(Integer(83).checked_isqrt() == Integer(9));
        CHECK(Integer(84).checked_isqrt() == Integer(9));
        CHECK(Integer(85).checked_isqrt() == Integer(9));
        CHECK(Integer(86).checked_isqrt() == Integer(9));
        CHECK(Integer(87).checked_isqrt() == Integer(9));
        CHECK(Integer(88).checked_isqrt() == Integer(9));
        CHECK(Integer(89).checked_isqrt() == Integer(9));
        CHECK(Integer(90).checked_isqrt() == Integer(9));
        CHECK(Integer(91).checked_isqrt() == Integer(9));
        CHECK(Integer(92).checked_isqrt() == Integer(9));
        CHECK(Integer(93).checked_isqrt() == Integer(9));
        CHECK(Integer(94).checked_isqrt() == Integer(9));
        CHECK(Integer(95).checked_isqrt() == Integer(9));
        CHECK(Integer(96).checked_isqrt() == Integer(9));
        CHECK(Integer(97).checked_isqrt() == Integer(9));
        CHECK(Integer(98).checked_isqrt() == Integer(9));
        CHECK(Integer(99).checked_isqrt() == Integer(9));
        CHECK(Integer(100).checked_isqrt() == Integer(10));
        CHECK(Integer(101).checked_isqrt() == Integer(10));
        CHECK(Integer(102).checked_isqrt() == Integer(10));
        CHECK(Integer(103).checked_isqrt() == Integer(10));
        CHECK(Integer(104).checked_isqrt() == Integer(10));
        CHECK(Integer(105).checked_isqrt() == Integer(10));
        CHECK(Integer(106).checked_isqrt() == Integer(10));
        CHECK(Integer(107).checked_isqrt() == Integer(10));
        CHECK(Integer(108).checked_isqrt() == Integer(10));
        CHECK(Integer(109).checked_isqrt() == Integer(10));
        CHECK(Integer(110).checked_isqrt() == Integer(10));
        CHECK(Integer(111).checked_isqrt() == Integer(10));
        CHECK(Integer(112).checked_isqrt() == Integer(10));
        CHECK(Integer(113).checked_isqrt() == Integer(10));
        CHECK(Integer(114).checked_isqrt() == Integer(10));
        CHECK(Integer(115).checked_isqrt() == Integer(10));
        CHECK(Integer(116).checked_isqrt() == Integer(10));
        CHECK(Integer(117).checked_isqrt() == Integer(10));
        CHECK(Integer(118).checked_isqrt() == Integer(10));
        CHECK(Integer(119).checked_isqrt() == Integer(10));
        CHECK(Integer(120).checked_isqrt() == Integer(10));
        CHECK(Integer(121).checked_isqrt() == Integer(11));
        CHECK(Integer(122).checked_isqrt() == Integer(11));
        CHECK(Integer(123).checked_isqrt() == Integer(11));
        CHECK(Integer(124).checked_isqrt() == Integer(11));
        CHECK(Integer(125).checked_isqrt() == Integer(11));
        CHECK(Integer(126).checked_isqrt() == Integer(11));
        CHECK(Integer(127).checked_isqrt() == Integer(11));
    }

    TEST_CASE_TEMPLATE("random ",
                       TestType,
                       //
                       ztd::i8,
                       ztd::i16,
                       ztd::i32,
                       ztd::i64,
                       ztd::isize)
    {
        using Integer = TestType;

        SUBCASE("small range")
        {
            const auto min = Integer(1);
            const auto max = Integer(100);

            for (auto _ : std::views::iota(0, 100))
            {
                const auto value = Integer::random(min, max);
                CHECK(value >= min);
                CHECK(value <= max);
            }
        }

        SUBCASE("whole range")
        {
            const auto min = Integer::MIN();
            const auto max = Integer::MAX();

            for (auto _ : std::views::iota(0, 100))
            {
                const auto value = Integer::random(min, max);
                CHECK(value >= min);
                CHECK(value <= max);
            }
        }

        SUBCASE("zero range")
        {
            const auto min = Integer(69);
            const auto max = Integer(69);

            for (auto _ : std::views::iota(0, 10))
            {
                const auto value = Integer::random(min, max);
                CHECK(value == min);
            }
        }
    }

    TEST_CASE_TEMPLATE("next_multiple_of",
                       TestType,
                       //
                       ztd::i8,
                       ztd::i16,
                       ztd::i32,
                       ztd::i64,
                       ztd::isize)
    {
        using Integer = TestType;

        CHECK(Integer(16).next_multiple_of(Integer(8)) == 16);
        CHECK(Integer(23).next_multiple_of(Integer(8)) == 24);
        CHECK(Integer(16).next_multiple_of(Integer(-8)) == 16);
        CHECK(Integer(23).next_multiple_of(Integer(-8)) == 16);
        CHECK(Integer(-16).next_multiple_of(Integer(8)) == -16);
        CHECK(Integer(-23).next_multiple_of(Integer(8)) == -16);
        CHECK(Integer(-16).next_multiple_of(Integer(-8)) == -16);
        CHECK(Integer(-23).next_multiple_of(Integer(-8)) == -24);
        CHECK(Integer(4).next_multiple_of(Integer(-20)) == 0);
        CHECK(Integer(-20).next_multiple_of(Integer(-25)) == -25);
        CHECK(Integer::MIN().next_multiple_of(Integer(-1)) == Integer::MIN());
    }

    TEST_CASE("checked_next_multiple_of overflow and zero")
    {
        CHECK(ztd::i8(127).checked_next_multiple_of(ztd::i8(8)) == std::nullopt);
        CHECK(ztd::i8(-128).checked_next_multiple_of(ztd::i8(-7)) == std::nullopt);
        CHECK(ztd::i8(100).checked_next_multiple_of(ztd::i8(-30)) == 90);
        CHECK(ztd::u8(255).checked_next_multiple_of(ztd::u8(100)) == std::nullopt);
        CHECK(ztd::u8(5).checked_next_multiple_of(ztd::u8(0)) == std::nullopt);
        CHECK(ztd::u8(200).checked_next_multiple_of(ztd::u8(100)) == 200);

        CHECK(ztd::u8::MAX().checked_next_multiple_of(2) == std::nullopt);
    }
}
