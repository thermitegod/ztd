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

#pragma once

#include <algorithm>
#include <bit>
#include <compare>
#include <concepts>
#include <expected>
#include <format>
#include <functional>
#include <limits>
#include <numeric>
#include <optional>
#include <ranges>
#include <string_view>
#include <system_error>
#include <type_traits>
#include <utility>

#include <cstddef>

#include "../concepts.hxx"
#include "../from_string.hxx"
#include "../random.hxx"
#include "integer_type.hxx"
#include "panic.hxx"
#include "results.hxx"

#if defined(MIN)
#undef MIN
#endif

#if defined(MAX)
#undef MAX
#endif

namespace ztd
{
template<integer_tag Tag> class integer final
{
    static constexpr bool is_strict_math = std::same_as<detail::default_math, detail::math_strict>;

  public:
    using tag = Tag;
    using value_type = tag::value_type;

    using difference_type = std::ptrdiff_t;

    using signed_t = integer<typename tag::signed_tag>;
    using unsigned_t = integer<typename tag::unsigned_tag>;

    template<integer_tag T> friend class integer;

    constexpr integer() noexcept = default;

    template<typename T>
    constexpr integer(const T) noexcept
        requires(is_character<T>)
    = delete ("help: cannot construct an integer from a char");

    template<typename T>
    constexpr integer(const T) noexcept
        requires(is_boolean<T>)
    = delete ("help: cannot construct an integer from a bool");

    template<is_builtin_integer T> constexpr integer(const T rhs) noexcept : value_(convert(rhs)) {}

    /**
     * @brief create
     * @return an integer, side effects determined by default math mode.
     */
    template<is_builtin_integer T>
    [[nodiscard]] static constexpr integer
    create(const T rhs) noexcept
    {
        return integer(rhs);
    }

    /**
     * @brief checked_create - Create an integer with bounds checking. If the integral
     * value will not fit in this type return std::nullopt.
     * @param[in] v Integral to create from
     * @return The integer, std::nullopt
     */
    template<is_builtin_integer T>
    [[nodiscard]] static constexpr std::optional<integer>
    checked_create(const T v) noexcept
    {
        return to_checked(overflowing_create(v));
    }

    /**
     * @brief strict_create - Create an integer with bounds checking. If the integral
     * value will not fit in this type then panic.
     * @param[in] v Integral to create from
     * @return The integer
     */
    template<is_builtin_integer T>
    [[nodiscard]] static constexpr integer
    strict_create(const T v) noexcept
    {
        return to_strict(overflowing_create(v), detail::panic_type::convert);
    }

    /**
     * @brief overflowing_create
     * @return the truncated value, and whether v did not fit in this type.
     */
    template<is_builtin_integer T>
    [[nodiscard]] static constexpr overflow_result<integer>
    overflowing_create(const T v) noexcept
    {
        return {integer(static_cast<value_type>(v)), !std::in_range<value_type>(v)};
    }

    /**
     * @brief wrapping_create
     * @return v truncated to this type.
     */
    template<is_builtin_integer T>
    [[nodiscard]] static constexpr integer
    wrapping_create(const T v) noexcept
    {
        return to_wrapping(overflowing_create(v));
    }

    /**
     * @brief unchecked_create - Create an integer without bounds checking it first.
     * UB if v does not fit in this type.
     * @param[in] v Integral to create from
     * @return The integer
     */
    template<is_builtin_integer T>
    [[nodiscard]] static constexpr integer
    unchecked_create(const T v) noexcept
    {
        return to_unchecked(overflowing_create(v));
    }

    /**
     * @brief saturating_create - Create an integer, saturating the value if it
     * will not fit in this type.
     * @param[in] v Integral to create from
     * @return The integer
     */
    template<is_builtin_integer T>
    [[nodiscard]] static constexpr integer
    saturating_create(const T v) noexcept
    {
        return unchecked_create(std::saturating_cast<value_type>(v));
    }

    /**
     * @brief random - get a random value between type MIN, MAX
     */
    [[nodiscard]] static integer
    random() noexcept
    {
        return unchecked_create(ztd::random<value_type>());
    }

    /**
     * @brief random - get a random value between (min, max)
     * @param[in] min min random value
     * @param[in] max max random value
     */
    [[nodiscard]] static integer
    random(const integer min, const integer max) noexcept
    {
        return unchecked_create(ztd::random<value_type>(min.value_, max.value_));
    }

    /**
     * @brief from_string_radix - parse an integer in the given radix.
     * Accepts an optional leading '+' and '-', no whitespace or trailing characters.
     *
     * @param[in] str The string to extract a numeric value from
     * @param[in] radix radix (2..36), will panic if radix is outside of range.
     */
    [[nodiscard]] static constexpr std::expected<integer, std::error_code>
    from_string_radix(std::string_view str, const integer<detail::u32> radix) noexcept
    {
        auto e = ztd::from_string_radix<value_type>(str, radix.value_);
        if (!e)
        {
            return std::unexpected(e.error());
        }
        return unchecked_create(*e);
    }

    /**
     * @brief from_string - Extract a base 10 integer from a string,
     * the string must only be a numeric and can not be a mix of letters,
     * numbers, or control characters.
     * @param[in] str The string to extract a numeric value from
     * @return The numeric value from str, or an std::error_code
     */
    [[nodiscard]] static constexpr std::expected<integer, std::error_code>
    from_string(const std::string_view str) noexcept
    {
        return from_string_radix(str, 10);
    }

    // conversions operators

    explicit operator bool() const = delete ("help: use either '!= 0' or '== 0'");

    template<typename T>
        requires(std::is_arithmetic_v<T>)
    explicit constexpr operator T() const = delete ("help: implicit conversion is not supported");

    // assignment operators

    template<typename T>
    constexpr integer& operator=(const T)
        requires(is_character<T>)
    = delete ("help: cannot assign a char to an integer");

    template<typename T>
    constexpr integer& operator=(const T)
        requires(is_boolean<T>)
    = delete ("help: cannot assign a bool to an integer");

    template<typename T>
    constexpr integer&
    operator=(const T rhs) noexcept
        requires(is_builtin_integer<T>)
    {
        value_ = convert(rhs);
        return *this;
    }

    // unary operators

    constexpr integer operator+() const noexcept
        requires(tag::is_unsigned)
    = delete ("help: cannot use a unary plus on an unsigned integer");

    constexpr integer
    operator+() const noexcept
        requires(tag::is_signed)
    {
        return *this;
    }

    constexpr integer operator-() const noexcept
        requires(tag::is_unsigned)
    = delete ("help: cannot use a unary minus on an unsigned integer");

    constexpr integer
    operator-() const noexcept
        requires(tag::is_signed)
    {
        return neg();
    }

    // increment/decrement operators

    constexpr integer&
    operator++() noexcept
    {
        return *this = add(unchecked_create(1));
    }

    constexpr integer
    operator++(int) noexcept
    {
        const integer old = *this;
        ++*this;
        return old;
    }

    constexpr integer&
    operator--() noexcept
    {
        return *this = sub(unchecked_create(1));
    }

    constexpr integer
    operator--(int) noexcept
    {
        const integer old = *this;
        --*this;
        return old;
    }

    // arithmetic operators

    [[nodiscard]] friend constexpr integer
    operator+(const integer lhs, const integer rhs) noexcept
    {
        return lhs.add(rhs);
    }

    [[nodiscard]] friend constexpr integer
    operator-(const integer lhs, const integer rhs) noexcept
    {
        return lhs.sub(rhs);
    }

    [[nodiscard]] friend constexpr integer
    operator*(const integer lhs, const integer rhs) noexcept
    {
        return lhs.mul(rhs);
    }

    [[nodiscard]] friend constexpr integer
    operator/(const integer lhs, const integer rhs) noexcept
    {
        return lhs.div(rhs);
    }

    [[nodiscard]] friend constexpr integer
    operator%(const integer lhs, const integer rhs) noexcept
    {
        return lhs.rem(rhs);
    }

    // assignment operators

    constexpr integer&
    operator+=(const integer rhs) noexcept
    {
        return *this = add(rhs);
    }

    constexpr integer&
    operator-=(const integer rhs) noexcept
    {
        return *this = sub(rhs);
    }

    constexpr integer&
    operator*=(const integer rhs) noexcept
    {
        return *this = mul(rhs);
    }

    constexpr integer&
    operator/=(const integer rhs) noexcept
    {
        return *this = div(rhs);
    }

    constexpr integer&
    operator%=(const integer rhs) noexcept
    {
        return *this = rem(rhs);
    }

    // bit operators

    // bit AND

    [[nodiscard]] friend constexpr integer
    operator&(const integer lhs, const integer rhs) noexcept
    {
        return unchecked_create(lhs.value_ & rhs.value_);
    }

    constexpr integer&
    operator&=(const integer rhs) noexcept
    {
        value_ &= rhs.value_;
        return *this;
    }

    // bit OR

    [[nodiscard]] friend constexpr integer
    operator|(const integer lhs, const integer rhs) noexcept
    {
        return unchecked_create(lhs.value_ | rhs.value_);
    }

    constexpr integer&
    operator|=(const integer rhs) noexcept
    {
        value_ |= rhs.value_;
        return *this;
    }

    // bit XOR

    [[nodiscard]] friend constexpr integer
    operator^(const integer lhs, const integer rhs) noexcept
    {
        return unchecked_create(lhs.value_ ^ rhs.value_);
    }

    constexpr integer&
    operator^=(const integer rhs) noexcept
    {
        value_ ^= rhs.value_;
        return *this;
    }

    // bit NOT

    [[nodiscard]] constexpr integer
    operator~() const noexcept
    {
        return wrapping_create(~value_);
    }

    // bit shift left

    template<is_builtin_integer T>
    [[nodiscard]] constexpr integer
    operator<<(const T rhs) const noexcept
    {
        return shl(shift_amount(rhs, detail::panic_type::shl));
    }

    template<integer_tag T>
    [[nodiscard]] constexpr integer
    operator<<(const integer<T> rhs) const noexcept
    {
        return shl(shift_amount(rhs.value_, detail::panic_type::shl));
    }

    template<is_builtin_integer T>
    constexpr integer&
    operator<<=(const T rhs) noexcept
    {
        return *this = shl(shift_amount(rhs, detail::panic_type::shl));
    }

    template<integer_tag T>
    constexpr integer&
    operator<<=(const integer<T> rhs) noexcept
    {
        return *this = shl(shift_amount(rhs.value_, detail::panic_type::shl));
    }

    // bit shift right

    template<is_builtin_integer T>
    [[nodiscard]] constexpr integer
    operator>>(const T rhs) const noexcept
    {
        return shr(shift_amount(rhs, detail::panic_type::shr));
    }
    template<integer_tag T>
    [[nodiscard]] constexpr integer
    operator>>(const integer<T> rhs) const noexcept
    {
        return shr(shift_amount(rhs.value_, detail::panic_type::shr));
    }

    template<is_builtin_integer T>
    constexpr integer&
    operator>>=(const T rhs) noexcept
    {
        return *this = shr(shift_amount(rhs, detail::panic_type::shr));
    }
    template<integer_tag T>
    constexpr integer&
    operator>>=(const integer<T> rhs) noexcept
    {
        return *this = shr(shift_amount(rhs.value_, detail::panic_type::shr));
    }

    // comparison operators

    template<integer_tag R>
    [[nodiscard]] friend constexpr bool
    operator==(const integer lhs, const integer<R> rhs) noexcept
    {
        return std::cmp_equal(lhs.value_, rhs.value_);
    }

    template<integer_tag R>
    [[nodiscard]] friend constexpr std::strong_ordering
    operator<=>(const integer lhs, const integer<R> rhs) noexcept
    {
        if (std::cmp_less(lhs.value_, rhs.value_))
        {
            return std::strong_ordering::less;
        }
        if (std::cmp_greater(lhs.value_, rhs.value_))
        {
            return std::strong_ordering::greater;
        }
        return std::strong_ordering::equal;
    }

    template<is_builtin_integer T>
    [[nodiscard]] friend constexpr bool
    operator==(const integer lhs, const T rhs) noexcept
    {
        return std::cmp_equal(lhs.value_, rhs);
    }

    template<is_builtin_integer T>
    [[nodiscard]] friend constexpr std::strong_ordering
    operator<=>(const integer lhs, const T rhs) noexcept
        requires(is_builtin_integer<T>)
    {
        if (std::cmp_less(lhs.value_, rhs))
        {
            return std::strong_ordering::less;
        }
        if (std::cmp_greater(lhs.value_, rhs))
        {
            return std::strong_ordering::greater;
        }
        return std::strong_ordering::equal;
    }

    // functions

    /**
     * @brief abs - absolute value
     * @return self.abs(), side effects determined by default math mode.
     */
    [[nodiscard]] constexpr integer
    abs() const noexcept
        requires(tag::is_signed)
    {
        return to_mode(overflowing_abs(), detail::panic_type::neg);
    }

    /**
     * @brief add - integer addition
     * @return self + rhs, side effects determined by default math mode.
     */
    [[nodiscard]] constexpr integer
    add(const integer rhs) const noexcept
    {
        return to_mode(overflowing_add(rhs), detail::panic_type::add);
    }

    /**
     * @brief add_signed - integer addition
     * @return self + rhs, side effects determined by default math mode.
     */
    [[nodiscard]] constexpr integer
    add_signed(const signed_t rhs) const noexcept
        requires(tag::is_unsigned)
    {
        return to_mode(overflowing_add_signed(rhs), detail::panic_type::add);
    }

    /**
     * @brief add_unsigned - integer addition
     * @return self + rhs, side effects determined by default math mode.
     */
    [[nodiscard]] constexpr integer
    add_unsigned(const unsigned_t rhs) const noexcept
        requires(tag::is_signed)
    {
        return to_mode(overflowing_add_unsigned(rhs), detail::panic_type::add);
    }

    /**
     * @brief sub - integer subtraction
     * @return self - rhs, side effects determined by default math mode.
     */
    [[nodiscard]] constexpr integer
    sub(const integer rhs) const noexcept
    {
        return to_mode(overflowing_sub(rhs), detail::panic_type::sub);
    }

    /**
     * @brief sub_signed - integer subtraction
     * @return self - rhs, side effects determined by default math mode.
     */
    [[nodiscard]] constexpr integer
    sub_signed(const signed_t rhs) const noexcept
        requires(tag::is_unsigned)
    {
        return to_mode(overflowing_sub_signed(rhs), detail::panic_type::sub);
    }

    /**
     * @brief sub_unsigned - integer subtraction
     * @return self - rhs, side effects determined by default math mode.
     */
    [[nodiscard]] constexpr integer
    sub_unsigned(const unsigned_t rhs) const noexcept
        requires(tag::is_signed)
    {
        return to_mode(overflowing_sub_unsigned(rhs), detail::panic_type::sub);
    }

    /**
     * @brief mul - integer multiplication
     * @return self * rhs, side effects determined by default math mode.
     */
    [[nodiscard]] constexpr integer
    mul(const integer rhs) const noexcept
    {
        return to_mode(overflowing_mul(rhs), detail::panic_type::mul);
    }

    /**
     * @brief div - integer division
     * @return self / rhs, side effects determined by default math mode.
     */
    [[nodiscard]] constexpr integer
    div(const integer rhs) const noexcept
    {
        return to_mode(overflowing_div(rhs), detail::panic_type::div);
    }

    /**
     * @brief div_down - integer division
     * NOTE - this has the same behaviour as div(), use when you want to explicitly
     * set the rounding mode.
     * @return self / rhs, rounded towards zero. side effects determined by default math mode.
     */
    [[nodiscard]] constexpr integer
    div_down(const integer rhs) const noexcept
    {
        return to_mode(overflowing_div_down(rhs), detail::panic_type::div);
    }

    /**
     * @brief div_up - integer division
     * @return self / rhs, rounded away from zero. side effects determined by default math mode.
     */
    [[nodiscard]] constexpr integer
    div_up(const integer rhs) const noexcept
    {
        return to_mode(overflowing_div_up(rhs), detail::panic_type::div);
    }

    /**
     * @brief div_floor - integer division
     * @return self / rhs, rounded towards negative infinity. side effects determined by default math mode.
     */
    [[nodiscard]] constexpr integer
    div_floor(const integer rhs) const noexcept
    {
        return to_mode(overflowing_div_floor(rhs), detail::panic_type::div);
    }

    /**
     * @brief div_ceil - integer division
     * @return self / rhs, rounded towards positive infinity. side effects determined by default math mode.
     */
    [[nodiscard]] constexpr integer
    div_ceil(const integer rhs) const noexcept
    {
        return to_mode(overflowing_div_ceil(rhs), detail::panic_type::div);
    }

    /**
     * @brief div_euclid - euclidean division
     * @return self / rhs, euclidean: rounds toward negative infinity
     * when rhs > 0 and toward positive infinity when rhs < 0.
     * side effects determined by default math mode.
     */
    [[nodiscard]] constexpr integer
    div_euclid(const integer rhs) const noexcept
    {
        return to_mode(overflowing_div_euclid(rhs), detail::panic_type::div);
    }

    /**
     * @brief div_exact - integer division without remainder
     * @return self / rhs, or std::nullopt if self % rhs != 0.
     * Will panic if rhs is zero or the division overflows.
     */
    [[nodiscard]] constexpr std::optional<integer>
    div_exact(const integer rhs) const noexcept
    {
        const auto q = strict_div(rhs);
        if (overflowing_rem(rhs).value != 0)
        {
            return std::nullopt;
        }
        return q;
    }

    /**
     * @brief checked_div_exact - Checked integer division without remainder
     * @return self / rhs, or std::nullopt if rhs is zero, the division
     * overflows, or self % rhs != 0.
     */
    [[nodiscard]] constexpr std::optional<integer>
    checked_div_exact(const integer rhs) const noexcept
    {
        const auto q = checked_div(rhs);
        if (!q || overflowing_rem(rhs).value != 0)
        {
            return std::nullopt;
        }
        return q;
    }

    /**
     * @brief rem - integer remainder
     * @return self % rhs, side effects determined by default math mode.
     */
    [[nodiscard]] constexpr integer
    rem(const integer rhs) const noexcept
    {
        return to_mode(overflowing_rem(rhs), detail::panic_type::rem);
    }

    /**
     * @brief rem_euclid - euclidean remainder
     * @return self % rhs, side effects determined by default math mode.
     */
    [[nodiscard]] constexpr integer
    rem_euclid(const integer rhs) const noexcept
    {
        return to_mode(overflowing_rem_euclid(rhs), detail::panic_type::rem);
    }

    /**
     * @brief neg - integer negation
     * @return -self, side effects determined by default math mode.
     */
    [[nodiscard]] constexpr integer
    neg() const noexcept
    {
        return to_mode(overflowing_neg(), detail::panic_type::neg);
    }

    /**
     * @brief pow - integer exponentiation.
     * @return self.pow(exp), side effects determined by default math mode.
     */
    [[nodiscard]] constexpr integer
    pow(const integer<detail::u32> exp) const noexcept
    {
        return to_mode(overflowing_pow(exp), detail::panic_type::mul);
    }

    /**
     * @brief shl - integer shift left.
     * @return self << rhs, side effects determined by default math mode.
     */
    [[nodiscard]] constexpr integer
    shl(const integer<detail::u32> rhs) const noexcept
    {
        return to_mode(overflowing_shl(rhs), detail::panic_type::shl);
    }

    /**
     * @brief shr - integer shift right.
     * @return self >> rhs, side effects determined by default math mode.
     */
    [[nodiscard]] constexpr integer
    shr(const integer<detail::u32> rhs) const noexcept
    {
        return to_mode(overflowing_shr(rhs), detail::panic_type::shr);
    }

    /**
     * @brief shl_exact
     * @return self << rhs, or std::nullopt if the shift is not reversible.
     */
    [[nodiscard]] constexpr std::optional<integer>
    shl_exact(const integer<detail::u32> rhs) const noexcept
    {
        if (rhs >= BITS())
        {
            return std::nullopt;
        }
        if constexpr (tag::is_signed)
        {
            if (rhs >= leading_zeros() && rhs >= leading_ones())
            {
                return std::nullopt;
            }
        }
        else
        {
            if (rhs > leading_zeros())
            {
                return std::nullopt;
            }
        }
        return wrapping_shl(rhs);
    }

    /**
     * @brief shr_exact
     * @return self >> rhs, or std::nullopt if any one bits would be lost
     * or rhs >= BITS.
     */
    [[nodiscard]] constexpr std::optional<integer>
    shr_exact(const integer<detail::u32> rhs) const noexcept
    {
        if (rhs >= BITS() || rhs > trailing_zeros())
        {
            return std::nullopt;
        }
        return wrapping_shr(rhs);
    }

    /**
     * @brief unbounded_shl
     * @return self << rhs, without bounding the value of rhs. If rhs is larger
     * or equal to the number of bits in self, the entire value is shifted out,
     * and 0 is returned.
     */
    [[nodiscard]] constexpr integer
    unbounded_shl(const integer<detail::u32> rhs) const noexcept
    {
        if (rhs >= BITS())
        {
            return unchecked_create(0);
        }
        return wrapping_shl(rhs);
    }

    /**
     * @brief unbounded_shr
     * @return Computes self >> rhs, without bounding the value of rhs. If rhs
     * is larger or equal to the number of bits in self, the entire value is
     * shifted out, which yields 0 for a positive number, and -1 for a negative number.
     */
    [[nodiscard]] constexpr integer
    unbounded_shr(const integer<detail::u32> rhs) const noexcept
    {
        if (rhs >= BITS())
        {
            if constexpr (tag::is_signed)
            {
                if (value_ < 0)
                {
                    return unchecked_create(-1);
                }
            }
            return unchecked_create(0);
        }
        return wrapping_shr(rhs);
    }

    /**
     * @brief checked_abs - Checked absolute value
     * @return self.abs(), or std::nullopt if a overflow, underflow, or other error occured.
     */
    [[nodiscard]] constexpr std::optional<integer>
    checked_abs() const noexcept
        requires(tag::is_signed)
    {
        return to_checked(overflowing_abs());
    }

    /**
     * @brief checked_add - Checked integer addition
     * @return self + rhs, or std::nullopt if a overflow, underflow, or other error occured.
     */
    [[nodiscard]] constexpr std::optional<integer>
    checked_add(const integer rhs) const noexcept
    {
        return to_checked(overflowing_add(rhs));
    }

    /**
     * @brief checked_add_signed - Checked integer addition
     * @return self + rhs, or std::nullopt if a overflow, underflow, or other error occured.
     */
    [[nodiscard]] constexpr std::optional<integer>
    checked_add_signed(const signed_t rhs) const noexcept
        requires(tag::is_unsigned)
    {
        return to_checked(overflowing_add_signed(rhs));
    }

    /**
     * @brief checked_add_unsigned - Checked integer addition
     * @return self + rhs, or std::nullopt if a overflow, underflow, or other error occured.
     */
    [[nodiscard]] constexpr std::optional<integer>
    checked_add_unsigned(const unsigned_t rhs) const noexcept
        requires(tag::is_signed)
    {
        return to_checked(overflowing_add_unsigned(rhs));
    }

    /**
     * @brief checked_sub - Checked integer subtraction
     * @return self - rhs, or std::nullopt if a overflow, underflow, or other error occured.
     */
    [[nodiscard]] constexpr std::optional<integer>
    checked_sub(const integer rhs) const noexcept
    {
        return to_checked(overflowing_sub(rhs));
    }

    /**
     * @brief checked_sub_signed - Checked integer subtraction
     * @return self - rhs, or std::nullopt if a overflow, underflow, or other error occured.
     */
    [[nodiscard]] constexpr std::optional<integer>
    checked_sub_signed(const signed_t rhs) const noexcept
        requires(tag::is_unsigned)
    {
        return to_checked(overflowing_sub_signed(rhs));
    }

    /**
     * @brief checked_sub_unsigned - Checked integer subtraction
     * @return self - rhs, or std::nullopt if a overflow, underflow, or other error occured.
     */
    [[nodiscard]] constexpr std::optional<integer>
    checked_sub_unsigned(const unsigned_t rhs) const noexcept
        requires(tag::is_signed)
    {
        return to_checked(overflowing_sub_unsigned(rhs));
    }

    /**
     * @brief checked_mul - Checked integer multiplication
     * @return self * rhs, or std::nullopt if a overflow, underflow, or other error occured.
     */
    [[nodiscard]] constexpr std::optional<integer>
    checked_mul(const integer rhs) const noexcept
    {
        return to_checked(overflowing_mul(rhs));
    }

    /**
     * @brief checked_div - Checked integer division
     * @return self / rhs, or std::nullopt if a overflow, underflow, or other error occured.
     */
    [[nodiscard]] constexpr std::optional<integer>
    checked_div(const integer rhs) const noexcept
    {
        if (rhs == 0)
        {
            return std::nullopt;
        }
        return to_checked(overflowing_div(rhs));
    }

    /**
     * @brief checked_div_down - Checked integer division
     * NOTE - this has the same behaviour as div(), use when you want to explicitly
     * set the rounding mode.
     * @return self / rhs, rounded towards zero, or std::nullopt if a overflow,
     * underflow, or other error occured.
     */
    [[nodiscard]] constexpr std::optional<integer>
    checked_div_down(const integer rhs) const noexcept
    {
        if (rhs == 0)
        {
            return std::nullopt;
        }
        return to_checked(overflowing_div_down(rhs));
    }

    /**
     * @brief checked_div_up - Checked integer division
     * @return self / rhs, rounded away from zero, or std::nullopt if a
     * overflow, underflow, or other error occured.
     */
    [[nodiscard]] constexpr std::optional<integer>
    checked_div_up(const integer rhs) const noexcept
    {
        if (rhs == 0)
        {
            return std::nullopt;
        }
        return to_checked(overflowing_div_up(rhs));
    }

    /**
     * @brief checked_div_floor - Checked integer division
     * @return self / rhs, rounded towards negative infinity, or std::nullopt
     * if a overflow, underflow, or other error occured.
     */
    [[nodiscard]] constexpr std::optional<integer>
    checked_div_floor(const integer rhs) const noexcept
    {
        if (rhs == 0)
        {
            return std::nullopt;
        }
        return to_checked(overflowing_div_floor(rhs));
    }

    /**
     * @brief checked_div_ceil - Checked integer division
     * @return self / rhs, rounded towards positive infinity, or std::nullopt
     * if a overflow, underflow, or other error occured.
     */
    [[nodiscard]] constexpr std::optional<integer>
    checked_div_ceil(const integer rhs) const noexcept
    {
        if (rhs == 0)
        {
            return std::nullopt;
        }
        return to_checked(overflowing_div_ceil(rhs));
    }

    /**
     * @brief checked_div_euclid - Checked euclidean division
     * @return self / rhs, euclidean: rounds toward negative infinity
     * when rhs > 0 and toward positive infinity when rhs < 0, or std::nullopt
     * if a overflow, underflow, or other error occured.
     */
    [[nodiscard]] constexpr std::optional<integer>
    checked_div_euclid(const integer rhs) const noexcept
    {
        if (rhs == 0)
        {
            return std::nullopt;
        }
        return to_checked(overflowing_div_euclid(rhs));
    }

    /**
     * @brief checked_rem - Checked integer remainder
     * @return self % rhs, or std::nullopt if a overflow, underflow, or other error occured.
     */
    [[nodiscard]] constexpr std::optional<integer>
    checked_rem(const integer rhs) const noexcept
    {
        if (rhs == 0)
        {
            return std::nullopt;
        }
        return to_checked(overflowing_rem(rhs));
    }

    /**
     * @brief checked_rem_euclid - Checked euclidean remainder
     * @return self % rhs, or std::nullopt if a overflow, underflow, or other error occured.
     */
    [[nodiscard]] constexpr std::optional<integer>
    checked_rem_euclid(const integer rhs) const noexcept
    {
        if (rhs == 0)
        {
            return std::nullopt;
        }
        return to_checked(overflowing_rem_euclid(rhs));
    }

    /**
     * @brief checked_neg - Checked integer negation
     * @return -self, or std::nullopt if a overflow, underflow, or other error occured.
     */
    [[nodiscard]] constexpr std::optional<integer>
    checked_neg() const noexcept
    {
        return to_checked(overflowing_neg());
    }

    /**
     * @brief checked_pow - Checked integer exponentiation.
     * @return self.pow(exp), or std::nullopt if a overflow, underflow, or other error occured.
     */
    [[nodiscard]] constexpr std::optional<integer>
    checked_pow(const integer<detail::u32> exp) const noexcept
    {
        return to_checked(overflowing_pow(exp));
    }

    /**
     * @brief checked_shl - Checked shift left.
     * @return self << rhs, or std::nullopt if rhs is larger than or equal to the number of bits in self.
     */
    [[nodiscard]] constexpr std::optional<integer>
    checked_shl(const integer<detail::u32> rhs) const noexcept
    {
        return to_checked(overflowing_shl(rhs));
    }

    /**
     * @brief checked_shr - Checked shift right.
     * @return self >> rhs, or std::nullopt if rhs is larger than or equal to the number of bits in self.
     */
    [[nodiscard]] constexpr std::optional<integer>
    checked_shr(const integer<detail::u32> rhs) const noexcept
    {
        return to_checked(overflowing_shr(rhs));
    }

    /**
     * @brief saturating_abs - Saturating absolute value
     * @return self.abs(), instead of overflowing will return a saturated value.
     */
    [[nodiscard]] constexpr integer
    saturating_abs() const noexcept
        requires(tag::is_signed)
    {
        return to_saturating(overflowing_abs());
    }

    /**
     * @brief saturating_add - Saturating integer addition
     * @return self + rhs, instead of overflowing will return a saturated value.
     */
    [[nodiscard]] constexpr integer
    saturating_add(const integer rhs) const noexcept
    {
        return unchecked_create(std::saturating_add(value_, rhs.value_));
    }

    /**
     * @brief saturating_add_signed - Saturating integer addition
     * @return self + rhs, instead of overflowing will return a saturated value.
     */
    [[nodiscard]] constexpr integer
    saturating_add_signed(const signed_t rhs) const noexcept
        requires(tag::is_unsigned)
    {
        if (rhs.is_negative())
        {
            return saturating_sub(rhs.unsigned_abs());
        }
        else
        {
            return saturating_add(rhs.cast_unsigned());
        }
    }

    /**
     * @brief saturating_add_unsigned - Saturating integer addition
     * @return self + rhs, instead of overflowing will return a saturated value.
     */
    [[nodiscard]] constexpr integer
    saturating_add_unsigned(const unsigned_t rhs) const noexcept
        requires(tag::is_signed)
    {
        return checked_add_unsigned(rhs).value_or(MAX());
    }

    /**
     * @brief saturating_sub - Saturating integer subtraction
     * @return self - rhs, instead of overflowing will return a saturated value.
     */
    [[nodiscard]] constexpr integer
    saturating_sub(const integer rhs) const noexcept
    {
        return unchecked_create(std::saturating_sub(value_, rhs.value_));
    }

    /**
     * @brief saturating_sub_signed - Saturating integer subtraction
     * @return self - rhs, instead of overflowing will return a saturated value.
     */
    [[nodiscard]] constexpr integer
    saturating_sub_signed(const signed_t rhs) const noexcept
        requires(tag::is_unsigned)
    {
        if (rhs.is_negative())
        {
            return saturating_add(rhs.unsigned_abs());
        }
        else
        {
            return saturating_sub(rhs.cast_unsigned());
        }
    }

    /**
     * @brief saturating_sub_unsigned - Saturating integer subtraction
     * @return self - rhs, instead of overflowing will return a saturated value.
     */
    [[nodiscard]] constexpr integer
    saturating_sub_unsigned(const unsigned_t rhs) const noexcept
        requires(tag::is_signed)
    {
        return checked_sub_unsigned(rhs).value_or(MIN());
    }

    /**
     * @brief saturating_mul - Saturating integer multiplication
     * @return self * rhs, instead of overflowing will return a saturated value.
     */
    [[nodiscard]] constexpr integer
    saturating_mul(const integer rhs) const noexcept
    {
        return unchecked_create(std::saturating_mul(value_, rhs.value_));
    }

    /**
     * @brief saturating_div - Saturating integer division
     * @return self / rhs, instead of overflowing will return a saturated value.
     */
    [[nodiscard]] constexpr integer
    saturating_div(const integer rhs) const noexcept
    {
        detail::panic_if(rhs == 0, detail::panic_type::div_zero);

        return unchecked_create(std::saturating_div(value_, rhs.value_));
    }

    /**
     * @brief saturating_div_down - Saturating integer division
     * NOTE - this has the same behaviour as div(), use when you want to explicitly
     * set the rounding mode.
     * @return self / rhs, rounded towards zero, instead of overflowing will return
     * a saturated value.
     */
    [[nodiscard]] constexpr integer
    saturating_div_down(const integer rhs) const noexcept
    {
        return to_saturating(overflowing_div_down(rhs));
    }

    /**
     * @brief saturating_div_up - Saturating integer division
     * @return self / rhs, rounded away from zero, instead of overflowing will
     * return a saturated value.
     */
    [[nodiscard]] constexpr integer
    saturating_div_up(const integer rhs) const noexcept
    {
        return to_saturating(overflowing_div_up(rhs));
    }

    /**
     * @brief saturating_div_floor - Saturating integer division
     * @return self / rhs, rounded towards negative infinity, instead of overflowing
     * will return a saturated value.
     */
    [[nodiscard]] constexpr integer
    saturating_div_floor(const integer rhs) const noexcept
    {
        return to_saturating(overflowing_div_floor(rhs));
    }

    /**
     * @brief saturating_div_ceil - Saturating integer division
     * @return self / rhs, rounded towards positive infinity, instead of overflowing
     * will return a saturated value.
     */
    [[nodiscard]] constexpr integer
    saturating_div_ceil(const integer rhs) const noexcept
    {
        return to_saturating(overflowing_div_ceil(rhs));
    }

    /**
     * @brief saturating_div_euclid - Saturating euclidean division
     * @return self / rhs, euclidean: rounds toward negative infinity
     * when rhs > 0 and toward positive infinity when rhs < 0, instead
     * of overflowing will return a saturated value.
     */
    [[nodiscard]] constexpr integer
    saturating_div_euclid(const integer rhs) const noexcept
    {
        return to_saturating(overflowing_div_euclid(rhs));
    }

    /**
     * @brief saturating_neg - Saturating integer negation
     * @return -self, instead of overflowing will return a saturated value.
     */
    [[nodiscard]] constexpr integer
    saturating_neg() const noexcept
        requires(tag::is_signed)
    {
        return to_saturating(overflowing_neg());
    }

    /**
     * @brief saturating_pow - Saturating integer exponentiation.
     * @return self.pow(exp), instead of overflowing will return a saturated value.
     */
    [[nodiscard]] constexpr integer
    saturating_pow(const integer<detail::u32> exp) const noexcept
    {
        if (auto x = checked_pow(exp))
        {
            return *x;
        }
        if constexpr (tag::is_signed)
        {
            if (value_ < 0 && (exp.data() & 1) == 1)
            {
                return MIN();
            }
        }
        return MAX();
    }

    /**
     * @brief strict_abs - Strict absolute value
     * @return self.abs(), will panic on any overflow, underflow, or any other error that occured.
     */
    [[nodiscard]] constexpr integer
    strict_abs() const noexcept
        requires(tag::is_signed)
    {
        return to_strict(overflowing_abs(), detail::panic_type::neg);
    }

    /**
     * @brief strict_add - Strict integer addition
     * @return self + rhs, will panic on any overflow, underflow, or any other error that occured.
     */
    [[nodiscard]] constexpr integer
    strict_add(const integer rhs) const noexcept
    {
        return to_strict(overflowing_add(rhs), detail::panic_type::add);
    }

    /**
     * @brief strict_add_signed - Strict integer addition
     * @return self + rhs, will panic on any overflow, underflow, or any other error that occured.
     */
    [[nodiscard]] constexpr integer
    strict_add_signed(const signed_t rhs) const noexcept
        requires(tag::is_unsigned)
    {
        return to_strict(overflowing_add_signed(rhs), detail::panic_type::add);
    }

    /**
     * @brief strict_add_unsigned - Strict integer addition
     * @return self + rhs, will panic on any overflow, underflow, or any other error that occured.
     */
    [[nodiscard]] constexpr integer
    strict_add_unsigned(const unsigned_t rhs) const noexcept
        requires(tag::is_signed)
    {
        return to_strict(overflowing_add_unsigned(rhs), detail::panic_type::add);
    }

    /**
     * @brief strict_sub - Strict integer subtraction
     * @return self - rhs, will panic on any overflow, underflow, or any other error that occured.
     */
    [[nodiscard]] constexpr integer
    strict_sub(const integer rhs) const noexcept
    {
        return to_strict(overflowing_sub(rhs), detail::panic_type::sub);
    }

    /**
     * @brief strict_sub_signed - Strict integer subtraction
     * @return self - rhs, will panic on any overflow, underflow, or any other error that occured.
     */
    [[nodiscard]] constexpr integer
    strict_sub_signed(const signed_t rhs) const noexcept
        requires(tag::is_unsigned)
    {
        return to_strict(overflowing_sub_signed(rhs), detail::panic_type::sub);
    }

    /**
     * @brief strict_sub_unsigned - Strict integer subtraction
     * @return self - rhs, will panic on any overflow, underflow, or any other error that occured.
     */
    [[nodiscard]] constexpr integer
    strict_sub_unsigned(const unsigned_t rhs) const noexcept
        requires(tag::is_signed)
    {
        return to_strict(overflowing_sub_unsigned(rhs), detail::panic_type::sub);
    }

    /**
     * @brief strict_mul - Strict integer multiplication
     * @return self * rhs, will panic on any overflow, underflow, or any other error that occured.
     */
    [[nodiscard]] constexpr integer
    strict_mul(const integer rhs) const noexcept
    {
        return to_strict(overflowing_mul(rhs), detail::panic_type::mul);
    }

    /**
     * @brief strict_div - Strict integer division
     * @return self / rhs, will panic on any overflow, underflow, or any other error that occured.
     */
    [[nodiscard]] constexpr integer
    strict_div(const integer rhs) const noexcept
    {
        return to_strict(overflowing_div(rhs), detail::panic_type::div);
    }

    /**
     * @brief strict_div_down - Strict integer division
     * NOTE - this has the same behaviour as div(), use when you want to explicitly
     * set the rounding mode.
     * @return self / rhs, rounded towards zero. Will panic on any overflow,
     * underflow, or any other error that occured.
     */
    [[nodiscard]] constexpr integer
    strict_div_down(const integer rhs) const noexcept
    {
        return to_strict(overflowing_div_down(rhs), detail::panic_type::div);
    }

    /**
     * @brief strict_div_up - Strict integer division
     * @return self / rhs, rounded away from zero. Will panic on any
     * overflow, underflow, or any other error that occured.
     */
    [[nodiscard]] constexpr integer
    strict_div_up(const integer rhs) const noexcept
    {
        return to_strict(overflowing_div_up(rhs), detail::panic_type::div);
    }

    /**
     * @brief strict_div_floor - Strict integer division
     * @return self / rhs, rounded towards negative infinity. Will panic on
     * any overflow, underflow, or any other error that occured.
     */
    [[nodiscard]] constexpr integer
    strict_div_floor(const integer rhs) const noexcept
    {
        return to_strict(overflowing_div_floor(rhs), detail::panic_type::div);
    }

    /**
     * @brief strict_div_ceil - Strict integer division
     * @return self / rhs, rounded towards positive infinity. Will panic on
     * any overflow, underflow, or any other error that occured.
     */
    [[nodiscard]] constexpr integer
    strict_div_ceil(const integer rhs) const noexcept
    {
        return to_strict(overflowing_div_ceil(rhs), detail::panic_type::div);
    }

    /**
     * @brief strict_div_euclid - Strict euclidean division
     * @return self / rhs, euclidean: rounds toward negative infinity
     * when rhs > 0 and toward positive infinity when rhs < 0. Will panic on
     * any overflow, underflow, or any other error that occured.
     */
    [[nodiscard]] constexpr integer
    strict_div_euclid(const integer rhs) const noexcept
    {
        return to_strict(overflowing_div_euclid(rhs), detail::panic_type::div);
    }

    /**
     * @brief strict_rem - Strict integer remainder
     * @return self % rhs, will panic on any overflow, underflow, or any other error that occured.
     */
    [[nodiscard]] constexpr integer
    strict_rem(const integer rhs) const noexcept
    {
        return to_strict(overflowing_rem(rhs), detail::panic_type::rem);
    }

    /**
     * @brief strict_rem_euclid - Strict euclidean remainder
     * @return self % rhs, will panic on any overflow, underflow, or any other error that occured.
     */
    [[nodiscard]] constexpr integer
    strict_rem_euclid(const integer rhs) const noexcept
    {
        return to_strict(overflowing_rem_euclid(rhs), detail::panic_type::rem);
    }

    /**
     * @brief strict_neg - Strict integer negation
     * @return -self, will panic on any overflow, underflow, or any other error that occured.
     */
    [[nodiscard]] constexpr integer
    strict_neg() const noexcept
    {
        return to_strict(overflowing_neg(), detail::panic_type::neg);
    }

    /**
     * @brief strict_pow - Strict integer exponentiation.
     * @return self.pow(exp), will panic on any overflow, underflow, or any other error that occured.
     */
    [[nodiscard]] constexpr integer
    strict_pow(const integer<detail::u32> exp) const noexcept
    {
        return to_strict(overflowing_pow(exp), detail::panic_type::mul);
    }

    /**
     * @brief strict_shl - Strict integer shift left.
     * @return self << rhs, will panic on any overflow, underflow, or any other error that occured.
     */
    [[nodiscard]] constexpr integer
    strict_shl(const integer<detail::u32> rhs) const noexcept
    {
        return to_strict(overflowing_shl(rhs), detail::panic_type::shl);
    }

    /**
     * @brief strict_shr - Strict integer shift right.
     * @return self >> rhs, will panic on any overflow, underflow, or any other error that occured.
     */
    [[nodiscard]] constexpr integer
    strict_shr(const integer<detail::u32> rhs) const noexcept
    {
        return to_strict(overflowing_shr(rhs), detail::panic_type::shr);
    }

    /**
     * @brief overflowing_abs - Overflowing absolute value
     * @return self.abs(), If an overflow would occur the minimum value will be returned.
     */
    [[nodiscard]] constexpr overflow_result<integer>
    overflowing_abs() const noexcept
        requires(tag::is_signed)
    {
        return {unsigned_abs().cast_signed(), *this == MIN()};
    }

    /**
     * @brief overflowing_add - Overflowing addition
     * @return self + rhs, If an overflow would occurred the wrapped value is returned.
     */
    [[nodiscard]] constexpr overflow_result<integer>
    overflowing_add(const integer rhs) const noexcept
    {
        value_type result{};
        const bool overflow = __builtin_add_overflow(value_, rhs.value_, &result);
        return {unchecked_create(result), overflow};
    }

    /**
     * @brief overflowing_add_signed - Overflowing addition
     * @return self + rhs, If an overflow would occurred the wrapped value is returned.
     */
    [[nodiscard]] constexpr overflow_result<integer>
    overflowing_add_signed(const signed_t rhs) const noexcept
        requires(tag::is_unsigned)
    {
        value_type result{};
        const bool overflow = __builtin_add_overflow(value_, rhs.value_, &result);
        return {unchecked_create(result), overflow};
    }

    /**
     * @brief overflowing_add_unsigned - Overflowing addition
     * @return self + rhs, If an overflow would occurred the wrapped value is returned.
     */
    [[nodiscard]] constexpr overflow_result<integer>
    overflowing_add_unsigned(const unsigned_t rhs) const noexcept
        requires(tag::is_signed)
    {
        value_type result{};
        const bool overflow = __builtin_add_overflow(value_, rhs.value_, &result);
        return {unchecked_create(result), overflow};
    }

    /**
     * @brief overflowing_sub - Overflowing subtraction
     * @return self - rhs, If an overflow would occurred the wrapped value is returned.
     */
    [[nodiscard]] constexpr overflow_result<integer>
    overflowing_sub(const integer rhs) const noexcept
    {
        value_type result{};
        const bool overflow = __builtin_sub_overflow(value_, rhs.value_, &result);
        return {unchecked_create(result), overflow};
    }

    /**
     * @brief overflowing_sub_signed - Overflowing subtraction
     * @return self - rhs, If an overflow would occurred the wrapped value is returned.
     */
    [[nodiscard]] constexpr overflow_result<integer>
    overflowing_sub_signed(const signed_t rhs) const noexcept
        requires(tag::is_unsigned)
    {
        value_type result{};
        const bool overflow = __builtin_sub_overflow(value_, rhs.value_, &result);
        return {unchecked_create(result), overflow};
    }

    /**
     * @brief overflowing_sub_unsigned - Overflowing subtraction
     * @return self - rhs, If an overflow would occurred the wrapped value is returned.
     */
    [[nodiscard]] constexpr overflow_result<integer>
    overflowing_sub_unsigned(const unsigned_t rhs) const noexcept
        requires(tag::is_signed)
    {
        value_type result{};
        const bool overflow = __builtin_sub_overflow(value_, rhs.value_, &result);
        return {unchecked_create(result), overflow};
    }

    /**
     * @brief overflowing_mul - Overflowing multiplication
     * @return self * rhs, If an overflow would occurred the wrapped value is returned.
     */
    [[nodiscard]] constexpr overflow_result<integer>
    overflowing_mul(const integer rhs) const noexcept
    {
        value_type result{};
        const bool overflow = __builtin_mul_overflow(value_, rhs.value_, &result);
        return {unchecked_create(result), overflow};
    }

    /**
     * @brief overflowing_div - Overflowing division
     * @return self / rhs, If an overflow would occur then MIN is returned.
     */
    [[nodiscard]] constexpr overflow_result<integer>
    overflowing_div(const integer rhs) const noexcept
    {
        return overflowing_div_impl<rounding::trunc>(rhs);
    }

    /**
     * @brief overflowing_div_down - Overflowing division
     * NOTE - this has the same behaviour as div(), use when you want to explicitly
     * set the rounding mode.
     * @return self / rhs, rounded towards zero. If an overflow would occur then
     * MIN is returned.
     */
    [[nodiscard]] constexpr overflow_result<integer>
    overflowing_div_down(const integer rhs) const noexcept
    {
        return overflowing_div(rhs);
    }

    /**
     * @brief overflowing_div_up - Overflowing division
     * @return self / rhs, rounded away from zero. If an overflow would occur then
     * MIN is returned.
     */
    [[nodiscard]] constexpr overflow_result<integer>
    overflowing_div_up(const integer rhs) const noexcept
    {
        return overflowing_div_impl<rounding::away>(rhs);
    }

    /**
     * @brief overflowing_div_floor - Overflowing division
     * @return self / rhs, rounded towards negative infinity. If an overflow would
     * occur then MIN is returned.
     */
    [[nodiscard]] constexpr overflow_result<integer>
    overflowing_div_floor(const integer rhs) const noexcept
    {
        return overflowing_div_impl<rounding::floor>(rhs);
    }

    /**
     * @brief overflowing_div_ceil - Overflowing division
     * @return self / rhs, rounded towards positive infinity. If an overflow would
     * occur then MIN is returned.
     */
    [[nodiscard]] constexpr overflow_result<integer>
    overflowing_div_ceil(const integer rhs) const noexcept
    {
        return overflowing_div_impl<rounding::ceil>(rhs);
    }

    /**
     * @brief overflowing_div_euclid - Overflowing euclidean division
     * @return self / rhs, euclidean: rounds toward negative infinity
     * when rhs > 0 and toward positive infinity when rhs < 0. If an
     * overflow would occur then MIN is returned.
     */
    [[nodiscard]] constexpr overflow_result<integer>
    overflowing_div_euclid(const integer rhs) const noexcept
    {
        if constexpr (tag::is_signed)
        {
            if (rhs < 0)
            {
                return overflowing_div_impl<rounding::ceil>(rhs);
            }
            else
            {
                return overflowing_div_impl<rounding::floor>(rhs);
            }
        }
        else
        {
            return overflowing_div_impl<rounding::floor>(rhs);
        }
    }

    /**
     * @brief overflowing_rem - Overflowing remainder
     * @return self % rhs, If an overflow would occur then 0 is returned.
     */
    [[nodiscard]] constexpr overflow_result<integer>
    overflowing_rem(const integer rhs) const noexcept
    {
        detail::panic_if(rhs == 0, detail::panic_type::rem_zero);

        if constexpr (tag::is_signed)
        {
            if (rhs == -1 && *this == MIN())
            {
                return {unchecked_create(0), true};
            }
        }
        return {unchecked_create(value_ % rhs.value_), false};
    }

    /**
     * @brief overflowing_rem_euclid - Overflowing euclidean remainder
     * @return self % rhs, If an overflow would occur then 0 is returned.
     */
    [[nodiscard]] constexpr overflow_result<integer>
    overflowing_rem_euclid(const integer rhs) const noexcept
    {
        detail::panic_if(rhs == 0, detail::panic_type::rem_zero);

        if constexpr (tag::is_signed)
        {
            if (rhs == -1 && *this == MIN())
            {
                return {unchecked_create(0), true};
            }

            auto r = static_cast<value_type>(value_ % rhs.value_);
            if (r < 0)
            {
                r = static_cast<value_type>(rhs < 0 ? r - rhs.value_ : r + rhs.value_);
            }
            return {unchecked_create(r), false};
        }
        else
        {
            return {unchecked_create(value_ % rhs.value_), false};
        }
    }

    /**
     * @brief overflowing_neg - Overflowing negation
     * @return -self, If an overflow would occur the minimum value will be returned.
     */
    [[nodiscard]] constexpr overflow_result<integer>
    overflowing_neg() const noexcept
    {
        value_type result{};
        const bool overflow = __builtin_sub_overflow(value_type{0}, value_, &result);
        return {unchecked_create(result), overflow};
    }

    /**
     * @brief overflowing_pow - Overflowing exponentiation.
     * @return self.pow(exp), If an overflow would occurred the wrapped value is returned.
     */
    [[nodiscard]] constexpr overflow_result<integer>
    overflowing_pow(const integer<detail::u32> exp) const noexcept
    {
        auto e = exp.data();
        if (e == 0)
        {
            return {unchecked_create(1), false};
        }

        auto base = *this;
        auto acc = unchecked_create(1);
        bool overflown = false;

        while (true)
        {
            if ((e & 1) == 1)
            {
                auto [r, o] = acc.overflowing_mul(base);
                if (e == 1)
                {
                    return {r, o || overflown};
                }
                acc = r;
                overflown = overflown || o;
            }
            e /= 2;
            auto [b, o] = base.overflowing_mul(base);
            base = b;
            overflown = overflown || o;
        }
    }

    /**
     * @brief overflowing_shl - Overflowing shift left.
     * @return the shifted version of self along with a boolean indicating whether
     * the shift value was larger than or equal to the number of bits. If the shift value
     * is too large, then value is masked with (N-1) where N is the number of bits, and this
     * value is then used to perform the shift.
     */
    [[nodiscard]] constexpr overflow_result<integer>
    overflowing_shl(const integer<detail::u32> rhs) const noexcept
    {
        using U = std::make_unsigned_t<value_type>;
        const std::uint32_t bits = BITS().data();
        const bool overflow = rhs >= bits;
        const std::uint32_t shift = rhs.value_ & (bits - 1);

        const auto result =
            static_cast<value_type>(static_cast<U>(static_cast<U>(value_) << shift));
        return {unchecked_create(result), overflow};
    }

    /**
     * @brief overflowing_shr - Overflowing shift right.
     * @return the shifted version of self along with a boolean indicating whether
     * the shift value was larger than or equal to the number of bits. If the shift value
     * is too large, then value is masked with (N-1) where N is the number of bits, and this
     * value is then used to perform the shift.
     */
    [[nodiscard]] constexpr overflow_result<integer>
    overflowing_shr(const integer<detail::u32> rhs) const noexcept
    {
        const std::uint32_t bits = BITS().data();
        const bool overflow = rhs >= bits;
        const std::uint32_t shift = rhs.value_ & (bits - 1);

        return {unchecked_create(static_cast<value_type>(value_ >> shift)), overflow};
    }

    /**
     * @brief wrapping_abs - Wrapping (modular) absolute value
     * @return self.abs(), wrapping around at the boundary of the type.
     */
    [[nodiscard]] constexpr integer
    wrapping_abs() const noexcept
        requires(tag::is_signed)
    {
        return to_wrapping(overflowing_abs());
    }

    /**
     * @brief wrapping_add - Wrapping (modular) addition
     * @return self + rhs, wrapping around at the boundary of the type.
     */
    [[nodiscard]] constexpr integer
    wrapping_add(const integer rhs) const noexcept
    {
        return to_wrapping(overflowing_add(rhs));
    }

    /**
     * @brief wrapping_add_signed - Wrapping (modular) addition
     * @return self + rhs, wrapping around at the boundary of the type.
     */
    [[nodiscard]] constexpr integer
    wrapping_add_signed(const signed_t rhs) const noexcept
        requires(tag::is_unsigned)
    {
        return to_wrapping(overflowing_add_signed(rhs));
    }

    /**
     * @brief wrapping_add_unsigned - Wrapping (modular) addition
     * @return self + rhs, wrapping around at the boundary of the type.
     */
    [[nodiscard]] constexpr integer
    wrapping_add_unsigned(const unsigned_t rhs) const noexcept
        requires(tag::is_signed)
    {
        return to_wrapping(overflowing_add_unsigned(rhs));
    }

    /**
     * @brief wrapping_sub - Wrapping (modular) subtraction
     * @return self - rhs, wrapping around at the boundary of the type.
     */
    [[nodiscard]] constexpr integer
    wrapping_sub(const integer rhs) const noexcept
    {
        return to_wrapping(overflowing_sub(rhs));
    }

    /**
     * @brief wrapping_sub_signed - Wrapping (modular) subtraction
     * @return self - rhs, wrapping around at the boundary of the type.
     */
    [[nodiscard]] constexpr integer
    wrapping_sub_signed(const signed_t rhs) const noexcept
        requires(tag::is_unsigned)
    {
        return to_wrapping(overflowing_sub_signed(rhs));
    }

    /**
     * @brief wrapping_sub_unsigned - Wrapping (modular) subtraction
     * @return self - rhs, wrapping around at the boundary of the type.
     */
    [[nodiscard]] constexpr integer
    wrapping_sub_unsigned(const unsigned_t rhs) const noexcept
        requires(tag::is_signed)
    {
        return to_wrapping(overflowing_sub_unsigned(rhs));
    }

    /**
     * @brief wrapping_mul - Wrapping (modular) multiplication
     * @return self * rhs, wrapping around at the boundary of the type.
     */
    [[nodiscard]] constexpr integer
    wrapping_mul(const integer rhs) const noexcept
    {
        return to_wrapping(overflowing_mul(rhs));
    }

    /**
     * @brief wrapping_div - Wrapping (modular) division
     * @return self / rhs, wrapping around at the boundary of the type.
     */
    [[nodiscard]] constexpr integer
    wrapping_div(const integer rhs) const noexcept
    {
        return to_wrapping(overflowing_div(rhs));
    }

    /**
     * @brief wrapping_div_down - Wrapping (modular) division
     * NOTE - this has the same behaviour as div(), use when you want to explicitly
     * set the rounding mode.
     * @return self / rhs, rounded towards zero.
     */
    [[nodiscard]] constexpr integer
    wrapping_div_down(const integer rhs) const noexcept
    {
        return to_wrapping(overflowing_div_down(rhs));
    }

    /**
     * @brief wrapping_div_up - Wrapping (modular) division
     * @return self / rhs, rounded away from zero.
     */
    [[nodiscard]] constexpr integer
    wrapping_div_up(const integer rhs) const noexcept
    {
        return to_wrapping(overflowing_div_up(rhs));
    }

    /**
     * @brief wrapping_div_floor - Wrapping (modular) division
     * @return self / rhs, rounded towards negative infinity.
     */
    [[nodiscard]] constexpr integer
    wrapping_div_floor(const integer rhs) const noexcept
    {
        return to_wrapping(overflowing_div_floor(rhs));
    }

    /**
     * @brief wrapping_div_ceil - Wrapping (modular) division
     * @return self / rhs, rounded towards positive infinity.
     */
    [[nodiscard]] constexpr integer
    wrapping_div_ceil(const integer rhs) const noexcept
    {
        return to_wrapping(overflowing_div_ceil(rhs));
    }

    /**
     * @brief wrapping_div_euclid - Wrapping euclidean division
     * @return self / rhs, euclidean: rounds toward negative infinity
     * when rhs > 0 and toward positive infinity when rhs < 0.
     */
    [[nodiscard]] constexpr integer
    wrapping_div_euclid(const integer rhs) const noexcept
    {
        return to_wrapping(overflowing_div_euclid(rhs));
    }

    /**
     * @brief wrapping_rem - Wrapping (modular) remainder
     * @return self % rhs, wrapping around at the boundary of the type.
     */
    [[nodiscard]] constexpr integer
    wrapping_rem(const integer rhs) const noexcept
    {
        return to_wrapping(overflowing_rem(rhs));
    }

    /**
     * @brief wrapping_rem_euclid - Wrapping euclidean remainder
     * @return self % rhs, wrapping around at the boundary of the type.
     */
    [[nodiscard]] constexpr integer
    wrapping_rem_euclid(const integer rhs) const noexcept
    {
        return to_wrapping(overflowing_rem_euclid(rhs));
    }

    /**
     * @brief wrapping_neg - Wrapping (modular) negation
     * @return -self, wrapping around at the boundary of the type.
     */
    [[nodiscard]] constexpr integer
    wrapping_neg() const noexcept
    {
        return to_wrapping(overflowing_neg());
    }

    /**
     * @brief wrapping_pow - Wrapping (modular) exponentiation.
     * @return self.pow(exp), If an overflow would occurred the wrapped value is returned.
     */
    [[nodiscard]] constexpr integer
    wrapping_pow(const integer<detail::u32> exp) const noexcept
    {
        return to_wrapping(overflowing_pow(exp));
    }

    /**
     * @brief wrapping_shl - Wrapping integer shift left.
     * @return self << rhs, If an overflow would occurred the wrapped value is returned.
     */
    [[nodiscard]] constexpr integer
    wrapping_shl(const integer<detail::u32> rhs) const noexcept
    {
        return to_wrapping(overflowing_shl(rhs));
    }

    /**
     * @brief wrapping_shr - Wrapping integer shift right.
     * @return self >> rhs, If an overflow would occurred the wrapped value is returned.
     */
    [[nodiscard]] constexpr integer
    wrapping_shr(const integer<detail::u32> rhs) const noexcept
    {
        return to_wrapping(overflowing_shr(rhs));
    }

    /**
     * @brief unchecked_add
     * @return self + rhs. UB on overflow.
     */
    [[nodiscard]] constexpr integer
    unchecked_add(const integer rhs) const noexcept
    {
        return to_unchecked(overflowing_add(rhs));
    }

    /**
     * @brief unchecked_sub
     * @return self - rhs. UB on overflow.
     */
    [[nodiscard]] constexpr integer
    unchecked_sub(const integer rhs) const noexcept
    {
        return to_unchecked(overflowing_sub(rhs));
    }

    /**
     * @brief unchecked_mul
     * @return self * rhs. UB on overflow.
     */
    [[nodiscard]] constexpr integer
    unchecked_mul(const integer rhs) const noexcept
    {
        return to_unchecked(overflowing_mul(rhs));
    }

    /**
     * @brief unchecked_neg
     * @return -self. UB if self is MIN.
     */
    [[nodiscard]] constexpr integer
    unchecked_neg() const noexcept
        requires(tag::is_signed)
    {
        return to_unchecked(overflowing_neg());
    }

    /**
     * @brief unchecked_shl
     * @return self << rhs. UB if rhs >= BITS.
     */
    [[nodiscard]] constexpr integer
    unchecked_shl(const integer<detail::u32> rhs) const noexcept
    {
        return to_unchecked(overflowing_shl(rhs));
    }

    /**
     * @brief unchecked_shr
     * @return self >> rhs. UB if rhs >= BITS.
     */
    [[nodiscard]] constexpr integer
    unchecked_shr(const integer<detail::u32> rhs) const noexcept
    {
        return to_unchecked(overflowing_shr(rhs));
    }

    /**
     * @brief unchecked_shl_exact
     * @return self << rhs. UB if shl_exact(rhs) would return std::nullopt.
     */
    [[nodiscard]] constexpr integer
    unchecked_shl_exact(const integer<detail::u32> rhs) const noexcept
    {
        return to_unchecked(shl_exact(rhs));
    }

    /**
     * @brief unchecked_shr_exact
     * @return self >> rhs. UB if shr_exact(rhs) would return std::nullopt.
     */
    [[nodiscard]] constexpr integer
    unchecked_shr_exact(const integer<detail::u32> rhs) const noexcept
    {
        return to_unchecked(shr_exact(rhs));
    }

    /**
     * @brief unchecked_div_exact
     * @return self / rhs. UB if rhs is zero, the division overflows,
     * or self % rhs != 0.
     */
    [[nodiscard]] constexpr integer
    unchecked_div_exact(const integer rhs) const noexcept
    {
        return to_unchecked(checked_div_exact(rhs));
    }

    /**
     * @brief abs_diff
     * @return the absolute difference between self and rhs
     */
    [[nodiscard]] constexpr unsigned_t
    abs_diff(const integer rhs) const noexcept
    {
        using U = std::make_unsigned_t<value_type>;
        const U a = static_cast<U>(value_);
        const U b = static_cast<U>(rhs.value_);
        return unsigned_t::unchecked_create(static_cast<U>(*this > rhs ? a - b : b - a));
    }

    /**
     * @brief checked_signed_diff
     * @return self - rhs as the signed type of the same width, or std::nullopt
     * if the difference does not fit.
     */
    [[nodiscard]] constexpr std::optional<signed_t>
    checked_signed_diff(const integer rhs) const noexcept
        requires(tag::is_unsigned)
    {
        if (value_ >= rhs.value_)
        {
            const auto diff = checked_sub(rhs);
            return diff ? signed_t::checked_create(diff->data()) : std::nullopt;
        }

        const auto diff = rhs.checked_sub(*this);
        return diff ? signed_t{}.checked_sub_unsigned(*diff) : std::nullopt;
    }

    /**
     * @brief unsigned_abs
     * @return the absolute value of self without any wrapping or panicking.
     */
    [[nodiscard]] constexpr unsigned_t
    unsigned_abs() const noexcept
        requires(tag::is_signed)
    {
        using U = std::make_unsigned_t<value_type>;
        const U u = static_cast<U>(value_);
        return unsigned_t::unchecked_create(value_ < 0 ? static_cast<U>(U{0} - u) : u);
    }

    /**
     * @brief count_ones
     * @return the number of ones in the binary representation of self.
     */
    [[nodiscard]] constexpr integer<detail::u32>
    count_ones() const noexcept
    {
        auto u = static_cast<std::make_unsigned_t<value_type>>(value_);

        return integer<detail::u32>::unchecked_create(std::popcount(u));
    }

    /**
     * @brief count_zeros
     * @return the number of zeros in the binary representation of self.
     */
    [[nodiscard]] constexpr integer<detail::u32>
    count_zeros() const noexcept
    {
        return BITS() - count_ones();
    }

    /**
     * @brief leading_ones
     * @return the number of leading ones in the binary representation of self.
     */
    [[nodiscard]] constexpr integer<detail::u32>
    leading_ones() const noexcept
    {
        auto u = static_cast<std::make_unsigned_t<value_type>>(value_);

        return integer<detail::u32>::unchecked_create(std::countl_one(u));
    }

    /**
     * @brief leading_zeros
     * @return the number of leading zeros in the binary representation of self.
     */
    [[nodiscard]] constexpr integer<detail::u32>
    leading_zeros() const noexcept
    {
        auto u = static_cast<std::make_unsigned_t<value_type>>(value_);

        return integer<detail::u32>::unchecked_create(std::countl_zero(u));
    }

    /**
     * @brief trailing_ones
     * @return the number of trailing ones in the binary representation of self.
     */
    [[nodiscard]] constexpr integer<detail::u32>
    trailing_ones() const noexcept
    {
        auto u = static_cast<std::make_unsigned_t<value_type>>(value_);

        return integer<detail::u32>::unchecked_create(std::countr_one(u));
    }

    /**
     * @brief trailing_zeros
     * @return the number of trailing zeros in the binary representation of self.
     */
    [[nodiscard]] constexpr integer<detail::u32>
    trailing_zeros() const noexcept
    {
        auto u = static_cast<std::make_unsigned_t<value_type>>(value_);

        return integer<detail::u32>::unchecked_create(std::countr_zero(u));
    }

    /**
     * @brief highest_one
     * @return the index of the highest bit set to one, or std::nullopt if self is zero.
     */
    [[nodiscard]] constexpr std::optional<integer<detail::u32>>
    highest_one() const noexcept
    {
        const auto u = static_cast<std::make_unsigned_t<value_type>>(value_);
        if (u == 0)
        {
            return std::nullopt;
        }
        return integer<detail::u32>::unchecked_create(std::bit_width(u) - 1);
    }

    /**
     * @brief lowest_one
     * @return the index of the lowest bit set to one, or std::nullopt if self is zero.
     */
    [[nodiscard]] constexpr std::optional<integer<detail::u32>>
    lowest_one() const noexcept
    {
        const auto u = static_cast<std::make_unsigned_t<value_type>>(value_);
        if (u == 0)
        {
            return std::nullopt;
        }
        return integer<detail::u32>::unchecked_create(std::countr_zero(u));
    }

    /**
     * @brief rotate_right
     * @return the bits shifted to the right by a specified amount, n, wrapping
     * the truncated bits to the end of the resulting integer.
     */
    [[nodiscard]] constexpr integer
    rotate_right(const integer<detail::u32> n) const noexcept
    {
        using U = std::make_unsigned_t<value_type>;
        const auto s = static_cast<std::int32_t>(n.data() % BITS().data());
        return wrapping_create(std::rotr(static_cast<U>(value_), s));
    }

    /**
     * @brief rotate_left
     * @return the bits shifted to the left by a specified amount, n, wrapping
     * the truncated bits to the end of the resulting integer.
     */
    [[nodiscard]] constexpr integer
    rotate_left(const integer<detail::u32> n) const noexcept
    {
        using U = std::make_unsigned_t<value_type>;
        const auto s = static_cast<std::int32_t>(n.data() % BITS().data());
        return wrapping_create(std::rotl(static_cast<U>(value_), s));
    }

    /**
     * @brief bit_width
     * @return the number of bits needed to represent self, 0 if self is 0.
     */
    [[nodiscard]] constexpr integer<detail::u32>
    bit_width() const noexcept
        requires(tag::is_unsigned)
    {
        return integer<detail::u32>::unchecked_create(std::bit_width(value_));
    }

    /**
     * @brief reverse_bits
     * @return self with its bits reversed. Reverses the order of bits in the
     * integer. The least significant bit becomes the most significant bit,
     * second least-significant bit becomes second most-significant bit, etc.
     */
    [[nodiscard]] constexpr integer
    reverse_bits() const noexcept
    {
        // TODO C++29 std::bit_reverse(), or __builtin_bitreverseg
        using U = std::make_unsigned_t<value_type>;
        constexpr U all = static_cast<U>(~U{0});
        constexpr U m1 = static_cast<U>(all / 0x03);
        constexpr U m2 = static_cast<U>(all / 0x05);
        constexpr U m4 = static_cast<U>(all / 0x11);

        U u = static_cast<U>(value_);
        u = static_cast<U>(((u >> 1) & m1) | ((u & m1) << 1));
        u = static_cast<U>(((u >> 2) & m2) | ((u & m2) << 2));
        u = static_cast<U>(((u >> 4) & m4) | ((u & m4) << 4));
        return wrapping_create(std::byteswap(u));
    }

    /**
     * @brief repeat_bit
     * @return the low length bits of self repeated across the whole width.
     * Will panic if length is zero.
     */
    [[nodiscard]] constexpr integer
    repeat_bit(const integer<detail::u32> length) const noexcept
        requires(tag::is_unsigned)
    {
        // TODO C++29 std::bit_repeat()
        detail::panic_if(length == 0, detail::panic_type::repeat_length);
        if (length >= BITS())
        {
            return *this;
        }

        const std::uint32_t n = length.value_;
        auto result = static_cast<value_type>(value_ & ((value_type{1} << n) - 1));
        for (std::uint32_t s = n; s < BITS().data(); s *= 2)
        {
            result |= static_cast<value_type>(result << s);
        }
        return unchecked_create(result);
    }

    /**
     * @brief expand_bits
     * @return the low bits of self scattered into the one bit positions of mask.
     */
    [[nodiscard]] constexpr integer
    expand_bits(const integer mask) const noexcept
        requires(tag::is_unsigned)
    {
        // TODO C++29 std::bit_expand()
        value_type result = 0;

        std::uint32_t j = 0;
        for (const auto i : std::views::indices(BITS().data()))
        {
            const bool bit = (mask.value_ >> i) & 1u;
            result |= static_cast<value_type>((bit & (value_ >> j)) << i);
            j += bit;
        }
        return unchecked_create(result);
    }

    /**
     * @brief rexpand_bits
     * @return the high bits of self scattered into the one bit positions of mask.
     */
    [[nodiscard]] constexpr integer
    rexpand_bits(const integer mask) const noexcept
        requires(tag::is_unsigned)
    {
        return wrapping_shr(mask.count_zeros()).expand_bits(mask);
    }

    /**
     * @brief compress_bits
     * @return the bits of self selected by mask, packed into the low bits.
     */
    [[nodiscard]] constexpr integer
    compress_bits(const integer mask) const noexcept
        requires(tag::is_unsigned)
    {
        // TODO C++29 std::bit_compress()
        value_type result = 0;

        std::uint32_t j = 0;
        for (const auto i : std::views::indices(BITS().data()))
        {
            const bool bit = (mask.value_ >> i) & 1u;
            result |= static_cast<value_type>((bit & (value_ >> i)) << j);
            j += bit;
        }
        return unchecked_create(result);
    }

    /**
     * @brief rcompress_bits
     * @return the bits of self selected by mask, packed into the high bits.
     */
    [[nodiscard]] constexpr integer
    rcompress_bits(const integer mask) const noexcept
        requires(tag::is_unsigned)
    {
        return compress_bits(mask).wrapping_shl(mask.count_zeros());
    }

    /**
     * @brief swap_bytes
     * @return reverses the byte order of the integer.
     */
    [[nodiscard]] constexpr integer
    swap_bytes() const noexcept
    {
        return unchecked_create(std::byteswap(value_));
    }

    /**
     * @brief is_power_of_two
     * @return true if self == 2^k for some k
     */
    [[nodiscard]] constexpr bool
    is_power_of_two() const noexcept
        requires(tag::is_unsigned)
    {
        return std::has_single_bit(value_);
    }

    /**
     * @brief next_power_of_two
     * @return the smallest power of two greater than or equal to self.
     */
    [[nodiscard]] constexpr integer
    next_power_of_two() const noexcept
        requires(tag::is_unsigned)
    {
        if constexpr (is_strict_math)
        {
            const auto x = checked_next_power_of_two();
            detail::panic_if(!x, detail::panic_type::next_power);
            return *x;
        }
        else
        {
            return wrapping_next_power_of_two();
        }
    }

    /**
     * @brief checked_next_power_of_two
     * @return the smallest power of two greater than or equal to self.
     * If the next power of two is greater than the type's maximum value,
     * std::nullopt is returned.
     */
    [[nodiscard]] constexpr std::optional<integer>
    checked_next_power_of_two() const noexcept
        requires(tag::is_unsigned)
    {
        constexpr auto top =
            static_cast<value_type>(value_type{1} << (std::numeric_limits<value_type>::digits - 1));
        if (value_ > top)
        {
            return std::nullopt;
        }
        return unchecked_create(std::bit_ceil(value_));
    }

    /**
     * @brief wrapping_next_power_of_two
     * @return the smallest power of two greater than or equal to n. If
     * the next power of two is greater than the type’s maximum value, the
     * return value is wrapped to 0.
     */
    [[nodiscard]] constexpr integer
    wrapping_next_power_of_two() const noexcept
        requires(tag::is_unsigned)
    {
        auto x = checked_next_power_of_two();
        if (!x)
        {
            return unchecked_create(0);
        }
        return *x;
    }

    /**
     * @brief as
     * @return self casted to type T
     */
    template<typename T>
    [[nodiscard]] constexpr T
    as() const noexcept
        requires(std::same_as<T, integer<typename T::tag>>)
    {
        return T::wrapping_create(value_);
    }

    /**
     * @brief as
     * @return self saturate casted to type T
     */
    template<typename T>
    [[nodiscard]] constexpr T
    as_saturating() const noexcept
        requires(std::same_as<T, integer<typename T::tag>>)
    {
        return T::saturating_create(value_);
    }

    /**
     * @brief as_checked
     * @return self casted to type T, or std::nullopt if the value does not fit.
     */
    template<typename T>
    [[nodiscard]] constexpr std::optional<T>
    as_checked() const noexcept
        requires(std::same_as<T, integer<typename T::tag>>)
    {
        return T::checked_create(value_);
    }

    /**
     * @brief cast_unsigned
     * @return self casted to a unsigned integer of the same size
     */
    [[nodiscard]] constexpr unsigned_t
    cast_unsigned() const noexcept
        requires(tag::is_signed)
    {
        return unsigned_t::wrapping_create(value_);
    }

    /**
     * @brief cast_signed
     * @return self casted to a signed integer of the same size
     */
    [[nodiscard]] constexpr signed_t
    cast_signed() const noexcept
        requires(tag::is_unsigned)
    {
        return signed_t::wrapping_create(value_);
    }

    /**
     * @brief saturating_cast_unsigned
     * @return self as unsigned, negative values become 0.
     */
    [[nodiscard]] constexpr unsigned_t
    saturating_cast_unsigned() const noexcept
        requires(tag::is_signed)
    {
        return unsigned_t::saturating_create(value_);
    }

    /**
     * @brief saturating_cast_signed
     * @return self as signed, values above the signed MAX become MAX.
     */
    [[nodiscard]] constexpr signed_t
    saturating_cast_signed() const noexcept
        requires(tag::is_unsigned)
    {
        return signed_t::saturating_create(value_);
    }

    /**
     * @brief checked_cast_unsigned
     * @return self as unsigned, or std::nullopt if self is negative.
     */
    [[nodiscard]] constexpr std::optional<unsigned_t>
    checked_cast_unsigned() const noexcept
        requires(tag::is_signed)
    {
        return unsigned_t::checked_create(value_);
    }

    /**
     * @brief checked_cast_signed
     * @return self as signed, or std::nullopt if self does not fit.
     */
    [[nodiscard]] constexpr std::optional<signed_t>
    checked_cast_signed() const noexcept
        requires(tag::is_unsigned)
    {
        return signed_t::checked_create(value_);
    }

    /**
     * @brief strict_cast_unsigned
     * @return self as unsigned, will panic if self is negative.
     */
    [[nodiscard]] constexpr unsigned_t
    strict_cast_unsigned() const noexcept
        requires(tag::is_signed)
    {
        return unsigned_t::strict_create(value_);
    }

    /**
     * @brief strict_cast_signed
     * @return self as signed, will panic if self does not fit.
     */
    [[nodiscard]] constexpr signed_t
    strict_cast_signed() const noexcept
        requires(tag::is_unsigned)
    {
        return signed_t::strict_create(value_);
    }

    /**
     * @brief widen
     * @return self as an integer of the same size or larger, preserving its value.
     */
    template<typename T>
    [[nodiscard]] constexpr T
    widen() const noexcept
        requires(integer_tags_are_same_sign<tag, typename T::tag> &&
                 sizeof(typename T::value_type) >= sizeof(value_type))
    {
        return T::wrapping_create(value_);
    }

    /**
     * @brief truncate
     * @return self truncated to an integer of the same size or
     * smaller, preserving the least significant bits.
     */
    template<typename T>
    [[nodiscard]] constexpr T
    truncate() const noexcept
        requires(integer_tags_are_same_sign<tag, typename T::tag> &&
                 sizeof(typename T::value_type) <= sizeof(value_type))
    {
        return T::wrapping_create(value_);
    }

    /**
     * @brief saturating_truncate
     * @return self saturated to an integer of the same size or
     * smaller, saturating at numeric bounds instead of truncating.
     */
    template<typename T>
    [[nodiscard]] constexpr T
    saturating_truncate() const noexcept
        requires(integer_tags_are_same_sign<tag, typename T::tag> &&
                 sizeof(typename T::value_type) <= sizeof(value_type))
    {
        return T::saturating_create(value_);
    }

    /**
     * @brief checked_truncate
     * @return self truncated to an integer of the same size or
     * smaller, returning std::nullopt if the value is outside the
     * bounds of the smaller type.
     */
    template<typename T>
    [[nodiscard]] constexpr std::optional<T>
    checked_truncate() const noexcept
        requires(integer_tags_are_same_sign<tag, typename T::tag> &&
                 sizeof(typename T::value_type) <= sizeof(value_type))
    {
        return T::checked_create(value_);
    }

    /**
     * @brief max
     * @return the largest value between self and rhs
     */
    [[nodiscard]] constexpr integer
    max(const integer rhs) const noexcept
    {
        return unchecked_create(std::max(value_, rhs.value_));
    }

    /**
     * @brief min
     * @return the smallest value between self and rhs
     */
    [[nodiscard]] constexpr integer
    min(const integer rhs) const noexcept
    {
        return unchecked_create(std::min(value_, rhs.value_));
    }

    /**
     * @brief clamp
     * @return self restricted to between [min, max]
     */
    [[nodiscard]] constexpr integer
    clamp(const integer min, const integer max) const noexcept
    {
        detail::panic_if(min > max, detail::panic_type::min_max);
        return unchecked_create(std::clamp(value_, min.value_, max.value_));
    }

    /**
     * @brief clamp_magnitude
     * @return self restricted to between [-limit, limit]
     */
    [[nodiscard]] constexpr integer
    clamp_magnitude(const unsigned_t limit) const noexcept
        requires(tag::is_signed)
    {
        if (limit > MAX().cast_unsigned())
        {
            return *this;
        }
        const auto bound = limit.cast_signed();
        return clamp(-bound, bound);
    }

    /**
     * @brief midpoint - (self + rhs) / 2 computed without overflow.
     * unsigned rounds down; signed rounds toward zero
     */
    [[nodiscard]] constexpr integer
    midpoint(const integer rhs) const noexcept
    {
        const auto m =
            static_cast<value_type>((value_ & rhs.value_) + ((value_ ^ rhs.value_) >> 1));

        if constexpr (tag::is_signed)
        {
            const bool odd = ((value_ ^ rhs.value_) & 1) != 0;
            return unchecked_create((odd && m < 0) ? m + 1 : m);
        }
        else
        {
            return unchecked_create(m);
        }
    }

    /**
     * @brief signum
     * @return a number that represents the sign of self
     * -1 if the number is negative
     * 0 if the number is zero
     * 1 if the number is positive
     */
    [[nodiscard]] constexpr integer
    signum() const noexcept
        requires(tag::is_signed)
    {
        return unchecked_create((value_ > 0) - (value_ < 0));
    }

    /**
     * @brief is_positive
     * @return is the current value positive
     */
    [[nodiscard]] constexpr bool
    is_positive() const noexcept
        requires(tag::is_signed)
    {
        return *this > 0;
    }

    /**
     * @brief is_negative
     * @return is the current value negative
     */
    [[nodiscard]] constexpr bool
    is_negative() const noexcept
        requires(tag::is_signed)
    {
        return *this < 0;
    }

    /**
     * @brief is_zero
     * @return is the current value zero
     */
    [[nodiscard]] constexpr bool
    is_zero() const noexcept
    {
        return value_ == 0;
    }

    /**
     * @brief is_even
     * @return is the current value even
     */
    [[nodiscard]] constexpr bool
    is_even() const noexcept
    {
        return (value_ & 1) == 0;
    }

    /**
     * @brief is_odd
     * @return is the current value odd
     */
    [[nodiscard]] constexpr bool
    is_odd() const noexcept
    {
        return !is_even();
    }

    /**
     * @brief divmod - Divide two numbers and return the quotient and remainder.
     * @param[in] rhs The denominator
     * @return The quotient and remainder of a division
     */
    [[nodiscard]] constexpr divmod_result<integer>
    divmod(const integer rhs) const noexcept
    {
        return {*this / rhs, *this % rhs};
    }

    /**
     * @brief checked_divmod - Divide two numbers and return the quotient and remainder.
     * @param[in] rhs The denominator
     * @return The quotient and remainder of a division, or std::nullopt
     * if a overflow, underflow, or other error occured.
     */
    [[nodiscard]] constexpr std::optional<divmod_result<integer>>
    checked_divmod(const integer rhs) const noexcept
    {
        if (rhs == 0)
        {
            return std::nullopt;
        }

        auto [q, r, overflow] = overflowing_divmod(rhs);
        if (overflow)
        {
            return std::nullopt;
        }
        return divmod_result{q, r};
    }

    /**
     * @brief strict_divmod - Divide two numbers and return the quotient and remainder.
     * @param[in] rhs The denominator
     * @return The quotient and remainder of a division, will panic on any overflow,
     * underflow, or any other error that occured.
     */
    [[nodiscard]] constexpr divmod_result<integer>
    strict_divmod(const integer rhs) const noexcept
    {
        detail::panic_if(rhs == 0, detail::panic_type::div_zero);
        auto [q, r, overflow] = overflowing_divmod(rhs);
        detail::panic_if(overflow, detail::panic_type::div);
        return divmod_result{q, r};
    }

    /**
     * @brief wrapping_divmod - Divide two numbers and return the quotient and remainder.
     * @param[in] rhs The denominator
     * @return The quotient and remainder of a division, If an overflow would occurred the
     * wrapped values is returned.
     */
    [[nodiscard]] constexpr divmod_result<integer>
    wrapping_divmod(const integer rhs) const noexcept
    {
        auto [q, r, _] = overflowing_divmod(rhs);
        return divmod_result{q, r};
    }

    /**
     * @brief overflowing_divmod - Divide two numbers and return the quotient and remainder.
     * @param[in] rhs The denominator
     * @return The quotient and remainder of a division, If an overflow would occurred the
     * wrapped values is returned.
     */
    [[nodiscard]] constexpr overflowing_divmod_result<integer>
    overflowing_divmod(const integer rhs) const noexcept
    {
        auto [q, q_overflow] = overflowing_div(rhs);
        auto [r, r_overflow] = overflowing_rem(rhs);
        return overflowing_divmod_result{q, r, q_overflow || r_overflow};
    }

    /**
     * @brief ilog
     * @return the logarithm of the number with respect to an arbitrary base, rounded down.
     */
    [[nodiscard]] constexpr integer<detail::u32>
    ilog(const integer base) const noexcept
    {
        detail::panic_if(*this <= 0, detail::panic_type::log_argument);
        detail::panic_if(base < 2, detail::panic_type::log_base);

        using U = std::make_unsigned_t<value_type>;
        const U b = static_cast<U>(base.value_);
        U n = static_cast<std::make_unsigned_t<value_type>>(value_);

        std::uint32_t r = 0;
        while (n >= b)
        {
            n = static_cast<U>(n / b);
            ++r;
        }
        return integer<detail::u32>::unchecked_create(r);
    }

    /**
     * @brief ilog2
     * @return the base 2 logarithm of the number, rounded down.
     */
    [[nodiscard]] constexpr integer<detail::u32>
    ilog2() const noexcept
    {
        detail::panic_if(*this <= 0, detail::panic_type::log_argument);

        auto u = static_cast<std::make_unsigned_t<value_type>>(value_);
        return integer<detail::u32>::unchecked_create(std::bit_width(u) - 1);
    }

    /**
     * @brief ilog10
     * @return the base 10 logarithm of the number, rounded down.
     */
    [[nodiscard]] constexpr integer<detail::u32>
    ilog10() const noexcept
    {
        return ilog(unchecked_create(10));
    }

    /**
     * @brief checked_ilog
     * @return the logarithm of the number with respect to an arbitrary base, rounded down.
     */
    [[nodiscard]] constexpr std::optional<integer<detail::u32>>
    checked_ilog(const integer base) const noexcept
    {
        if (*this <= 0 || base < 2)
        {
            return std::nullopt;
        }
        return ilog(base);
    }

    /**
     * @brief checked_ilog2
     * @return the base 2 logarithm of the number, rounded down.
     */
    [[nodiscard]] constexpr std::optional<integer<detail::u32>>
    checked_ilog2() const noexcept
    {
        if (*this <= 0)
        {
            return std::nullopt;
        }
        return ilog2();
    }

    /**
     * @brief checked_ilog10
     * @return the base 10 logarithm of the number, rounded down.
     */
    [[nodiscard]] constexpr std::optional<integer<detail::u32>>
    checked_ilog10() const noexcept
    {
        if (*this <= 0)
        {
            return std::nullopt;
        }
        return ilog10();
    }

    /**
     * @brief isqrt
     * @return the square root of the number, rounded down.
     */
    [[nodiscard]] constexpr integer
    isqrt() const noexcept
    {
        detail::panic_if(*this < 0, detail::panic_type::sqrt_argument);

        using U = std::make_unsigned_t<value_type>;
        U r = 0;
        U n = static_cast<std::make_unsigned_t<value_type>>(value_);
        U bit = static_cast<U>(U{1} << (std::numeric_limits<U>::digits - 2));

        while (bit > n)
        {
            bit = static_cast<U>(bit >> 2);
        }
        while (bit != 0)
        {
            if (n >= static_cast<U>(r + bit))
            {
                n = static_cast<U>(n - (r + bit));
                r = static_cast<U>((r >> 1) + bit);
            }
            else
            {
                r = static_cast<U>(r >> 1);
            }
            bit = static_cast<U>(bit >> 2);
        }
        return unchecked_create(r);
    }

    /**
     * @brief checked_isqrt
     * @return the square root of the number, rounded down, or std::nullopt if self is negative.
     */
    [[nodiscard]] constexpr std::optional<integer>
    checked_isqrt() const noexcept
        requires(tag::is_signed)
    {
        if (*this < 0)
        {
            return std::nullopt;
        }
        return isqrt();
    }

    /**
     * @brief is_multiple_of
     * @return true if self is an integer multiple of rhs, and false otherwise.
     */
    [[nodiscard]] constexpr bool
    is_multiple_of(const integer rhs) const noexcept
        requires(tag::is_unsigned)
    {
        if (rhs == 0)
        {
            return *this == 0;
        }
        return rem(rhs) == 0;
    }

    /**
     * @brief overflowing_next_multiple_of
     * @return the smallest value greater than or equal to self that is
     * a multiple of rhs, If an overflow would occur the wrapped value is returned.
     */
    [[nodiscard]] constexpr overflow_result<integer>
    overflowing_next_multiple_of(const integer rhs) const noexcept
    {
        detail::panic_if(rhs == 0, detail::panic_type::rem_zero);

        if constexpr (tag::is_signed)
        {
            if (rhs == -1)
            {
                return {*this, false};
            }
        }

        const auto r = unchecked_create(value_ % rhs.value_);
        if (r == 0)
        {
            return {*this, false};
        }

        if constexpr (tag::is_signed)
        {
            if (r.is_positive() != rhs.is_positive())
            {
                return {unchecked_create(value_ - r.value_), false};
            }
        }

        return overflowing_add(unchecked_create(rhs.value_ - r.value_));
    }

    /**
     * @brief next_multiple_of
     * @return the smallest value greater than or equal to self that is
     * a multiple of rhs.
     */
    [[nodiscard]] constexpr integer
    next_multiple_of(const integer rhs) const noexcept
    {
        return to_mode(overflowing_next_multiple_of(rhs), detail::panic_type::add);
    }

    /**
     * @brief checked_next_multiple_of
     * @return the smallest value greater than or equal to self that is
     * a multiple of rhs. Returns std::nullopt if rhs is zero or the operation
     * would result in overflow.
     */
    [[nodiscard]] constexpr std::optional<integer>
    checked_next_multiple_of(const integer rhs) const noexcept
    {
        if (rhs == 0)
        {
            return std::nullopt;
        }
        return to_checked(overflowing_next_multiple_of(rhs));
    }

    /**
     * @brief A pointer to the underlying value
     * - Useful for C APIs that want a pointer for out arguments
     * @return Pointer to the underlying c value
     */
    [[nodiscard]] constexpr auto*
    ptr(this auto& self) noexcept
    {
        return &self.value_;
    }

    /**
     * @brief Get the underlying c value
     * @return The underlying c value
     */
    [[nodiscard]] constexpr value_type
    data() const noexcept
    {
        return value_;
    }

    // constants

    /**
     * @brief MAX
     * @return the largest value this type can hold
     */
    [[nodiscard]] static constexpr integer
    MAX() noexcept
    {
        return unchecked_create(std::numeric_limits<value_type>::max());
    }

    /**
     * @brief MIN
     * @return the smallest value this type can hold
     */
    [[nodiscard]] static constexpr integer
    MIN() noexcept
    {
        return unchecked_create(std::numeric_limits<value_type>::min());
    }

    /**
     * @brief BITS
     * @return the size of this integer type in bits.
     */
    [[nodiscard]] static constexpr integer<detail::u32>
    BITS() noexcept
    {
        return integer<detail::u32>::unchecked_create(std::numeric_limits<value_type>::digits +
                                                      std::numeric_limits<value_type>::is_signed);
    }

  private:
    template<is_builtin_integer T>
    [[nodiscard]] static constexpr value_type
    convert(const T rhs) noexcept
    {
        if constexpr (!is_lossless_convertible<T, value_type> && is_strict_math)
        {
            detail::panic_if(!std::in_range<value_type>(rhs), detail::panic_type::convert);
        }
        return static_cast<value_type>(rhs);
    }

    [[nodiscard]] static constexpr integer
    to_mode(const overflow_result<integer> r, [[maybe_unused]] const detail::panic_type t) noexcept
    {
        if constexpr (is_strict_math)
        {
            detail::panic_if(r.overflow, t);
        }
        return r.value;
    }

    [[nodiscard]] static constexpr std::optional<integer>
    to_checked(const overflow_result<integer> r) noexcept
    {
        if (r.overflow)
        {
            return std::nullopt;
        }
        return r.value;
    }

    [[nodiscard]] static constexpr integer
    to_saturating(const overflow_result<integer> r) noexcept
    {
        return r.overflow ? MAX() : r.value;
    }

    [[nodiscard]] static constexpr integer
    to_strict(const overflow_result<integer> r, const detail::panic_type t) noexcept
    {
        detail::panic_if(r.overflow, t);
        return r.value;
    }

    [[nodiscard]] static constexpr integer
    to_wrapping(const overflow_result<integer> r) noexcept
    {
        return r.value;
    }

    [[nodiscard]] static constexpr integer
    to_unchecked(const overflow_result<integer> r) noexcept
    {
        if (r.overflow)
        {
            std::unreachable();
        }
        return r.value;
    }

    [[nodiscard]] static constexpr integer
    to_unchecked(const std::optional<integer> r) noexcept
    {
        if (!r)
        {
            std::unreachable();
        }
        return *r;
    }

    template<is_builtin_integer T>
    [[nodiscard]] static constexpr integer<detail::u32>
    shift_amount(const T n, const detail::panic_type t) noexcept
    {
        detail::panic_if(std::cmp_less(n, 0), t);

        if constexpr (is_strict_math)
        {
            return integer<detail::u32>::unchecked_create(std::saturating_cast<std::uint32_t>(n));
        }
        else
        {
            return integer<detail::u32>::unchecked_create(static_cast<std::uint32_t>(n));
        }
    }

    enum class rounding : std::uint8_t
    {
        trunc,
        away,
        floor,
        ceil,
    };

    template<rounding R>
    [[nodiscard]] constexpr overflow_result<integer>
    overflowing_div_impl(const integer rhs) const noexcept
    {
        detail::panic_if(rhs == 0, detail::panic_type::div_zero);

        if constexpr (tag::is_signed)
        {
            if (rhs == -1 && *this == MIN())
            {
                return {MIN(), true};
            }
        }

        auto q = static_cast<value_type>(value_ / rhs.value_);

        if constexpr (R != rounding::trunc)
        {
            if (value_ % rhs.value_ != 0)
            {
                bool quotient_negative = false;
                if constexpr (tag::is_signed)
                {
                    quotient_negative = (value_ < 0) != (rhs < 0);
                }

                if constexpr (R == rounding::away)
                {
                    q = static_cast<value_type>(quotient_negative ? q - 1 : q + 1);
                }
                else if constexpr (R == rounding::floor)
                {
                    if (quotient_negative)
                    {
                        q = static_cast<value_type>(q - 1);
                    }
                }
                else if constexpr (R == rounding::ceil)
                {
                    if (!quotient_negative)
                    {
                        q = static_cast<value_type>(q + 1);
                    }
                }
            }
        }
        return {unchecked_create(q), false};
    }

    value_type value_{0};
};
} // namespace ztd

template<ztd::integer_tag Tag>
struct std::formatter<ztd::integer<Tag>> : std::formatter<typename Tag::value_type>
{
    template<typename FormatContext>
    auto
    format(const ztd::integer<Tag>& obj, FormatContext& ctx) const
    {
        return std::formatter<typename Tag::value_type>::format(obj.data(), ctx);
    }
};

template<ztd::integer_tag Tag> struct std::hash<ztd::integer<Tag>>
{
    [[nodiscard]] std::size_t
    operator()(const ztd::integer<Tag>& obj) const noexcept
    {
        return std::hash<typename Tag::value_type>{}(obj.data());
    }
};

template<ztd::integer_tag Tag>
struct std::numeric_limits<ztd::integer<Tag>> : std::numeric_limits<typename Tag::value_type>
{
    static constexpr ztd::integer<Tag>
    min() noexcept
    {
        return ztd::integer<Tag>::MIN();
    }

    static constexpr ztd::integer<Tag>
    max() noexcept
    {
        return ztd::integer<Tag>::MAX();
    }

    static constexpr ztd::integer<Tag>
    lowest() noexcept
    {
        return min();
    }

    static constexpr ztd::integer<Tag>
    epsilon() noexcept
    {
        return {};
    }

    static constexpr ztd::integer<Tag>
    round_error() noexcept
    {
        return {};
    }

    static constexpr ztd::integer<Tag>
    infinity() noexcept
    {
        return {};
    }

    static constexpr ztd::integer<Tag>
    quiet_NaN() noexcept
    {
        return {};
    }

    static constexpr ztd::integer<Tag>
    signaling_NaN() noexcept
    {
        return {};
    }

    static constexpr ztd::integer<Tag>
    denorm_min() noexcept
    {
        return {};
    }

    static constexpr bool is_modulo =
        std::same_as<ztd::detail::default_math, ztd::detail::math_wrapping>;
};
