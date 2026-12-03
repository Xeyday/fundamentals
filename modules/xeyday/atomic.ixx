// SPDX-FileCopyrightText: 2026 Sultan Luchezarniy and Xeyday contributors <https://github.com/Xeyday>
// SPDX-License-Identifier: UPL-1.0

/**
 * @file
 * @copyright Copyright (c) 2026 Sultan Luchezarniy and Xeyday contributors <https://github.com/Xeyday>
 */
module;

#include <atomic>

#include "xeyday/xeyday_prefetch.hpp"

export module xeyday.fundamentals:atomic;

namespace xeyday
{
template<int Rw, int Locality>
struct prefetch
{
    static_assert(Rw >= 0 && Rw <= 2, "Invalid prefetch access type");
    static_assert(Locality >= 0 && Locality <= 3, "Invalid prefetch locality");

    const void* ptr = []() -> const void*
    {
        static_assert(Rw < 0, "A prefetch address must be specified");
        return nullptr;
    }();

#if defined(XEYDAY_PREFETCH_IMPL)
    struct completion
    {
    private:
        friend struct prefetch;

        completion() = default;
        completion(const completion&) = delete;
        completion(completion&&) = default;
    };

    completion result =
        (XEYDAY_PREFETCH_IMPL(ptr, Rw, Locality), completion{});
#endif
};
} // namespace xeyday

export extern "C++" namespace xeyday
{
using prefetch_read_l1 = prefetch<0, 3>;
using prefetch_read_l2 = prefetch<0, 2>;
using prefetch_read_l3 = prefetch<0, 1>;
using prefetch_read_streaming = prefetch<0, 0>;

using prefetch_write_l1 = prefetch<1, 3>;
using prefetch_write_l2 = prefetch<1, 2>;
using prefetch_write_l3 = prefetch<1, 1>;
using prefetch_write_streaming = prefetch<1, 0>;

#if defined(__MOVRS__) && defined(XEYDAY_COMPILER_GCC) && __GNUC__ >= 15
using prefetch_shared_read = prefetch<2, 1>;
#else
using prefetch_shared_read = prefetch<0, 3>;
#endif

using prefetch_read = prefetch_read_l1;
using prefetch_write = prefetch_write_l1;

template <typename... Args>
class atomic final : public std::atomic<Args...>
{
    using super = std::atomic<Args... >;

public:
    static_assert(super::is_always_lock_free,
        "We want xeyday::atomic always to be lock-free. Use std::atomic directly otherwise.");
};

template <typename... Args>
class atomic_ref final : public std::atomic_ref<Args...>
{
    using super = std::atomic_ref<Args...>;

public:
    using super::super;

    static_assert(super::is_always_lock_free,
        "We want xeyday::atomic to be always lock-free. Use std::atomic directly otherwise.");
};
} // namespace xeyday
