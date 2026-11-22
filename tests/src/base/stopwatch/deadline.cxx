/**
 * Copyright (C) 2026 Brandon Zorn <brandonzorn@cock.li>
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

#include <doctest/doctest.h>

#include "clock/manual.hxx"
#include "ztd/detail/stopwatch/deadline.hxx"

using namespace std::chrono_literals;

using deadline_test = ztd::basic_deadline<manual_clock>;

TEST_SUITE("basic_deadline")
{
    TEST_CASE("constructor")
    {
        manual_clock::reset();

        SUBCASE("not expired")
        {
            deadline_test d{100ms};
            CHECK_FALSE(d.expired());
        }

        SUBCASE("remaining equal to timeout")
        {
            deadline_test d{100ms};
            CHECK(d.remaining() == 100ms);
        }

        SUBCASE("expiry is now plus the timeout")
        {
            manual_clock::advance(1s);
            deadline_test d{100ms};
            CHECK(d.expiry() == manual_clock::now() + 100ms);
        }
    }

    TEST_CASE("expiry over time")
    {
        manual_clock::reset();
        deadline_test d{100ms};

        SUBCASE("not expired")
        {
            manual_clock::advance(99ms);
            CHECK_FALSE(d.expired());
            CHECK(d.remaining() == 1ms);
        }

        SUBCASE("expired at deadline")
        {
            manual_clock::advance(100ms);
            CHECK(d.expired());
            CHECK(d.remaining() == 0ns);
        }

        SUBCASE("stays expired")
        {
            manual_clock::advance(100ms);
            manual_clock::advance(1h);
            CHECK(d.expired());
        }

        SUBCASE("remaining decreases")
        {
            manual_clock::advance(30ms);
            CHECK(d.remaining() == 70ms);
            manual_clock::advance(30ms);
            CHECK(d.remaining() == 40ms);
        }

        SUBCASE("remaining is zero after expiry")
        {
            manual_clock::advance(5s);
            CHECK(d.remaining() == 0ns);
        }
    }

    TEST_CASE("zero and negative timeouts")
    {
        manual_clock::reset();

        SUBCASE("zero timeout")
        {
            deadline_test d{0ns};
            CHECK(d.expired());
            CHECK(d.remaining() == 0ns);
        }

        SUBCASE("negative timeout")
        {
            deadline_test d{-5s};
            CHECK(d.expired());
            CHECK(d.remaining() == 0ns);
        }
    }

    TEST_CASE("at")
    {
        manual_clock::reset();

        SUBCASE("expires")
        {
            auto d = deadline_test::at(manual_clock::now() + 10ms);
            CHECK(d.expiry() == manual_clock::now() + 10ms);
            CHECK_FALSE(d.expired());

            manual_clock::advance(10ms);
            CHECK(d.expired());
        }

        SUBCASE("past time point is expired")
        {
            manual_clock::advance(10ms);
            auto d = deadline_test::at(manual_clock::time_point{5ms});
            CHECK(d.expired());
            CHECK(d.remaining() == 0ns);
        }
    }

    TEST_CASE("never")
    {
        manual_clock::reset();
        auto d = deadline_test::never();

        SUBCASE("not expired")
        {
            CHECK_FALSE(d.expired());
        }

        SUBCASE("expiry at time point")
        {
            CHECK(d.expiry() == manual_clock::time_point::max());
        }
    }
}
