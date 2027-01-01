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

#include <bit>
#include <limits>
#include <optional>
#include <type_traits>

#include <climits>
#include <cstdint>

#include "utils/bits.hxx"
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
template<typename Integer>
void
check_count(auto op, auto ref) noexcept
{
    using V = Integer::value_type;
    using U = std::make_unsigned_t<V>;

    for (const auto a : pattern_values<Integer>())
    {
        CAPTURE(+a);
        CHECK(op(Integer(a)) == ztd::u32(static_cast<std::uint32_t>(ref(static_cast<U>(a)))));
    }
}

template<typename Integer>
void
check_rotate(auto op, auto ref) noexcept
{
    using V = Integer::value_type;
    using U = std::make_unsigned_t<V>;

    constexpr std::int32_t bits = test::bit_constants<V>::bits;

    for (const auto a : pattern_values<Integer>())
    {
        for (std::int32_t n = 0; n < bits; ++n)
        {
            CAPTURE(+a, n);
            CHECK(op(Integer(a), ztd::u32(static_cast<std::uint32_t>(n))) ==
                  Integer(static_cast<V>(ref(static_cast<U>(a), n))));
        }
    }
}

template<typename U>
[[nodiscard]] U
ref_reverse_bits(U value) noexcept
{
    constexpr std::int32_t bits = std::numeric_limits<U>::digits;

    const auto wide_value = static_cast<std::uint64_t>(value);

    std::uint64_t result = 0;
    for (std::int32_t i = 0; i < bits; ++i)
    {
        result |= ((wide_value >> i) & 1U) << (bits - 1 - i);
    }
    return static_cast<U>(result);
}
} // namespace test

TEMPLATE_LIST_TEST_CASE("count_ones", "[integer][bits]", test::integers)
{
    test::check_count<TestType>([](auto x) { return x.count_ones(); },
                                [](auto u) { return std::popcount(u); });
}

TEMPLATE_LIST_TEST_CASE("count_zeros", "[integer][bits]", test::integers)
{
    test::check_count<TestType>(
        [](auto x) { return x.count_zeros(); },
        [](auto u) { return std::numeric_limits<decltype(u)>::digits - std::popcount(u); });
}

TEMPLATE_LIST_TEST_CASE("leading_ones", "[integer][bits]", test::integers)
{
    test::check_count<TestType>([](auto x) { return x.leading_ones(); },
                                [](auto u) { return std::countl_one(u); });
}

TEMPLATE_LIST_TEST_CASE("leading_zeros", "[integer][bits]", test::integers)
{
    test::check_count<TestType>([](auto x) { return x.leading_zeros(); },
                                [](auto u) { return std::countl_zero(u); });
}

TEMPLATE_LIST_TEST_CASE("trailing_ones", "[integer][bits]", test::integers)
{
    test::check_count<TestType>([](auto x) { return x.trailing_ones(); },
                                [](auto u) { return std::countr_one(u); });
}

TEMPLATE_LIST_TEST_CASE("trailing_zeros", "[integer][bits]", test::integers)
{
    test::check_count<TestType>([](auto x) { return x.trailing_zeros(); },
                                [](auto u) { return std::countr_zero(u); });
}

TEMPLATE_LIST_TEST_CASE("bit counts of MIN and MAX", "[integer][bits]", test::integers)
{
    using Integer = TestType;
    using V = Integer::value_type;

    const auto bits = Integer::BITS();
    const auto one = ztd::u32(1);
    const auto zero = ztd::u32(0);

    if constexpr (std::is_signed_v<V>)
    {
        CHECK(Integer::MAX().count_ones() == bits - one);
        CHECK(Integer::MAX().count_zeros() == one);
        CHECK(Integer::MAX().leading_ones() == zero);
        CHECK(Integer::MAX().leading_zeros() == one);
        CHECK(Integer::MAX().trailing_ones() == bits - one);
        CHECK(Integer::MAX().trailing_zeros() == zero);

        CHECK(Integer::MIN().count_ones() == one);
        CHECK(Integer::MIN().count_zeros() == bits - one);
        CHECK(Integer::MIN().leading_ones() == one);
        CHECK(Integer::MIN().leading_zeros() == zero);
        CHECK(Integer::MIN().trailing_ones() == zero);
        CHECK(Integer::MIN().trailing_zeros() == bits - one);
    }
    else
    {
        CHECK(Integer::MAX().count_ones() == bits);
        CHECK(Integer::MAX().count_zeros() == zero);
        CHECK(Integer::MAX().leading_ones() == bits);
        CHECK(Integer::MAX().leading_zeros() == zero);
        CHECK(Integer::MAX().trailing_ones() == bits);
        CHECK(Integer::MAX().trailing_zeros() == zero);

        CHECK(Integer::MIN().count_ones() == zero);
        CHECK(Integer::MIN().count_zeros() == bits);
        CHECK(Integer::MIN().leading_ones() == zero);
        CHECK(Integer::MIN().leading_zeros() == bits);
        CHECK(Integer::MIN().trailing_ones() == zero);
        CHECK(Integer::MIN().trailing_zeros() == bits);
    }
}

TEMPLATE_LIST_TEST_CASE("highest_one and lowest_one", "[integer][bits]", test::integers)
{
    using Integer = TestType;
    using V = Integer::value_type;
    using U = std::make_unsigned_t<V>;

    constexpr std::uint32_t top = test::bit_constants<V>::top;

    SECTION("zero")
    {
        CHECK(Integer(0).highest_one() == std::nullopt);
        CHECK(Integer(0).lowest_one() == std::nullopt);
    }

    SECTION("reference")
    {
        for (const auto a : test::pattern_values<Integer>())
        {
            CAPTURE(+a);

            const auto u = static_cast<U>(a);

            std::optional<std::uint32_t> highest;
            std::optional<std::uint32_t> lowest;
            if (u != 0)
            {
                highest = top - static_cast<std::uint32_t>(std::countl_zero(u));
                lowest = static_cast<std::uint32_t>(std::countr_zero(u));
            }

            test::check_optional<ztd::u32>(Integer(a).highest_one(), highest);
            test::check_optional<ztd::u32>(Integer(a).lowest_one(), lowest);
        }
    }

    SECTION("two bits")
    {
        for (std::uint32_t lo = 0; lo <= top; ++lo)
        {
            for (std::uint32_t hi = lo; hi <= top; ++hi)
            {
                CAPTURE(lo, hi);

                const auto x = Integer(
                    static_cast<V>(static_cast<U>(U{1} << lo) | static_cast<U>(U{1} << hi)));

                test::check_optional<ztd::u32>(x.lowest_one(), std::optional<std::uint32_t>(lo));
                test::check_optional<ztd::u32>(x.highest_one(), std::optional<std::uint32_t>(hi));
            }
        }
    }

    SECTION("limits")
    {
        if constexpr (std::is_signed_v<V>)
        {
            test::check_optional<ztd::u32>(Integer::MAX().highest_one(),
                                           std::optional<std::uint32_t>(top - 1));
            test::check_optional<ztd::u32>(Integer::MAX().lowest_one(),
                                           std::optional<std::uint32_t>(0));
            test::check_optional<ztd::u32>(Integer::MIN().highest_one(),
                                           std::optional<std::uint32_t>(top));
            test::check_optional<ztd::u32>(Integer::MIN().lowest_one(),
                                           std::optional<std::uint32_t>(top));
            test::check_optional<ztd::u32>(Integer(-1).highest_one(),
                                           std::optional<std::uint32_t>(top));
        }
        else
        {
            test::check_optional<ztd::u32>(Integer::MAX().highest_one(),
                                           std::optional<std::uint32_t>(top));
            test::check_optional<ztd::u32>(Integer::MAX().lowest_one(),
                                           std::optional<std::uint32_t>(0));
        }
    }
}

TEMPLATE_LIST_TEST_CASE("rotate_left", "[integer][bits]", test::integers)
{
    test::check_rotate<TestType>([](auto x, auto n) { return x.rotate_left(n); },
                                 [](auto u, std::int32_t n) { return std::rotl(u, n); });
}

TEMPLATE_LIST_TEST_CASE("rotate_right", "[integer][bits]", test::integers)
{
    test::check_rotate<TestType>([](auto x, auto n) { return x.rotate_right(n); },
                                 [](auto u, std::int32_t n) { return std::rotr(u, n); });
}

TEMPLATE_LIST_TEST_CASE("bit_width", "[integer][bits]", test::integer_unsigned)
{
    using Integer = TestType;

    for (const auto a : test::pattern_values<Integer>())
    {
        CAPTURE(+a);
        CHECK(Integer(a).bit_width() == ztd::u32(std::bit_width(a)));
    }
}

TEMPLATE_LIST_TEST_CASE("reverse_bits", "[integer][bits]", test::integers)
{
    using Integer = TestType;
    using V = Integer::value_type;
    using U = std::make_unsigned_t<V>;

    constexpr std::int32_t top = test::bit_constants<V>::top;

    SECTION("reference")
    {
        for (const auto a : test::pattern_values<Integer>())
        {
            CAPTURE(+a);
            CHECK(Integer(a).reverse_bits() ==
                  Integer(static_cast<V>(test::ref_reverse_bits(static_cast<U>(a)))));
        }
    }

    SECTION("known values")
    {
        const auto high = Integer(static_cast<V>(static_cast<U>(U{1} << top)));

        CHECK(Integer(0).reverse_bits() == 0);
        CHECK(Integer(1).reverse_bits() == high);
        CHECK(high.reverse_bits() == 1);
        CHECK(Integer(6).reverse_bits() ==
              Integer(static_cast<V>(static_cast<U>(U{3} << (top - 2)))));

        if constexpr (std::is_signed_v<V>)
        {
            CHECK(Integer::MIN().reverse_bits() == 1);
            CHECK(Integer(-1).reverse_bits() == -1);
            CHECK(Integer::MAX().reverse_bits() == -2);
        }
        else
        {
            CHECK((Integer::MAX() >> 1).reverse_bits() == Integer::MAX() - 1);
        }
    }

    SECTION("round trip")
    {
        for (const auto a : test::pattern_values<Integer>())
        {
            CAPTURE(+a);
            CHECK(Integer(a).reverse_bits().reverse_bits() == Integer(a));
        }
    }
}

TEMPLATE_LIST_TEST_CASE("repeat_bit", "[integer][bits]", test::integer_unsigned)
{
    using Integer = TestType;
    using V = Integer::value_type;

    constexpr std::uint32_t bits = test::bit_constants<V>::bits;

    SECTION("reference")
    {
        for (const auto a : test::pattern_values<Integer>())
        {
            for (std::uint32_t n = 1; n <= bits + 1; ++n)
            {
                CAPTURE(+a, n);
                CHECK(Integer(a).repeat_bit(ztd::u32(n)) == Integer(test::ref_repeat(a, n)));
            }
        }
    }

    SECTION("single bit")
    {
        CHECK(Integer(0).repeat_bit(ztd::u32(1)) == 0);
        CHECK(Integer(1).repeat_bit(ztd::u32(1)) == Integer::MAX());
        CHECK(Integer(2).repeat_bit(ztd::u32(1)) == 0);
        CHECK(Integer::MAX().repeat_bit(ztd::u32(1)) == Integer::MAX());
    }

    SECTION("large length")
    {
        for (const auto a : test::pattern_values<Integer>())
        {
            CAPTURE(+a);
            CHECK(Integer(a).repeat_bit(ztd::u32(bits)) == Integer(a));
            CHECK(Integer(a).repeat_bit(ztd::u32(bits + 1)) == Integer(a));
            CHECK(Integer(a).repeat_bit(ztd::u32::MAX()) == Integer(a));
        }
    }

    SECTION("zero length")
    {
        CHECK(test::aborts([] { (void)Integer(1).repeat_bit(ztd::u32(0)); }));
    }

    SECTION("constexpr support")
    {
        STATIC_REQUIRE(Integer(1).repeat_bit(ztd::u32(1)) == Integer::MAX());
        STATIC_REQUIRE(Integer(100).repeat_bit(ztd::u32(bits)) == 100);
    }
}

TEST_CASE("repeat_bit known values", "[integer][bits]")
{
    CHECK(ztd::u8(0b101).repeat_bit(ztd::u32(3)) == 0b0110'1101);
    CHECK(ztd::u8(0b10).repeat_bit(ztd::u32(2)) == 0b1010'1010);
    CHECK(ztd::u16(0xab).repeat_bit(ztd::u32(8)) == 0xabab);
    CHECK(ztd::u32(0xab).repeat_bit(ztd::u32(8)) == 0xabab'ababu);
    CHECK(ztd::u64(0xabcd).repeat_bit(ztd::u32(16)) == 0xabcd'abcd'abcd'abcdull);
}

TEMPLATE_LIST_TEST_CASE("swap_bytes", "[integer][bits]", test::integers)
{
    using Integer = TestType;
    using V = Integer::value_type;
    using U = std::make_unsigned_t<V>;

    SECTION("reference")
    {
        for (const auto a : test::pattern_values<Integer>())
        {
            CAPTURE(+a);
            CHECK(Integer(a).swap_bytes() ==
                  Integer(static_cast<V>(std::byteswap(static_cast<U>(a)))));
        }
    }

    SECTION("round trip")
    {
        for (const auto a : test::pattern_values<Integer>())
        {
            CAPTURE(+a);
            CHECK(Integer(a).swap_bytes().swap_bytes() == Integer(a));
        }
    }
}

TEMPLATE_LIST_TEST_CASE("shl_exact and shr_exact", "[integer][bits]", test::integers)
{
    using Integer = TestType;
    using V = Integer::value_type;

    constexpr std::uint32_t bits = test::bit_constants<V>::bits;

    for (const auto a : test::pattern_values<Integer>())
    {
        for (const auto s : test::shift_values<Integer>())
        {
            CAPTURE(+a, s);
            std::optional<V> left;
            std::optional<V> right;
            if (s < bits)
            {
                const auto l = static_cast<V>(a << s);
                if (static_cast<V>(l >> s) == a)
                {
                    left = l;
                }
                const auto r = static_cast<V>(a >> s);
                if (static_cast<V>(r << s) == a)
                {
                    right = r;
                }
            }
            test::check_optional<Integer>(Integer(a).shl_exact(ztd::u32(s)), left);
            test::check_optional<Integer>(Integer(a).shr_exact(ztd::u32(s)), right);
        }
    }
}

TEMPLATE_LIST_TEST_CASE("unbounded_shl", "[integer][bits]", test::integers)
{
    using Integer = TestType;
    using V = Integer::value_type;

    constexpr std::uint32_t bits = test::bit_constants<V>::bits;

    SECTION("reference")
    {
        for (const auto a : test::pattern_values<Integer>())
        {
            for (const auto s : test::shift_values<Integer>())
            {
                CAPTURE(+a, s);
                const auto expected = s < bits ? static_cast<V>(a << s) : V{0};
                CHECK(Integer(a).unbounded_shl(ztd::u32(s)) == Integer(expected));
            }
        }
    }

    SECTION("constexpr support")
    {
        STATIC_REQUIRE(Integer(1).unbounded_shl(ztd::u32(3)) == 8);
        STATIC_REQUIRE(Integer(1).unbounded_shl(ztd::u32(bits)) == 0);
    }
}

TEMPLATE_LIST_TEST_CASE("unbounded_shr", "[integer][bits]", test::integers)
{
    using Integer = TestType;
    using V = Integer::value_type;

    constexpr std::uint32_t bits = test::bit_constants<V>::bits;

    SECTION("reference")
    {
        for (const auto a : test::pattern_values<Integer>())
        {
            for (const auto s : test::shift_values<Integer>())
            {
                CAPTURE(+a, s);
                V expected = std::cmp_less(a, 0) ? static_cast<V>(-1) : V{0};
                if (s < bits)
                {
                    expected = static_cast<V>(a >> s);
                }
                CHECK(Integer(a).unbounded_shr(ztd::u32(s)) == Integer(expected));
            }
        }
    }

    SECTION("constexpr support")
    {
        STATIC_REQUIRE(Integer(16).unbounded_shr(ztd::u32(2)) == 4);
        STATIC_REQUIRE(Integer(16).unbounded_shr(ztd::u32(bits)) == 0);
    }
}

TEMPLATE_LIST_TEST_CASE("expand_bits and compress_bits", "[integer][bits]", test::integer_unsigned)
{
    using Integer = TestType;

    SECTION("reference")
    {
        for (const auto a : test::pattern_values<Integer>())
        {
            for (const auto m : test::pattern_values<Integer>())
            {
                CAPTURE(+a, +m);
                const auto expected = test::ref_bits(a, m);

                CHECK(Integer(a).expand_bits(Integer(m)) == Integer(expected.expanded));
                CHECK(Integer(a).compress_bits(Integer(m)) == Integer(expected.compressed));
            }
        }
    }

    SECTION("round trip")
    {
        for (const auto a : test::pattern_values<Integer>())
        {
            for (const auto m : test::pattern_values<Integer>())
            {
                CAPTURE(+a, +m);
                const auto x = Integer(a);
                const auto mask = Integer(m);
                const auto low = Integer::MAX().unbounded_shr(mask.count_zeros());

                CHECK(x.compress_bits(mask).expand_bits(mask) == (x & mask));
                CHECK(x.expand_bits(mask).compress_bits(mask) == (x & low));
            }
        }
    }

    SECTION("edge masks")
    {
        for (const auto a : test::pattern_values<Integer>())
        {
            CAPTURE(+a);
            const auto x = Integer(a);

            CHECK(x.expand_bits(Integer(0)) == 0);
            CHECK(x.compress_bits(Integer(0)) == 0);
            CHECK(x.expand_bits(Integer::MAX()) == x);
            CHECK(x.compress_bits(Integer::MAX()) == x);
        }
    }

    SECTION("constexpr support")
    {
        STATIC_REQUIRE(Integer(0b101).expand_bits(Integer(0b1110)) == 0b1010);
        STATIC_REQUIRE(Integer(0b1010).compress_bits(Integer(0b1110)) == 0b101);
    }
}

TEMPLATE_LIST_TEST_CASE("rcompress_bits and rexpand_bits", "[integer][bits]",
                        test::integer_unsigned)
{
    using Integer = TestType;

    SECTION("reference")
    {
        for (const auto a : test::pattern_values<Integer>())
        {
            for (const auto m : test::pattern_values<Integer>())
            {
                CAPTURE(+a, +m);
                const auto expected = test::ref_rbits(a, m);

                CHECK(Integer(a).rexpand_bits(Integer(m)) == Integer(expected.expanded));
                CHECK(Integer(a).rcompress_bits(Integer(m)) == Integer(expected.compressed));
            }
        }
    }

    SECTION("round trip")
    {
        for (const auto a : test::pattern_values<Integer>())
        {
            for (const auto m : test::pattern_values<Integer>())
            {
                CAPTURE(+a, +m);
                const auto x = Integer(a);
                const auto mask = Integer(m);
                const auto high = Integer::MAX().unbounded_shl(mask.count_zeros());

                CHECK(x.rcompress_bits(mask).rexpand_bits(mask) == (x & mask));
                CHECK(x.rexpand_bits(mask).rcompress_bits(mask) == (x & high));
            }
        }
    }

    SECTION("edge masks")
    {
        for (const auto a : test::pattern_values<Integer>())
        {
            CAPTURE(+a);
            const auto x = Integer(a);

            CHECK(x.rexpand_bits(Integer(0)) == 0);
            CHECK(x.rcompress_bits(Integer(0)) == 0);
            CHECK(x.rexpand_bits(Integer::MAX()) == x);
            CHECK(x.rcompress_bits(Integer::MAX()) == x);
        }
    }

    SECTION("constexpr support")
    {
        STATIC_REQUIRE(Integer(5).rexpand_bits(Integer::MAX()) == 5);
        STATIC_REQUIRE(Integer(5).rcompress_bits(Integer::MAX()) == 5);
    }
}

TEST_CASE("compress and expand known values", "[integer][bits]")
{
    const auto x = ztd::u8(0b1011'0010);
    const auto mask = ztd::u8(0b1100'1010);

    CHECK(x.compress_bits(mask) == 0b0000'1001);
    CHECK(x.expand_bits(mask) == 0b0000'1000);
    CHECK(x.rcompress_bits(mask) == 0b1001'0000);
    CHECK(x.rexpand_bits(mask) == 0b1000'1010);
}
