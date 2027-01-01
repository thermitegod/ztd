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

#pragma once

#include <limits>
#include <type_traits>
#include <utility>

#include <climits>
#include <cstdint>

#include "bits.hxx"
#include "values.hxx"

namespace test
{
template<typename V> struct ref_result
{
    V wrapped;
    bool overflow;
    V saturated;
    bool defined = true;
};

template<typename V>
[[nodiscard]] constexpr V
pick_saturated(bool overflow, V wrapped, bool high) noexcept
{
    if (!overflow)
    {
        return wrapped;
    }
    return high ? std::numeric_limits<V>::max() : std::numeric_limits<V>::min();
}

inline constexpr auto ov_add = [](auto a, auto b) -> ref_result<decltype(a)>
{
    decltype(a) r;
    const bool overflow = __builtin_add_overflow(a, b, &r);
    return {r, overflow, pick_saturated(overflow, r, !std::cmp_less(b, 0))};
};

inline constexpr auto ov_sub = [](auto a, auto b) -> ref_result<decltype(a)>
{
    decltype(a) r;
    const bool overflow = __builtin_sub_overflow(a, b, &r);
    return {r, overflow, pick_saturated(overflow, r, !std::cmp_greater(b, 0))};
};

inline constexpr auto ov_mul = [](auto a, auto b) -> ref_result<decltype(a)>
{
    decltype(a) r;
    const bool overflow = __builtin_mul_overflow(a, b, &r);
    return {r, overflow, pick_saturated(overflow, r, std::cmp_less(a, 0) == std::cmp_less(b, 0))};
};

inline constexpr auto ov_neg = [](auto a) -> ref_result<decltype(a)>
{
    using V = decltype(a);
    V r;
    const bool overflow = __builtin_sub_overflow(static_cast<V>(0), a, &r);
    return {r, overflow, pick_saturated(overflow, r, std::is_signed_v<V>)};
};

inline constexpr auto ov_abs = [](auto a) -> ref_result<decltype(a)>
{
    if (a < 0)
    {
        return ov_neg(a);
    }
    return {a, false, a};
};

inline constexpr auto ov_pow = [](auto a, auto e) -> ref_result<decltype(a)>
{
    using V = decltype(a);

    V r = 1;
    bool overflow = false;
    for (decltype(e) i = 0; i < e; ++i)
    {
        V next;
        overflow |= __builtin_mul_overflow(r, a, &next);
        r = next;
    }

    const bool negative = std::cmp_less(a, 0) && e % 2 == 1;
    return {r, overflow, pick_saturated(overflow, r, !negative)};
};

inline constexpr auto ov_shl = [](auto a, auto s) -> ref_result<decltype(a)>
{
    using V = decltype(a);
    constexpr std::uint32_t bits = bit_constants<V>::bits;

    const V r = static_cast<V>(a << (s % bits));
    return {r, s >= bits, r, s < bits};
};

inline constexpr auto ov_shr = [](auto a, auto s) -> ref_result<decltype(a)>
{
    using V = decltype(a);
    constexpr std::uint32_t bits = bit_constants<V>::bits;

    const V r = static_cast<V>(a >> (s % bits));
    return {r, s >= bits, r, s < bits};
};

inline constexpr auto ov_div = [](auto a, auto b) -> ref_result<decltype(a)>
{
    using V = decltype(a);
    if (b == 0)
    {
        return {0, true, 0, false};
    }
    if constexpr (std::is_signed_v<V>)
    {
        if (a == std::numeric_limits<V>::min() && b == static_cast<V>(-1))
        {
            return {a, true, std::numeric_limits<V>::max()};
        }
    }
    const auto q = static_cast<V>(a / b);
    return {q, false, q};
};

inline constexpr auto ov_rem = [](auto a, auto b) -> ref_result<decltype(a)>
{
    using V = decltype(a);
    if (b == 0)
    {
        return {0, true, 0, false};
    }
    if constexpr (std::is_signed_v<V>)
    {
        if (a == std::numeric_limits<V>::min() && b == static_cast<V>(-1))
        {
            return {0, true, 0};
        }
    }
    const auto r = static_cast<V>(a % b);
    return {r, false, r};
};

inline constexpr auto ov_next_multiple_of = [](auto a, auto b) -> ref_result<decltype(a)>
{
    using V = decltype(a);
    __extension__ using wide = __int128;

    if (b == 0)
    {
        return {0, true, 0, false};
    }

    const wide x = a;
    const wide m = std::cmp_less(b, 0) ? -static_cast<wide>(b) : static_cast<wide>(b);
    const wide r = ((x % m) + m) % m;

    wide v = x - r;
    if (std::cmp_greater(b, 0) && r != 0)
    {
        v += m;
    }

    const bool overflow = v < static_cast<wide>(std::numeric_limits<V>::min()) ||
                          v > static_cast<wide>(std::numeric_limits<V>::max());
    const auto wrapped = static_cast<V>(v);
    return {wrapped, overflow, wrapped};
};
} // namespace test
