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
#include <memory>
#include <thread>
#include <type_traits>
#include <vector>

#include <cstdint>

#include "clock/manual.hxx"

#include "ztd/detail/stopwatch/scoped-stopwatch.hxx"

#include <catch2/catch_test_macros.hpp>

namespace test
{
using scoped_stopwatch = ztd::basic_scoped_stopwatch<test::manual_clock>;
using reports_type = std::vector<manual_clock::duration>;

static reports_type function_pointer_reports;

static void
record_to_global(test::manual_clock::duration d) noexcept
{
    function_pointer_reports.push_back(d);
}
} // namespace test

using namespace std::chrono_literals;

TEST_CASE_METHOD(test::clock_fixture, "scoped_stopwatch callback", "[stopwatch]")
{
    test::reports_type reports;
    auto record = [&](test::manual_clock::duration d) noexcept { reports.push_back(d); };

    SECTION("not called while alive")
    {
        const test::scoped_stopwatch timer{record};
        test::manual_clock::advance(5ms);
        CHECK(reports.empty());
    }

    SECTION("called once on scope exit")
    {
        {
            const test::scoped_stopwatch timer{record};
            test::manual_clock::advance(5ms);
        }
        REQUIRE(reports.size() == 1);
        CHECK(reports[0] == 5ms);
    }
}

TEST_CASE_METHOD(test::clock_fixture, "scoped_stopwatch callable types", "[stopwatch]")
{
    test::reports_type reports;

    SECTION("lvalue lambda")
    {
        auto record = [&](test::manual_clock::duration d) noexcept { reports.push_back(d); };
        {
            const test::scoped_stopwatch timer{record};
            test::manual_clock::advance(2ms);
        }
        REQUIRE(reports.size() == 1);
        CHECK(reports[0] == 2ms);
    }

    SECTION("rvalue lambda")
    {
        {
            const test::scoped_stopwatch timer{[&](test::manual_clock::duration d) noexcept
                                               { reports.push_back(d); }};
            test::manual_clock::advance(4ms);
        }
        REQUIRE(reports.size() == 1);
        CHECK(reports[0] == 4ms);
    }

    SECTION("move only")
    {
        std::int64_t seen = 0;
        {
            const test::scoped_stopwatch timer{[&seen, owned = std::make_unique<std::int64_t>(0)](
                                                   test::manual_clock::duration d) noexcept
                                               {
                                                   *owned = d.count();
                                                   seen = *owned;
                                               }};
            test::manual_clock::advance(9ns);
        }
        CHECK(seen == 9);
    }

    SECTION("function pointer")
    {
        test::function_pointer_reports.clear();
        {
            const test::scoped_stopwatch timer{&test::record_to_global};
            test::manual_clock::advance(6ms);
        }
        REQUIRE(test::function_pointer_reports.size() == 1);
        CHECK(test::function_pointer_reports[0] == 6ms);
    }
}

TEST_CASE_METHOD(test::clock_fixture, "scoped_stopwatch nested", "[stopwatch]")
{
    test::reports_type reports;
    auto record = [&](test::manual_clock::duration d) noexcept { reports.push_back(d); };

    SECTION("nested")
    {
        {
            const test::scoped_stopwatch outer{record};
            test::manual_clock::advance(10ms);
            {
                const test::scoped_stopwatch inner{record};
                test::manual_clock::advance(5ms);
            }
            test::manual_clock::advance(10ms);
        }
        REQUIRE(reports.size() == 2);
        CHECK(reports[0] == 5ms);
        CHECK(reports[1] == 25ms);
    }

    SECTION("sequential")
    {
        for (std::int32_t i = 1; i <= 3; ++i)
        {
            const test::scoped_stopwatch timer{record};
            test::manual_clock::advance(std::chrono::milliseconds{i});
        }
        REQUIRE(reports.size() == 3);
        CHECK(reports[0] == 1ms);
        CHECK(reports[1] == 2ms);
        CHECK(reports[2] == 3ms);
    }
}

TEST_CASE_METHOD(test::clock_fixture, "scoped_stopwatch elapsed", "[stopwatch]")
{
    test::reports_type reports;
    const test::scoped_stopwatch timer{[&](test::manual_clock::duration d) noexcept
                                       { reports.push_back(d); }};

    CHECK(timer.elapsed() == 0ns);
    test::manual_clock::advance(3ms);
    CHECK(timer.elapsed() == 3ms);
}

TEST_CASE_METHOD(test::clock_fixture, "scoped_stopwatch constraints", "[stopwatch]")
{
    constexpr auto may_throw = [](test::manual_clock::duration) {};
    constexpr auto no_throw = [](test::manual_clock::duration) noexcept {};

    STATIC_CHECK(std::is_constructible_v<test::scoped_stopwatch, decltype(no_throw)>);
    STATIC_CHECK_FALSE(std::is_constructible_v<test::scoped_stopwatch, decltype(may_throw)>);
    STATIC_CHECK_FALSE(std::is_constructible_v<test::scoped_stopwatch, int>);
    STATIC_CHECK_FALSE(std::is_constructible_v<test::scoped_stopwatch, test::scoped_stopwatch&>);

    STATIC_CHECK_FALSE(std::is_copy_constructible_v<test::scoped_stopwatch>);
    STATIC_CHECK_FALSE(std::is_move_constructible_v<test::scoped_stopwatch>);
    STATIC_CHECK_FALSE(std::is_copy_assignable_v<test::scoped_stopwatch>);
    STATIC_CHECK_FALSE(std::is_move_assignable_v<test::scoped_stopwatch>);
}

TEST_CASE_METHOD(test::clock_fixture, "scoped_stopwatch real clock", "[stopwatch]")
{
    std::chrono::steady_clock::duration report{};
    {
        const ztd::scoped_stopwatch timer{[&](std::chrono::steady_clock::duration d) noexcept
                                          { report = d; }};
        std::this_thread::sleep_for(2ms);
    }
    CHECK(report >= 2ms);
}
