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

#pragma once

#include <csignal>
#include <cstdint>
#include <cstdio>

#include <sys/prctl.h>
#include <sys/wait.h>

#include <unistd.h>

namespace test
{
[[nodiscard]] bool
aborts(auto&& fn) noexcept
{
    const auto pid = ::fork();
    if (pid == 0)
    {
        ::prctl(PR_SET_DUMPABLE, 0);
        std::signal(SIGABRT, SIG_DFL); // drop Catch2 handler
        if (std::freopen("/dev/null", "w", stderr) == nullptr)
        {
            ::_exit(1);
        }
        fn();
        ::_exit(0);
    }

    std::int32_t status = 0;
    return pid > 0 && ::waitpid(pid, &status, 0) == pid && WIFSIGNALED(status) &&
           WTERMSIG(status) == SIGABRT;
}
} // namespace test
