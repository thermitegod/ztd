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

#include <format>
#include <limits>
#include <stdfloat>
#include <string_view>
#include <system_error>
#include <tuple>
#include <type_traits>
#include <utility>

#include <cmath>
#include <cstddef>
#include <cstdint>

#include "utils/types.hxx"

#include "ztd/detail/from_string.hxx"

#include <catch2/catch_template_test_macros.hpp>
#include <catch2/catch_test_macros.hpp>
#include <catch2/generators/catch_generators.hpp>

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
        REQUIRE_FALSE(result.has_value());                                                         \
        CHECK(result.error() == (code));                                                           \
    } while (false)

constexpr auto invalid = std::errc::invalid_argument;
constexpr auto range = std::errc::result_out_of_range;

TEMPLATE_LIST_TEST_CASE("from_string_radix", "[from_string]", test::builtin_integers)
{
    const auto [str, radix, value] = GENERATE(table<std::string_view, std::uint32_t, long long>({
        {"101", 2, 5},
        {"-101", 2, -5},
        {"77", 8, 63},
        {"100", 10, 100},
        {"f", 16, 15},
        {"F", 16, 15},
        {"ff", 16, 255},
        {"fF", 16, 255},
        {"+7f", 16, 127},
        {"-80", 16, -128},
        {"z", 36, 35},
        {"Z", 36, 35},
    }));
    CAPTURE(str, radix);

    if (!std::in_range<TestType>(value))
    {
        SKIP("value does not fit");
    }
    CHECK_RESULT_OK(ztd::from_string_radix<TestType>(str, radix), static_cast<TestType>(value));
}

TEMPLATE_LIST_TEST_CASE("from_string_radix invalid", "[from_string]", test::builtin_integers)
{
    const auto [str, radix] = GENERATE(table<std::string_view, std::uint32_t>({
        {"", 16},
        {"2", 2},
        {"8", 8},
        {"g", 16},
        {"z", 35},
        {"0x10", 16},
        {"+", 16},
        {"-", 16},
        {"++ff", 16},
        {"+-ff", 16},
        {"-+ff", 16},
        {"--ff", 16},
        {" 7f", 16},
        {"7f ", 16},
    }));
    CAPTURE(str, radix);

    CHECK_RESULT_ERROR(ztd::from_string_radix<TestType>(str, radix), invalid);
}

TEMPLATE_LIST_TEST_CASE("from_string", "[from_string]", test::builtin_integers)
{
    const auto [str, value] = GENERATE(table<std::string_view, long long>({
        {"100", 100},
        {"-100", -100},
        {"+100", 100},
        {"0", 0},
        {"+0", 0},
        {"007", 7},
    }));
    CAPTURE(str);

    if (!std::in_range<TestType>(value))
    {
        SKIP("value does not fit");
    }
    CHECK_RESULT_OK(ztd::from_string<TestType>(str), static_cast<TestType>(value));
}

TEMPLATE_LIST_TEST_CASE("from_string negative zero", "[from_string]", test::builtin_integer_signed)
{
    CHECK_RESULT_OK(ztd::from_string<TestType>("-0"), TestType{0});
}

TEMPLATE_LIST_TEST_CASE("from_string invalid", "[from_string]", test::builtin_integers)
{
    const auto str = GENERATE(as<std::string_view>{},
                              "",
                              "100a",
                              "a100",
                              "ABC",
                              "+",
                              "-",
                              "++100",
                              "+-100",
                              "-+100",
                              "--100",
                              " 100",
                              "100 ",
                              "1.5",
                              "1e3",
                              "0x10");
    CAPTURE(str);

    CHECK_RESULT_ERROR(ztd::from_string<TestType>(str), invalid);
}

TEMPLATE_LIST_TEST_CASE("from_string minus on unsigned", "[from_string]", test::builtin_integers)
{
    if constexpr (std::is_signed_v<TestType>)
    {
        SKIP("signed type");
    }
    else
    {
        CHECK_RESULT_ERROR(ztd::from_string<TestType>("-1"), invalid);
        CHECK_RESULT_ERROR(ztd::from_string<TestType>("-0"), invalid);
        CHECK_RESULT_ERROR(ztd::from_string_radix<TestType>("-1", 16), invalid);
        CHECK_RESULT_ERROR(ztd::from_string_radix<TestType>("-0", 16), invalid);
    }
}

TEMPLATE_LIST_TEST_CASE("from_string limits", "[from_string]", test::builtin_integers)
{
    constexpr auto max = std::numeric_limits<TestType>::max();
    constexpr auto min = std::numeric_limits<TestType>::min();
    const auto max_str = std::format("{}", max);
    const auto min_str = std::format("{}", min);

    CHECK_RESULT_OK(ztd::from_string<TestType>(max_str), max);
    CHECK_RESULT_OK(ztd::from_string<TestType>(min_str), min);

    CHECK_RESULT_ERROR(ztd::from_string<TestType>(max_str + "0"), range);
    CHECK_RESULT_ERROR(ztd::from_string_radix<TestType>(max_str + "0", 10), range);
    if constexpr (std::is_signed_v<TestType>)
    {
        CHECK_RESULT_ERROR(ztd::from_string<TestType>(min_str + "0"), range);
    }

    CHECK_RESULT_ERROR(ztd::from_string<TestType>("100000000000000000000000000"), range);
    if constexpr (std::is_signed_v<TestType>)
    {
        CHECK_RESULT_ERROR(ztd::from_string<TestType>("-100000000000000000000000000"), range);
    }
}

TEMPLATE_LIST_TEST_CASE("from_string floating", "[from_string]", test::builtin_floating)
{
    const auto [str, value] = GENERATE(table<std::string_view, double>({
        {"100.0", 100.0},
        {"-100.5", -100.5},
        {"+2.5", 2.5},
        {"100", 100.0},
        {"1e3", 1000.0},
        {"-1E3", -1000.0},
        {"1.25e-1", 0.125},
        {".5", 0.5},
        {"5.", 5.0},
        {"0", 0.0},
        {"inf", std::numeric_limits<double>::infinity()},
        {"-INF", -std::numeric_limits<double>::infinity()},
        {"+infinity", std::numeric_limits<double>::infinity()},
    }));
    CAPTURE(str);

    CHECK_RESULT_OK(ztd::from_string<TestType>(str), static_cast<TestType>(value));
}

TEMPLATE_LIST_TEST_CASE("from_string nan", "[from_string]", test::builtin_floating)
{
    const auto str = GENERATE(as<std::string_view>{}, "nan", "-NaN", "+nan");
    CAPTURE(str);

    const auto result = ztd::from_string<TestType>(str);
    REQUIRE(result.has_value());
    CHECK(std::isnan(result.value()));
}

TEMPLATE_LIST_TEST_CASE("from_string floating invalid", "[from_string]", test::builtin_floating)
{
    const auto str = GENERATE(as<std::string_view>{},
                              "",
                              "abc",
                              "+",
                              "-",
                              "++1.5",
                              "+-1.5",
                              "-+1.5",
                              "--1.5",
                              " 1.5",
                              "1.5 ",
                              "1.5x",
                              "1.5.5",
                              "1e",
                              "0x1p0");
    CAPTURE(str);

    CHECK_RESULT_ERROR(ztd::from_string<TestType>(str), invalid);
}

TEMPLATE_LIST_TEST_CASE("from_string floating overflow", "[from_string]", test::builtin_floating)
{
    CHECK_RESULT_ERROR(ztd::from_string<TestType>("1e99999"), range);
    CHECK_RESULT_ERROR(ztd::from_string<TestType>("-1e99999"), range);
}

TEMPLATE_LIST_TEST_CASE("from_string chars_format", "[from_string]", test::builtin_floating)
{
    const auto [str, format, value, ok] =
        GENERATE(table<std::string_view, std::chars_format, double, bool>({
            {"1e3", std::chars_format::general, 1000.0, true},
            {"1.5", std::chars_format::general, 1.5, true},
            {"1.5", std::chars_format::fixed, 1.5, true},
            {"+1.5", std::chars_format::fixed, 1.5, true},
            {"-100", std::chars_format::fixed, -100.0, true},
            {"1e3", std::chars_format::fixed, 0.0, false},
            {"1e3", std::chars_format::scientific, 1000.0, true},
            {"1.5e2", std::chars_format::scientific, 150.0, true},
            {"1.5", std::chars_format::scientific, 0.0, false},
            {"ff", std::chars_format::hex, 255.0, true},
            {"FF", std::chars_format::hex, 255.0, true},
            {"+ff", std::chars_format::hex, 255.0, true},
            {"1.8p1", std::chars_format::hex, 3.0, true},
            {"1.8p-1", std::chars_format::hex, 0.75, true},
            {"-ff.8", std::chars_format::hex, -255.5, true},
            {"0x1p0", std::chars_format::hex, 0.0, false},
            {"g", std::chars_format::hex, 0.0, false},
        }));
    CAPTURE(str, value);

    if (ok)
    {
        CHECK_RESULT_OK(ztd::from_string<TestType>(str, format), static_cast<TestType>(value));
    }
    else
    {
        CHECK_RESULT_ERROR(ztd::from_string<TestType>(str, format), invalid);
    }
}

TEST_CASE("from_string constexpr support", "[from_string]")
{
    STATIC_CHECK(ztd::from_string<std::int32_t>("-42").value() == -42);
    STATIC_CHECK(ztd::from_string_radix<std::uint8_t>("ff", 16).value() == 255);
}
