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

#include <limits>
#include <type_traits>

#include <cstdint>

#include "utils/panic.hxx"
#include "utils/printing.hxx"
#include "utils/types.hxx"

#include <catch2/catch_template_test_macros.hpp>
#include <catch2/catch_test_macros.hpp>

#define CHECK_PANIC(...) CHECK(test::aborts([&] { __VA_ARGS__; }))

TEMPLATE_LIST_TEST_CASE("panic", "[integer][panic]", test::integers)
{
    using Integer = TestType;
    using V = Integer::value_type;

    const auto zero = Integer(0);
    const auto one = Integer(1);
    const auto two = Integer(2);
    const auto min = Integer::MIN();
    const auto max = Integer::MAX();
    const auto bits = Integer::BITS();

    SECTION("divide by zero")
    {
        CHECK_PANIC((void)one.div(zero));
        CHECK_PANIC((void)one.div_up(zero));
        CHECK_PANIC((void)one.rem(zero));
        CHECK_PANIC((void)one.rem_euclid(zero));
        CHECK_PANIC((void)one.saturating_div(zero));
        CHECK_PANIC((void)one.wrapping_div(zero));
        CHECK_PANIC((void)one.overflowing_rem(zero));
        CHECK_PANIC((void)one.divmod(zero));
        CHECK_PANIC((void)one.strict_divmod(zero));
        CHECK_PANIC((void)one.next_multiple_of(zero));
        CHECK_PANIC((void)one.div_exact(zero));
    }

    SECTION("strict")
    {
        CHECK_PANIC((void)max.strict_add(one));
        CHECK_PANIC((void)min.strict_sub(one));
        CHECK_PANIC((void)max.strict_mul(two));
        CHECK_PANIC((void)two.strict_pow(bits));
        CHECK_PANIC((void)one.strict_shl(bits));
        CHECK_PANIC((void)one.strict_shr(bits));
    }

    SECTION("arguments")
    {
        CHECK_PANIC((void)zero.ilog2());
        CHECK_PANIC((void)zero.ilog10());
        CHECK_PANIC((void)two.ilog(one));
        CHECK_PANIC((void)one.clamp(one, zero));
        if constexpr (std::is_unsigned_v<V>)
        {
            CHECK_PANIC((void)one.repeat_bit(ztd::u32(0)));
        }
    }

    SECTION("default math")
    {
        if constexpr (test::is_strict)
        {
            CHECK_PANIC((void)(max + one));
            CHECK_PANIC((void)(min - one));
            CHECK_PANIC((void)(max * two));
            CHECK_PANIC((void)(one << bits));
            CHECK_PANIC((void)(one >> bits));
            CHECK_PANIC(auto x = max; ++x);
            CHECK_PANIC(auto x = min; --x);
        }
    }

    SECTION("signed")
    {
        if constexpr (std::is_signed_v<V>)
        {
            const auto neg = Integer(-1);
            CHECK_PANIC((void)neg.isqrt());
            CHECK_PANIC((void)neg.ilog2());
            CHECK_PANIC((void)min.strict_neg());
            CHECK_PANIC((void)min.strict_abs());
            CHECK_PANIC((void)min.strict_div(neg));
            CHECK_PANIC((void)min.strict_rem(neg));
            if constexpr (test::is_strict)
            {
                CHECK_PANIC((void)-min);
                CHECK_PANIC((void)(min / neg));
                CHECK_PANIC((void)(one << -1));
            }
            CHECK_PANIC((void)min.div_exact(neg));
            CHECK_PANIC((void)neg.strict_cast_unsigned());
        }
    }

    SECTION("unsigned")
    {
        if constexpr (std::is_unsigned_v<V>)
        {
            CHECK_PANIC((void)one.strict_neg());
            CHECK_PANIC((void)Integer::strict_create(-1));
            if constexpr (test::is_strict)
            {
                CHECK_PANIC((void)max.next_power_of_two());
            }
            CHECK_PANIC((void)max.strict_cast_signed());
        }
        else
        {
            CHECK_PANIC((void)Integer::strict_create(std::numeric_limits<std::uint64_t>::max()));
        }
    }
}
