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

#include <utility>

#include <cstdint>

#include "../panic.hxx"

namespace ztd::detail
{
enum class panic_type : std::uint8_t
{
    add,
    sub,
    mul,
    div,
    div_zero,
    rem,
    rem_zero,
    neg,
    shr,
    shl,
    convert,
    min_max,
    next_power,
    log_base,
    log_argument,
    sqrt_argument,
    repeat_length,
};

[[noreturn, gnu::cold, gnu::noinline]] inline void
panic_impl(const panic_type e) noexcept
{
    switch (e)
    {
        case panic_type::add:
            ztd::panic("attempt to add with overflow");
        case panic_type::sub:
            ztd::panic("attempt to subtract with overflow");
        case panic_type::mul:
            ztd::panic("attempt to multiply with overflow");
        case panic_type::div:
            ztd::panic("attempt to divide with overflow");
        case panic_type::div_zero:
            ztd::panic("attempt to divide by zero");
        case panic_type::rem:
            ztd::panic("attempt to calculate the remainder with overflow");
        case panic_type::rem_zero:
            ztd::panic("attempt to calculate the remainder with a divisor of zero");
        case panic_type::neg:
            ztd::panic("attempt to negate with overflow");
        case panic_type::shr:
            ztd::panic("attempt to shift right with overflow");
        case panic_type::shl:
            ztd::panic("attempt to shift left with overflow");
        case panic_type::convert:
            ztd::panic("attempt to create integer overflows");
        case panic_type::min_max:
            ztd::panic("min must be less than or equal to max");
        case panic_type::next_power:
            ztd::panic("next power of two overflow");
        case panic_type::log_base:
            ztd::panic("base of integer logarithm must be at least 2");
        case panic_type::log_argument:
            ztd::panic("argument of integer logarithm must be positive");
        case panic_type::sqrt_argument:
            ztd::panic("argument of integer square root cannot be negative");
        case panic_type::repeat_length:
            ztd::panic("repeat length must be greater than zero");
    }
    std::unreachable();
}

constexpr void
panic_if(const bool cond, const panic_type t) noexcept
{
    if (cond) [[unlikely]]
    {
        panic_impl(t);
    }
}
} // namespace ztd::detail
