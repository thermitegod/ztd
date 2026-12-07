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
#include <ranges>

#include <doctest/doctest.h>

#include "data/add-data.hxx"
#include "data/div-data.hxx"
#include "data/mul-data.hxx"
#include "data/pow-data.hxx"
#include "data/rem-data.hxx"
#include "data/sub-data.hxx"
#include "ztd/detail/types.hxx"

TEST_SUITE("unsigned integer<T>")
{
    using namespace ztd::literals::type_literals;

    TEST_CASE_TEMPLATE("std::formatter ",
                       TestType,
                       //
                       ztd::u8,
                       ztd::u16,
                       ztd::u32,
                       ztd::u64,
                       ztd::usize)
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

    TEST_CASE_TEMPLATE("abs_diff ",
                       TestType,
                       //
                       ztd::u8,
                       ztd::u16,
                       ztd::u32,
                       ztd::u64,
                       ztd::usize)
    {
        using Integer = TestType;

        CHECK((Integer(100)).abs_diff(Integer(80)) == Integer(20));
        CHECK((Integer(100)).abs_diff(Integer(10)) == Integer(90));

        CHECK((Integer(80)).abs_diff(Integer(100)) == Integer(20));
        CHECK((Integer(10)).abs_diff(Integer(100)) == Integer(90));
    }

    TEST_CASE_TEMPLATE("checked_signed_diff ",
                       TestType,
                       //
                       ztd::u8,
                       ztd::u16,
                       ztd::u32,
                       ztd::u64,
                       ztd::usize)
    {
        using Integer = TestType;
        using Signed = Integer::signed_t;

        constexpr std::uint32_t top = Integer::BITS().data() - 1;

        const Integer zero(0);
        const Integer half = Integer(1) << top;
        const Integer below_half = half - 1;

        SUBCASE("equal operands")
        {
            for (const Integer v : {zero, Integer(1), below_half, half, Integer::MAX()})
            {
                CAPTURE(v);
                CHECK(v.checked_signed_diff(v) == 0);
            }
        }

        SUBCASE("small differences")
        {
            CHECK(Integer(100).checked_signed_diff(Integer(50)) == 50);
            CHECK(Integer(50).checked_signed_diff(Integer(100)) == -50);
        }

        SUBCASE("small difference sign boundary")
        {
            CHECK(half.checked_signed_diff(below_half) == 1);
            CHECK(below_half.checked_signed_diff(half) == -1);
            CHECK(Integer::MAX().checked_signed_diff(Integer::MAX() - 1) == 1);
            CHECK((Integer::MAX() - 1).checked_signed_diff(Integer::MAX()) == -1);
        }

        SUBCASE("limits")
        {
            CHECK(below_half.checked_signed_diff(zero) == Signed::MAX());
            CHECK(zero.checked_signed_diff(half) == Signed::MIN());
        }

        SUBCASE("overflow")
        {
            CHECK(half.checked_signed_diff(zero) == std::nullopt);
            CHECK(zero.checked_signed_diff(half + 1) == std::nullopt);

            CHECK(Integer::MAX().checked_signed_diff(zero) == std::nullopt);
            CHECK(zero.checked_signed_diff(Integer::MAX()) == std::nullopt);
        }
    }

    TEST_CASE_TEMPLATE("max ",
                       TestType,
                       //
                       ztd::u8,
                       ztd::u16,
                       ztd::u32,
                       ztd::u64,
                       ztd::usize)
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
                       ztd::u8,
                       ztd::u16,
                       ztd::u32,
                       ztd::u64,
                       ztd::usize)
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
                       ztd::u8,
                       ztd::u16,
                       ztd::u32,
                       ztd::u64,
                       ztd::usize)
    {
        using Integer = TestType;

        SUBCASE("inside range")
        {
            CHECK(Integer(5).clamp(Integer(1), Integer(10)) == 5);
            CHECK(Integer(2).clamp(Integer(1), Integer(10)) == 2);
        }

        SUBCASE("below range return min")
        {
            CHECK(Integer(0).clamp(Integer(1), Integer(10)) == 1);
            CHECK(Integer(3).clamp(Integer(5), Integer(10)) == 5);
        }

        SUBCASE("above range return max")
        {
            CHECK(Integer(20).clamp(Integer(1), Integer(10)) == 10);
            CHECK(Integer(100).clamp(Integer(5), Integer(10)) == 10);
        }

        SUBCASE("range bounds")
        {
            CHECK(Integer(1).clamp(Integer(1), Integer(10)) == 1);
            CHECK(Integer(10).clamp(Integer(1), Integer(10)) == 10);
        }
    }

    TEST_CASE_TEMPLATE("midpoint",
                       TestType,
                       //
                       ztd::u8,
                       ztd::u16,
                       ztd::u32,
                       ztd::u64,
                       ztd::usize)
    {
        using Integer = TestType;

        SUBCASE("basic")
        {
            CHECK(Integer(2).midpoint(Integer(8)) == 5);
            CHECK(Integer(0).midpoint(Integer(10)) == 5);
            CHECK(Integer(100).midpoint(Integer(100)) == 100);
        }

        SUBCASE("rounds down")
        {
            CHECK(Integer(0).midpoint(Integer(1)) == 0);
            CHECK(Integer(1).midpoint(Integer(0)) == 0);
            CHECK(Integer(1).midpoint(Integer(2)) == 1);
            CHECK(Integer(5).midpoint(Integer(8)) == 6);
            CHECK(Integer(8).midpoint(Integer(5)) == 6);
        }
    }

    TEST_CASE_TEMPLATE("is_even ",
                       TestType,
                       //
                       ztd::u8,
                       ztd::u16,
                       ztd::u32,
                       ztd::u64,
                       ztd::usize)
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
                       ztd::u8,
                       ztd::u16,
                       ztd::u32,
                       ztd::u64,
                       ztd::usize)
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
                       ztd::u8,
                       ztd::u16,
                       ztd::u32,
                       ztd::u64,
                       ztd::usize)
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
                       ztd::u8,
                       ztd::u16,
                       ztd::u32,
                       ztd::u64,
                       ztd::usize)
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
                       ztd::u8,
                       ztd::u16,
                       ztd::u32,
                       ztd::u64,
                       ztd::usize)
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
                       ztd::u8,
                       ztd::u16,
                       ztd::u32,
                       ztd::u64,
                       ztd::usize)
    {
        using Integer = TestType;

        SUBCASE("base")
        {
            for (auto v : std::views::iota(2, 100))
            {
                CHECK(Integer(v).checked_ilog(Integer(v)) == 1_u32);
            }
        }
    }

    TEST_CASE_TEMPLATE("isqrt ",
                       TestType,
                       //
                       ztd::u8,
                       ztd::u16,
                       ztd::u32,
                       ztd::u64,
                       ztd::usize)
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
    TEST_CASE_TEMPLATE("random ",
                       TestType,
                       //
                       ztd::u8,
                       ztd::u16,
                       ztd::u32,
                       ztd::u64,
                       ztd::usize)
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

    static constexpr auto powers = []
    {
        std::array<std::uint64_t, 64> a{};
        for (std::size_t i = 0; i < a.size(); ++i)
        {
            a[i] = std::uint64_t{1} << i;
        }
        return a;
    }();

    TEST_CASE_TEMPLATE("is_power_of_two ",
                       TestType,
                       //
                       ztd::u8,
                       ztd::u16,
                       ztd::u32,
                       ztd::u64,
                       ztd::usize)
    {
        using Integer = TestType;

        SUBCASE("is a power of two")
        {
            for (auto idx : std::views::iota(0u, Integer::BITS().data() - 1))
            {
                auto x = Integer(powers.at(idx));

                CHECK(x.is_power_of_two());
            }
        }

        SUBCASE("is not a power of two")
        {
            for (auto idx : std::views::iota(2u, Integer::BITS().data() - 1))
            {
                auto x = Integer(powers.at(idx) - 1ull);
                CHECK_MESSAGE(!x.is_power_of_two(), x);
            }
        }
    }

    TEST_CASE_TEMPLATE("next_power_of_two ",
                       TestType,
                       //
                       ztd::u8,
                       ztd::u16,
                       ztd::u32,
                       ztd::u64,
                       ztd::usize)
    {
        using Integer = TestType;

        constexpr auto top = Integer::BITS().data() - 1;

        SUBCASE("is a power of two")
        {
            for (auto idx : std::views::iota(2u, top + 1))
            {
                auto x = Integer(powers.at(idx) - 1);

                CHECK(x.next_power_of_two() == powers.at(idx));
            }
        }
    }

    TEST_CASE_TEMPLATE("checked_next_power_of_two",
                       TestType,
                       //
                       ztd::u8,
                       ztd::u16,
                       ztd::u32,
                       ztd::u64,
                       ztd::usize)
    {
        using Integer = TestType;

        constexpr auto top = Integer::BITS().data() - 1;

        SUBCASE("0, 1 map to 1")
        {
            CHECK(Integer(0).checked_next_power_of_two() == 1);
            CHECK(Integer(1).checked_next_power_of_two() == 1);
        }

        SUBCASE("rounds up")
        {
            for (const auto idx : std::views::iota(2u, top + 1))
            {
                const auto x = Integer(powers.at(idx) - 1);
                CHECK(x.checked_next_power_of_two() == powers.at(idx));
            }
        }

        SUBCASE("overflow")
        {
            CHECK(Integer(powers.at(top) + 1).checked_next_power_of_two() == std::nullopt);
            CHECK(Integer::MAX().checked_next_power_of_two() == std::nullopt);
        }
    }

    TEST_CASE_TEMPLATE("wrapping_next_power_of_two ",
                       TestType,
                       //
                       ztd::u8,
                       ztd::u16,
                       ztd::u32,
                       ztd::u64,
                       ztd::usize)
    {
        using Integer = TestType;
        using value_type = Integer::value_type;

        constexpr auto top = Integer::BITS().data() - 1;

        const auto pow2 = [](const auto k) { return static_cast<value_type>(value_type{1} << k); };

        SUBCASE("0, 1 map to 1")
        {
            CHECK(Integer(0).wrapping_next_power_of_two() == 1);
            CHECK(Integer(1).wrapping_next_power_of_two() == 1);
        }

        SUBCASE("exact maps to self")
        {
            for (const auto k : std::views::iota(0u, top + 1))
            {
                CHECK(Integer(pow2(k)).wrapping_next_power_of_two() == pow2(k));
            }
        }

        SUBCASE("values above power round to next power")
        {
            for (const auto k : std::views::iota(1u, top))
            {
                const auto x = Integer(pow2(k) + 1);
                CHECK(x.wrapping_next_power_of_two() == pow2(k + 1));
            }
        }

        SUBCASE("values below power round to that power")
        {
            for (const auto k : std::views::iota(2u, top + 1))
            {
                const auto x = Integer(pow2(k) - 1);
                CHECK(x.wrapping_next_power_of_two() == pow2(k));
            }
        }

        SUBCASE("wrap to 0")
        {
            CHECK(Integer(pow2(top) + 1).wrapping_next_power_of_two() == 0);
            CHECK(Integer::MAX().wrapping_next_power_of_two() == 0);
        }
    }

    TEST_CASE_TEMPLATE("is_multiple_of ",
                       TestType,
                       //
                       ztd::u8,
                       ztd::u16,
                       ztd::u32,
                       ztd::u64,
                       ztd::usize)
    {
        using Integer = TestType;

        CHECK(Integer(0).is_multiple_of(0));
        CHECK_FALSE(Integer(5).is_multiple_of(0));

        CHECK_FALSE(Integer(5).is_multiple_of(3));
        CHECK(Integer(10).is_multiple_of(5));
        CHECK(Integer(100).is_multiple_of(2));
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
        CHECK(Integer(31).next_multiple_of(Integer(8)) == 32);
        CHECK(Integer(32).next_multiple_of(Integer(8)) == 32);
        CHECK(Integer(33).next_multiple_of(Integer(8)) == 40);
    }

    TEST_CASE("checked_next_multiple_of overflow and zero")
    {
        CHECK(ztd::i8(127).checked_next_multiple_of(ztd::i8(8)) == std::nullopt);
        CHECK(ztd::u8(255).checked_next_multiple_of(ztd::u8(100)) == std::nullopt);
        CHECK(ztd::u8(5).checked_next_multiple_of(ztd::u8(0)) == std::nullopt);
        CHECK(ztd::u8(200).checked_next_multiple_of(ztd::u8(100)) == 200);

        CHECK(ztd::u8::MAX().checked_next_multiple_of(2) == std::nullopt);
    }
}
