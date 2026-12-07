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

TEST_SUITE("unsigned integer<T>")
{
    using namespace ztd::literals::type_literals;

    TEST_CASE_TEMPLATE("checked_add ",
                       TestType,
                       //
                       ztd::u8,
                       ztd::u16,
                       ztd::u32,
                       ztd::u64,
                       ztd::usize)
    {
        using Integer = TestType;
        using type = Integer::value_type;

        SUBCASE("basic")
        {
            for (const auto& [x, y, wanted] : test::unsigned_int::add_data<Integer>)
            {
                auto result = x.checked_add(y);

                CHECK_MESSAGE(result == wanted,
                              std::format("{} + {} = {} | wanted {}", x, y, *result, wanted));
            }
        }

        SUBCASE("self")
        {
            const auto x = Integer(type(10));
            const auto result = x.checked_add(x);

            REQUIRE(result.has_value());
            CHECK(*result == Integer(type(20)));
        }

        SUBCASE("overflow")
        {
            const auto x = Integer::MAX();
            const auto result = x.checked_add(Integer(type(1)));

            REQUIRE(!result.has_value());
            CHECK(result == std::nullopt);
        }
    }

    TEST_CASE_TEMPLATE("checked_add signed overload ",
                       TestType,
                       //
                       ztd::u8,
                       ztd::u16,
                       ztd::u32,
                       ztd::u64,
                       ztd::usize)
    {
        using Integer = TestType;
        using type = Integer::value_type;

        SUBCASE("basic")
        {
            for (const auto& [x, y, wanted] :
                 test::unsigned_int::add_signed_data<Integer,
                                                     decltype(Integer(type(1)).cast_signed())>)
            {
                auto result = x.checked_add_signed(y);

                REQUIRE(result.has_value());
                CHECK_MESSAGE(result == wanted,
                              std::format("{} + {} = {} | wanted {}", x, y, *result, wanted));
            }
        }

        SUBCASE("self")
        {
            const auto x = Integer(type(10));
            const auto result = x.checked_add_signed(x.cast_signed());

            REQUIRE(result.has_value());
            CHECK(*result == Integer(type(20)));
        }

        SUBCASE("overflow")
        {
            const auto x = Integer::MAX();
            const auto result = x.checked_add_signed(Integer(type(1)).cast_signed());

            REQUIRE(!result.has_value());
            CHECK(result == std::nullopt);
        }
    }

    TEST_CASE_TEMPLATE("checked_sub ",
                       TestType,
                       //
                       ztd::u8,
                       ztd::u16,
                       ztd::u32,
                       ztd::u64,
                       ztd::usize)
    {
        using Integer = TestType;
        using type = Integer::value_type;

        SUBCASE("basic")
        {
            for (const auto& [x, y, wanted] : test::unsigned_int::sub_data<Integer>)
            {
                auto result = x.checked_sub(y);

                REQUIRE(result.has_value());
                CHECK_MESSAGE(result == wanted,
                              std::format("{} - {} = {} | wanted {}", x, y, *result, wanted));
            }
        }

        SUBCASE("self")
        {
            const auto x = Integer(type(100));
            const auto result = x.checked_sub(x);

            REQUIRE(result.has_value());
            CHECK(*result == Integer(type(0)));
        }

        SUBCASE("underflow")
        {
            const auto x = Integer::MIN();
            const auto result = x.checked_sub(Integer(type(1)));

            REQUIRE(!result.has_value());
            CHECK(result == std::nullopt);
        }
    }

    TEST_CASE_TEMPLATE("checked_sub signed overload ",
                       TestType,
                       //
                       ztd::u8,
                       ztd::u16,
                       ztd::u32,
                       ztd::u64,
                       ztd::usize)
    {
        using Integer = TestType;
        using type = Integer::value_type;

        SUBCASE("basic")
        {
            for (const auto& [x, y, wanted] :
                 test::unsigned_int::sub_signed_data<Integer,
                                                     decltype(Integer(type(1)).cast_signed())>)
            {
                auto result = x.checked_sub_signed(y);

                REQUIRE(result.has_value());
                CHECK_MESSAGE(result == wanted,
                              std::format("{} + {} = {} | wanted {}", x, y, *result, wanted));
            }
        }

        SUBCASE("self")
        {
            const auto x = Integer(type(100));
            const auto result = x.checked_sub_signed(x.cast_signed());

            REQUIRE(result.has_value());
            CHECK(*result == Integer(type(0)));
        }

        SUBCASE("underflow")
        {
            const auto x = Integer::MIN();
            const auto result = x.checked_sub_signed(Integer(type(1)).cast_signed());

            REQUIRE(!result.has_value());
            CHECK(result == std::nullopt);
        }
    }

    TEST_CASE_TEMPLATE("checked_mul ",
                       TestType,
                       //
                       ztd::u8,
                       ztd::u16,
                       ztd::u32,
                       ztd::u64,
                       ztd::usize)
    {
        using Integer = TestType;
        using type = Integer::value_type;

        SUBCASE("basic")
        {
            for (const auto& [x, y, wanted] : test::unsigned_int::mul_data<Integer>)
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
            const auto result = x.checked_mul(x);

            REQUIRE(result.has_value());
            CHECK(*result == Integer(type(25)));
        }

        SUBCASE("overflow")
        {
            CHECK(Integer::MAX().checked_mul(Integer::MAX()) == std::nullopt);
        }
    }

    TEST_CASE_TEMPLATE("checked_div ",
                       TestType,
                       //
                       ztd::u8,
                       ztd::u16,
                       ztd::u32,
                       ztd::u64,
                       ztd::usize)
    {
        using Integer = TestType;
        using type = Integer::value_type;

        SUBCASE("basic")
        {
            for (const auto& [dividend, divisor, wanted] : test::unsigned_int::div_data<Integer>)
            {
                auto result = dividend.checked_div(divisor);

                CHECK_MESSAGE(
                    result == wanted,
                    std::format("{} / {} = {} | wanted {}", dividend, divisor, *result, wanted));
            }
        }

        SUBCASE("division by zero")
        {
            const auto x = Integer(type(1));
            const auto result = x.checked_div(Integer(type(0)));

            REQUIRE(!result.has_value());
            CHECK(result == std::nullopt);
        }
    }

    TEST_CASE_TEMPLATE("checked_div_down ",
                       TestType,
                       //
                       ztd::u8,
                       ztd::u16,
                       ztd::u32,
                       ztd::u64,
                       ztd::usize)
    {
        using Integer = TestType;
        using type = Integer::value_type;

        SUBCASE("basic")
        {
            for (const auto& [dividend, divisor, wanted] : test::unsigned_int::div_data<Integer>)
            {
                auto result = dividend.checked_div_down(divisor);

                CHECK_MESSAGE(
                    result == wanted,
                    std::format("{} / {} = {} | wanted {}", dividend, divisor, *result, wanted));
            }
        }

        SUBCASE("division by zero")
        {
            const auto x = Integer(type(1));
            const auto result = x.checked_div_down(Integer(type(0)));

            REQUIRE(!result.has_value());
            CHECK(result == std::nullopt);
        }
    }

    TEST_CASE_TEMPLATE("checked_div_up ",
                       TestType,
                       //
                       ztd::u8,
                       ztd::u16,
                       ztd::u32,
                       ztd::u64,
                       ztd::usize)
    {
        using Integer = TestType;
        using type = Integer::value_type;

        SUBCASE("basic")
        {
            for (const auto& [dividend, divisor, wanted] : test::unsigned_int::div_up_data<Integer>)
            {
                auto result = dividend.checked_div_up(divisor);

                CHECK_MESSAGE(
                    result == wanted,
                    std::format("{} / {} = {} | wanted {}", dividend, divisor, *result, wanted));
            }
        }

        SUBCASE("division by zero")
        {
            const auto x = Integer(type(1));
            const auto result = x.checked_div_up(Integer(type(0)));

            REQUIRE(!result.has_value());
            CHECK(result == std::nullopt);
        }
    }

    TEST_CASE_TEMPLATE("checked_div_floor ",
                       TestType,
                       //
                       ztd::u8,
                       ztd::u16,
                       ztd::u32,
                       ztd::u64,
                       ztd::usize)
    {
        using Integer = TestType;
        using type = Integer::value_type;

        SUBCASE("example")
        {
            auto x = Integer(type(8));
            auto y = Integer(type(3));

            CHECK(x.checked_div_floor(y) == 2);
        }

        SUBCASE("basic")
        {
            for (const auto& [dividend, divisor, wanted] :
                 test::unsigned_int::div_floor_data<Integer>)
            {
                auto result = dividend.checked_div_floor(divisor);

                CHECK_MESSAGE(
                    result == wanted,
                    std::format("{} / {} = {} | wanted {}", dividend, divisor, *result, wanted));
            }
        }

        SUBCASE("division by zero")
        {
            const auto x = Integer(type(1));
            const auto result = x.checked_div_floor(Integer(type(0)));

            REQUIRE(!result.has_value());
            CHECK(result == std::nullopt);
        }
    }

    TEST_CASE_TEMPLATE("checked_div_ceil ",
                       TestType,
                       //
                       ztd::u8,
                       ztd::u16,
                       ztd::u32,
                       ztd::u64,
                       ztd::usize)
    {
        using Integer = TestType;
        using type = Integer::value_type;

        SUBCASE("example")
        {
            auto x = Integer(type(8));
            auto y = Integer(type(3));

            CHECK(x.checked_div_ceil(y) == 3);
        }

        SUBCASE("basic")
        {
            for (const auto& [dividend, divisor, wanted] :
                 test::unsigned_int::div_ceil_data<Integer>)
            {
                auto result = dividend.checked_div_ceil(divisor);

                CHECK_MESSAGE(
                    result == wanted,
                    std::format("{} / {} = {} | wanted {}", dividend, divisor, *result, wanted));
            }
        }

        SUBCASE("division by zero")
        {
            const auto x = Integer(type(1));
            const auto result = x.checked_div_ceil(Integer(type(0)));

            REQUIRE(!result.has_value());
            CHECK(result == std::nullopt);
        }
    }

    TEST_CASE_TEMPLATE("checked_div_euclid ",
                       TestType,
                       //
                       ztd::u8,
                       ztd::u16,
                       ztd::u32,
                       ztd::u64,
                       ztd::usize)
    {
        using Integer = TestType;
        using type = Integer::value_type;

        SUBCASE("example")
        {
            auto x = Integer(type(7));
            auto y = Integer(type(4));

            CHECK(x.checked_div_euclid(y) == 1); // 7 >= 4 * 1
        }

        SUBCASE("basic")
        {
            for (const auto& [dividend, divisor, wanted] :
                 test::unsigned_int::div_euclid_data<Integer>)
            {
                auto result = dividend.checked_div_euclid(divisor);

                CHECK_MESSAGE(
                    result == wanted,
                    std::format("{} / {} = {} | wanted {}", dividend, divisor, *result, wanted));
            }
        }

        SUBCASE("division by zero")
        {
            const auto x = Integer(type(1));
            const auto result = x.checked_div_euclid(Integer(type(0)));

            REQUIRE(!result.has_value());
            CHECK(result == std::nullopt);
        }
    }

    TEST_CASE_TEMPLATE("checked_rem ",
                       TestType,
                       //
                       ztd::u8,
                       ztd::u16,
                       ztd::u32,
                       ztd::u64,
                       ztd::usize)
    {
        using Integer = TestType;
        using type = Integer::value_type;

        SUBCASE("basic")
        {
            for (const auto& [x, y, wanted] : test::unsigned_int::rem_data<Integer>)
            {
                auto result = x.checked_rem(y);

                CHECK_MESSAGE(result == wanted,
                              std::format("{} % {} = {} | wanted {}", x, y, *result, wanted));
            }
        }

        SUBCASE("division by zero")
        {
            const auto x = Integer(type(5));
            const auto result = x.checked_rem(Integer(type(0)));

            REQUIRE(!result.has_value());
            CHECK(result == std::nullopt);
        }
    }

    TEST_CASE_TEMPLATE("checked_rem_euclid ",
                       TestType,
                       //
                       ztd::u8,
                       ztd::u16,
                       ztd::u32,
                       ztd::u64,
                       ztd::usize)
    {
        using Integer = TestType;
        using type = Integer::value_type;

        SUBCASE("basic")
        {
            for (const auto& [x, y, wanted] : test::unsigned_int::rem_euclid_data<Integer>)
            {
                auto result = x.checked_rem(y);

                CHECK_MESSAGE(result == wanted,
                              std::format("{} % {} = {} | wanted {}", x, y, *result, wanted));
            }
        }

        SUBCASE("division by zero")
        {
            const auto x = Integer(type(5));
            const auto result = x.checked_rem_euclid(Integer(type(0)));

            REQUIRE(!result.has_value());
            CHECK(result == std::nullopt);
        }
    }

    TEST_CASE_TEMPLATE("checked_neg ",
                       TestType,
                       //
                       ztd::u8,
                       ztd::u16,
                       ztd::u32,
                       ztd::u64,
                       ztd::usize)
    {
        using Integer = TestType;
        using type = Integer::value_type;

        SUBCASE("zero")
        {
            const auto x = Integer(type(0));
            const auto result = x.checked_neg();

            REQUIRE(result.has_value());
            CHECK(result == Integer(type(0)));
        }

        SUBCASE("overflow")
        {
            Integer x;

            SUBCASE("basic")
            {
                x = Integer(type(1));
            }

            SUBCASE("max")
            {
                x = Integer::MAX();
            }

            const auto result = x.checked_neg();

            REQUIRE(!result.has_value());
            CHECK(result == std::nullopt);
        }
    }

    TEST_CASE_TEMPLATE("checked_pow ",
                       TestType,
                       //
                       ztd::u8,
                       ztd::u16,
                       ztd::u32,
                       ztd::u64,
                       ztd::usize)
    {
        using Integer = TestType;
        using type = Integer::value_type;

        SUBCASE("basic")
        {
            for (const auto& [x, e, wanted] : test::unsigned_int::pow_data<Integer>)
            {
                auto result = x.checked_pow(e);

                REQUIRE(result.has_value());
                CHECK_MESSAGE(result == wanted,
                              std::format("{} ^ {} = {} | wanted {}", x, e, *result, wanted));
            }
        }

        SUBCASE("overflow")
        {
            auto x = Integer(type(2));
            CHECK(x.checked_pow(100_u32) == std::nullopt);
        }
    }

    TEST_CASE_TEMPLATE("checked_shl ",
                       TestType,
                       //
                       ztd::u8,
                       ztd::u16,
                       ztd::u32,
                       ztd::u64,
                       ztd::usize)
    {
        using Integer = TestType;
        using type = Integer::value_type;

        SUBCASE("basic")
        {
            for (const auto& [x, shift, wanted] : test::unsigned_int::shl_data<Integer>)
            {
                auto result = x.checked_shl(shift);

                REQUIRE(result.has_value());
                CHECK_MESSAGE(result == wanted,
                              std::format("{} << {} = {} | wanted {}", x, shift, *result, wanted));
            }
        }

        SUBCASE("overflow")
        {
            auto x = Integer(type(2));
            CHECK(x.checked_shl(129_u32) == std::nullopt);
        }
    }

    TEST_CASE_TEMPLATE("checked_shr ",
                       TestType,
                       //
                       ztd::u8,
                       ztd::u16,
                       ztd::u32,
                       ztd::u64,
                       ztd::usize)
    {
        using Integer = TestType;
        using type = Integer::value_type;

        SUBCASE("basic")
        {
            for (const auto& [x, shift, wanted] : test::unsigned_int::shr_data<Integer>)
            {
                auto result = x.checked_shr(shift);

                REQUIRE(result.has_value());
                CHECK_MESSAGE(result == wanted,
                              std::format("{} >> {} = {} | wanted {}", x, shift, *result, wanted));
            }
        }

        SUBCASE("overflow")
        {
            auto x = Integer(type(2));
            CHECK(x.checked_shr(129_u32) == std::nullopt);
        }
    }

    TEST_CASE_TEMPLATE("checked_divmod ",
                       TestType,
                       //
                       ztd::u8,
                       ztd::u16,
                       ztd::u32,
                       ztd::u64,
                       ztd::usize)
    {
        using Integer = TestType;
        using type = Integer::value_type;

        SUBCASE("basic")
        {
            for (const auto& [dividend, divisor, wanted] : test::signed_int::divmod_data<Integer>)
            {
                const auto result = dividend.checked_divmod(divisor);
                REQUIRE(result.has_value());

                const auto& [q_result, r_result] = *result;
                const auto& [q_wanted, r_wanted] = wanted;

                CHECK_MESSAGE(*result == wanted,
                              std::format("{}.divmod({}) = [{}, {}] | wanted [{}, {}]",
                                          dividend,
                                          divisor,
                                          q_result,
                                          r_result,
                                          q_wanted,
                                          r_wanted));
            }
        }

        SUBCASE("division by zero")
        {
            const auto x = Integer(type(1));
            const auto result = x.checked_divmod(Integer(type(0)));

            CHECK_FALSE(result.has_value());
        }
    }
}
