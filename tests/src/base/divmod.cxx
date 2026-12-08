/**
 * Copyright (C) 2025 Brandon Zorn <brandonzorn@cock.li>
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

#include <cstddef>
#include <cstdint>

#include <doctest/doctest.h>

#include "ztd/detail/divmod.hxx"

TEST_SUITE("ztd::divmod")
{
    TEST_CASE_TEMPLATE("divmod signed ",
                       TestType,
                       //
                       std::int8_t,
                       std::int16_t,
                       std::int32_t,
                       std::int64_t,
                       std::ptrdiff_t)
    {
        TestType numerator = 0;
        TestType denominator = 0;

        TestType quotient = 0;
        TestType remainder = 0;

        SUBCASE("1")
        {
            numerator = -10;
            denominator = 3;

            quotient = -3;
            remainder = -1;
        }

        SUBCASE("2")
        {
            numerator = 10;
            denominator = -3;

            quotient = -3;
            remainder = 1;
        }

        SUBCASE("3")
        {
            numerator = -10;
            denominator = -3;

            quotient = 3;
            remainder = -1;
        }

        SUBCASE("4")
        {
            numerator = 10;
            denominator = 3;

            quotient = 3;
            remainder = 1;
        }

        SUBCASE("5")
        {
            numerator = 100;
            denominator = 10;

            quotient = 10;
            remainder = 0;
        }

        const auto [q, r] = ztd::divmod(numerator, denominator);
        CHECK(quotient == q);
        CHECK(remainder == r);
    }

    TEST_CASE_TEMPLATE("divmod unsigned ",
                       TestType,
                       //
                       std::uint8_t,
                       std::uint16_t,
                       std::uint32_t,
                       std::uint64_t,
                       std::size_t)
    {
        TestType numerator = 0;
        TestType denominator = 0;

        TestType quotient = 0;
        TestType remainder = 0;

        SUBCASE("1")
        {
            numerator = 10;
            denominator = 3;

            quotient = 3;
            remainder = 1;
        }

        SUBCASE("2")
        {
            numerator = 100;
            denominator = 10;

            quotient = 10;
            remainder = 0;
        }

        const auto [q, r] = ztd::divmod(numerator, denominator);
        CHECK(quotient == q);
        CHECK(remainder == r);
    }

    TEST_CASE_TEMPLATE("divmod floating ",
                       TestType,
                       //
                       float,
                       double,
                       std::float_t,
                       std::double_t)
    {
        TestType numerator = 0.0;
        TestType denominator = 0.0;

        TestType quotient = 0.0;
        TestType remainder = 0.0;

        SUBCASE("1")
        {
            numerator = 10.0;
            denominator = 3.0;

            quotient = 3.0;
            remainder = 1.0;
        }

        SUBCASE("2")
        {
            numerator = 100.0;
            denominator = 10.0;

            quotient = 10.0;
            remainder = 0.0;
        }

        const auto [q, r] = ztd::divmod(numerator, denominator);
        CHECK(quotient == q);
        CHECK(remainder == r);
    }
}
