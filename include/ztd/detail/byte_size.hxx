/**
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

#include <array>
#include <compare>
#include <format>
#include <string>
#include <string_view>
#include <utility>

#include <cstddef>
#include <cstdint>

#include "types.hxx"

namespace ztd
{
enum class unit_system : std::uint8_t
{
    iec,
    si,
};

using base [[deprecated("help: use ztd::unit_system")]] = unit_system;

template<unit_system U, std::size_t S = (U == unit_system::iec ? 1024 : 1000)> class byte_size
{
    static_assert((U == unit_system::iec && S == 1024) || (U == unit_system::si && S == 1000));

  public:
    byte_size() = default;

    constexpr explicit byte_size(const ztd::u64 value) noexcept : value_(value) {}

    [[nodiscard]] constexpr byte_size
    operator+(const byte_size& rhs) const noexcept
    {
        return byte_size{value_ + rhs.value_};
    }

    [[nodiscard]] constexpr byte_size
    operator-(const byte_size& rhs) const noexcept
    {
        return byte_size{value_ - rhs.value_};
    }

    [[nodiscard]] constexpr byte_size
    operator*(const ztd::u64 rhs) const noexcept
    {
        return byte_size{value_ * rhs};
    }

    [[nodiscard]] constexpr byte_size
    operator/(const ztd::u64 rhs) const noexcept
    {
        return byte_size{value_ / rhs};
    }

    [[nodiscard]] constexpr byte_size
    operator%(const ztd::u64 rhs) const noexcept
    {
        return byte_size{value_ % rhs};
    }

    constexpr byte_size&
    operator+=(const byte_size& rhs) noexcept
    {
        value_ += rhs.value_;
        return *this;
    }

    constexpr byte_size&
    operator-=(const byte_size& rhs) noexcept
    {
        value_ -= rhs.value_;
        return *this;
    }

    constexpr byte_size&
    operator*=(const ztd::u64 rhs) noexcept
    {
        value_ *= rhs;
        return *this;
    }

    constexpr byte_size&
    operator/=(const ztd::u64 rhs) noexcept
    {
        value_ /= rhs;
        return *this;
    }

    constexpr byte_size&
    operator%=(const ztd::u64 rhs) noexcept
    {
        value_ %= rhs;
        return *this;
    }

    [[nodiscard]] constexpr bool
    operator==(const byte_size& rhs) const noexcept
    {
        return value_ == rhs.value_;
    }

    [[nodiscard]] constexpr std::strong_ordering
    operator<=>(const byte_size& rhs) const noexcept
    {
        return bytes() <=> rhs.bytes();
    }

    [[nodiscard]] constexpr byte_size
    min(const byte_size& rhs) const noexcept
    {
        return rhs < *this ? rhs : *this;
    }

    [[nodiscard]] constexpr byte_size
    max(const byte_size& rhs) const noexcept
    {
        return rhs > *this ? rhs : *this;
    }

    [[nodiscard]] constexpr bool
    is_byte() const noexcept
    {
        return is(unit::b);
    }

    // clang-format off
    // IEC names
    [[nodiscard]] constexpr bool is_kibibyte() const noexcept requires(U == unit_system::iec) { return is(unit::k); }
    [[nodiscard]] constexpr bool is_mebibyte() const noexcept requires(U == unit_system::iec) { return is(unit::m); }
    [[nodiscard]] constexpr bool is_gibibyte() const noexcept requires(U == unit_system::iec) { return is(unit::g); }
    [[nodiscard]] constexpr bool is_tebibyte() const noexcept requires(U == unit_system::iec) { return is(unit::t); }
    [[nodiscard]] constexpr bool is_pebibyte() const noexcept requires(U == unit_system::iec) { return is(unit::p); }
    [[nodiscard]] constexpr bool is_exbibyte() const noexcept requires(U == unit_system::iec) { return is(unit::e); }
    [[nodiscard]] constexpr bool is_zebibyte() const noexcept requires(U == unit_system::iec) { return is(unit::z); }
    [[nodiscard]] constexpr bool is_yobibyte() const noexcept requires(U == unit_system::iec) { return is(unit::y); }
    [[nodiscard]] constexpr bool is_robibyte() const noexcept requires(U == unit_system::iec) { return is(unit::r); }
    [[nodiscard]] constexpr bool is_quebibyte() const noexcept requires(U == unit_system::iec) { return is(unit::q); }

    // SI names
    [[nodiscard]] constexpr bool is_kilobyte() const noexcept requires(U == unit_system::si) { return is(unit::k); }
    [[nodiscard]] constexpr bool is_megabyte() const noexcept requires(U == unit_system::si) { return is(unit::m); }
    [[nodiscard]] constexpr bool is_gigabyte() const noexcept requires(U == unit_system::si) { return is(unit::g); }
    [[nodiscard]] constexpr bool is_terabyte() const noexcept requires(U == unit_system::si) { return is(unit::t); }
    [[nodiscard]] constexpr bool is_petabyte() const noexcept requires(U == unit_system::si) { return is(unit::p); }
    [[nodiscard]] constexpr bool is_exabyte() const noexcept requires(U == unit_system::si) { return is(unit::e); }
    [[nodiscard]] constexpr bool is_zettabyte() const noexcept requires(U == unit_system::si) { return is(unit::z); }
    [[nodiscard]] constexpr bool is_yottabyte() const noexcept requires(U == unit_system::si) { return is(unit::y); }
    [[nodiscard]] constexpr bool is_ronnabyte() const noexcept requires(U == unit_system::si) { return is(unit::r); }
    [[nodiscard]] constexpr bool is_quettabyte() const noexcept requires(U == unit_system::si) { return is(unit::q); }
    // clang-format on

    /**
     * @brief Size with unit suffix.
     * @param[in] precision number of decimal places, ignored for bytes
     */
    [[nodiscard]] std::string
    format(ztd::u32 precision = 1_u32) const noexcept
    {
        static constexpr auto labels = []() -> std::array<std::string_view, 11>
        {
            if constexpr (U == unit_system::iec)
            {
                return {"B", "KiB", "MiB", "GiB", "TiB", "PiB", "EiB", "ZiB", "YiB", "RiB", "QiB"};
            }
            else
            {
                return {"B", "kB", "MB", "GB", "TB", "PB", "EB", "ZB", "YB", "RB", "QB"};
            }
        }();

        const auto mag = magnitude();
        return std::format("{:.{}f} {}",
                           static_cast<double>(bytes()) / static_cast<double>(mag.divisor.data()),
                           mag.index == 0_usize ? 0 : precision.data(),
                           labels.at(mag.index.data()));
    }

    [[nodiscard]] constexpr auto
    as_iec() const noexcept
        requires(U == unit_system::si)
    {
        return byte_size<unit_system::iec>(value_);
    }

    [[nodiscard]] constexpr auto
    as_si() const noexcept
        requires(U == unit_system::iec)
    {
        return byte_size<unit_system::si>(value_);
    }

    [[nodiscard]] constexpr auto
    bytes() const noexcept
    {
        return value_.data();
    }

  private:
    enum class unit : std::uint8_t
    {
        b, // byte
        k, // IEC kibibyte / SI kilobyte
        m, // IEC mebibyte / SI megabyte
        g, // IEC gibibyte / SI gigabyte
        t, // IEC tebibyte / SI terabyte
        p, // IEC pebibyte / SI petabyte
        e, // IEC exbibyte / SI exabyte
        z, // IEC zebibyte / SI zettabyte
        y, // IEC yobibyte / SI yottabyte
        r, // IEC robibyte / SI ronnabyte
        q, // IEC quebibyte / SI quettabyte
    };

    struct magnitude_info final
    {
        ztd::usize index; // unit
        ztd::u64 divisor; // bytes in that unit
    };

    [[nodiscard]] constexpr magnitude_info
    magnitude() const noexcept
    {
        constexpr auto step = ztd::u64(S);

        magnitude_info result{0_usize, 1_u64};
        while (value_ / result.divisor >= step)
        {
            result.divisor *= step;
            result.index += 1_usize;
        }
        return result;
    }

    [[nodiscard]] constexpr bool
    is(const unit u) const noexcept
    {
        return magnitude().index == ztd::usize(std::to_underlying(u));
    }

    ztd::u64 value_ = 0_u64;
};

using iec_size = byte_size<unit_system::iec>;
using si_size = byte_size<unit_system::si>;

using byte_iec [[deprecated("help: use ztd::iec_size")]] = iec_size;
using byte_si [[deprecated("help: use ztd::si_size")]] = si_size;

[[nodiscard]] inline std::string
format_filesize(const ztd::u64 size_in_bytes, const unit_system u = unit_system::iec,
                const ztd::u32 precision = 1_u32) noexcept
{
    return u == unit_system::iec ? iec_size(size_in_bytes).format(precision)
                                 : si_size(size_in_bytes).format(precision);
}

namespace detail
{
[[nodiscard]] consteval ztd::u64
size_literal(ztd::u64 value, ztd::u64 step, ztd::u32 exponent)
{
    return value.strict_mul(step.strict_pow(exponent));
}
} // namespace detail

// clang-format off
namespace literals::iec_size_literals
{
consteval iec_size operator""_B(unsigned long long v)   { return iec_size{detail::size_literal(v, 1024, 0)}; }
consteval iec_size operator""_KiB(unsigned long long v) { return iec_size{detail::size_literal(v, 1024, 1)}; }
consteval iec_size operator""_MiB(unsigned long long v) { return iec_size{detail::size_literal(v, 1024, 2)}; }
consteval iec_size operator""_GiB(unsigned long long v) { return iec_size{detail::size_literal(v, 1024, 3)}; }
consteval iec_size operator""_TiB(unsigned long long v) { return iec_size{detail::size_literal(v, 1024, 4)}; }
consteval iec_size operator""_PiB(unsigned long long v) { return iec_size{detail::size_literal(v, 1024, 5)}; }
consteval iec_size operator""_EiB(unsigned long long v) { return iec_size{detail::size_literal(v, 1024, 6)}; }
consteval iec_size operator""_ZiB(unsigned long long v) { return iec_size{detail::size_literal(v, 1024, 7)}; }
consteval iec_size operator""_YiB(unsigned long long v) { return iec_size{detail::size_literal(v, 1024, 8)}; }
consteval iec_size operator""_RiB(unsigned long long v) { return iec_size{detail::size_literal(v, 1024, 9)}; }
consteval iec_size operator""_QiB(unsigned long long v) { return iec_size{detail::size_literal(v, 1024, 10)}; }
} // namespace byte_iec_literals

namespace literals::si_size_literals
{
consteval si_size operator""_B(unsigned long long v)  { return si_size{detail::size_literal(v, 1000, 0)}; }
consteval si_size operator""_kB(unsigned long long v) { return si_size{detail::size_literal(v, 1000, 1)}; }
consteval si_size operator""_MB(unsigned long long v) { return si_size{detail::size_literal(v, 1000, 2)}; }
consteval si_size operator""_GB(unsigned long long v) { return si_size{detail::size_literal(v, 1000, 3)}; }
consteval si_size operator""_TB(unsigned long long v) { return si_size{detail::size_literal(v, 1000, 4)}; }
consteval si_size operator""_PB(unsigned long long v) { return si_size{detail::size_literal(v, 1000, 5)}; }
consteval si_size operator""_EB(unsigned long long v) { return si_size{detail::size_literal(v, 1000, 6)}; }
consteval si_size operator""_ZB(unsigned long long v) { return si_size{detail::size_literal(v, 1000, 7)}; }
consteval si_size operator""_YB(unsigned long long v) { return si_size{detail::size_literal(v, 1000, 8)}; }
consteval si_size operator""_RB(unsigned long long v) { return si_size{detail::size_literal(v, 1000, 9)}; }
consteval si_size operator""_QB(unsigned long long v) { return si_size{detail::size_literal(v, 1000, 10)}; }
} // namespace byte_si_literals
// clang-format on

namespace [[deprecated("help: use literals::iec_size_literals")]] byte_iec_literals
{
using namespace literals::iec_size_literals;
}

namespace [[deprecated("help: use literals::si_size_literals")]] byte_si_literals
{
using namespace literals::si_size_literals;
}
} // namespace ztd

template<ztd::unit_system U, std::size_t S>
struct std::formatter<ztd::byte_size<U, S>> : std::formatter<std::string>
{
    auto
    format(const ztd::byte_size<U, S>& obj, format_context& ctx) const
    {
        return std::formatter<std::string>::format(obj.format(), ctx);
    }
};
