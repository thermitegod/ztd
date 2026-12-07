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

#include <doctest/doctest.h>

#include "ztd/detail/types.hxx"

TEST_SUITE("signed integer<T>")
{
    TEST_CASE_TEMPLATE("constructor ",
                       TestType,
                       //
                       ztd::i8,
                       ztd::i16,
                       ztd::i32,
                       ztd::i64,
                       ztd::isize)
    {
        using Integer = TestType;

        SUBCASE("default init value")
        {
            const Integer x;
            CHECK(x == Integer(0));
        }

        SUBCASE("basic")
        {
            const auto x = Integer(100);
            const auto y = x;

            CHECK(x == y);
            CHECK(Integer(x) == y);
            CHECK(x == Integer(100));
        }

        SUBCASE("checked_create()")
        {
            SUBCASE("zero")
            {
                const auto x = Integer::checked_create(0);

                REQUIRE(x.has_value());
                CHECK(x.value() == Integer(0));
            }

            SUBCASE("basic")
            {
                const auto x = Integer::checked_create(100);

                REQUIRE(x.has_value());
                CHECK(x.value() == Integer(100));
            }

            SUBCASE("negative")
            {
                const auto x = Integer::checked_create(-100);

                REQUIRE(x.has_value());
                CHECK(x.value() == Integer(-100));
            }
        }

        SUBCASE("unchecked_create()")
        {
            SUBCASE("zero")
            {
                const auto x = Integer::unchecked_create(0);

                CHECK(x == Integer(0));
            }

            SUBCASE("basic")
            {
                const auto x = Integer::unchecked_create(100);

                CHECK(x == Integer(100));
            }

            SUBCASE("negative")
            {
                const auto x = Integer::unchecked_create(-100);

                CHECK(x == Integer(-100));
            }
        }

        SUBCASE("saturating_create()")
        {
            SUBCASE("zero")
            {
                const auto x = Integer::saturating_create(0);

                CHECK(x == Integer(0));
            }

            SUBCASE("basic")
            {
                const auto x = Integer::saturating_create(100);

                CHECK(x == Integer(100));
            }

            SUBCASE("negative")
            {
                const auto x = Integer::saturating_create(-100);

                CHECK(x == Integer(-100));
            }
        }

        SUBCASE("from_string_radix()")
        {
            SUBCASE("zero")
            {
                const auto x = Integer::from_string_radix("0", 16);

                REQUIRE(x.has_value());
                CHECK(x.value() == Integer(0));
            }

            SUBCASE("positive")
            {
                const auto x = Integer::from_string_radix("f", 16);

                REQUIRE(x.has_value());
                CHECK(x.value() == Integer(15));
            }

            SUBCASE("negative")
            {
                const auto x = Integer::from_string_radix("-f", 16);

                REQUIRE(x.has_value());
                CHECK(x.value() == Integer(-15));
            }

            SUBCASE("error")
            {
                const auto x = Integer::from_string_radix("g", 16);

                CHECK_FALSE(x.has_value());
            }
        }

        SUBCASE("from_string()")
        {
            SUBCASE("zero")
            {
                const auto x = Integer::from_string("0");

                REQUIRE(x.has_value());
                CHECK(x.value() == Integer(0));
            }

            SUBCASE("positive")
            {
                const auto x = Integer::from_string("100");

                REQUIRE(x.has_value());
                CHECK(x.value() == Integer(100));
            }

            SUBCASE("negative")
            {
                const auto x = Integer::from_string("-100");

                REQUIRE(x.has_value());
                CHECK(x.value() == Integer(-100));
            }

            SUBCASE("error")
            {
                const auto x = Integer::from_string("100z");

                CHECK_FALSE(x.has_value());
            }
        }
    }
}
