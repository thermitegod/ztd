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

#include <charconv>
#include <format>
#include <limits>
#include <string>
#include <system_error>
#include <type_traits>

#include <cmath>
#include <cstdint>

#include <doctest/doctest.h>

#include "ztd/detail/from_string.hxx"

#define CHECK_RESULT_OK(expr, expected)                                                            \
    do                                                                                             \
    {                                                                                              \
        const auto result = (expr);                                                                \
        REQUIRE(result.has_value());                                                               \
        CHECK(result.value() == (expected));                                                       \
    } while (false)

#define CHECK_RESULT_ERROR(expr, code)                                                             \
    do                                                                                             \
    {                                                                                              \
        const auto result = (expr);                                                                \
        REQUIRE(!result.has_value());                                                              \
        CHECK((result.error() == (code)));                                                         \
    } while (false)

TEST_SUITE("ztd::from_string()")
{
    TEST_CASE_TEMPLATE("from_string_radix()",
                       TestType,
                       std::int8_t,
                       std::int16_t,
                       std::int32_t,
                       std::int64_t,
                       std::uint8_t,
                       std::uint16_t,
                       std::uint32_t,
                       std::uint64_t)
    {
        SUBCASE("ok")
        {
            SUBCASE("binary")
            {
                CHECK_RESULT_OK(ztd::from_string_radix<TestType>("101", 2), 5);
                if constexpr (std::is_signed_v<TestType>)
                {
                    CHECK_RESULT_OK(ztd::from_string_radix<TestType>("-101", 2), -5);
                }
            }

            SUBCASE("octal")
            {
                CHECK_RESULT_OK(ztd::from_string_radix<TestType>("77", 8), 63);
            }

            SUBCASE("decimal")
            {
                CHECK_RESULT_OK(ztd::from_string_radix<TestType>("100", 10), 100);
            }

            SUBCASE("hex")
            {
                CHECK_RESULT_OK(ztd::from_string_radix<TestType>("f", 16), 15);
                CHECK_RESULT_OK(ztd::from_string_radix<TestType>("F", 16), 15);

                if constexpr (!std::same_as<TestType, std::int8_t>)
                {
                    CHECK_RESULT_OK(ztd::from_string_radix<TestType>("ff", 16), 255);
                    CHECK_RESULT_OK(ztd::from_string_radix<TestType>("FF", 16), 255);
                    CHECK_RESULT_OK(ztd::from_string_radix<TestType>("fF", 16), 255);
                    CHECK_RESULT_OK(ztd::from_string_radix<TestType>("Ff", 16), 255);
                }
            }

            SUBCASE("largest radix")
            {
                CHECK_RESULT_OK(ztd::from_string_radix<TestType>("z", 36), 35);
                CHECK_RESULT_OK(ztd::from_string_radix<TestType>("Z", 36), 35);
            }

            SUBCASE("plus sign")
            {
                CHECK_RESULT_OK(ztd::from_string_radix<TestType>("+7f", 16), 127);
            }

            SUBCASE("minus sign")
            {
                if constexpr (std::is_signed_v<TestType>)
                {
                    CHECK_RESULT_OK(ztd::from_string_radix<TestType>("-80", 16), -128);
                }
            }
        }

        SUBCASE("invalid")
        {
            SUBCASE("empty")
            {
                CHECK_RESULT_ERROR(ztd::from_string_radix<TestType>("", 16),
                                   std::errc::invalid_argument);
            }

            SUBCASE("out of range")
            {
                CHECK_RESULT_ERROR(ztd::from_string_radix<TestType>("2", 2),
                                   std::errc::invalid_argument);
                CHECK_RESULT_ERROR(ztd::from_string_radix<TestType>("8", 8),
                                   std::errc::invalid_argument);
                CHECK_RESULT_ERROR(ztd::from_string_radix<TestType>("g", 16),
                                   std::errc::invalid_argument);
                CHECK_RESULT_ERROR(ztd::from_string_radix<TestType>("z", 35),
                                   std::errc::invalid_argument);
            }

            SUBCASE("0x prefix")
            {
                CHECK_RESULT_ERROR(ztd::from_string_radix<TestType>("0x10", 16),
                                   std::errc::invalid_argument);
            }

            SUBCASE("sign only")
            {
                CHECK_RESULT_ERROR(ztd::from_string_radix<TestType>("+", 16),
                                   std::errc::invalid_argument);
                CHECK_RESULT_ERROR(ztd::from_string_radix<TestType>("-", 16),
                                   std::errc::invalid_argument);
            }

            SUBCASE("double sign")
            {
                CHECK_RESULT_ERROR(ztd::from_string_radix<TestType>("++ff", 16),
                                   std::errc::invalid_argument);
                CHECK_RESULT_ERROR(ztd::from_string_radix<TestType>("+-ff", 16),
                                   std::errc::invalid_argument);
                CHECK_RESULT_ERROR(ztd::from_string_radix<TestType>("-+ff", 16),
                                   std::errc::invalid_argument);
                CHECK_RESULT_ERROR(ztd::from_string_radix<TestType>("--ff", 16),
                                   std::errc::invalid_argument);
            }

            SUBCASE("whitespace")
            {
                CHECK_RESULT_ERROR(ztd::from_string_radix<TestType>(" 7f", 16),
                                   std::errc::invalid_argument);
                CHECK_RESULT_ERROR(ztd::from_string_radix<TestType>("7f ", 16),
                                   std::errc::invalid_argument);
            }

            SUBCASE("minus on unsigned type")
            {
                if constexpr (std::is_unsigned_v<TestType>)
                {
                    CHECK_RESULT_ERROR(ztd::from_string_radix<TestType>("-1", 16),
                                       std::errc::invalid_argument);
                    CHECK_RESULT_ERROR(ztd::from_string_radix<TestType>("-0", 16),
                                       std::errc::invalid_argument);
                }
            }
        }

        SUBCASE("overflow")
        {
            SUBCASE("positive")
            {
                const std::string str = "100000000000000000000000000";
                CHECK_RESULT_ERROR(ztd::from_string_radix<TestType>(str, 10),
                                   std::errc::result_out_of_range);
            }

            SUBCASE("negative")
            {
                if constexpr (std::is_signed_v<TestType>)
                {
                    const std::string str = "-100000000000000000000000000";
                    CHECK_RESULT_ERROR(ztd::from_string_radix<TestType>(str, 10),
                                       std::errc::result_out_of_range);
                }
            }
        }
    }

    TEST_CASE_TEMPLATE("from_string()",
                       TestType,
                       std::int8_t,
                       std::int16_t,
                       std::int32_t,
                       std::int64_t,
                       std::uint8_t,
                       std::uint16_t,
                       std::uint32_t,
                       std::uint64_t)
    {
        SUBCASE("OK")
        {
            SUBCASE("positive")
            {
                const std::string str = "100";
                CHECK_RESULT_OK(ztd::from_string<TestType>(str), 100);
            }

            SUBCASE("negative")
            {
                if constexpr (std::is_signed_v<TestType>)
                {
                    const std::string str = "-100";
                    CHECK_RESULT_OK(ztd::from_string<TestType>(str), -100);
                }
            }

            SUBCASE("plus")
            {
                const std::string str = "+100";
                CHECK_RESULT_OK(ztd::from_string<TestType>(str), 100);
            }

            SUBCASE("zero")
            {
                CHECK_RESULT_OK(ztd::from_string<TestType>("0"), 0);
                CHECK_RESULT_OK(ztd::from_string<TestType>("+0"), 0);
                if constexpr (std::is_signed_v<TestType>)
                {
                    CHECK_RESULT_OK(ztd::from_string<TestType>("-0"), 0);
                }
            }

            SUBCASE("leading zeros")
            {
                CHECK_RESULT_OK(ztd::from_string<TestType>("007"), 7);
            }
        }

        SUBCASE("Not a number")
        {
            SUBCASE("empty")
            {
                const std::string str;
                CHECK_RESULT_ERROR(ztd::from_string<TestType>(str), std::errc::invalid_argument);
            }

            SUBCASE("mixed trailing")
            {
                const std::string str = "100a";
                CHECK_RESULT_ERROR(ztd::from_string<TestType>(str), std::errc::invalid_argument);
            }

            SUBCASE("mixed leading")
            {
                const std::string str = "a100";
                CHECK_RESULT_ERROR(ztd::from_string<TestType>(str), std::errc::invalid_argument);
            }

            SUBCASE("alpha")
            {
                const std::string str = "ABC";
                CHECK_RESULT_ERROR(ztd::from_string<TestType>(str), std::errc::invalid_argument);
            }

            SUBCASE("sign only")
            {
                CHECK_RESULT_ERROR(ztd::from_string<TestType>("+"), std::errc::invalid_argument);
                CHECK_RESULT_ERROR(ztd::from_string<TestType>("-"), std::errc::invalid_argument);
            }

            SUBCASE("double sign")
            {
                CHECK_RESULT_ERROR(ztd::from_string<TestType>("++100"),
                                   std::errc::invalid_argument);
                CHECK_RESULT_ERROR(ztd::from_string<TestType>("+-100"),
                                   std::errc::invalid_argument);
                CHECK_RESULT_ERROR(ztd::from_string<TestType>("-+100"),
                                   std::errc::invalid_argument);
                CHECK_RESULT_ERROR(ztd::from_string<TestType>("--100"),
                                   std::errc::invalid_argument);
            }

            SUBCASE("whitespace")
            {
                CHECK_RESULT_ERROR(ztd::from_string<TestType>(" 100"), std::errc::invalid_argument);
                CHECK_RESULT_ERROR(ztd::from_string<TestType>("100 "), std::errc::invalid_argument);
            }

            SUBCASE("not integer literal")
            {
                CHECK_RESULT_ERROR(ztd::from_string<TestType>("1.5"), std::errc::invalid_argument);
                CHECK_RESULT_ERROR(ztd::from_string<TestType>("1e3"), std::errc::invalid_argument);
                CHECK_RESULT_ERROR(ztd::from_string<TestType>("0x10"), std::errc::invalid_argument);
            }

            SUBCASE("minus on unsigned type")
            {
                if constexpr (std::is_unsigned_v<TestType>)
                {
                    CHECK_RESULT_ERROR(ztd::from_string<TestType>("-1"),
                                       std::errc::invalid_argument);
                    CHECK_RESULT_ERROR(ztd::from_string<TestType>("-0"),
                                       std::errc::invalid_argument);
                }
            }
        }

        SUBCASE("overflow")
        {
            SUBCASE("positive")
            {
                const std::string str = "100000000000000000000000000";
                CHECK_RESULT_ERROR(ztd::from_string<TestType>(str), std::errc::result_out_of_range);
            }

            SUBCASE("negative")
            {
                if constexpr (std::is_signed_v<TestType>)
                {
                    const std::string str = "-100000000000000000000000000";
                    CHECK_RESULT_ERROR(ztd::from_string<TestType>(str),
                                       std::errc::result_out_of_range);
                }
            }
        }
    }

    TEST_CASE_TEMPLATE("from_string() limits",
                       TestType,
                       std::int8_t,
                       std::int16_t,
                       std::int32_t,
                       std::int64_t,
                       std::uint8_t,
                       std::uint16_t,
                       std::uint32_t,
                       std::uint64_t)
    {
        constexpr TestType max = std::numeric_limits<TestType>::max();
        constexpr TestType min = std::numeric_limits<TestType>::min();
        const std::string max_str = std::format("{}", max);
        const std::string min_str = std::format("{}", min);

        SUBCASE("max")
        {
            CHECK_RESULT_OK(ztd::from_string<TestType>(max_str), max);
        }

        SUBCASE("min")
        {
            CHECK_RESULT_OK(ztd::from_string<TestType>(min_str), min);
        }
    }

    TEST_CASE_TEMPLATE("from_string() floating point",
                       TestType,
                       float,
                       double,
                       std::float_t,
                       std::double_t)
    {
        SUBCASE("OK")
        {
            SUBCASE("decimal")
            {
                const std::string str = "100.0";
                CHECK_RESULT_OK(ztd::from_string<TestType>(str), TestType(100));
            }

            SUBCASE("negative")
            {
                CHECK_RESULT_OK(ztd::from_string<TestType>("-100.5"), TestType(-100.5));
            }

            SUBCASE("leading plus")
            {
                CHECK_RESULT_OK(ztd::from_string<TestType>("+2.5"), TestType(2.5));
            }

            SUBCASE("integer text")
            {
                CHECK_RESULT_OK(ztd::from_string<TestType>("100"), TestType(100));
            }

            SUBCASE("exponent, either case")
            {
                CHECK_RESULT_OK(ztd::from_string<TestType>("1e3"), TestType(1000));
                CHECK_RESULT_OK(ztd::from_string<TestType>("-1E3"), TestType(-1000));
                CHECK_RESULT_OK(ztd::from_string<TestType>("1.5e-1"), TestType(1.5e-1));
            }

            SUBCASE("bare radix point")
            {
                CHECK_RESULT_OK(ztd::from_string<TestType>(".5"), TestType(0.5));
                CHECK_RESULT_OK(ztd::from_string<TestType>("5."), TestType(5));
            }

            SUBCASE("infinity and nan")
            {
                CHECK_RESULT_OK(ztd::from_string<TestType>("inf"),
                                std::numeric_limits<TestType>::infinity());
                CHECK_RESULT_OK(ztd::from_string<TestType>("-INF"),
                                -std::numeric_limits<TestType>::infinity());
                CHECK_RESULT_OK(ztd::from_string<TestType>("+infinity"),
                                std::numeric_limits<TestType>::infinity());

                const auto nan = ztd::from_string<TestType>("nan");
                REQUIRE(nan.has_value());
                CHECK(std::isnan(nan.value()));

                const auto neg_nan = ztd::from_string<TestType>("-NaN");
                REQUIRE(neg_nan.has_value());
                CHECK(std::isnan(neg_nan.value()));
            }
        }

        SUBCASE("invalid")
        {
            SUBCASE("empty")
            {
                CHECK_RESULT_ERROR(ztd::from_string<TestType>(""), std::errc::invalid_argument);
            }

            SUBCASE("alpha")
            {
                CHECK_RESULT_ERROR(ztd::from_string<TestType>("abc"), std::errc::invalid_argument);
            }

            SUBCASE("sign only")
            {
                CHECK_RESULT_ERROR(ztd::from_string<TestType>("+"), std::errc::invalid_argument);
                CHECK_RESULT_ERROR(ztd::from_string<TestType>("-"), std::errc::invalid_argument);
            }

            SUBCASE("double sign")
            {
                CHECK_RESULT_ERROR(ztd::from_string<TestType>("++1.5"),
                                   std::errc::invalid_argument);
                CHECK_RESULT_ERROR(ztd::from_string<TestType>("+-1.5"),
                                   std::errc::invalid_argument);
                CHECK_RESULT_ERROR(ztd::from_string<TestType>("-+1.5"),
                                   std::errc::invalid_argument);
                CHECK_RESULT_ERROR(ztd::from_string<TestType>("--1.5"),
                                   std::errc::invalid_argument);
            }

            SUBCASE("whitespace")
            {
                CHECK_RESULT_ERROR(ztd::from_string<TestType>(" 1.5"), std::errc::invalid_argument);
                CHECK_RESULT_ERROR(ztd::from_string<TestType>("1.5 "), std::errc::invalid_argument);
            }

            SUBCASE("trailing characters")
            {
                CHECK_RESULT_ERROR(ztd::from_string<TestType>("1.5x"), std::errc::invalid_argument);
                CHECK_RESULT_ERROR(ztd::from_string<TestType>("1.5.5"),
                                   std::errc::invalid_argument);
                CHECK_RESULT_ERROR(ztd::from_string<TestType>("1e"), std::errc::invalid_argument);
            }

            SUBCASE("hex prefix")
            {
                CHECK_RESULT_ERROR(ztd::from_string<TestType>("0x1p0"),
                                   std::errc::invalid_argument);
            }
        }

        SUBCASE("overflow")
        {
            CHECK_RESULT_ERROR(ztd::from_string<TestType>("1e999"), std::errc::result_out_of_range);
            CHECK_RESULT_ERROR(ztd::from_string<TestType>("-1e999"),
                               std::errc::result_out_of_range);
        }

        SUBCASE("std::chars_format")
        {
            SUBCASE("general")
            {
                CHECK_RESULT_OK(ztd::from_string<TestType>("1e3", std::chars_format::general),
                                1000.0);
                CHECK_RESULT_OK(ztd::from_string<TestType>("1.5", std::chars_format::general), 1.5);
            }

            SUBCASE("fixed")
            {
                CHECK_RESULT_OK(ztd::from_string<TestType>("1.5", std::chars_format::fixed), 1.5);
                CHECK_RESULT_OK(ztd::from_string<TestType>("+1.5", std::chars_format::fixed), 1.5);
                CHECK_RESULT_OK(ztd::from_string<TestType>("-100", std::chars_format::fixed),
                                -100.0);

                CHECK_RESULT_ERROR(ztd::from_string<TestType>("1e3", std::chars_format::fixed),
                                   std::errc::invalid_argument);
            }

            SUBCASE("scientific")
            {
                CHECK_RESULT_OK(ztd::from_string<TestType>("1e3", std::chars_format::scientific),
                                1000.0);
                CHECK_RESULT_OK(ztd::from_string<TestType>("1.5e2", std::chars_format::scientific),
                                150.0);

                CHECK_RESULT_ERROR(ztd::from_string<TestType>("1.5", std::chars_format::scientific),
                                   std::errc::invalid_argument);
            }

            SUBCASE("hex")
            {
                CHECK_RESULT_OK(ztd::from_string<TestType>("ff", std::chars_format::hex), 255.0);
                CHECK_RESULT_OK(ztd::from_string<TestType>("FF", std::chars_format::hex), 255.0);
                CHECK_RESULT_OK(ztd::from_string<TestType>("1.8p1", std::chars_format::hex), 3.0);
                CHECK_RESULT_OK(ztd::from_string<TestType>("1.8p-1", std::chars_format::hex), 0.75);
                CHECK_RESULT_OK(ztd::from_string<TestType>("-ff.8", std::chars_format::hex),
                                -255.5);
                CHECK_RESULT_OK(ztd::from_string<TestType>("+ff", std::chars_format::hex), 255.0);

                CHECK_RESULT_ERROR(ztd::from_string<TestType>("0x1p0", std::chars_format::hex),
                                   std::errc::invalid_argument);
                CHECK_RESULT_ERROR(ztd::from_string<TestType>("g", std::chars_format::hex),
                                   std::errc::invalid_argument);
            }
        }
    }
}
