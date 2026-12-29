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

#include <algorithm>
#include <bit>
#include <format>
#include <limits>
#include <optional>
#include <type_traits>
#include <utility>
#include <vector>

#include "utils/family.hxx"
#include "utils/printing.hxx"
#include "utils/types.hxx"
#include "utils/values.hxx"

#include "ztd/detail/types.hxx"

#include <catch2/catch_template_test_macros.hpp>
#include <catch2/catch_test_macros.hpp>

namespace test
{
// using wide = __int128;
__extension__ using wide = __int128;

template<typename V>
[[nodiscard]] std::optional<V>
narrow(wide value) noexcept
{
    if (value < static_cast<wide>(std::numeric_limits<V>::min()) ||
        value > static_cast<wide>(std::numeric_limits<V>::max()))
    {
        return std::nullopt;
    }
    return static_cast<V>(value);
}

template<typename V>
[[nodiscard]] std::vector<V>
small_values(std::int32_t first) noexcept
{
    std::vector<V> values;
    for (std::int32_t i = first; i <= 127; ++i)
    {
        values.push_back(static_cast<V>(i));
    }
    values.push_back(std::numeric_limits<V>::max());
    return values;
}

template<typename V>
[[nodiscard]] std::vector<V>
parity_values() noexcept
{
    std::vector<V> values;
    for (std::int32_t i = 0; i <= 30; ++i)
    {
        values.push_back(static_cast<V>(i));
    }
    for (const auto v : builtin_edge_values<V>())
    {
        values.push_back(v);
    }
    return values;
}

template<typename V>
[[nodiscard]] std::vector<V>
power_values() noexcept
{
    constexpr std::int32_t bits = sizeof(V) * CHAR_BIT;

    std::vector<V> values{0, std::numeric_limits<V>::max()};
    for (std::int32_t k = 0; k < bits; ++k)
    {
        const auto power = static_cast<V>(V{1} << k);
        values.push_back(static_cast<V>(power - 1));
        values.push_back(power);
        values.push_back(static_cast<V>(power + 1));
    }
    return values;
}

[[nodiscard]] std::uint32_t
ref_ilog(wide x, wide base) noexcept
{
    unsigned count = 0;
    while (x >= base)
    {
        x /= base;
        ++count;
    }
    return count;
}

[[nodiscard]] wide
ref_isqrt(wide n) noexcept
{
    wide lo = 0;
    wide hi = wide{1} << 32;
    while (lo < hi)
    {
        const wide mid = (lo + hi + 1) / 2;
        if (mid * mid <= n)
        {
            lo = mid;
        }
        else
        {
            hi = mid - 1;
        }
    }
    return lo;
}

template<typename V>
[[nodiscard]] std::optional<V>
ref_next_multiple_of(V x, V rhs) noexcept
{
    if (rhs == 0)
    {
        return std::nullopt;
    }

    const wide m = std::cmp_less(rhs, 0) ? -static_cast<wide>(rhs) : static_cast<wide>(rhs);
    const wide r = ((static_cast<wide>(x) % m) + m) % m;

    wide result = static_cast<wide>(x) - r;
    if (std::cmp_greater(rhs, 0) && r != 0)
    {
        result = static_cast<wide>(x) + (m - r);
    }
    return narrow<V>(result);
}
} // namespace test

TEMPLATE_LIST_TEST_CASE("abs_diff", "[integer][misc]", test::integers)
{
    using Integer = TestType;
    using Unsigned = TestType::unsigned_t;
    using U = Unsigned::value_type;

    for (const auto a : test::arithmetic_values<Integer>())
    {
        for (const auto b : test::arithmetic_values<Integer>())
        {
            CAPTURE(+a, +b);

            const auto ua = static_cast<U>(a);
            const auto ub = static_cast<U>(b);
            const auto expected = a > b ? static_cast<U>(ua - ub) : static_cast<U>(ub - ua);

            CHECK(Integer(a).abs_diff(Integer(b)) == Unsigned(expected));
        }
    }
}

TEMPLATE_LIST_TEST_CASE("unsigned_abs", "[integer][misc]", test::integer_signed)
{
    using Integer = TestType;
    using Unsigned = TestType::unsigned_t;
    using U = Unsigned::value_type;

    for (const auto a : test::arithmetic_values<Integer>())
    {
        CAPTURE(+a);

        const auto ua = static_cast<U>(a);
        const auto expected = a < 0 ? static_cast<U>(static_cast<U>(0) - ua) : ua;

        CHECK(Integer(a).unsigned_abs() == Unsigned(expected));
    }
}

TEMPLATE_LIST_TEST_CASE("max", "[integer][misc]", test::integers)
{
    using Integer = TestType;

    for (const auto a : test::arithmetic_values<Integer>())
    {
        for (const auto b : test::arithmetic_values<Integer>())
        {
            CAPTURE(+a, +b);
            CHECK(Integer(a).max(Integer(b)) == Integer(std::max(a, b)));
        }
    }
}

TEMPLATE_LIST_TEST_CASE("min", "[integer][misc]", test::integers)
{
    using Integer = TestType;

    for (const auto a : test::arithmetic_values<Integer>())
    {
        for (const auto b : test::arithmetic_values<Integer>())
        {
            CAPTURE(+a, +b);
            CHECK(Integer(a).min(Integer(b)) == Integer(std::min(a, b)));
        }
    }
}

TEMPLATE_LIST_TEST_CASE("clamp", "[integer][misc]", test::integers)
{
    using Integer = TestType;

    for (const auto a : test::arithmetic_values<Integer>())
    {
        for (const auto lo : test::arithmetic_values<Integer>())
        {
            for (const auto hi : test::arithmetic_values<Integer>())
            {
                if (lo > hi)
                {
                    continue;
                }

                CAPTURE(+a, +lo, +hi);
                CHECK(Integer(a).clamp(Integer(lo), Integer(hi)) == Integer(std::clamp(a, lo, hi)));
            }
        }
    }
}

TEMPLATE_LIST_TEST_CASE("clamp_magnitude", "[integer][misc]", test::integer_signed)
{
    using Integer = TestType;
    using V = Integer::value_type;
    using Unsigned = Integer::unsigned_t;

    for (const auto a : test::arithmetic_values<Integer>())
    {
        for (const auto limit : test::arithmetic_values<Unsigned>())
        {
            CAPTURE(+a, +limit);
            const auto wide_limit = static_cast<test::wide>(limit);
            const auto expected = std::clamp(static_cast<test::wide>(a), -wide_limit, wide_limit);
            CHECK(Integer(a).clamp_magnitude(Unsigned(limit)) == Integer(static_cast<V>(expected)));
        }
    }
}

TEMPLATE_LIST_TEST_CASE("midpoint", "[integer][misc]", test::integers)
{
    using Integer = TestType;
    using V = Integer::value_type;

    for (const auto a : test::arithmetic_values<Integer>())
    {
        for (const auto b : test::arithmetic_values<Integer>())
        {
            CAPTURE(+a, +b);

            const auto expected =
                static_cast<V>((static_cast<test::wide>(a) + static_cast<test::wide>(b)) / 2);
            CHECK(Integer(a).midpoint(Integer(b)) == Integer(expected));
        }
    }
}

TEMPLATE_LIST_TEST_CASE("signum", "[integer][misc]", test::integer_signed)
{
    using Integer = TestType;
    using V = Integer::value_type;

    for (const auto a : test::arithmetic_values<Integer>())
    {
        CAPTURE(+a);
        CHECK(Integer(a).signum() == Integer(static_cast<V>((a > 0) - (a < 0))));
    }
}

TEMPLATE_LIST_TEST_CASE("is_positive", "[integer][misc]", test::integer_signed)
{
    using Integer = TestType;

    for (const auto a : test::arithmetic_values<Integer>())
    {
        CAPTURE(+a);
        CHECK(Integer(a).is_positive() == (a > 0));
    }
}

TEMPLATE_LIST_TEST_CASE("is_negative", "[integer][misc]", test::integer_signed)
{
    using Integer = TestType;

    for (const auto a : test::arithmetic_values<Integer>())
    {
        CAPTURE(+a);
        CHECK(Integer(a).is_negative() == (a < 0));
    }
}

TEMPLATE_LIST_TEST_CASE("is_zero", "[integer][misc]", test::integers)
{
    for (const auto a : test::arithmetic_values<TestType>())
    {
        CAPTURE(+a);
        CHECK(TestType(a).is_zero() == (a == 0));
    }
}

TEMPLATE_LIST_TEST_CASE("is_even", "[integer][misc]", test::integers)
{
    using Integer = TestType;
    using V = Integer::value_type;

    for (const auto v : test::parity_values<V>())
    {
        CAPTURE(+v);
        CHECK(Integer(v).is_even() == (v % 2 == 0));
    }
}

TEMPLATE_LIST_TEST_CASE("is_odd", "[integer][misc]", test::integers)
{
    using Integer = TestType;
    using V = Integer::value_type;

    for (const auto v : test::parity_values<V>())
    {
        CAPTURE(+v);
        CHECK(Integer(v).is_odd() == (v % 2 != 0));
    }
}

TEMPLATE_LIST_TEST_CASE("ilog", "[integer][misc]", test::integers)
{
    using Integer = TestType;
    using V = Integer::value_type;

    for (const auto x : test::small_values<V>(1))
    {
        for (const std::int32_t base : {2, 3, 10, 16})
        {
            CAPTURE(+x, base);
            CHECK(Integer(x).ilog(Integer(static_cast<V>(base))) ==
                  ztd::u32(test::ref_ilog(x, base)));
        }

        if (x >= 2)
        {
            CAPTURE(+x);
            CHECK(Integer(x).ilog(Integer(x)) == ztd::u32(1));
        }
    }
}

TEMPLATE_LIST_TEST_CASE("ilog2", "[integer][misc]", test::integers)
{
    using Integer = TestType;
    using V = Integer::value_type;

    for (const auto x : test::small_values<V>(1))
    {
        CAPTURE(+x);
        CHECK(Integer(x).ilog2() == ztd::u32(test::ref_ilog(x, 2)));
    }
}

TEMPLATE_LIST_TEST_CASE("ilog10", "[integer][misc]", test::integers)
{
    using Integer = TestType;
    using V = Integer::value_type;

    for (const auto x : test::small_values<V>(1))
    {
        CAPTURE(+x);
        CHECK(Integer(x).ilog10() == ztd::u32(test::ref_ilog(x, 10)));
    }
}

TEMPLATE_LIST_TEST_CASE("checked_ilog", "[integer][misc]", test::integers)
{
    using Integer = TestType;
    using V = Integer::value_type;

    SECTION("valid")
    {
        for (const auto x : test::small_values<V>(1))
        {
            for (const std::int32_t base : {2, 3, 10, 16})
            {
                CAPTURE(+x, base);
                test::check_optional<ztd::u32>(
                    Integer(x).checked_ilog(Integer(static_cast<V>(base))),
                    std::optional<std::uint32_t>(test::ref_ilog(x, base)));
            }
        }
    }

    if constexpr (std::is_signed_v<V>)
    {
        SECTION("negative")
        {
            CHECK(Integer(-2).checked_ilog(Integer(2)) == std::nullopt);
            CHECK(Integer(2).checked_ilog(Integer(-2)) == std::nullopt);
        }
    }
}

TEMPLATE_LIST_TEST_CASE("checked_ilog2", "[integer][misc]", test::integers)
{
    using Integer = TestType;
    using V = Integer::value_type;

    SECTION("valid")
    {
        for (const auto x : test::small_values<V>(1))
        {
            CAPTURE(+x);
            test::check_optional<ztd::u32>(Integer(x).checked_ilog2(),
                                           std::optional<std::uint32_t>(test::ref_ilog(x, 2)));
        }
    }

    if constexpr (std::is_signed_v<V>)
    {
        SECTION("negative")
        {
            CHECK(Integer(-2).checked_ilog2() == std::nullopt);
        }
    }
}

TEMPLATE_LIST_TEST_CASE("checked_ilog10", "[integer][misc]", test::integers)
{
    using Integer = TestType;
    using V = Integer::value_type;

    SECTION("valid")
    {
        for (const auto x : test::small_values<V>(1))
        {
            CAPTURE(+x);
            test::check_optional<ztd::u32>(Integer(x).checked_ilog10(),
                                           std::optional<std::uint32_t>(test::ref_ilog(x, 10)));
        }
    }

    if constexpr (std::is_signed_v<V>)
    {
        SECTION("negative")
        {
            CHECK(Integer(-2).checked_ilog10() == std::nullopt);
        }
    }
}

TEMPLATE_LIST_TEST_CASE("isqrt", "[integer][misc]", test::integers)
{
    using Integer = TestType;
    using V = Integer::value_type;

    for (const auto x : test::small_values<V>(0))
    {
        CAPTURE(+x);
        CHECK(Integer(x).isqrt() == Integer(static_cast<V>(test::ref_isqrt(x))));
    }
}

TEMPLATE_LIST_TEST_CASE("checked_isqrt", "[integer][misc]", test::integer_signed)
{
    using Integer = TestType;
    using V = Integer::value_type;

    SECTION("valid")
    {
        for (const auto x : test::small_values<V>(0))
        {
            CAPTURE(+x);
            test::check_optional<Integer>(Integer(x).checked_isqrt(),
                                          std::optional<V>(static_cast<V>(test::ref_isqrt(x))));
        }
    }

    if constexpr (std::is_signed_v<V>)
    {
        SECTION("negative")
        {
            CHECK(Integer::MIN().checked_isqrt() == std::nullopt);

            for (std::int32_t i = 1; i <= 10; ++i)
            {
                CAPTURE(i);
                CHECK(Integer(static_cast<V>(-i)).checked_isqrt() == std::nullopt);
            }
        }
    }
}

TEMPLATE_LIST_TEST_CASE("random", "[integer][misc]", test::integers)
{
    using Integer = TestType;

    SECTION("small range")
    {
        const auto min = Integer(1);
        const auto max = Integer(100);

        for (std::int32_t i = 0; i < 100; ++i)
        {
            const auto value = Integer::random(min, max);
            CHECK(value >= min);
            CHECK(value <= max);
        }
    }

    SECTION("whole range")
    {
        const auto min = Integer::MIN();
        const auto max = Integer::MAX();

        for (std::int32_t i = 0; i < 100; ++i)
        {
            const auto value = Integer::random(min, max);
            CHECK(value >= min);
            CHECK(value <= max);
        }
    }

    SECTION("zero range")
    {
        const auto min = Integer(69);

        for (std::int32_t i = 0; i < 10; ++i)
        {
            CHECK(Integer::random(min, min) == min);
        }
    }

    SECTION("unbounded")
    {
        const auto value = Integer::random();

        CHECK(value >= Integer::MIN());
        CHECK(value <= Integer::MAX());
    }
}

TEMPLATE_LIST_TEST_CASE("next_multiple_of", "[integer][misc]", test::integers)
{
    using Integer = TestType;
    using V = Integer::value_type;

    SECTION("known values")
    {
        CHECK(Integer(16).next_multiple_of(Integer(8)) == 16);
        CHECK(Integer(23).next_multiple_of(Integer(8)) == 24);
        CHECK(Integer(31).next_multiple_of(Integer(8)) == 32);
        CHECK(Integer(32).next_multiple_of(Integer(8)) == 32);
        CHECK(Integer(33).next_multiple_of(Integer(8)) == 40);

        if constexpr (std::is_signed_v<V>)
        {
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
    }

    SECTION("reference")
    {
        for (const auto a : test::arithmetic_values<Integer>())
        {
            for (const auto b : test::arithmetic_values<Integer>())
            {
                const auto expected = test::ref_next_multiple_of(a, b);
                if (!expected)
                {
                    continue;
                }

                CAPTURE(+a, +b);
                CHECK(Integer(a).next_multiple_of(Integer(b)) == Integer(*expected));
            }
        }
    }
}

TEMPLATE_LIST_TEST_CASE("checked_next_multiple_of", "[integer][misc]", test::integers)
{
    using Integer = TestType;

    for (const auto a : test::arithmetic_values<Integer>())
    {
        for (const auto b : test::arithmetic_values<Integer>())
        {
            CAPTURE(+a, +b);
            test::check_optional<Integer>(Integer(a).checked_next_multiple_of(Integer(b)),
                                          test::ref_next_multiple_of(a, b));
        }
    }
}

TEMPLATE_LIST_TEST_CASE("checked_signed_diff", "[integer][misc]", test::integer_unsigned)
{
    using Integer = TestType;
    using V = Integer::value_type;
    using Signed = TestType::signed_t;
    using S = Signed::value_type;

    for (const auto a : test::power_values<V>())
    {
        for (const auto b : test::power_values<V>())
        {
            CAPTURE(+a, +b);
            test::check_optional<Signed>(
                Integer(a).checked_signed_diff(Integer(b)),
                test::narrow<S>(static_cast<test::wide>(a) - static_cast<test::wide>(b)));
        }
    }
}

TEMPLATE_LIST_TEST_CASE("is_power_of_two", "[integer][misc]", test::integer_unsigned)
{
    using Integer = TestType;
    using V = Integer::value_type;

    for (const auto v : test::power_values<V>())
    {
        CAPTURE(+v);
        CHECK(Integer(v).is_power_of_two() == std::has_single_bit(v));
    }
}

TEMPLATE_LIST_TEST_CASE("next_power_of_two", "[integer][misc]", test::integer_unsigned)
{
    using Integer = TestType;
    using V = Integer::value_type;

    constexpr auto half = static_cast<V>(V{1} << (sizeof(V) * CHAR_BIT - 1));

    for (const auto v : test::power_values<V>())
    {
        // overflow panics
        if (v > half)
        {
            continue;
        }

        CAPTURE(+v);
        CHECK(Integer(v).next_power_of_two() == Integer(std::bit_ceil(v)));
    }
}

TEMPLATE_LIST_TEST_CASE("checked_next_power_of_two", "[integer][misc]", test::integer_unsigned)
{
    using Integer = TestType;
    using V = Integer::value_type;

    constexpr auto half = static_cast<V>(V{1} << (sizeof(V) * CHAR_BIT - 1));

    for (const auto v : test::power_values<V>())
    {
        CAPTURE(+v);

        std::optional<V> expected;
        if (v <= half)
        {
            expected = std::bit_ceil(v);
        }

        test::check_optional<Integer>(Integer(v).checked_next_power_of_two(), expected);
    }
}

TEMPLATE_LIST_TEST_CASE("wrapping_next_power_of_two", "[integer][misc]", test::integer_unsigned)
{
    using Integer = TestType;
    using V = Integer::value_type;

    constexpr auto half = static_cast<V>(V{1} << (sizeof(V) * CHAR_BIT - 1));

    for (const auto v : test::power_values<V>())
    {
        CAPTURE(+v);

        const V expected = v <= half ? std::bit_ceil(v) : static_cast<V>(0);
        CHECK(Integer(v).wrapping_next_power_of_two() == Integer(expected));
    }
}

TEMPLATE_LIST_TEST_CASE("is_multiple_of", "[integer][misc]", test::integer_unsigned)
{
    using Integer = TestType;

    SECTION("known values")
    {
        CHECK(Integer(0).is_multiple_of(0));
        CHECK_FALSE(Integer(5).is_multiple_of(0));
        CHECK_FALSE(Integer(5).is_multiple_of(3));
        CHECK(Integer(10).is_multiple_of(5));
        CHECK(Integer(100).is_multiple_of(2));
    }

    SECTION("reference")
    {
        for (const auto a : test::arithmetic_values<Integer>())
        {
            for (const auto b : test::arithmetic_values<Integer>())
            {
                CAPTURE(+a, +b);
                CHECK(Integer(a).is_multiple_of(Integer(b)) == (b == 0 ? a == 0 : a % b == 0));
            }
        }
    }
}
