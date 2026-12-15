/**
 * Copyright (C) 2024 Brandon Zorn <brandonzorn@cock.li>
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

#include <algorithm>
#include <array>
#include <concepts>
#include <initializer_list>
#include <ranges>
#include <stdexcept>
#include <utility>

#include <cstddef>

#include "panic.hxx"

// https://www.youtube.com/watch?v=INn3xa4pMfg

namespace ztd
{
template<typename KType, typename VType, std::size_t Size> class static_map final
{
  public:
    using key_type = KType;
    using mapped_type = VType;
    using value_type = std::pair<KType, VType>;
    using size_type = std::size_t;
    using const_iterator = std::array<value_type, Size>::const_iterator;

    constexpr explicit static_map(std::initializer_list<value_type> items) noexcept
    {
        assign(items);
    }

    template<std::ranges::sized_range R>
        requires std::convertible_to<std::ranges::range_reference_t<R>, value_type>
    constexpr explicit static_map(R&& items) noexcept
    {
        assign(items);
    }

    static_map() = delete;

    template<typename Self>
    [[nodiscard]] constexpr auto&&
    at(this Self&& self, const KType& key)
    {
        const auto it = std::ranges::lower_bound(self.data_, key, {}, &value_type::first);
        if (it == std::ranges::end(self.data_) || it->first != key)
        {
            throw std::out_of_range("static_map: key not found");
        }
        return std::forward_like<Self>(it->second);
    }

    [[nodiscard]] constexpr const_iterator
    find(const KType& key) const noexcept
    {
        const auto it = std::ranges::lower_bound(data_, key, {}, &value_type::first);
        return it != data_.end() && it->first == key ? it : data_.end();
    }

    [[nodiscard]] constexpr bool
    contains(const KType& key) const noexcept
    {
        return std::ranges::binary_search(data_, key, {}, &value_type::first);
    }

    [[nodiscard]] constexpr size_type
    count(const KType& key) const noexcept
    {
        return contains(key) ? 1 : 0;
    }

    [[nodiscard]] constexpr const_iterator
    begin() const noexcept
    {
        return data_.begin();
    }
    [[nodiscard]] constexpr const_iterator
    end() const noexcept
    {
        return data_.end();
    }

    [[nodiscard]] constexpr bool
    empty() const noexcept
    {
        return Size == 0;
    }

    [[nodiscard]] constexpr size_type
    size() const noexcept
    {
        return Size;
    }

  private:
    constexpr void
    assign(const auto& items) noexcept
    {
        ztd::panic_if(std::ranges::size(items) != Size,
                      "expected {} items, got {}",
                      Size,
                      std::ranges::size(items));

        std::ranges::copy(items, data_.begin());

        std::ranges::sort(data_, {}, &value_type::first);

        ztd::panic_if(std::ranges::adjacent_find(data_, {}, &value_type::first) != data_.end(),
                      "duplicate key");
    }

    std::array<value_type, Size> data_{};
};

template<typename KType, typename VType, std::size_t Size>
using map [[deprecated("help: renamed to ztd::static_map")]] = static_map<KType, VType, Size>;
} // namespace ztd
