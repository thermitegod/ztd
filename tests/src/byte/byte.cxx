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
#include <string_view>

#include <cstdint>

#include "utils/byte_size.hxx"

#include <catch2/catch_template_test_macros.hpp>
#include <catch2/generators/catch_generators.hpp>
#include <catch2/generators/catch_generators_range.hpp>

TEMPLATE_TEST_CASE("size construct", "[size]", test::iec, test::si)
{
    using byte = TestType::type;

    CHECK(byte{}.bytes() == 0u);
    CHECK(byte{std::uint8_t{200}}.bytes() == 200u);
    CHECK(byte{1024ull}.bytes() == 1024u);
    CHECK(byte{1024_u64}.bytes() == 1024u);

    byte copy;
    copy = byte{5u};
    CHECK(copy == byte{5u});
}

TEMPLATE_TEST_CASE("size arithmetic", "[size]", test::iec, test::si)
{
    using byte = TestType::type;

    byte value{100u};
    const byte other{30u};

    SECTION("add")
    {
        CHECK(value + other == byte{130u});
        value += other;
        CHECK(value == byte{130u});
        value += value;
        CHECK(value == byte{260u});
    }

    SECTION("subtract")
    {
        CHECK(value - other == byte{70u});
        value -= other;
        CHECK(value == byte{70u});
        value -= value;
        CHECK(value == byte{});
    }

    SECTION("mul")
    {
        CHECK(value * 3u == byte{300u});
        CHECK(value * 3_u64 == byte{300u});
        value *= 0u;
        CHECK(value == byte{});
    }

    SECTION("div")
    {
        CHECK(value / 3u == byte{33u});
        value /= 10u;
        CHECK(value == byte{10u});
    }

    SECTION("rem")
    {
        CHECK(value % 3u == byte{1u});
        value %= 30u;
        CHECK(value == byte{10u});
    }
}

TEMPLATE_TEST_CASE("size compare", "[size]", test::iec, test::si)
{
    using byte = TestType::type;

    const byte small{0u};
    const byte big{std::numeric_limits<std::uint64_t>::max()};

    CHECK(small == small);
    CHECK(small != big);
    CHECK(small < big);
    CHECK(small <= big);
    CHECK(big > small);
    CHECK(big >= small);
    CHECK(small.min(big) == small);
    CHECK(big.min(small) == small);
    CHECK(small.max(big) == big);
    CHECK(big.max(small) == big);
}

TEMPLATE_TEST_CASE("size units", "[size]", test::iec, test::si)
{
    using byte = TestType::type;

    const auto index = GENERATE(range(std::size_t{0}, TestType::labels.size()));
    std::uint64_t unit = 1;
    for (std::size_t i = 0; i < index; ++i)
    {
        unit *= TestType::step;
    }
    CAPTURE(index, unit);

    const byte value{unit};
    const auto flags = TestType::units(value);
    for (std::size_t i = 0; i < flags.size(); ++i)
    {
        CAPTURE(i);
        CHECK(flags[i] == (i == index));
    }

    const auto label = TestType::labels[index];
    for (std::uint32_t precision = 0; precision < 4; ++precision)
    {
        const std::string_view decimals =
            index == 0 || precision == 0 ? "" : std::string_view(".000").substr(0, precision + 1);
        CHECK(value.format(ztd::u32{precision}) == std::format("1{} {}", decimals, label));
    }

    if (index > 0)
    {
        CHECK(TestType::units(byte{unit - 1})[index - 1]);
    }
}

TEMPLATE_TEST_CASE("size format limits", "[size]", test::iec, test::si)
{
    using byte = TestType::type;
    constexpr auto step = TestType::step;

    CHECK(byte{}.format() == "0 B");

    CHECK(byte{step * step + step - 1}.format(3_u32) ==
          std::format("1.001 {}", TestType::labels[2]));

    const byte max{std::numeric_limits<std::uint64_t>::max()};
    CHECK(max.format() == (step == 1024 ? "16.0 EiB" : "18.4 EB"));
}

TEST_CASE("size format sizes", "[size]")
{
    const auto [size, iec, si] = GENERATE(table<std::uint64_t, std::string_view, std::string_view>({
        {360, "360 B", "360 B"},
        {19260, "18.8 KiB", "19.3 kB"},
        {942819, "920.7 KiB", "942.8 kB"},
        {4488998912, "4.2 GiB", "4.5 GB"},
        {5973753856, "5.6 GiB", "6.0 GB"},
        {12544835584, "11.7 GiB", "12.5 GB"},
        {111031328768, "103.4 GiB", "111.0 GB"},
        {249008676864, "231.9 GiB", "249.0 GB"},
    }));
    CAPTURE(size);

    CHECK(ztd::iec_size{size}.format() == iec);
    CHECK(ztd::si_size{size}.format() == si);
    CHECK(std::format("{}", ztd::iec_size{size}) == iec);
    CHECK(std::format("{}", ztd::si_size{size}) == si);
    CHECK(ztd::format_filesize(ztd::u64{size}) == iec);
    CHECK(ztd::format_filesize(ztd::u64{size}, ztd::unit_system::si) == si);
}

TEST_CASE("size formatter spec", "[size]")
{
    CHECK(std::format("{:>8}", ztd::si_size{1000u}) == "  1.0 kB");
}

TEST_CASE("size conversion", "[size]")
{
    CHECK(ztd::iec_size{1000000u}.as_si() == ztd::si_size{1000000u});
    CHECK(ztd::si_size{1048576u}.as_iec() == ztd::iec_size{1048576u});
}
