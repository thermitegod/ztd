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

#include <concepts>
#include <limits>
#include <optional>
#include <type_traits>
#include <utility>

#include "utils/family.hxx"
#include "utils/printing.hxx"
#include "utils/types.hxx"
#include "utils/values.hxx"

#include "ztd/detail/types.hxx"

#include <catch2/catch_template_test_macros.hpp>
#include <catch2/catch_test_macros.hpp>

namespace test
{
using conversion_pairs = test::product_t<test::integers, test::integers>;
} // namespace test

TEMPLATE_LIST_TEST_CASE("as", "[integer][as]", test::conversion_pairs)
{
    using From = TestType::first_type;
    using To = TestType::second_type;

    SECTION("in range")
    {
        auto y = From(100).template as<To>();

        STATIC_REQUIRE(std::same_as<decltype(y), To>);
        CHECK(y == To(100));
    }

    SECTION("constexpr support")
    {
        STATIC_REQUIRE(From(100).template as<To>() == To(100));
    }

    SECTION("wrapping")
    {
        for (const auto v : test::edge_values<From>())
        {
            CAPTURE(+v);
            CHECK(From(v).template as<To>() == To(static_cast<To::value_type>(v)));
        }
    }
}

TEMPLATE_LIST_TEST_CASE("as_saturate", "[integer][as_saturate]", test::conversion_pairs)
{
    using From = TestType::first_type;
    using To = TestType::second_type;

    SECTION("in range")
    {
        auto y = From(100).template as_saturate<To>();

        STATIC_REQUIRE(std::same_as<decltype(y), To>);
        CHECK(y == To(100));
    }

    SECTION("constexpr support")
    {
        STATIC_REQUIRE(From(100).template as_saturate<To>() == To(100));
    }

    SECTION("clamping")
    {
        for (const auto v : test::edge_values<From>())
        {
            CAPTURE(+v);
            CHECK(From(v).template as_saturate<To>() == To(test::saturate<To>(v)));
        }
    }
}

TEMPLATE_LIST_TEST_CASE("as_checked", "[integer][as_checked]", test::conversion_pairs)
{
    using From = TestType::first_type;
    using To = TestType::second_type;
    using V = To::value_type;

    SECTION("edge values")
    {
        for (const auto v : test::edge_values<From>())
        {
            CAPTURE(+v);
            std::optional<V> expected;
            if (std::in_range<V>(v))
            {
                expected = static_cast<V>(v);
            }
            test::check_optional<To>(From(v).template as_checked<To>(), expected);
        }
    }

    SECTION("constexpr support")
    {
        STATIC_REQUIRE(From(100).template as_checked<To>() == To(100));
    }
}

TEMPLATE_LIST_TEST_CASE("cast", "[integer][cast]", test::integers)
{
    using V = TestType::value_type;

    for (const auto v : test::edge_values<TestType>())
    {
        CAPTURE(+v);
        const auto x = TestType(v);

        if constexpr (std::is_signed_v<V>)
        {
            using Expected = std::make_unsigned_t<V>;

            const auto y = x.cast_unsigned();
            using Y = decltype(y);
            using YV = Y::value_type;

            STATIC_REQUIRE(std::same_as<YV, Expected>);
            CHECK(y == Y(static_cast<Expected>(v)));
            CHECK(y.cast_signed() == x);
        }
        else
        {
            using Expected = std::make_signed_t<V>;

            const auto y = x.cast_signed();
            using Y = decltype(y);
            using YV = Y::value_type;

            STATIC_REQUIRE(std::same_as<YV, Expected>);
            CHECK(y == Y(static_cast<Expected>(v)));
            CHECK(y.cast_unsigned() == x);
        }
    }
}
