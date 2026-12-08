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

#include <array>
#include <utility>

#include <cstdint>

namespace test
{
struct div_row
{
    std::int32_t x;
    std::int32_t y;
    std::int32_t down; // div, div_down, divmod quotient
    std::int32_t up;
    std::int32_t floor;
    std::int32_t ceil;
    std::int32_t euclid;
    std::int32_t rem; // rem, divmod remainder
    std::int32_t rem_euclid;
};

// clang-format off
inline constexpr auto div_rows = std::to_array<div_row>({
    // x   y  down  up floor ceil euclid rem rem_euclid
    {  7,  3,    2,  3,    2,   3,     2,   1,  1},
    {  5,  2,    2,  3,    2,   3,     2,   1,  1},
    {  8,  3,    2,  3,    2,   3,     2,   2,  2},
    { 10,  5,    2,  2,    2,   2,     2,   0,  0},
    {  7,  4,    1,  2,    1,   2,     1,   3,  3},
    {  1,  3,    0,  1,    0,   1,     0,   1,  1},
    {  0,  5,    0,  0,    0,   0,     0,   0,  0},
    {  5,  1,    5,  5,    5,   5,     5,   0,  0},

    {  7, -3,   -2, -3,   -3,  -2,    -2,   1,  1},
    {  5, -2,   -2, -3,   -3,  -2,    -2,   1,  1},
    {  8, -3,   -2, -3,   -3,  -2,    -2,   2,  2},
    { 10, -5,   -2, -2,   -2,  -2,    -2,   0,  0},
    {  7, -4,   -1, -2,   -2,  -1,    -1,   3,  3},
    {  1, -3,    0, -1,   -1,   0,     0,   1,  1},
    {  0, -5,    0,  0,    0,   0,     0,   0,  0},
    {  5, -1,   -5, -5,   -5,  -5,    -5,   0,  0},

    { -7,  3,   -2, -3,   -3,  -2,    -3,  -1,  2},
    { -5,  2,   -2, -3,   -3,  -2,    -3,  -1,  1},
    { -8,  3,   -2, -3,   -3,  -2,    -3,  -2,  1},
    {-10,  5,   -2, -2,   -2,  -2,    -2,   0,  0},
    { -7,  4,   -1, -2,   -2,  -1,    -2,  -3,  1},
    { -1,  3,    0, -1,   -1,   0,    -1,  -1,  2},
    { -5,  1,   -5, -5,   -5,  -5,    -5,   0,  0},

    { -7, -3,    2,  3,    2,   3,     3,  -1,  2},
    { -5, -2,    2,  3,    2,   3,     3,  -1,  1},
    { -8, -3,    2,  3,    2,   3,     3,  -2,  1},
    {-10, -5,    2,  2,    2,   2,     2,   0,  0},
    { -7, -4,    1,  2,    1,   2,     2,  -3,  1},
    { -1, -3,    0,  1,    0,   1,     1,  -1,  2},
    { -5, -1,    5,  5,    5,   5,     5,   0,  0},
});
// clang-format on

template<typename V>
[[nodiscard]] constexpr bool
fits(const div_row& row) noexcept
{
    return std::in_range<V>(row.x) && std::in_range<V>(row.y);
}
} // namespace test
