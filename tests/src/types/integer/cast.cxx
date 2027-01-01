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
template<typename From, typename To>
concept has_widen = requires(From a) { a.template widen<To>(); };

template<typename From, typename To>
concept has_truncate = requires(From a) { a.template truncate<To>(); };

template<typename From, typename To>
concept has_saturating_truncate = requires(From a) { a.template saturating_truncate<To>(); };

template<typename From, typename To>
concept has_checked_truncate = requires(From a) { a.template checked_truncate<To>(); };

template<typename From, typename To>
inline constexpr bool same_sign =
    std::is_signed_v<typename From::value_type> == std::is_signed_v<typename To::value_type>;

template<typename From, typename To>
inline constexpr bool can_widen =
    same_sign<From, To> && sizeof(typename To::value_type) >= sizeof(typename From::value_type);

template<typename From, typename To>
inline constexpr bool can_truncate =
    same_sign<From, To> && sizeof(typename To::value_type) <= sizeof(typename From::value_type);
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

TEMPLATE_LIST_TEST_CASE("as_saturating", "[integer][as_saturating]", test::conversion_pairs)
{
    using From = TestType::first_type;
    using To = TestType::second_type;

    SECTION("in range")
    {
        auto y = From(100).template as_saturating<To>();

        STATIC_REQUIRE(std::same_as<decltype(y), To>);
        CHECK(y == To(100));
    }

    SECTION("constexpr support")
    {
        STATIC_REQUIRE(From(100).template as_saturating<To>() == To(100));
    }

    SECTION("clamping")
    {
        for (const auto v : test::edge_values<From>())
        {
            CAPTURE(+v);
            CHECK(From(v).template as_saturating<To>() == To(test::saturate<To>(v)));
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

TEMPLATE_LIST_TEST_CASE("cast_unsigned variants", "[integer][cast]", test::integer_signed)
{
    using Integer = TestType;
    using Unsigned = Integer::unsigned_t;
    using U = Unsigned::value_type;

    for (const auto v : test::edge_values<Integer>())
    {
        CAPTURE(+v);
        const auto x = Integer(v);
        std::optional<U> expected;
        if (v >= 0)
        {
            expected = static_cast<U>(v);
        }

        test::check_optional<Unsigned>(x.checked_cast_unsigned(), expected);
        CHECK(x.saturating_cast_unsigned() == Unsigned(expected.value_or(U{0})));
        if (expected)
        {
            CHECK(x.strict_cast_unsigned() == Unsigned(*expected));
        }
    }
}

TEMPLATE_LIST_TEST_CASE("cast_signed variants", "[integer][cast]", test::integer_unsigned)
{
    using Integer = TestType;
    using Signed = Integer::signed_t;
    using S = Signed::value_type;

    for (const auto v : test::edge_values<Integer>())
    {
        CAPTURE(+v);
        const auto x = Integer(v);
        std::optional<S> expected;
        if (std::in_range<S>(v))
        {
            expected = static_cast<S>(v);
        }

        test::check_optional<Signed>(x.checked_cast_signed(), expected);
        CHECK(x.saturating_cast_signed() ==
              Signed(expected.value_or(std::numeric_limits<S>::max())));
        if (expected)
        {
            CHECK(x.strict_cast_signed() == Signed(*expected));
        }
    }
}

TEMPLATE_LIST_TEST_CASE("widen", "[integer][cast]", test::conversion_pairs)
{
    using From = TestType::first_type;
    using To = TestType::second_type;

    STATIC_REQUIRE(test::has_widen<From, To> == test::can_widen<From, To>);

    if constexpr (test::can_widen<From, To>)
    {
        SECTION("values")
        {
            for (const auto v : test::pattern_values<From>())
            {
                CAPTURE(+v);
                CHECK(From(v).template widen<To>() == To(static_cast<To::value_type>(v)));
            }
        }

        SECTION("constexpr support")
        {
            STATIC_REQUIRE(From(100).template widen<To>() == 100);
        }
    }
}

TEMPLATE_LIST_TEST_CASE("truncate", "[integer][cast]", test::conversion_pairs)
{
    using From = TestType::first_type;
    using To = TestType::second_type;
    using V = To::value_type;

    STATIC_REQUIRE(test::has_truncate<From, To> == test::can_truncate<From, To>);
    STATIC_REQUIRE(test::has_saturating_truncate<From, To> == test::can_truncate<From, To>);
    STATIC_REQUIRE(test::has_checked_truncate<From, To> == test::can_truncate<From, To>);

    if constexpr (test::can_truncate<From, To>)
    {
        SECTION("wrapping")
        {
            for (const auto v : test::pattern_values<From>())
            {
                CAPTURE(+v);
                CHECK(From(v).template truncate<To>() == To(static_cast<V>(v)));
            }
        }

        SECTION("saturating")
        {
            for (const auto v : test::pattern_values<From>())
            {
                CAPTURE(+v);
                CHECK(From(v).template saturating_truncate<To>() == To(test::saturate<To>(v)));
            }
        }

        SECTION("checked")
        {
            for (const auto v : test::pattern_values<From>())
            {
                CAPTURE(+v);
                std::optional<V> expected;
                if (std::in_range<V>(v))
                {
                    expected = static_cast<V>(v);
                }
                test::check_optional<To>(From(v).template checked_truncate<To>(), expected);
            }
        }

        SECTION("constexpr support")
        {
            STATIC_REQUIRE(From(100).template truncate<To>() == 100);
            STATIC_REQUIRE(From(100).template saturating_truncate<To>() == 100);
            STATIC_REQUIRE(*From(100).template checked_truncate<To>() == 100);
        }
    }
}
