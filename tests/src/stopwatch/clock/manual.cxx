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

#include "manual.hxx"

#include <catch2/catch_test_macros.hpp>

using namespace std::chrono_literals;

TEST_CASE_METHOD(test::clock_fixture, "manual_clock requirements", "[stopwatch]")
{
    STATIC_CHECK(std::chrono::is_clock_v<test::manual_clock>);
    STATIC_CHECK(test::manual_clock::is_steady);
}

TEST_CASE_METHOD(test::clock_fixture, "manual_clock now", "[stopwatch]")
{
    SECTION("starts at the epoch")
    {
        CHECK(test::manual_clock::now() == test::manual_clock::time_point{});
    }

    SECTION("does not move by itself")
    {
        const auto a = test::manual_clock::now();
        std::this_thread::sleep_for(10ms);
        CHECK(test::manual_clock::now() == a);
    }
}

TEST_CASE_METHOD(test::clock_fixture, "manual_clock advance", "[stopwatch]")
{
    SECTION("accumulates")
    {
        test::manual_clock::advance(1s);
        test::manual_clock::advance(250ms);
        test::manual_clock::advance(750ms);
        CHECK(test::manual_clock::now().time_since_epoch() == 2s);
    }

    SECTION("zero")
    {
        test::manual_clock::advance(500ms);
        test::manual_clock::advance(0ns);
        CHECK(test::manual_clock::now().time_since_epoch() == 500ms);
    }

    SECTION("units")
    {
        test::manual_clock::advance(1h);
        test::manual_clock::advance(30min);
        test::manual_clock::advance(std::chrono::days{1});
        test::manual_clock::advance(5us);
        CHECK(test::manual_clock::now().time_since_epoch() == 25h + 30min + 5us);
    }

    SECTION("floating point")
    {
        test::manual_clock::advance(1.5s);
        CHECK(test::manual_clock::now().time_since_epoch() == 1500ms);
    }
}

TEST_CASE_METHOD(test::clock_fixture, "manual_clock reset", "[stopwatch]")
{
    test::manual_clock::advance(10s);
    test::manual_clock::reset();
    CHECK(test::manual_clock::now() == test::manual_clock::time_point{});

    test::manual_clock::advance(1ms);
    CHECK(test::manual_clock::now().time_since_epoch() == 1ms);
}
