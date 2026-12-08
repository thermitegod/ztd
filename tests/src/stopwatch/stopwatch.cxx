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
#include <thread>
#include <type_traits>

#include "clock/manual.hxx"

#include "ztd/detail/stopwatch/stopwatch.hxx"

#include <catch2/catch_test_macros.hpp>

namespace test
{
using stopwatch = ztd::basic_stopwatch<test::manual_clock>;
}

using namespace std::chrono_literals;

TEST_CASE_METHOD(test::clock_fixture, "stopwatch construct", "[stopwatch]")
{
    SECTION("default")
    {
        const test::stopwatch sw;
        CHECK_FALSE(sw.running());
        CHECK(sw.elapsed() == 0ns);
    }

    SECTION("no autostart")
    {
        const test::stopwatch sw;
        test::manual_clock::advance(10s);
        CHECK(sw.elapsed() == 0ns);
    }

    SECTION("started")
    {
        const auto sw = test::stopwatch::started();
        CHECK(sw.running());
        CHECK(sw.elapsed() == 0ns);

        test::manual_clock::advance(5ms);
        CHECK(sw.elapsed() == 5ms);
    }
}

TEST_CASE_METHOD(test::clock_fixture, "stopwatch start", "[stopwatch]")
{
    test::stopwatch sw;

    sw.start();
    CHECK(sw.running());

    test::manual_clock::advance(100ns);
    CHECK(sw.elapsed() == 100ns);
    test::manual_clock::advance(50ns);
    CHECK(sw.elapsed() == 150ns);

    SECTION("while running keeps the time")
    {
        sw.start();
        test::manual_clock::advance(10ns);
        CHECK(sw.elapsed() == 160ns);
    }
}

TEST_CASE_METHOD(test::clock_fixture, "stopwatch stop", "[stopwatch]")
{
    test::stopwatch sw;

    SECTION("freezes the time")
    {
        sw.start();
        test::manual_clock::advance(250ms);
        sw.stop();

        CHECK_FALSE(sw.running());
        CHECK(sw.elapsed() == 250ms);

        test::manual_clock::advance(10s);
        CHECK(sw.elapsed() == 250ms);
    }

    SECTION("when not running")
    {
        sw.stop();
        CHECK_FALSE(sw.running());
        CHECK(sw.elapsed() == 0ns);
    }

    SECTION("twice")
    {
        sw.start();
        test::manual_clock::advance(1ms);
        sw.stop();
        test::manual_clock::advance(1ms);
        sw.stop();
        CHECK(sw.elapsed() == 1ms);
    }
}

TEST_CASE_METHOD(test::clock_fixture, "stopwatch accumulate", "[stopwatch]")
{
    test::stopwatch sw;

    sw.start();
    test::manual_clock::advance(100ms);
    sw.stop();

    test::manual_clock::advance(5s);

    sw.start();
    test::manual_clock::advance(200ms);
    sw.stop();

    sw.start();
    test::manual_clock::advance(300ms);

    CHECK(sw.elapsed() == 600ms);
}

TEST_CASE_METHOD(test::clock_fixture, "stopwatch reset", "[stopwatch]")
{
    test::stopwatch sw;

    SECTION("stopped")
    {
        sw.start();
        test::manual_clock::advance(1s);
        sw.stop();

        sw.reset();
        CHECK(sw.elapsed() == 0ns);
        CHECK_FALSE(sw.running());
    }

    SECTION("running")
    {
        sw.start();
        test::manual_clock::advance(1s);

        sw.reset();
        CHECK(sw.elapsed() == 0ns);
        CHECK_FALSE(sw.running());
    }

    SECTION("reuse")
    {
        sw.start();
        test::manual_clock::advance(1s);
        sw.reset();

        sw.start();
        test::manual_clock::advance(2s);
        CHECK(sw.elapsed() == 2s);
    }
}

TEST_CASE_METHOD(test::clock_fixture, "stopwatch restart", "[stopwatch]")
{
    test::stopwatch sw;

    SECTION("running")
    {
        sw.start();
        test::manual_clock::advance(5ms);

        CHECK(sw.restart() == 5ms);
        CHECK(sw.running());
        CHECK(sw.elapsed() == 0ns);

        test::manual_clock::advance(2ms);
        CHECK(sw.elapsed() == 2ms);
    }

    SECTION("stopped with time")
    {
        sw.start();
        test::manual_clock::advance(5ms);
        sw.stop();
        test::manual_clock::advance(1s);

        CHECK(sw.restart() == 5ms);
        CHECK(sw.running());
        CHECK(sw.elapsed() == 0ns);
    }

    SECTION("never started")
    {
        test::manual_clock::advance(1s);

        CHECK(sw.restart() == 0ns);
        CHECK(sw.running());
    }

    SECTION("running with accumulated time")
    {
        sw.start();
        test::manual_clock::advance(3ms);
        sw.stop();
        sw.start();
        test::manual_clock::advance(4ms);

        CHECK(sw.restart() == 7ms);
    }
}

TEST_CASE_METHOD(test::clock_fixture, "stopwatch elapsed duration", "[stopwatch]")
{
    auto sw = test::stopwatch::started();
    test::manual_clock::advance(2500ms);

    CHECK(sw.elapsed<std::chrono::seconds>() == 2s);
    CHECK(sw.elapsed<std::chrono::milliseconds>() == 2500ms);
    CHECK(sw.elapsed<std::chrono::duration<double>>().count() == 2.5);

    STATIC_CHECK(
        std::is_same_v<decltype(sw.elapsed<std::chrono::seconds>()), std::chrono::seconds>);
}

TEST_CASE_METHOD(test::clock_fixture, "stopwatch traits", "[stopwatch]")
{
    STATIC_CHECK(std::is_copy_constructible_v<test::stopwatch>);
    STATIC_CHECK(std::is_nothrow_move_constructible_v<test::stopwatch>);
    STATIC_CHECK(std::is_same_v<ztd::stopwatch::clock, std::chrono::steady_clock>);
    STATIC_CHECK(std::is_same_v<test::stopwatch::duration, test::manual_clock::duration>);
}

TEST_CASE_METHOD(test::clock_fixture, "stopwatch real clock", "[stopwatch]")
{
    auto sw = ztd::stopwatch::started();
    std::this_thread::sleep_for(2ms);

    const auto first = sw.elapsed();
    const auto second = sw.elapsed();
    CHECK(first >= 2ms);
    CHECK(second >= first);

    sw.stop();
    const auto stopped = sw.elapsed();
    std::this_thread::sleep_for(1ms);
    CHECK(sw.elapsed() == stopped);
}
