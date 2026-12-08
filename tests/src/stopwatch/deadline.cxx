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

#include <chrono>
#include <ratio>
#include <thread>

#include <cstdint>

#include "clock/manual.hxx"

#include "ztd/detail/stopwatch/deadline.hxx"

#include <catch2/catch_test_macros.hpp>
#include <catch2/generators/catch_generators.hpp>

namespace test
{
using deadline = ztd::basic_deadline<test::manual_clock>;
}

using namespace std::chrono_literals;

TEST_CASE_METHOD(test::clock_fixture, "deadline construct", "[stopwatch]")
{
    SECTION("not expired")
    {
        const test::deadline d{100ms};
        CHECK_FALSE(d.expired());
        CHECK(d.remaining() == 100ms);
    }

    SECTION("expiry is now plus the timeout")
    {
        test::manual_clock::advance(1s);
        const test::deadline d{100ms};
        CHECK(d.expiry() == test::manual_clock::now() + 100ms);
    }
}

TEST_CASE_METHOD(test::clock_fixture, "deadline over time", "[stopwatch]")
{
    const test::deadline d{100ms};

    SECTION("before")
    {
        test::manual_clock::advance(99ms);
        CHECK_FALSE(d.expired());
        CHECK(d.remaining() == 1ms);
    }

    SECTION("at the deadline")
    {
        test::manual_clock::advance(100ms);
        CHECK(d.expired());
        CHECK(d.remaining() == 0ns);
    }

    SECTION("stays expired")
    {
        test::manual_clock::advance(100ms);
        test::manual_clock::advance(1h);
        CHECK(d.expired());
        CHECK(d.remaining() == 0ns);
    }

    SECTION("remaining decreases")
    {
        test::manual_clock::advance(30ms);
        CHECK(d.remaining() == 70ms);
        test::manual_clock::advance(30ms);
        CHECK(d.remaining() == 40ms);
    }
}

TEST_CASE_METHOD(test::clock_fixture, "deadline timeout types", "[stopwatch]")
{
    SECTION("coarser unit")
    {
        const test::deadline d{2s};
        CHECK(d.remaining() == 2000ms);
    }

    SECTION("clock duration")
    {
        const test::deadline d{test::manual_clock::duration{7}};
        CHECK(d.remaining() == 7ns);
    }

    SECTION("floating point")
    {
        const test::deadline d{1.5s};
        CHECK(d.remaining() == 1500ms);
    }

    SECTION("finer unit rounds up")
    {
        const test::deadline d{std::chrono::duration<std::int64_t, std::pico>{1500}};
        CHECK(d.remaining() == 2ns);
    }
}

TEST_CASE_METHOD(test::clock_fixture, "deadline zero and negative", "[stopwatch]")
{
    const auto timeout = GENERATE(0ns, -1ns, -5s);
    const test::deadline d{timeout};

    CHECK(d.expired());
    CHECK(d.remaining() == 0ns);
}

TEST_CASE_METHOD(test::clock_fixture, "deadline saturates", "[stopwatch]")
{
    test::manual_clock::advance(10s);

    const test::deadline d{test::manual_clock::duration::max()};
    CHECK(d.expiry() == test::manual_clock::time_point::max());
    CHECK_FALSE(d.expired());

    test::manual_clock::advance(24h * 365 * 100);
    CHECK_FALSE(d.expired());
}

TEST_CASE_METHOD(test::clock_fixture, "deadline at", "[stopwatch]")
{
    SECTION("future")
    {
        const auto d = test::deadline::at(test::manual_clock::now() + 10ms);
        CHECK(d.expiry() == test::manual_clock::now() + 10ms);
        CHECK_FALSE(d.expired());

        test::manual_clock::advance(10ms);
        CHECK(d.expired());
    }

    SECTION("now")
    {
        CHECK(test::deadline::at(test::manual_clock::now()).expired());
    }

    SECTION("past")
    {
        test::manual_clock::advance(10ms);
        const auto d = test::deadline::at(test::manual_clock::time_point{5ms});
        CHECK(d.expired());
        CHECK(d.remaining() == 0ns);
    }
}

TEST_CASE_METHOD(test::clock_fixture, "deadline never", "[stopwatch]")
{
    const auto d = test::deadline::never();

    CHECK_FALSE(d.expired());
    CHECK(d.expiry() == test::manual_clock::time_point::max());

    test::manual_clock::advance(1000h);
    CHECK_FALSE(d.expired());
    CHECK(d.remaining() > 1h);
}

TEST_CASE_METHOD(test::clock_fixture, "deadline real clock", "[stopwatch]")
{
    CHECK_FALSE(ztd::deadline{1h}.expired());
    CHECK(ztd::deadline{0ms}.expired());
    CHECK_FALSE(ztd::deadline::never().expired());

    const ztd::deadline d{1ms};
    std::this_thread::sleep_for(3ms);
    CHECK(d.expired());
    CHECK(d.remaining() == 0ns);
}
