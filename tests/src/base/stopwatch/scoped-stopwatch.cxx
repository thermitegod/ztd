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
#include <memory>
#include <vector>

#include <doctest/doctest.h>

#include "clock/manual.hxx"
#include "ztd/detail/stopwatch/scoped-stopwatch.hxx"

using namespace std::chrono_literals;

using scoped_stopwatch_test = ztd::basic_scoped_stopwatch<manual_clock>;

namespace
{
std::vector<manual_clock::duration> function_pointer_reports;

void
record_to_global(manual_clock::duration d) noexcept
{
    function_pointer_reports.push_back(d);
}
} // namespace

TEST_SUITE("scoped_stopwatch")
{
    TEST_CASE("callback")
    {
        manual_clock::reset();
        std::vector<manual_clock::duration> reports;
        auto record = [&](manual_clock::duration d) noexcept { reports.push_back(d); };

        SUBCASE("scope alive")
        {
            scoped_stopwatch_test timer{record};
            manual_clock::advance(5ms);
            CHECK(reports.empty());
        }

        SUBCASE("scope exit with the elapsed time")
        {
            {
                scoped_stopwatch_test timer{record};
                manual_clock::advance(5ms);
            }
            REQUIRE(reports.size() == 1);
            CHECK(reports[0] == 5ms);
        }
    }

    TEST_CASE("callbacks")
    {
        manual_clock::reset();
        std::vector<manual_clock::duration> reports;

        SUBCASE("lvalue callback")
        {
            auto record = [&](manual_clock::duration d) noexcept { reports.push_back(d); };
            {
                scoped_stopwatch_test timer{record};
                manual_clock::advance(2ms);
            }
            REQUIRE(reports.size() == 1);
            CHECK(reports[0] == 2ms);
        }

        SUBCASE("rvalue lambda")
        {
            {
                scoped_stopwatch_test timer{[&](manual_clock::duration d) noexcept
                                            { reports.push_back(d); }};
                manual_clock::advance(4ms);
            }
            REQUIRE(reports.size() == 1);
            CHECK(reports[0] == 4ms);
        }

        SUBCASE("move only callback")
        {
            int seen = 0;
            {
                scoped_stopwatch_test timer{[&seen, owned = std::make_unique<std::int32_t>(0)](
                                                manual_clock::duration d) noexcept
                                            {
                                                *owned = static_cast<std::int32_t>(d.count());
                                                seen = *owned;
                                            }};
                manual_clock::advance(9ns);
            }
            CHECK(seen == 9);
        }

        SUBCASE("function pointer")
        {
            function_pointer_reports.clear();
            {
                scoped_stopwatch_test timer{&record_to_global};
                manual_clock::advance(6ms);
            }
            REQUIRE(function_pointer_reports.size() == 1);
            CHECK(function_pointer_reports[0] == 6ms);
        }
    }

    TEST_CASE("nested and sequential scopes")
    {
        manual_clock::reset();
        std::vector<manual_clock::duration> reports;
        auto record = [&](manual_clock::duration d) noexcept { reports.push_back(d); };

        SUBCASE("nested timers")
        {
            {
                scoped_stopwatch_test outer{record};
                manual_clock::advance(10ms);
                {
                    scoped_stopwatch_test inner{record};
                    manual_clock::advance(5ms);
                }
                manual_clock::advance(10ms);
            }
            REQUIRE(reports.size() == 2);
            CHECK(reports[0] == 5ms);
            CHECK(reports[1] == 25ms);
        }

        SUBCASE("sequential timers")
        {
            for (int i = 1; i <= 3; ++i)
            {
                scoped_stopwatch_test timer{record};
                manual_clock::advance(std::chrono::milliseconds{i});
            }
            REQUIRE(reports.size() == 3);
            CHECK(reports[0] == 1ms);
            CHECK(reports[1] == 2ms);
            CHECK(reports[2] == 3ms);
        }
    }

    TEST_CASE("elapsed")
    {
        manual_clock::reset();
        std::vector<manual_clock::duration> reports;
        auto record = [&](manual_clock::duration d) noexcept { reports.push_back(d); };

        scoped_stopwatch_test timer{record};
        CHECK(timer.elapsed() == 0ns);

        manual_clock::advance(3ms);
        CHECK(timer.elapsed() == 3ms);
    }
}
