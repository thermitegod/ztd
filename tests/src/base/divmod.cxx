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

#include <cmath>
#include <cstdint>

#include "utils/types.hxx"

#include "ztd/detail/divmod.hxx"

#include <catch2/catch_approx.hpp>
#include <catch2/catch_template_test_macros.hpp>
#include <catch2/generators/catch_generators.hpp>

using Catch::Approx;

TEMPLATE_LIST_TEST_CASE("divmod signed", "[divmod]", test::builtin_integer_signed)
{
    const auto [n, d, q, r] =
        GENERATE(table<std::int32_t, std::int32_t, std::int32_t, std::int32_t>({
            {-10, 3, -3, -1},
            {10, -3, -3, 1},
            {-10, -3, 3, -1},
            {10, 3, 3, 1},
            {100, 10, 10, 0},
            {-100, 10, -10, 0},
            {3, 10, 0, 3},
            {-3, 10, 0, -3},
            {0, 7, 0, 0},
            {5, 5, 1, 0},
        }));
    CAPTURE(n, d);

    const auto result = ztd::divmod(static_cast<TestType>(n), static_cast<TestType>(d));
    CHECK(result.quotient == static_cast<TestType>(q));
    CHECK(result.remainder == static_cast<TestType>(r));
}

TEMPLATE_LIST_TEST_CASE("divmod unsigned", "[divmod]", test::builtin_integer_unsigned)
{
    const auto [n, d, q, r] =
        GENERATE(table<std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t>({
            {10, 3, 3, 1},
            {100, 10, 10, 0},
            {3, 10, 0, 3},
            {0, 7, 0, 0},
            {5, 5, 1, 0},
        }));
    CAPTURE(n, d);

    const auto result = ztd::divmod(static_cast<TestType>(n), static_cast<TestType>(d));
    CHECK(result.quotient == static_cast<TestType>(q));
    CHECK(result.remainder == static_cast<TestType>(r));
}

TEMPLATE_LIST_TEST_CASE("divmod limits", "[divmod]", test::builtin_integers)
{
    constexpr auto max = std::numeric_limits<TestType>::max();
    constexpr auto min = std::numeric_limits<TestType>::min();

    CHECK(ztd::divmod<TestType>(max, 1).quotient == max);
    CHECK(ztd::divmod<TestType>(max, 1).remainder == 0);
    CHECK(ztd::divmod<TestType>(max, max).quotient == 1);
    CHECK(ztd::divmod<TestType>(min, 1).quotient == min);
    CHECK(ztd::divmod<TestType>(min, max).remainder == (min % max));
}

TEST_CASE("divmod exhaustive 8 bit", "[divmod]")
{
    std::int32_t bad = 0;

    for (std::int32_t n = -128; n < 256; ++n)
    {
        for (std::int32_t d = -128; d < 256; ++d)
        {
            if (d == 0)
            {
                continue;
            }
            if (n >= 0 && d > 0)
            {
                const auto r =
                    ztd::divmod(static_cast<std::uint8_t>(n), static_cast<std::uint8_t>(d));
                bad += r.quotient != n / d || r.remainder != n % d;
            }
            if (n < 128 && d < 128 && !(n == -128 && d == -1))
            {
                const auto r =
                    ztd::divmod(static_cast<std::int8_t>(n), static_cast<std::int8_t>(d));
                bad += r.quotient != n / d || r.remainder != n % d;
            }
        }
    }
    CHECK(bad == 0);
}

TEMPLATE_LIST_TEST_CASE("divmod floating", "[divmod]", test::builtin_floating)
{
    const auto [n, d, q, r] = GENERATE(table<double, double, double, double>({
        {10.0, 3.0, 3.0, 1.0},
        {-10.0, 3.0, -3.0, -1.0},
        {10.0, -3.0, -3.0, 1.0},
        {-10.0, -3.0, 3.0, -1.0},
        {100.0, 10.0, 10.0, 0.0},
        {7.5, 2.0, 3.0, 1.5},
        {0.5, 2.0, 0.0, 0.5},
        {0.0, 2.0, 0.0, 0.0},
    }));
    CAPTURE(n, d);

    const auto result = ztd::divmod(static_cast<TestType>(n), static_cast<TestType>(d));
    CHECK(result.quotient == static_cast<TestType>(q));
    CHECK(result.remainder == static_cast<TestType>(r));
}

TEMPLATE_LIST_TEST_CASE("divmod floating rounding", "[divmod]", test::builtin_floating)
{
    const auto result = ztd::divmod(TestType{1}, static_cast<TestType>(0.1));
    CHECK(result.quotient == TestType{9});
    CHECK(result.remainder == Approx(0.1).epsilon(1e-5));

    const auto [n, d] = GENERATE(table<double, double>({
        {1.0, 0.1},
        {-1.0, 0.1},
        {123.456, 7.89},
        {1e6, 0.3},
        {-5.5, 1.1},
    }));
    CAPTURE(n, d);

    const auto r = ztd::divmod(static_cast<TestType>(n), static_cast<TestType>(d));
    CHECK(r.quotient == std::trunc(r.quotient));
    CHECK(r.quotient * static_cast<TestType>(d) + r.remainder == Approx(n).epsilon(1e-5));
    CHECK(std::abs(r.remainder) < std::abs(static_cast<TestType>(d)));
    CHECK((r.remainder == 0 || std::signbit(r.remainder) == std::signbit(n)));
}

TEMPLATE_LIST_TEST_CASE("divmod floating zero", "[divmod]", test::builtin_floating)
{
    const auto result = ztd::divmod(TestType{1}, TestType{0});
    CHECK(std::isnan(result.quotient));
    CHECK(std::isnan(result.remainder));
}

TEST_CASE("divmod structured binding", "[divmod]")
{
    const auto [quotient, remainder] = ztd::divmod(10, 3);
    CHECK(quotient == 3);
    CHECK(remainder == 1);
}

TEST_CASE("divmod constexpr support", "[divmod]")
{
    STATIC_CHECK(ztd::divmod(-10, 3).quotient == -3);
    STATIC_CHECK(ztd::divmod(-10, 3).remainder == -1);
    STATIC_CHECK(ztd::divmod(10u, 3u).quotient == 3u);
    STATIC_CHECK(ztd::divmod(10.0, 4.0).quotient == 2.0);
    STATIC_CHECK(ztd::divmod(10.0, 4.0).remainder == 2.0);
}
