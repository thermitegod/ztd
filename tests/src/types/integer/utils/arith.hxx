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

#include "../data/div.hxx"
#include "family.hxx"
#include "overflow.hxx"
#include "values.hxx"

#include "ztd/detail/types.hxx"

namespace test
{
template<typename F, typename Integer>
void
check_unary(auto op, auto ref) noexcept
{
    for (const auto a : arithmetic_values<Integer>())
    {
        const auto expected = ref(a);
        if (F::skip(expected))
        {
            continue;
        }

        CAPTURE(+a);
        F::template check<Integer>(op(Integer(a)), expected);
    }
}

template<typename F, typename Lhs, typename Rhs = Lhs>
void
check_binary_over(auto op, auto ref, const auto& rhs_values) noexcept
{
    for (const auto a : arithmetic_values<Lhs>())
    {
        for (const auto b : rhs_values)
        {
            const auto expected = ref(a, b);
            if (F::skip(expected))
            {
                continue;
            }

            CAPTURE(+a, +b);
            F::template check<Lhs>(op(Lhs(a), Rhs(b)), expected);
        }
    }
}

template<typename F, typename Lhs, typename Rhs = Lhs>
void
check_binary(auto op, auto ref) noexcept
{
    check_binary_over<F, Lhs, Rhs>(op, ref, arithmetic_values<Rhs>());
}

template<typename F, typename Integer>
void
check_mixed(auto signed_op, auto unsigned_op, auto ref) noexcept
{
    using V = Integer::value_type;

    if constexpr (std::is_signed_v<V>)
    {
        using Other = Integer::unsigned_t;
        check_binary<F, Integer, Other>(signed_op, ref);
    }
    else
    {
        using Other = Integer::signed_t;
        check_binary<F, Integer, Other>(unsigned_op, ref);
    }
}

template<typename F, typename Integer>
void
check_pow(auto op) noexcept
{
    check_binary_over<F, Integer, ztd::u32>(op, ov_pow, pow_values());
}

template<typename F, typename Integer>
void
check_shift(auto op, auto ref) noexcept
{
    check_binary_over<F, Integer, ztd::u32>(op, ref, shift_values<Integer>());
}

template<typename F, typename Integer>
void
check_div(auto op, std::int32_t div_row::* column) noexcept
{
    using V = Integer::value_type;

    for (const auto& row : div_rows)
    {
        if (!fits<V>(row))
        {
            continue;
        }

        const auto value = static_cast<V>(row.*column);
        const ref_result<V> expected{value, false, value};

        CAPTURE(row.x, row.y);
        F::template check<Integer>(
            op(Integer(static_cast<V>(row.x)), Integer(static_cast<V>(row.y))),
            expected);
    }
}

template<typename F, typename Integer>
void
check_divmod(auto op) noexcept
{
    using V = Integer::value_type;

    for (const auto& row : div_rows)
    {
        if (!fits<V>(row))
        {
            continue;
        }

        CAPTURE(row.x, row.y);
        F::template check_divmod<Integer>(
            op(Integer(static_cast<V>(row.x)), Integer(static_cast<V>(row.y))),
            static_cast<V>(row.down),
            static_cast<V>(row.rem),
            false);
    }
}

template<typename F, typename Integer>
void
check_min_div(auto op) noexcept
{
    using V = Integer::value_type;

    if constexpr (std::is_signed_v<V>)
    {
        const ref_result<V> expected{std::numeric_limits<V>::min(),
                                     true,
                                     std::numeric_limits<V>::max()};

        if (!F::skip(expected))
        {
            F::template check<Integer>(op(Integer::MIN(), Integer(-1)), expected);
        }
    }
}

template<typename F, typename Integer>
void
check_min_rem(auto op) noexcept
{
    using V = Integer::value_type;

    if constexpr (std::is_signed_v<V>)
    {
        const ref_result<V> expected{0, true, 0};

        if (!F::skip(expected))
        {
            F::template check<Integer>(op(Integer::MIN(), Integer(-1)), expected);
        }
    }
}

template<typename F, typename Integer>
void
check_min_divmod(auto op) noexcept
{
    using V = Integer::value_type;

    if constexpr (std::is_signed_v<V>)
    {
        const ref_result<V> expected{std::numeric_limits<V>::min(),
                                     true,
                                     std::numeric_limits<V>::max()};

        if (!F::skip(expected))
        {
            F::template check_divmod<Integer>(op(Integer::MIN(), Integer(-1)),
                                              std::numeric_limits<V>::min(),
                                              static_cast<V>(0),
                                              true);
        }
    }
}
} // namespace test
