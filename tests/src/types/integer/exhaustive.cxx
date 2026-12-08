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
#include <optional>
#include <tuple>
#include <utility>

#include <cstdlib>

#include "utils/printing.hxx"

#include "ztd/detail/types.hxx"

#include <catch2/catch_template_test_macros.hpp>
#include <catch2/catch_test_macros.hpp>

namespace test
{
using integers_8bit = std::tuple<ztd::i8, ztd::u8>;

template<typename Integer>
[[nodiscard]] bool
matches(const std::optional<Integer>& result, std::int32_t expected) noexcept
{
    using V = Integer::value_type;

    if (!std::in_range<V>(expected))
    {
        return !result.has_value();
    }
    return result.has_value() && result->data() == static_cast<V>(expected);
}

struct failure
{
    std::int32_t count = 0;
    std::int32_t a = 0;
    std::int32_t b = 0;
    const char* op = "";

    void
    expect(bool ok, std::int32_t lhs, std::int32_t rhs, const char* name) noexcept
    {
        if (!ok && count++ == 0)
        {
            a = lhs;
            b = rhs;
            op = name;
        }
    }
};
} // namespace test

TEMPLATE_LIST_TEST_CASE("exhaustive", "[integer][exhaustive]", test::integers_8bit)
{
    using Integer = TestType;
    using V = Integer::value_type;

    constexpr std::int32_t lo = std::numeric_limits<V>::min();
    constexpr std::int32_t hi = std::numeric_limits<V>::max();

    test::failure f;

    for (std::int32_t a = lo; a <= hi; ++a)
    {
        for (std::int32_t b = lo; b <= hi; ++b)
        {
            const auto x = Integer(static_cast<V>(a));
            const auto y = Integer(static_cast<V>(b));
            const auto check = [&](bool ok, const char* name) { f.expect(ok, a, b, name); };

            check(test::matches(x.checked_add(y), a + b), "add");
            check(test::matches(x.checked_sub(y), a - b), "sub");
            check(test::matches(x.checked_mul(y), a * b), "mul");
            check(x.abs_diff(y).data() == std::abs(a - b), "abs_diff");
            check(x.midpoint(y).data() == static_cast<V>((a + b) / 2), "midpoint");

            if (b == 0)
            {
                check(!x.checked_div(y) && !x.checked_div_up(y) && !x.checked_div_floor(y) &&
                          !x.checked_div_ceil(y) && !x.checked_div_euclid(y) && !x.checked_rem(y) &&
                          !x.checked_rem_euclid(y) && !x.checked_next_multiple_of(y),
                      "zero");
                continue;
            }

            const std::int32_t q = a / b;
            const std::int32_t r = a % b;
            const bool negative = (a < 0) != (b < 0);
            const std::int32_t up = r == 0 ? q : q + (negative ? -1 : 1);
            const std::int32_t floor = r != 0 && negative ? q - 1 : q;
            const std::int32_t ceil = r != 0 && !negative ? q + 1 : q;
            const std::int32_t rem_euclid = r < 0 ? r + std::abs(b) : r;
            const std::int32_t euclid = (a - rem_euclid) / b;
            const bool overflow = !std::in_range<V>(q); // MIN / -1

            check(test::matches(x.checked_div(y), q), "div");
            check(test::matches(x.checked_div_up(y), up), "div_up");
            check(test::matches(x.checked_div_floor(y), floor), "div_floor");
            check(test::matches(x.checked_div_ceil(y), ceil), "div_ceil");
            check(test::matches(x.checked_div_euclid(y), euclid), "div_euclid");
            check(overflow ? !x.checked_rem(y) : test::matches(x.checked_rem(y), r), "rem");
            check(overflow ? !x.checked_rem_euclid(y)
                           : test::matches(x.checked_rem_euclid(y), rem_euclid),
                  "rem_euclid");

            const std::int32_t m = std::abs(b);
            const std::int32_t low = a - (((a % m) + m) % m);
            const std::int32_t next = b > 0 && low != a ? low + m : low;
            check(test::matches(x.checked_next_multiple_of(y), next), "next_multiple_of");
        }
    }

    CAPTURE(f.op, f.a, f.b);
    CHECK(f.count == 0);
}
