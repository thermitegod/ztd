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

#include <ranges>

#include <doctest/doctest.h>

#include "ztd/detail/types.hxx"

TEST_SUITE("unsigned integer<T>")
{
    using namespace ztd::literals::type_literals;

    TEST_CASE_TEMPLATE("count_ones ",
                       TestType,
                       //
                       ztd::u8,
                       ztd::u16,
                       ztd::u32,
                       ztd::u64,
                       ztd::usize)
    {
        using Integer = TestType;

        // using type = typename Integer::value_type;

        SUBCASE("basic") {}

        SUBCASE("max")
        {
            CHECK(Integer::MAX().count_ones() == Integer::BITS());
        }

        SUBCASE("min")
        {
            CHECK(Integer::MIN().count_ones() == 0);
        }
    }

    TEST_CASE_TEMPLATE("count_zeros ",
                       TestType,
                       //
                       ztd::u8,
                       ztd::u16,
                       ztd::u32,
                       ztd::u64,
                       ztd::usize)
    {
        using Integer = TestType;

        // using type = typename Integer::value_type;

        SUBCASE("basic") {}

        SUBCASE("max")
        {
            CHECK(Integer::MAX().count_zeros() == 0);
        }

        SUBCASE("min")
        {
            CHECK(Integer::MIN().count_zeros() == Integer::BITS());
        }
    }

    TEST_CASE_TEMPLATE("leading_ones ",
                       TestType,
                       //
                       ztd::u8,
                       ztd::u16,
                       ztd::u32,
                       ztd::u64,
                       ztd::usize)
    {
        using Integer = TestType;

        // using type = typename Integer::value_type;

        SUBCASE("basic") {}

        SUBCASE("max")
        {
            CHECK(Integer::MAX().leading_ones() == Integer::BITS());
        }

        SUBCASE("min")
        {
            CHECK(Integer::MIN().leading_ones() == 0);
        }
    }

    TEST_CASE_TEMPLATE("leading_zeros ",
                       TestType,
                       //
                       ztd::u8,
                       ztd::u16,
                       ztd::u32,
                       ztd::u64,
                       ztd::usize)
    {
        using Integer = TestType;

        // using type = typename Integer::value_type;

        SUBCASE("basic") {}

        SUBCASE("max")
        {
            CHECK(Integer::MAX().leading_zeros() == 0);
        }

        SUBCASE("min")
        {
            CHECK(Integer::MIN().leading_zeros() == Integer::BITS());
        }
    }

    TEST_CASE_TEMPLATE("trailing_ones ",
                       TestType,
                       //
                       ztd::u8,
                       ztd::u16,
                       ztd::u32,
                       ztd::u64,
                       ztd::usize)
    {
        using Integer = TestType;

        // using type = typename Integer::value_type;

        SUBCASE("basic") {}

        SUBCASE("max")
        {
            CHECK(Integer::MAX().trailing_ones() == Integer::BITS());
        }

        SUBCASE("min")
        {
            CHECK(Integer::MIN().trailing_ones() == 0);
        }
    }

    TEST_CASE_TEMPLATE("trailing_zeros ",
                       TestType,
                       //
                       ztd::u8,
                       ztd::u16,
                       ztd::u32,
                       ztd::u64,
                       ztd::usize)
    {
        using Integer = TestType;

        // using type = typename Integer::value_type;

        SUBCASE("basic") {}

        SUBCASE("max")
        {
            CHECK(Integer::MAX().trailing_zeros() == 0);
        }

        SUBCASE("min")
        {
            CHECK(Integer::MIN().trailing_zeros() == Integer::BITS());
        }
    }

    TEST_CASE_TEMPLATE("highest_one and lowest_one",
                       TestType,
                       //
                       ztd::u8,
                       ztd::u16,
                       ztd::u32,
                       ztd::u64,
                       ztd::usize)
    {
        using Integer = TestType;

        constexpr std::uint32_t top = Integer::BITS().data() - 1;

        SUBCASE("zero")
        {
            CHECK(Integer(0).highest_one() == std::nullopt);
            CHECK(Integer(0).lowest_one() == std::nullopt);
        }

        SUBCASE("single bit")
        {
            for (const auto k : std::views::iota(0u, top + 1))
            {
                CAPTURE(k);
                const Integer x = Integer(1) << k;
                CHECK(x.highest_one() == k);
                CHECK(x.lowest_one() == k);
            }
        }

        SUBCASE("two bits")
        {
            for (const auto lo : std::views::iota(0u, top + 1))
            {
                for (const auto hi : std::views::iota(lo, top + 1))
                {
                    CAPTURE(lo);
                    CAPTURE(hi);
                    const Integer x = (Integer(1) << lo) | (Integer(1) << hi);
                    CHECK(x.lowest_one() == lo);
                    CHECK(x.highest_one() == hi);
                }
            }
        }

        SUBCASE("all bits set")
        {
            CHECK((~Integer(0)).highest_one() == top);
            CHECK((~Integer(0)).lowest_one() == 0);
        }

        SUBCASE("limits")
        {
            if constexpr (Integer::tag::is_signed)
            {
                CHECK(Integer::MAX().highest_one() == top - 1);
                CHECK(Integer::MAX().lowest_one() == 0);
                CHECK(Integer::MIN().highest_one() == top);
                CHECK(Integer::MIN().lowest_one() == top);
            }
            else
            {
                CHECK(Integer::MAX().highest_one() == top);
                CHECK(Integer::MAX().lowest_one() == 0);
            }
        }
    }

    TEST_CASE_TEMPLATE("rotate_right ",
                       TestType,
                       //
                       ztd::u8,
                       ztd::u16,
                       ztd::u32,
                       ztd::u64,
                       ztd::usize)
    {
        using Integer = TestType;

        SUBCASE("compile only")
        {
            auto x = Integer(0b10101);

            [[maybe_unused]] auto z = x.rotate_right(0_u32);
        }
    }

    TEST_CASE_TEMPLATE("rotate_left ",
                       TestType,
                       //
                       ztd::u8,
                       ztd::u16,
                       ztd::u32,
                       ztd::u64,
                       ztd::usize)
    {
        using Integer = TestType;

        SUBCASE("compile only")
        {
            auto x = Integer(0b10101);

            [[maybe_unused]] auto z = x.rotate_left(0_u32);
        }
    }

    TEST_CASE_TEMPLATE("reverse_bits ",
                       TestType,
                       //
                       ztd::u8,
                       ztd::u16,
                       ztd::u32,
                       ztd::u64,
                       ztd::usize)
    {
        using Integer = TestType;

        constexpr std::uint32_t top = Integer::BITS().data() - 1;
        const Integer high = Integer(1) << top;

        SUBCASE("zero")
        {
            CHECK(Integer(0).reverse_bits() == 0);
            CHECK((~Integer(0)).reverse_bits() == ~Integer(0));
        }

        SUBCASE("lowest and highest bit swap")
        {
            CHECK(Integer(1).reverse_bits() == high);
            CHECK(high.reverse_bits() == 1);
        }

        SUBCASE("mirrored position")
        {
            for (const auto k : std::views::iota(0u, top + 1))
            {
                CAPTURE(k);
                CHECK((Integer(1) << k).reverse_bits() == (Integer(1) << (top - k)));
            }
        }

        SUBCASE("multi bit")
        {
            CHECK(Integer(6).reverse_bits() == (Integer(3) << (top - 2)));
        }

        SUBCASE("overflow")
        {
            CHECK((Integer::MAX() >> 1).reverse_bits() == Integer::MAX() - 1);
        }
    }

    TEST_CASE_TEMPLATE("swap_bytes ",
                       TestType,
                       //
                       ztd::u8,
                       ztd::u16,
                       ztd::u32,
                       ztd::u64,
                       ztd::usize)
    {
        using Integer = TestType;

        SUBCASE("compile only")
        {
            auto x = Integer(0b10101);

            [[maybe_unused]] auto z = x.swap_bytes();
        }
    }
}
