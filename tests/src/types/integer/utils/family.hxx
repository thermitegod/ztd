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

#include <optional>

#include <catch2/catch_test_macros.hpp>

namespace test
{
struct panics
{
    static constexpr bool
    skip(const auto& expected) noexcept
    {
        return expected.overflow;
    }

    template<typename Integer>
    static void
    check(const auto& result, const auto& expected)
    {
        CHECK(result == Integer(expected.wrapped));
    }

    template<typename Integer, typename V>
    static void
    check_divmod(const auto& result, V quotient, V remainder, bool /*overflow*/)
    {
        const auto& [q, r] = result;

        CHECK(q == Integer(quotient));
        CHECK(r == Integer(remainder));
    }
};

struct wraps : panics
{
    static constexpr bool
    skip(const auto& expected) noexcept
    {
        return !expected.defined;
    }
};

struct saturates : panics
{
    static constexpr bool
    skip(const auto&) noexcept
    {
        return false;
    }

    template<typename Integer>
    static void
    check(const auto& result, const auto& expected)
    {
        CHECK(result == Integer(expected.saturated));
    }
};

struct overflows
{
    static constexpr bool
    skip(const auto&) noexcept
    {
        return false;
    }

    template<typename Integer>
    static void
    check(const auto& result, const auto& expected)
    {
        const auto& [value, overflow] = result;

        CHECK(overflow == expected.overflow);
        if (expected.defined)
        {
            CHECK(value == Integer(expected.wrapped));
        }
    }

    template<typename Integer, typename V>
    static void
    check_divmod(const auto& result, V quotient, V remainder, bool overflow)
    {
        const auto& [q, r, o] = result;

        CHECK(o == overflow);
        CHECK(q == Integer(quotient));
        CHECK(r == Integer(remainder));
    }
};

template<typename Integer>
void
check_optional(const auto& result, const auto& expected) noexcept
{
    if (expected)
    {
        REQUIRE(result.has_value());
        CHECK(*result == Integer(*expected));
    }
    else
    {
        CHECK_FALSE(result.has_value());
    }
}

struct checked : panics
{
    static constexpr bool
    skip(const auto&) noexcept
    {
        return false;
    }

    template<typename Integer>
    static void
    check(const auto& result, const auto& expected)
    {
        using V = Integer::value_type;

        check_optional<Integer>(result,
                                expected.overflow ? std::nullopt
                                                  : std::optional<V>(expected.wrapped));
    }

    template<typename Integer, typename V>
    static void
    check_divmod(const auto& result, V quotient, V remainder, bool overflow)
    {
        if (overflow)
        {
            CHECK_FALSE(result.has_value());
        }
        else
        {
            REQUIRE(result.has_value());
            panics::check_divmod<Integer>(*result, quotient, remainder, false);
        }
    }
};
} // namespace test
