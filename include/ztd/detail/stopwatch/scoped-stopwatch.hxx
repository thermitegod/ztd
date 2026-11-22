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
#include <concepts>
#include <functional>
#include <type_traits>
#include <utility>

#include "stopwatch.hxx"

namespace ztd
{
template<typename Clock = std::chrono::steady_clock> class basic_scoped_stopwatch final
{
  public:
    using clock = Clock;
    using duration = Clock::duration;
    using callback_type = std::move_only_function<void(duration) noexcept>;

    template<typename Callback>
        requires(!std::same_as<std::remove_cvref_t<Callback>, basic_scoped_stopwatch> &&
                 std::is_nothrow_invocable_v<std::decay_t<Callback>&, duration>)
    explicit basic_scoped_stopwatch(Callback&& callback)
        : callback_(std::forward<Callback>(callback)), stopwatch_(basic_stopwatch<clock>::started())
    {
    }

    basic_scoped_stopwatch(const basic_scoped_stopwatch&) = delete;
    basic_scoped_stopwatch& operator=(const basic_scoped_stopwatch&) = delete;
    basic_scoped_stopwatch(basic_scoped_stopwatch&&) = delete;
    basic_scoped_stopwatch& operator=(basic_scoped_stopwatch&&) = delete;

    ~basic_scoped_stopwatch() { callback_(stopwatch_.elapsed()); }

    [[nodiscard]] duration
    elapsed() const noexcept
    {
        return stopwatch_.elapsed();
    }

  private:
    callback_type callback_;
    basic_stopwatch<clock> stopwatch_;
};

using scoped_stopwatch = basic_scoped_stopwatch<>;
} // namespace ztd
