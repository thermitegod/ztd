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

    TEST_CASE_TEMPLATE("wrapping_abs ",
                       TestType,
                       //
                       ztd::i8,
                       ztd::i16,
                       ztd::i32,
                       ztd::i64,
                       ztd::isize)
    {
        using Integer = TestType;
        using type = Integer::value_type;

        SUBCASE("zero")
        {
            const auto x = Integer(type(0));
            const auto result = x.wrapping_abs();

            CHECK(result == Integer(type(0)));
        }

        SUBCASE("positive")
        {
            const auto x = Integer(type(100));
            const auto result = x.wrapping_abs();

            CHECK(result == Integer(type(100)));
        }

        SUBCASE("negative")
        {
            const auto x = Integer(type(-100));
            const auto result = x.wrapping_abs();

            CHECK(result == Integer(type(100)));
        }

        SUBCASE("overflow")
        {
            const auto x = Integer::MIN();
            const auto result = x.wrapping_abs();

            CHECK(result == Integer::MIN());
        }
    }

    TEST_CASE_TEMPLATE("wrapping_add ",
                       TestType,
                       //
                       ztd::i8,
                       ztd::i16,
                       ztd::i32,
                       ztd::i64,
                       ztd::isize)
    {
        using Integer = TestType;
        using type = Integer::value_type;

        SUBCASE("basic")
        {
            for (const auto& [x, y, wanted] : test::signed_int::add_data<Integer>)
            {
                auto result = x.wrapping_add(y);

                CHECK_MESSAGE(result == wanted,
                              std::format("{} + {} = {} | wanted {}", x, y, result, wanted));
            }
        }

        SUBCASE("self")
        {
            const auto x = Integer(type(10));
            const auto result = x.wrapping_add(x);

            CHECK(result == Integer(type(20)));
        }

        SUBCASE("overflow")
        {
            const auto x = Integer::MAX();
            const auto result = x.wrapping_add(Integer(type(1)));

            CHECK(result == Integer::MIN());
        }

        SUBCASE("underflow")
        {
            const auto x = Integer::MIN();
            const auto result = x.wrapping_add(Integer(type(-1)));

            CHECK(result == Integer::MAX());
        }
    }

    TEST_CASE_TEMPLATE("wrapping_add unsigned overload ",
                       TestType,
                       //
                       ztd::i8,
                       ztd::i16,
                       ztd::i32,
                       ztd::i64,
                       ztd::isize)
    {
        using Integer = TestType;
        using type = Integer::value_type;

        SUBCASE("basic")
        {
            for (const auto& [x, y, wanted] :
                 test::signed_int::add_unsigned_data<Integer,
                                                     decltype(Integer(type(1)).cast_unsigned())>)
            {
                auto result = x.wrapping_add_unsigned(y);

                CHECK_MESSAGE(result == wanted,
                              std::format("{} + {} = {} | wanted {}", x, y, result, wanted));
            }
        }

        SUBCASE("self")
        {
            const auto x = Integer(type(10));
            const auto result = x.wrapping_add_unsigned(x.cast_unsigned());

            CHECK(result == Integer(type(20)));
        }

        SUBCASE("overflow")
        {
            const auto x = Integer::MAX();
            const auto result = x.wrapping_add_unsigned(Integer(type(1)).cast_unsigned());

            CHECK(result == Integer::MIN());
        }
    }

    TEST_CASE_TEMPLATE("wrapping_sub ",
                       TestType,
                       //
                       ztd::i8,
                       ztd::i16,
                       ztd::i32,
                       ztd::i64,
                       ztd::isize)
    {
        using Integer = TestType;
        using type = Integer::value_type;

        SUBCASE("basic")
        {
            for (const auto& [x, y, wanted] : test::signed_int::sub_data<Integer>)
            {
                auto result = x.wrapping_sub(y);

                CHECK_MESSAGE(result == wanted,
                              std::format("{} - {} = {} | wanted {}", x, y, result, wanted));
            }
        }

        SUBCASE("self")
        {
            const auto x = Integer(type(100));
            const auto result = x.wrapping_sub(x);

            CHECK(result == Integer(type(0)));
        }

        SUBCASE("underflow")
        {
            const auto x = Integer::MIN();
            const auto result = x.wrapping_sub(Integer(type(1)));

            CHECK(result == Integer::MAX());
        }
    }

    TEST_CASE_TEMPLATE("wrapping_sub unsigned overload ",
                       TestType,
                       //
                       ztd::i8,
                       ztd::i16,
                       ztd::i32,
                       ztd::i64,
                       ztd::isize)
    {
        using Integer = TestType;
        using type = Integer::value_type;

        SUBCASE("basic")
        {
            for (const auto& [x, y, wanted] :
                 test::signed_int::sub_unsigned_data<Integer,
                                                     decltype(Integer(type(1)).cast_unsigned())>)
            {
                auto result = x.wrapping_sub_unsigned(y);

                CHECK_MESSAGE(result == wanted,
                              std::format("{} + {} = {} | wanted {}", x, y, result, wanted));
            }
        }

        SUBCASE("self")
        {
            const auto x = Integer(type(100));
            const auto result = x.wrapping_sub_unsigned(x.cast_unsigned());

            CHECK(result == Integer(type(0)));
        }

        SUBCASE("underflow")
        {
            const auto x = Integer::MIN();
            const auto result = x.wrapping_sub_unsigned(Integer(type(1)).cast_unsigned());

            CHECK(result == Integer::MAX());
        }
    }

    TEST_CASE_TEMPLATE("wrapping_mul ",
                       TestType,
                       //
                       ztd::i8,
                       ztd::i16,
                       ztd::i32,
                       ztd::i64,
                       ztd::isize)
    {
        using Integer = TestType;
        using type = Integer::value_type;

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
            const auto result = x.wrapping_mul(x);

            CHECK(result == Integer(type(25)));
        }
    }

    TEST_CASE_TEMPLATE("wrapping_div ",
                       TestType,
                       //
                       ztd::i8,
                       ztd::i16,
                       ztd::i32,
                       ztd::i64,
                       ztd::isize)
    {
        using Integer = TestType;
        using type = Integer::value_type;

        SUBCASE("basic")
        {
            for (const auto& [dividend, divisor, wanted] : test::signed_int::div_data<Integer>)
            {
                auto result = dividend.wrapping_div(divisor);

                CHECK_MESSAGE(
                    result == wanted,
                    std::format("{} / {} = {} | wanted {}", dividend, divisor, result, wanted));
            }
        }

        SUBCASE("overflow")
        {
            const auto x = Integer::MIN();
            const auto result = x.wrapping_div(Integer(type(-1)));

            CHECK(result == Integer::MIN());
        }

        SUBCASE("division by zero")
        {
#if 0
            const auto x = Integer(type(1));

            CHECK_THROWS_AS((void)x.wrapping_div(Integer(type(0))), std::runtime_error);
#endif
        }
    }

    TEST_CASE_TEMPLATE("wrapping_div_down ",
                       TestType,
                       //
                       ztd::i8,
                       ztd::i16,
                       ztd::i32,
                       ztd::i64,
                       ztd::isize)
    {
        using Integer = TestType;
        using type = Integer::value_type;

        SUBCASE("basic")
        {
            for (const auto& [dividend, divisor, wanted] : test::signed_int::div_data<Integer>)
            {
                auto result = dividend.wrapping_div_down(divisor);

                CHECK_MESSAGE(
                    result == wanted,
                    std::format("{} / {} = {} | wanted {}", dividend, divisor, result, wanted));
            }
        }

        SUBCASE("overflow")
        {
            const auto x = Integer::MIN();
            const auto result = x.wrapping_div_down(Integer(type(-1)));

            CHECK(result == Integer::MIN());
        }
    }

    TEST_CASE_TEMPLATE("wrapping_div_up ",
                       TestType,
                       //
                       ztd::i8,
                       ztd::i16,
                       ztd::i32,
                       ztd::i64,
                       ztd::isize)
    {
        using Integer = TestType;
        using type = Integer::value_type;

        SUBCASE("basic")
        {
            for (const auto& [dividend, divisor, wanted] : test::signed_int::div_up_data<Integer>)
            {
                auto result = dividend.wrapping_div_up(divisor);

                CHECK_MESSAGE(
                    result == wanted,
                    std::format("{} / {} = {} | wanted {}", dividend, divisor, result, wanted));
            }
        }

        SUBCASE("overflow")
        {
            const auto x = Integer::MIN();
            const auto result = x.wrapping_div_up(Integer(type(-1)));

            CHECK(result == Integer::MIN());
        }
    }

    TEST_CASE_TEMPLATE("wrapping_div_floor ",
                       TestType,
                       //
                       ztd::i8,
                       ztd::i16,
                       ztd::i32,
                       ztd::i64,
                       ztd::isize)
    {
        using Integer = TestType;
        using type = Integer::value_type;

        SUBCASE("example")
        {
            auto x = Integer(type(8));
            auto y = Integer(type(3));

            CHECK(x.wrapping_div_floor(y) == 2);
            CHECK(x.wrapping_div_floor(-y) == -3);
            CHECK((-x).wrapping_div_floor(y) == -3);
            CHECK((-x).wrapping_div_floor(-y) == 2);
        }

        SUBCASE("basic")
        {
            for (const auto& [dividend, divisor, wanted] :
                 test::signed_int::div_floor_data<Integer>)
            {
                auto result = dividend.wrapping_div_floor(divisor);

                CHECK_MESSAGE(
                    result == wanted,
                    std::format("{} / {} = {} | wanted {}", dividend, divisor, result, wanted));
            }
        }

        SUBCASE("overflow")
        {
            const auto x = Integer::MIN();
            const auto result = x.wrapping_div_floor(Integer(type(-1)));

            CHECK(result == Integer::MIN());
        }
    }

    TEST_CASE_TEMPLATE("wrapping_div_ceil ",
                       TestType,
                       //
                       ztd::i8,
                       ztd::i16,
                       ztd::i32,
                       ztd::i64,
                       ztd::isize)
    {
        using Integer = TestType;
        using type = Integer::value_type;

        SUBCASE("example")
        {
            auto x = Integer(type(8));
            auto y = Integer(type(3));

            CHECK(x.wrapping_div_ceil(y) == 3);
            CHECK(x.wrapping_div_ceil(-y) == -2);
            CHECK((-x).wrapping_div_ceil(y) == -2);
            CHECK((-x).wrapping_div_ceil(-y) == 3);
        }

        SUBCASE("basic")
        {
            for (const auto& [dividend, divisor, wanted] : test::signed_int::div_ceil_data<Integer>)
            {
                auto result = dividend.wrapping_div_ceil(divisor);

                CHECK_MESSAGE(
                    result == wanted,
                    std::format("{} / {} = {} | wanted {}", dividend, divisor, result, wanted));
            }
        }

        SUBCASE("overflow")
        {
            const auto x = Integer::MIN();
            const auto result = x.wrapping_div_ceil(Integer(type(-1)));

            CHECK(result == Integer::MIN());
        }
    }

    TEST_CASE_TEMPLATE("wrapping_div_euclid ",
                       TestType,
                       //
                       ztd::i8,
                       ztd::i16,
                       ztd::i32,
                       ztd::i64,
                       ztd::isize)
    {
        using Integer = TestType;
        using type = Integer::value_type;

        SUBCASE("example")
        {
            auto x = Integer(type(7));
            auto y = Integer(type(4));

            CHECK(x.wrapping_div_euclid(y) == 1);     // 7 >= 4 * 1
            CHECK(x.wrapping_div_euclid(-y) == -1);   // 7 >= -4 * -1
            CHECK((-x).wrapping_div_euclid(y) == -2); // -7 >= 4 * -2
            CHECK((-x).wrapping_div_euclid(-y) == 2); // -7 >= -4 * 2
        }

        SUBCASE("basic")
        {
            for (const auto& [dividend, divisor, wanted] :
                 test::signed_int::div_euclid_data<Integer>)
            {
                auto result = dividend.wrapping_div_euclid(divisor);

                CHECK_MESSAGE(
                    result == wanted,
                    std::format("{} / {} = {} | wanted {}", dividend, divisor, result, wanted));
            }
        }

        SUBCASE("overflow")
        {
            const auto x = Integer::MIN();
            const auto result = x.wrapping_div_euclid(Integer(type(-1)));

            CHECK(result == Integer::MIN());
        }

        SUBCASE("division by zero")
        {
#if 0
            const auto x = Integer(type(1));

            CHECK_THROWS_AS((void)x.wrapping_div_euclid(Integer(type(0))), std::runtime_error);
#endif
        }
    }

    TEST_CASE_TEMPLATE("wrapping_rem ",
                       TestType,
                       //
                       ztd::i8,
                       ztd::i16,
                       ztd::i32,
                       ztd::i64,
                       ztd::isize)
    {
        using Integer = TestType;
        using type = Integer::value_type;

        SUBCASE("basic")
        {
            for (const auto& [x, y, wanted] : test::signed_int::rem_data<Integer>)
            {
                auto result = x.wrapping_rem(y);

                CHECK_MESSAGE(result == wanted,
                              std::format("{} % {} = {} | wanted {}", x, y, result, wanted));
            }
        }

        SUBCASE("overflow")
        {
            const auto x = Integer::MIN();
            const auto result = x.wrapping_rem(Integer(type(-1)));

            CHECK(result == Integer(type(0)));
        }
    }

    TEST_CASE_TEMPLATE("wrapping_rem_euclid ",
                       TestType,
                       //
                       ztd::i8,
                       ztd::i16,
                       ztd::i32,
                       ztd::i64,
                       ztd::isize)
    {
        using Integer = TestType;
        using type = Integer::value_type;

        SUBCASE("basic")
        {
            for (const auto& [x, y, wanted] : test::signed_int::rem_euclid_data<Integer>)
            {
                auto result = x.wrapping_rem_euclid(y);

                CHECK_MESSAGE(result == wanted,
                              std::format("{} % {} = {} | wanted {}", x, y, result, wanted));
            }
        }

        SUBCASE("overflow")
        {
            const auto x = Integer::MIN();
            const auto result = x.wrapping_rem_euclid(Integer(type(-1)));

            CHECK(result == Integer(type(0)));
        }
    }

    TEST_CASE_TEMPLATE("wrapping_neg ",
                       TestType,
                       //
                       ztd::i8,
                       ztd::i16,
                       ztd::i32,
                       ztd::i64,
                       ztd::isize)
    {
        using Integer = TestType;
        using type = Integer::value_type;

        SUBCASE("zero")
        {
            const auto x = Integer(type(0));
            const auto result = x.wrapping_neg();

            CHECK(result == Integer(type(0)));
        }

        SUBCASE("positive")
        {
            const auto x = Integer(type(10));
            const auto result = x.wrapping_neg();

            CHECK(result == Integer(type(-10)));
        }

        SUBCASE("negative")
        {
            const auto x = Integer(type(-10));
            const auto result = x.wrapping_neg();

            CHECK(result == Integer(type(10)));
        }

        SUBCASE("overflow")
        {
            const auto x = Integer::MIN();
            const auto result = x.wrapping_neg();

            CHECK(result == Integer::MIN());
        }
    }

    TEST_CASE_TEMPLATE("wrapping_pow ",
                       TestType,
                       //
                       ztd::i8,
                       ztd::i16,
                       ztd::i32,
                       ztd::i64,
                       ztd::isize)
    {
        using Integer = TestType;

        SUBCASE("basic")
        {
            for (const auto& [x, e, wanted] : test::signed_int::pow_data<Integer>)
            {
                auto result = x.wrapping_pow(e);

                CHECK_MESSAGE(result == wanted,
                              std::format("{} ^ {} = {} | wanted {}", x, e, result, wanted));
            }
        }
    }

    TEST_CASE_TEMPLATE("wrapping_shl ",
                       TestType,
                       //
                       ztd::i8,
                       ztd::i16,
                       ztd::i32,
                       ztd::i64,
                       ztd::isize)
    {
        using Integer = TestType;

        SUBCASE("basic")
        {
            for (const auto& [x, shift, wanted] : test::signed_int::shl_data<Integer>)
            {
                auto result = x.wrapping_shl(shift);

                CHECK_MESSAGE(result == wanted,
                              std::format("{} << {} = {} | wanted {}", x, shift, result, wanted));
            }
        }
    }

    TEST_CASE_TEMPLATE("wrapping_shr ",
                       TestType,
                       //
                       ztd::i8,
                       ztd::i16,
                       ztd::i32,
                       ztd::i64,
                       ztd::isize)
    {
        using Integer = TestType;

        SUBCASE("basic")
        {
            for (const auto& [x, shift, wanted] : test::signed_int::shr_data<Integer>)
            {
                auto result = x.wrapping_shr(shift);

                CHECK_MESSAGE(result == wanted,
                              std::format("{} >> {} = {} | wanted {}", x, shift, result, wanted));
            }
        }
    }

    TEST_CASE_TEMPLATE("wrapping_divmod ",
                       TestType,
                       //
                       ztd::i8,
                       ztd::i16,
                       ztd::i32,
                       ztd::i64,
                       ztd::isize)
    {
        using Integer = TestType;
        using type = Integer::value_type;

        SUBCASE("basic")
        {
            for (const auto& [dividend, divisor, wanted] : test::signed_int::divmod_data<Integer>)
            {
                const auto result = dividend.wrapping_divmod(divisor);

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

        SUBCASE("overflow")
        {
            const auto x = Integer::MIN();
            const auto [q, r] = x.wrapping_divmod(Integer(type(-1)));

            CHECK(q == Integer::MIN());
            CHECK(r == 0);
        }
    }
}
