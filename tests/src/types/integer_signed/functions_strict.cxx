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

#include "data/add-data.hxx"
#include "data/div-data.hxx"
#include "data/divmod-data.hxx"
#include "data/mul-data.hxx"
#include "data/pow-data.hxx"
#include "data/rem-data.hxx"
#include "data/shl-data.hxx"
#include "data/shr-data.hxx"
#include "data/sub-data.hxx"
#include "ztd/detail/types.hxx"

TEST_SUITE("signed integer<T>")
{
    using namespace ztd::literals::type_literals;

    TEST_CASE_TEMPLATE("strict_abs ",
                       TestType,
                       ztd::v2::i8,
                       ztd::v2::i16,
                       ztd::v2::i32,
                       ztd::v2::i64,
                       ztd::v2::isize)
    {
        using Integer = TestType;
        using type = Integer::integer_type;

        SUBCASE("zero")
        {
            const auto x = Integer(type(0));
            const auto result = x.strict_abs();

            CHECK(result == Integer(type(0)));
        }

        SUBCASE("positive")
        {
            const auto x = Integer(type(100));
            const auto result = x.strict_abs();

            CHECK(result == Integer(type(100)));
        }

        SUBCASE("negative")
        {
            const auto x = Integer(type(-100));
            const auto result = x.strict_abs();

            CHECK(result == Integer(type(100)));
        }
    }

    TEST_CASE_TEMPLATE("strict_add ",
                       TestType,
                       ztd::v2::i8,
                       ztd::v2::i16,
                       ztd::v2::i32,
                       ztd::v2::i64,
                       ztd::v2::isize)
    {
        using Integer = TestType;
        using type = Integer::integer_type;

        SUBCASE("basic")
        {
            for (const auto& [x, y, wanted] : test::signed_int::add_data<Integer>)
            {
                auto result = x.strict_add(y);

                CHECK_MESSAGE(result == wanted,
                              std::format("{} + {} = {} | wanted {}", x, y, result, wanted));
            }
        }

        SUBCASE("self")
        {
            const auto x = Integer(type(10));
            const auto result = x.strict_add(x);

            CHECK(result == Integer(type(20)));
        }
    }

    TEST_CASE_TEMPLATE("strict_add unsigned overload ",
                       TestType,
                       ztd::v2::i8,
                       ztd::v2::i16,
                       ztd::v2::i32,
                       ztd::v2::i64,
                       ztd::v2::isize)
    {
        using Integer = TestType;
        using type = Integer::integer_type;

        SUBCASE("basic")
        {
            for (const auto& [x, y, wanted] :
                 test::signed_int::add_unsigned_data<Integer,
                                                     decltype(Integer(type(1)).cast_unsigned())>)
            {
                auto result = x.strict_add_unsigned(y);

                CHECK_MESSAGE(result == wanted,
                              std::format("{} + {} = {} | wanted {}", x, y, result, wanted));
            }
        }

        SUBCASE("self")
        {
            const auto x = Integer(type(10));
            const auto result = x.strict_add_unsigned(x.cast_unsigned());

            CHECK(result == Integer(type(20)));
        }
    }

    TEST_CASE_TEMPLATE("strict_sub ",
                       TestType,
                       ztd::v2::i8,
                       ztd::v2::i16,
                       ztd::v2::i32,
                       ztd::v2::i64,
                       ztd::v2::isize)
    {
        using Integer = TestType;
        using type = Integer::integer_type;

        SUBCASE("basic")
        {
            for (const auto& [x, y, wanted] : test::signed_int::sub_data<Integer>)
            {
                auto result = x.strict_sub(y);

                CHECK_MESSAGE(result == wanted,
                              std::format("{} - {} = {} | wanted {}", x, y, result, wanted));
            }
        }

        SUBCASE("self")
        {
            const auto x = Integer(type(100));
            const auto result = x.strict_sub(x);

            CHECK(result == Integer(type(0)));
        }
    }

    TEST_CASE_TEMPLATE("strict_sub unsigned overload ",
                       TestType,
                       ztd::v2::i8,
                       ztd::v2::i16,
                       ztd::v2::i32,
                       ztd::v2::i64,
                       ztd::v2::isize)
    {
        using Integer = TestType;
        using type = Integer::integer_type;

        SUBCASE("basic")
        {
            for (const auto& [x, y, wanted] :
                 test::signed_int::sub_unsigned_data<Integer,
                                                     decltype(Integer(type(1)).cast_unsigned())>)
            {
                auto result = x.strict_sub_unsigned(y);

                CHECK_MESSAGE(result == wanted,
                              std::format("{} + {} = {} | wanted {}", x, y, result, wanted));
            }
        }

        SUBCASE("self")
        {
            const auto x = Integer(type(100));
            const auto result = x.strict_sub_unsigned(x.cast_unsigned());

            CHECK(result == Integer(type(0)));
        }
    }

    TEST_CASE_TEMPLATE("strict_mul ",
                       TestType,
                       ztd::v2::i8,
                       ztd::v2::i16,
                       ztd::v2::i32,
                       ztd::v2::i64,
                       ztd::v2::isize)
    {
        using Integer = TestType;
        using type = Integer::integer_type;

        SUBCASE("basic")
        {
            for (const auto& [x, y, wanted] : test::signed_int::mul_data<Integer>)
            {
                auto result = x.checked_mul(y);

                REQUIRE(result.has_value());
                CHECK_MESSAGE(result == wanted,
                              std::format("{} * {} = {} | wanted {}", x, y, *result, wanted));
            }
        }

        SUBCASE("self")
        {
            const auto x = Integer(type(5));
            const auto result = x.strict_mul(x);

            CHECK(result == Integer(type(25)));
        }
    }

    TEST_CASE_TEMPLATE("strict_div ",
                       TestType,
                       ztd::v2::i8,
                       ztd::v2::i16,
                       ztd::v2::i32,
                       ztd::v2::i64,
                       ztd::v2::isize)
    {
        using Integer = TestType;

        SUBCASE("basic")
        {
            for (const auto& [dividend, divisor, wanted] : test::signed_int::div_data<Integer>)
            {
                auto result = dividend.strict_div(divisor);

                CHECK_MESSAGE(
                    result == wanted,
                    std::format("{} / {} = {} | wanted {}", dividend, divisor, result, wanted));
            }
        }
    }

    TEST_CASE_TEMPLATE("strict_div_down ",
                       TestType,
                       ztd::v2::i8,
                       ztd::v2::i16,
                       ztd::v2::i32,
                       ztd::v2::i64,
                       ztd::v2::isize)
    {
        using Integer = TestType;

        SUBCASE("basic")
        {
            for (const auto& [dividend, divisor, wanted] : test::signed_int::div_data<Integer>)
            {
                auto result = dividend.strict_div_down(divisor);

                CHECK_MESSAGE(
                    result == wanted,
                    std::format("{} / {} = {} | wanted {}", dividend, divisor, result, wanted));
            }
        }
    }

    TEST_CASE_TEMPLATE("strict_div_up ",
                       TestType,
                       ztd::v2::i8,
                       ztd::v2::i16,
                       ztd::v2::i32,
                       ztd::v2::i64,
                       ztd::v2::isize)
    {
        using Integer = TestType;

        SUBCASE("basic")
        {
            for (const auto& [dividend, divisor, wanted] : test::signed_int::div_up_data<Integer>)
            {
                auto result = dividend.strict_div_up(divisor);

                CHECK_MESSAGE(
                    result == wanted,
                    std::format("{} / {} = {} | wanted {}", dividend, divisor, result, wanted));
            }
        }
    }

    TEST_CASE_TEMPLATE("strict_div_floor ",
                       TestType,
                       ztd::v2::i8,
                       ztd::v2::i16,
                       ztd::v2::i32,
                       ztd::v2::i64,
                       ztd::v2::isize)
    {
        using Integer = TestType;
        using type = Integer::integer_type;

        SUBCASE("example")
        {
            auto x = Integer(type(8));
            auto y = Integer(type(3));

            CHECK(x.strict_div_floor(y) == 2);
            CHECK(x.strict_div_floor(-y) == -3);
            CHECK((-x).strict_div_floor(y) == -3);
            CHECK((-x).strict_div_floor(-y) == 2);
        }

        SUBCASE("basic")
        {
            for (const auto& [dividend, divisor, wanted] :
                 test::signed_int::div_floor_data<Integer>)
            {
                auto result = dividend.strict_div_floor(divisor);

                CHECK_MESSAGE(
                    result == wanted,
                    std::format("{} / {} = {} | wanted {}", dividend, divisor, result, wanted));
            }
        }
    }

    TEST_CASE_TEMPLATE("strict_div_ceil ",
                       TestType,
                       ztd::v2::i8,
                       ztd::v2::i16,
                       ztd::v2::i32,
                       ztd::v2::i64,
                       ztd::v2::isize)
    {
        using Integer = TestType;
        using type = Integer::integer_type;

        SUBCASE("example")
        {
            auto x = Integer(type(8));
            auto y = Integer(type(3));

            CHECK(x.strict_div_ceil(y) == 3);
            CHECK(x.strict_div_ceil(-y) == -2);
            CHECK((-x).strict_div_ceil(y) == -2);
            CHECK((-x).strict_div_ceil(-y) == 3);
        }

        SUBCASE("basic")
        {
            for (const auto& [dividend, divisor, wanted] : test::signed_int::div_ceil_data<Integer>)
            {
                auto result = dividend.strict_div_ceil(divisor);

                CHECK_MESSAGE(
                    result == wanted,
                    std::format("{} / {} = {} | wanted {}", dividend, divisor, result, wanted));
            }
        }
    }

    TEST_CASE_TEMPLATE("strict_div_euclid ",
                       TestType,
                       ztd::v2::i8,
                       ztd::v2::i16,
                       ztd::v2::i32,
                       ztd::v2::i64,
                       ztd::v2::isize)
    {
        using Integer = TestType;
        using type = Integer::integer_type;

        SUBCASE("example")
        {
            auto x = Integer(type(7));
            auto y = Integer(type(4));

            CHECK(x.strict_div_euclid(y) == 1);     // 7 >= 4 * 1
            CHECK(x.strict_div_euclid(-y) == -1);   // 7 >= -4 * -1
            CHECK((-x).strict_div_euclid(y) == -2); // -7 >= 4 * -2
            CHECK((-x).strict_div_euclid(-y) == 2); // -7 >= -4 * 2
        }

        SUBCASE("basic")
        {
            for (const auto& [dividend, divisor, wanted] :
                 test::signed_int::div_euclid_data<Integer>)
            {
                auto result = dividend.strict_div_euclid(divisor);

                CHECK_MESSAGE(
                    result == wanted,
                    std::format("{} / {} = {} | wanted {}", dividend, divisor, result, wanted));
            }
        }
    }

    TEST_CASE_TEMPLATE("strict_rem ",
                       TestType,
                       ztd::v2::i8,
                       ztd::v2::i16,
                       ztd::v2::i32,
                       ztd::v2::i64,
                       ztd::v2::isize)
    {
        using Integer = TestType;

        SUBCASE("basic")
        {
            for (const auto& [x, y, wanted] : test::signed_int::rem_data<Integer>)
            {
                auto result = x.strict_rem(y);

                CHECK_MESSAGE(result == wanted,
                              std::format("{} % {} = {} | wanted {}", x, y, result, wanted));
            }
        }
    }

    TEST_CASE_TEMPLATE("strict_rem_euclid ",
                       TestType,
                       ztd::v2::i8,
                       ztd::v2::i16,
                       ztd::v2::i32,
                       ztd::v2::i64,
                       ztd::v2::isize)
    {
        using Integer = TestType;

        SUBCASE("basic")
        {
            for (const auto& [x, y, wanted] : test::signed_int::rem_euclid_data<Integer>)
            {
                auto result = x.strict_rem_euclid(y);

                CHECK_MESSAGE(result == wanted,
                              std::format("{} % {} = {} | wanted {}", x, y, result, wanted));
            }
        }
    }

    TEST_CASE_TEMPLATE("strict_neg ",
                       TestType,
                       ztd::v2::i8,
                       ztd::v2::i16,
                       ztd::v2::i32,
                       ztd::v2::i64,
                       ztd::v2::isize)
    {
        using Integer = TestType;
        using type = Integer::integer_type;

        SUBCASE("zero")
        {
            const auto x = Integer(type(0));
            const auto result = x.strict_neg();

            CHECK(result == Integer(type(0)));
        }

        SUBCASE("positive")
        {
            const auto x = Integer(type(10));
            const auto result = x.strict_neg();

            CHECK(result == Integer(type(-10)));
        }

        SUBCASE("negative")
        {
            const auto x = Integer(type(-10));
            const auto result = x.strict_neg();

            CHECK(result == Integer(type(10)));
        }
    }

    TEST_CASE_TEMPLATE("strict_pow ",
                       TestType,
                       ztd::v2::i8,
                       ztd::v2::i16,
                       ztd::v2::i32,
                       ztd::v2::i64,
                       ztd::v2::isize)
    {
        using Integer = TestType;

        SUBCASE("basic")
        {
            for (const auto& [x, e, wanted] : test::signed_int::pow_data<Integer>)
            {
                auto result = x.strict_pow(e);

                CHECK_MESSAGE(result == wanted,
                              std::format("{} ^ {} = {} | wanted {}", x, e, result, wanted));
            }
        }
    }

    TEST_CASE_TEMPLATE("strict_shl ",
                       TestType,
                       ztd::v2::i8,
                       ztd::v2::i16,
                       ztd::v2::i32,
                       ztd::v2::i64,
                       ztd::v2::isize)
    {
        using Integer = TestType;

        SUBCASE("basic")
        {
            for (const auto& [x, shift, wanted] : test::signed_int::shl_data<Integer>)
            {
                auto result = x.strict_shl(shift);

                CHECK_MESSAGE(result == wanted,
                              std::format("{} << {} = {} | wanted {}", x, shift, result, wanted));
            }
        }
    }

    TEST_CASE_TEMPLATE("strict_shr ",
                       TestType,
                       ztd::v2::i8,
                       ztd::v2::i16,
                       ztd::v2::i32,
                       ztd::v2::i64,
                       ztd::v2::isize)
    {
        using Integer = TestType;

        SUBCASE("basic")
        {
            for (const auto& [x, shift, wanted] : test::signed_int::shr_data<Integer>)
            {
                auto result = x.strict_shr(shift);

                CHECK_MESSAGE(result == wanted,
                              std::format("{} >> {} = {} | wanted {}", x, shift, result, wanted));
            }
        }
    }

    TEST_CASE_TEMPLATE("strict_divmod ",
                       TestType,
                       ztd::v2::i8,
                       ztd::v2::i16,
                       ztd::v2::i32,
                       ztd::v2::i64,
                       ztd::v2::isize)
    {
        using Integer = TestType;

        SUBCASE("basic")
        {
            for (const auto& [dividend, divisor, wanted] : test::signed_int::divmod_data<Integer>)
            {
                const auto result = dividend.strict_divmod(divisor);

                const auto& [q_result, r_result] = result;
                const auto& [q_wanted, r_wanted] = wanted;

                CHECK_MESSAGE(result == wanted,
                              std::format("{}.divmod({}) = [{}, {}] | wanted [{}, {}]",
                                          dividend,
                                          divisor,
                                          q_result,
                                          r_result,
                                          q_wanted,
                                          r_wanted));
            }
        }
    }
}
