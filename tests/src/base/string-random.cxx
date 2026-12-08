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
#include <set>
#include <string>
#include <string_view>

#include <cstddef>

#include "utils/random.hxx"

#include "ztd/detail/string_random.hxx"

#include <catch2/catch_test_macros.hpp>
#include <catch2/generators/catch_generators.hpp>

namespace test
{
constexpr std::string_view hex = "0123456789ABCDEF";
}

TEST_CASE("random string default length", "[random]")
{
    CHECK(ztd::random<std::string>().size() == 10);
}

TEST_CASE("random string length", "[random]")
{
    const auto length = GENERATE(0uz, 1uz, 7uz, 8uz, 9uz, 16uz, 200uz);
    CAPTURE(length);

    CHECK(ztd::random<std::string>(ztd::usize{length}).size() == length);
}

TEST_CASE("random string characters", "[random]")
{
    const auto str = ztd::random<std::string>(2000_usize);

    REQUIRE(str.size() == 2000);
    CHECK(std::ranges::all_of(str, [](const char c) { return test::hex.contains(c); }));

    for (const char digit : test::hex)
    {
        CAPTURE(digit);
        CHECK(str.contains(digit));
    }
}

TEST_CASE("random string differs", "[random]")
{
    const auto values = test::distinct([] { return ztd::random<std::string>(32_usize); }, 100);
    CHECK(values.size() == 100);
}
