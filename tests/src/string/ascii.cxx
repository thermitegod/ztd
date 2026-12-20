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

#include <algorithm>
#include <array>
#include <string_view>

#include <cstddef>

#include "ztd/detail/string/ascii.hxx"

#include <catch2/catch_test_macros.hpp>
#include <catch2/generators/catch_generators.hpp>
#include <catch2/generators/catch_generators_range.hpp>

namespace test
{
struct byte_set final
{
    std::array<bool, 256> members{};

    [[nodiscard]] constexpr bool
    contains(const char c) const noexcept
    {
        return members[static_cast<unsigned char>(c)];
    }
};

[[nodiscard]] static constexpr byte_set
chars(const std::string_view str) noexcept
{
    byte_set set;
    for (const char c : str)
    {
        set.members[static_cast<unsigned char>(c)] = true;
    }
    return set;
}

[[nodiscard]] static constexpr byte_set
codes(const std::size_t first, const std::size_t last) noexcept
{
    byte_set set;
    for (std::size_t i = first; i <= last; ++i)
    {
        set.members[i] = true;
    }
    return set;
}

[[nodiscard]] constexpr byte_set
operator|(byte_set lhs, const byte_set& rhs) noexcept
{
    for (std::size_t i = 0; i < lhs.members.size(); ++i)
    {
        lhs.members[i] = lhs.members[i] || rhs.members[i];
    }
    return lhs;
}

inline constexpr std::string_view upper = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
inline constexpr std::string_view lower = "abcdefghijklmnopqrstuvwxyz";

struct predicate final
{
    std::string_view name;
    bool (*function)(char) noexcept;
    byte_set expected;
};

inline constexpr auto alphabetic = chars(upper) | chars(lower);
inline constexpr auto alphanumeric = alphabetic | chars("0123456789");
inline constexpr auto punctuation = chars("!\"#$%&'()*+,-./:;<=>?@[\\]^_`{|}~");

inline constexpr std::array predicates{
    predicate{"is_ascii", ztd::is_ascii, codes(0, 127)},
    predicate{"is_ascii_uppercase", ztd::is_ascii_uppercase, chars(upper)},
    predicate{"is_ascii_lowercase", ztd::is_ascii_lowercase, chars(lower)},
    predicate{"is_ascii_alphabetic", ztd::is_ascii_alphabetic, alphabetic},
    predicate{"is_ascii_digit", ztd::is_ascii_digit, chars("0123456789")},
    predicate{"is_ascii_octdigit", ztd::is_ascii_octdigit, chars("01234567")},
    predicate{"is_ascii_hexdigit", ztd::is_ascii_hexdigit, chars("0123456789abcdefABCDEF")},
    predicate{"is_ascii_alphanumeric", ztd::is_ascii_alphanumeric, alphanumeric},
    predicate{"is_ascii_punctuation", ztd::is_ascii_punctuation, punctuation},
    predicate{"is_ascii_graphic", ztd::is_ascii_graphic, codes(33, 126)},
    predicate{"is_ascii_whitespace", ztd::is_ascii_whitespace, chars(" \t\n\f\r")},
    predicate{"is_ascii_control", ztd::is_ascii_control, codes(0, 31) | codes(127, 127)},
};

[[nodiscard]] static constexpr char
byte(const std::size_t value) noexcept
{
    return static_cast<char>(value);
}

[[nodiscard]] static constexpr char
expected_uppercase(const char c) noexcept
{
    const auto pos = lower.find(c);
    return pos == std::string_view::npos ? c : upper[pos];
}

[[nodiscard]] static constexpr char
expected_lowercase(const char c) noexcept
{
    const auto pos = upper.find(c);
    return pos == std::string_view::npos ? c : lower[pos];
}

[[nodiscard]] static constexpr bool
predicates_correct() noexcept
{
    return std::ranges::all_of(predicates,
                               [](const predicate& p)
                               {
                                   for (std::size_t i = 0; i < 256; ++i)
                                   {
                                       if (p.function(byte(i)) != p.expected.contains(byte(i)))
                                       {
                                           return false;
                                       }
                                   }
                                   return true;
                               });
}

[[nodiscard]] static constexpr bool
conversions_correct() noexcept
{
    for (std::size_t i = 0; i < 256; ++i)
    {
        const char c = byte(i);

        auto up = c;
        ztd::make_ascii_uppercase(up);
        auto down = c;
        ztd::make_ascii_lowercase(down);

        if (ztd::to_ascii_uppercase(c) != expected_uppercase(c) || up != expected_uppercase(c) ||
            ztd::to_ascii_lowercase(c) != expected_lowercase(c) || down != expected_lowercase(c))
        {
            return false;
        }
    }
    return true;
}
} // namespace test

TEST_CASE("ascii predicates", "[ascii]")
{
    const auto& predicate = GENERATE(from_range(test::predicates));
    CAPTURE(predicate.name);

    for (std::size_t i = 0; i < 256; ++i)
    {
        const char c = test::byte(i);
        CAPTURE(i);
        CHECK(predicate.function(c) == predicate.expected.contains(c));
    }
}

TEST_CASE("ascii non ascii bytes", "[ascii]")
{
    for (std::size_t i = 128; i < 256; ++i)
    {
        const char c = test::byte(i);
        CAPTURE(i);

        CHECK_FALSE(ztd::is_ascii(c));
        CHECK_FALSE(ztd::is_ascii_alphanumeric(c));
        CHECK_FALSE(ztd::is_ascii_graphic(c));
        CHECK_FALSE(ztd::is_ascii_punctuation(c));
        CHECK_FALSE(ztd::is_ascii_whitespace(c));
        CHECK_FALSE(ztd::is_ascii_control(c));
        CHECK(ztd::to_ascii_uppercase(c) == c);
        CHECK(ztd::to_ascii_lowercase(c) == c);
    }
}

TEST_CASE("ascii rust examples", "[ascii]")
{
    CHECK(ztd::is_ascii('a'));
    CHECK_FALSE(ztd::is_ascii(test::byte(150)));

    CHECK(ztd::is_ascii_octdigit('0'));
    CHECK(ztd::is_ascii_octdigit('7'));
    CHECK_FALSE(ztd::is_ascii_octdigit('9'));

    CHECK(ztd::is_ascii_punctuation('%'));
    CHECK_FALSE(ztd::is_ascii_punctuation(' '));

    CHECK(ztd::is_ascii_graphic('%'));
    CHECK_FALSE(ztd::is_ascii_graphic(' '));

    CHECK(ztd::is_ascii_control('\n'));
    CHECK(ztd::is_ascii_control('\x1b'));
    CHECK(ztd::is_ascii_control('\x7f'));
    CHECK_FALSE(ztd::is_ascii_control(' '));
}

TEST_CASE("ascii whitespace", "[ascii]")
{
    CHECK(ztd::is_ascii_whitespace(' '));
    CHECK(ztd::is_ascii_whitespace('\t'));
    CHECK(ztd::is_ascii_whitespace('\n'));
    CHECK(ztd::is_ascii_whitespace('\f'));
    CHECK(ztd::is_ascii_whitespace('\r'));
    // not whitespace
    CHECK_FALSE(ztd::is_ascii_whitespace('\v'));
    CHECK(ztd::is_ascii_control('\v'));
}

TEST_CASE("ascii case conversion", "[ascii]")
{
    for (std::size_t i = 0; i < 256; ++i)
    {
        const char c = test::byte(i);
        CAPTURE(i);

        CHECK(ztd::to_ascii_uppercase(c) == test::expected_uppercase(c));
        CHECK(ztd::to_ascii_lowercase(c) == test::expected_lowercase(c));

        auto up = c;
        ztd::make_ascii_uppercase(up);
        CHECK(up == test::expected_uppercase(c));

        auto down = c;
        ztd::make_ascii_lowercase(down);
        CHECK(down == test::expected_lowercase(c));
    }
}

TEST_CASE("ascii case conversion examples", "[ascii]")
{
    CHECK(ztd::to_ascii_uppercase('a') == 'A');
    CHECK(ztd::to_ascii_uppercase('A') == 'A');
    CHECK(ztd::to_ascii_uppercase('1') == '1');
    CHECK(ztd::to_ascii_uppercase('`') == '`');
    CHECK(ztd::to_ascii_uppercase('{') == '{');
    CHECK(ztd::to_ascii_lowercase('A') == 'a');
    CHECK(ztd::to_ascii_lowercase('a') == 'a');
    CHECK(ztd::to_ascii_lowercase('@') == '@');
    CHECK(ztd::to_ascii_lowercase('[') == '[');

    char byte = 'a';
    ztd::make_ascii_uppercase(byte);
    CHECK(byte == 'A');
    ztd::make_ascii_lowercase(byte);
    CHECK(byte == 'a');
}

TEST_CASE("ascii eq_ignore_ascii_case", "[ascii]")
{
    const auto [a, b, equal] = GENERATE(table<char, char, bool>({
        {'a', 'a', true},
        {'a', 'A', true},
        {'A', 'a', true},
        {'Z', 'z', true},
        {'a', 'b', false},
        {'1', '1', true},
        {'1', '!', false},
        {'@', '`', false},
        {'[', '{', false},
        {test::byte(0xC1), test::byte(0xE1), false},
        {test::byte(0xC1), test::byte(0xC1), true},
    }));
    CAPTURE(a, b);

    CHECK(ztd::eq_ignore_ascii_case(a, b) == equal);
    CHECK(ztd::eq_ignore_ascii_case(b, a) == equal);
}

TEST_CASE("ascii eq_ignore_ascii_case all pairs", "[ascii]")
{
    std::size_t bad = 0;
    for (std::size_t i = 0; i < 256; ++i)
    {
        for (std::size_t j = 0; j < 256; ++j)
        {
            const char a = test::byte(i);
            const char b = test::byte(j);
            bad += ztd::eq_ignore_ascii_case(a, b) !=
                   (test::expected_lowercase(a) == test::expected_lowercase(b));
        }
    }
    CHECK(bad == 0);
}

TEST_CASE("ascii constexpr support", "[ascii]")
{
    STATIC_CHECK(test::predicates_correct());
    STATIC_CHECK(test::conversions_correct());
    STATIC_CHECK(ztd::eq_ignore_ascii_case('q', 'Q'));
}
