// SPDX-FileCopyrightText: 2026 Sultan Luchezarniy and Xeyday contributors <https://github.com/Xeyday>
// SPDX-License-Identifier: UPL-1.0

/**
 * @file
 * @copyright Copyright (c) 2026 Sultan Luchezarniy and Xeyday contributors <https://github.com/Xeyday>
 */
#pragma once

#include "xeyday_target_environment.hpp"

#define XEYDAY_PREFETCH_VALIDATE(rw, locality) \
    do \
    { \
        { \
            enum : int { xeyday_prefetch_rw = (rw) }; \
            static_assert(xeyday_prefetch_rw >= 0 && xeyday_prefetch_rw <= 2, "Invalid prefetch access type"); \
        } \
        { \
            enum : int { xeyday_prefetch_locality = (locality) }; \
            static_assert(xeyday_prefetch_locality >= 0 && xeyday_prefetch_locality <= 3, "Invalid prefetch locality"); \
        } \
    } while (0)

#if defined(XEYDAY_COMPILER_GCC) && __GNUC__ >= 15
#   define XEYDAY_PREFETCH_IMPL(ptr, rw, locality) \
        __builtin_prefetch((ptr), static_cast<int>(rw), static_cast<int>(locality))
#elif XEYDAY_HAS_BUILTIN(__builtin_prefetch)
#   define XEYDAY_PREFETCH_IMPL(ptr, rw, locality) \
        __builtin_prefetch((ptr), static_cast<int>(rw) == 2 ? 0 : static_cast<int>(rw), static_cast<int>(locality))
#elif defined(XEYDAY_COMPILER_MSVC_COMPATIBLE) && defined(XEYDAY_ARCHITECTURE_ARM64)
    extern "C" void __cdecl __prefetch2(const void*, unsigned char prfop);
#   define XEYDAY_PREFETCH_IMPL(ptr, rw, locality) \
        /* PRFM: select load/store and L1 streaming or L3/L2/L1 retention. */ \
        __prefetch2((ptr), (static_cast<int>(rw) == 1 ? 16 : 0) | \
            (static_cast<int>(locality) == 0 ? 1 : \
             static_cast<int>(locality) == 1 ? 4 : \
             static_cast<int>(locality) == 2 ? 2 : 0))
#elif defined(XEYDAY_COMPILER_MSVC_COMPATIBLE) && defined(XEYDAY_ARCHITECTURE_ARM32)
    extern "C" void __cdecl __prefetch(const void*);
    extern "C" void __cdecl __prefetchw(const void*);
#   define XEYDAY_PREFETCH_IMPL(ptr, rw, locality) \
        (static_cast<int>(rw) == 1 ? __prefetchw((ptr)) : __prefetch((ptr)))
#elif defined(XEYDAY_COMPILER_MSVC_COMPATIBLE) && (defined(_M_X64) || (defined(_M_IX86_FP) && _M_IX86_FP >= 1))
    extern "C" void _mm_prefetch(char const*, int);
#   define XEYDAY_PREFETCH_IMPL(ptr, rw, locality) \
        _mm_prefetch(reinterpret_cast<const char*>(ptr), \
            static_cast<int>(rw) == 1 ? 4 : \
            (4 - static_cast<int>(locality)) & 3)
#endif

/**
 * @brief Issues a data prefetch hint for the specified memory address.
 * @param ptr Memory address to prefetch.
 * @param rw Expected access type:
 *           0 - read,
 *           1 - write,
 *           2 - shared read (at least one other processor is expected
 *               to read the data before it is written, if at all).
 * @param locality Expected temporal locality:
 *                 0 - no temporal locality,
 *                 1 - low temporal locality,
 *                 2 - moderate temporal locality,
 *                 3 - high temporal locality.
 * @note rw and locality must be integral constant expressions.
 * @note ptr is evaluated exactly once.
 * @note Shared-read hints fall back to ordinary read hints if unsupported.
 * @note Access type and locality hints may be ignored if unsupported.
 * @note If prefetching is unsupported, ptr is still evaluated.
 * @note Prefetching does not guarantee cache residency.
 */
#if defined(XEYDAY_PREFETCH_IMPL)
#   define XEYDAY_PREFETCH(ptr, rw, locality) \
        do \
        { \
            XEYDAY_PREFETCH_VALIDATE(rw, locality); \
            XEYDAY_PREFETCH_IMPL(ptr, rw, locality); \
        } while (0)
#else
#   define XEYDAY_PREFETCH(ptr, rw, locality) \
        do \
        { \
            XEYDAY_PREFETCH_VALIDATE(rw, locality); \
            static_cast<void>(ptr); \
        } while (0)
#endif
