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
#include <concepts>
#include <functional>
#include <memory>
#include <mutex>
#include <shared_mutex>
#include <string>
#include <string_view>
#include <type_traits>
#include <unordered_map>
#include <utility>
#include <vector>

#include <cstddef>

// Based on <https://gist.github.com/reyoung/87f230ebc0dfc242ad90>

namespace ztd
{
namespace detail
{
struct string_hash
{
    using is_transparent = void;

    [[nodiscard]] std::size_t
    operator()(std::string_view str) const noexcept
    {
        return std::hash<std::string_view>{}(str);
    }
};
} // namespace detail

/**
 * Smart Pointer Key-Value Cache
 *
 * smart_cache, the cache instance will release when nobody hold a reference to it.
 *
 * It store a object instance global. User can invoke get method by key.
 * If there is a instance stored in cache, then it will return a shared_ptr of it,
 * otherwise, it will return a nullptr;
 *
 * The KType is the key type.
 * The VType is the value type.
 */
template<typename KType, typename VType> class smart_cache final
{
    static constexpr bool string_key = std::same_as<KType, std::string>;

    using hasher = std::conditional_t<string_key, detail::string_hash, std::hash<KType>>;
    using lookup_type = std::conditional_t<string_key, std::string_view, const KType&>;

  public:
    smart_cache() = default;
    smart_cache(const smart_cache&) = delete;
    smart_cache& operator=(const smart_cache&) = delete;
    smart_cache(smart_cache&&) = delete;
    smart_cache& operator=(smart_cache&&) = delete;
    ~smart_cache() = default;

    // Element access

    [[nodiscard]] std::shared_ptr<VType>
    at(lookup_type key) const noexcept
    {
        const std::shared_lock lock(mutex_);

        const auto it = storage_.find(key);
        return it != storage_.end() ? it->second.ref.lock() : nullptr;
    }

    // Lookup

    [[nodiscard]] bool
    contains(lookup_type key) const noexcept
    {
        const std::shared_lock lock(mutex_);

        const auto it = storage_.find(key);
        return it != storage_.end() && !it->second.ref.expired();
    }

    [[nodiscard]] std::size_t
    count(lookup_type key) const noexcept
    {
        return contains(key) ? 1 : 0;
    }

    [[nodiscard]] std::vector<KType>
    keys() const noexcept
    {
        const std::shared_lock lock(mutex_);

        std::vector<KType> result;
        result.reserve(storage_.size());
        for (const auto& [key, entry] : storage_)
        {
            if (!entry.ref.expired())
            {
                result.push_back(key);
            }
        }
        return result;
    }

    [[nodiscard]] std::vector<std::shared_ptr<VType>>
    items() const noexcept
    {
        std::vector<std::shared_ptr<VType>> result;

        const std::shared_lock lock(mutex_);
        result.reserve(storage_.size());
        for (const auto& [key, entry] : storage_)
        {
            if (auto value = entry.ref.lock())
            {
                result.push_back(std::move(value));
            }
        }
        return result;
    }

    // Modifiers

    template<std::invocable F>
    [[nodiscard]] std::shared_ptr<VType>
    create(lookup_type key, F&& creator, const bool keep_internal_reference = false)
        requires(std::convertible_to<std::invoke_result_t<F>, std::shared_ptr<VType>>)
    {
        std::shared_ptr<VType> value;

        const std::unique_lock lock(mutex_);

        auto it = storage_.find(key);
        if (it != storage_.end())
        {
            value = it->second.ref.lock();
        }

        if (!value)
        {
            try
            {
                value = std::invoke(std::forward<F>(creator));
            }
            catch (...)
            {
                return nullptr;
            }
            if (!value)
            {
                return nullptr;
            }

            if (it != storage_.end())
            {
                it->second.ref = value;
            }
            else
            {
                prune();
                it = storage_.emplace(KType(key), entry_type{value, nullptr}).first;
            }
        }

        if (keep_internal_reference)
        {
            it->second.pinned = value;
        }
        return value;
    }

    void
    clear() noexcept
    {
        storage_type discarded;

        const std::unique_lock lock(mutex_);
        discarded.swap(storage_);
    }

    void
    erase(lookup_type key) noexcept
    {
        std::shared_ptr<VType> discarded;

        const std::unique_lock lock(mutex_);
        if (const auto it = storage_.find(key); it != storage_.end())
        {
            discarded = std::move(it->second.pinned);
            storage_.erase(it);
        }
    }

    // Capacity

    [[nodiscard]] bool
    empty() const noexcept
    {
        const std::shared_lock lock(mutex_);

        return std::ranges::all_of(storage_, is_expired);
    }

    [[nodiscard]] std::size_t
    size() const noexcept
    {
        const std::shared_lock lock(mutex_);

        return storage_.size() -
               static_cast<std::size_t>(std::ranges::count_if(storage_, is_expired));
    }

  private:
    struct entry_type final
    {
        std::weak_ptr<VType> ref;
        std::shared_ptr<VType> pinned;
    };

    using storage_type = std::unordered_map<KType, entry_type, hasher, std::equal_to<>>;

    static bool
    is_expired(const storage_type::value_type& item) noexcept
    {
        return item.second.ref.expired();
    }

    void
    prune()
    {
        std::erase_if(storage_, is_expired);
    }

    mutable std::shared_mutex mutex_;
    storage_type storage_;
};
} // namespace ztd
