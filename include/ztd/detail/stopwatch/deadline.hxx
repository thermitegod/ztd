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

#pragma once

#include <chrono>

namespace ztd
{
template<typename Clock = std::chrono::steady_clock> class basic_deadline
{
    static_assert(std::chrono::is_clock_v<Clock>);
    static_assert(Clock::is_steady);

  public:
    using clock = Clock;
    using duration = Clock::duration;
    using time_point = Clock::time_point;

    explicit basic_deadline(duration timeout) noexcept : end_(add_saturated(clock::now(), timeout))
    {
    }

    template<typename Rep, typename Period>
    explicit basic_deadline(std::chrono::duration<Rep, Period> timeout) noexcept
        : basic_deadline(std::chrono::ceil<duration>(timeout))
    {
    }

    [[nodiscard]] static basic_deadline
    at(time_point when) noexcept
    {
        return basic_deadline{when};
    }

    [[nodiscard]] static basic_deadline
    never() noexcept
    {
        return basic_deadline{time_point::max()};
    }

    [[nodiscard]] bool
    expired() const noexcept
    {
        return clock::now() >= end_;
    }

    [[nodiscard]] duration
    remaining() const noexcept
    {
        const auto now = clock::now();
        return now >= end_ ? duration::zero() : end_ - now;
    }

    [[nodiscard]] time_point
    expiry() const noexcept
    {
        return end_;
    }

  private:
    explicit basic_deadline(time_point end) noexcept : end_(end) {}

    [[nodiscard]] static time_point
    add_saturated(time_point now, duration timeout) noexcept
    {
        if (timeout <= duration::zero())
        {
            return now;
        }
        if (now >= time_point{} && timeout > time_point::max() - now)
        {
            return time_point::max();
        }
        return now + timeout;
    }

    time_point end_;
};

using deadline = basic_deadline<>;
} // namespace ztd
