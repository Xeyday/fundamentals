// SPDX-FileCopyrightText: 2026 Sultan Luchezarniy and Xeyday contributors <https://github.com/Xeyday>
// SPDX-License-Identifier: UPL-1.0

/**
 * @file
 * @copyright Copyright (c) 2026 Sultan Luchezarniy and Xeyday contributors <https://github.com/Xeyday>
 */
module;

#include <cstddef>
#include <cstdint>

#include "xeyday/xeyday_target_environment.hpp"

export module xeyday.fundamentals:typedefs;

export import :atomic;

export extern "C++" namespace xeyday
{
using int8_t           = std::int8_t;
using uint8_t          = std::uint8_t;
using int16_t          = std::int16_t;
using uint16_t         = std::uint16_t;
using int32_t          = std::int32_t;
using uint32_t         = std::uint32_t;
using int64_t          = std::int64_t;
using uint64_t         = std::uint64_t;

using size_t           = std::size_t;
using ptrdiff_t        = std::ptrdiff_t;
using intptr_t         = std::intptr_t;
using uintptr_t        = std::uintptr_t;

using intmax_t         = std::intmax_t;
using uintmax_t        = std::uintmax_t;

using atomic_int8_t    = atomic<int8_t>;
using atomic_uint8_t   = atomic<uint8_t>;
using atomic_int16_t   = atomic<int16_t>;
using atomic_uint16_t  = atomic<uint16_t>;
using atomic_int32_t   = atomic<int32_t>;
using atomic_uint32_t  = atomic<uint32_t>;
using atomic_int64_t   = atomic<int64_t>;
using atomic_uint64_t  = atomic<uint64_t>;

using atomic_size_t    = atomic<size_t>;
using atomic_ptrdiff_t = atomic<ptrdiff_t>;
using atomic_intptr_t  = atomic<intptr_t>;
using atomic_uintptr_t = atomic<uintptr_t>;

using atomic_intmax_t  = atomic<intmax_t>;
using atomic_uintmax_t = atomic<uintmax_t>;

using atomic_schar     = atomic<signed char>;
using atomic_uchar     = atomic<unsigned char>;
using atomic_short     = atomic<short>;
using atomic_ushort    = atomic<unsigned short>;
using atomic_int       = atomic<int>;
using atomic_uint      = atomic<unsigned int>;
using atomic_long      = atomic<long>;
using atomic_ulong     = atomic<unsigned long>;
using atomic_llong     = atomic<long long>;
using atomic_ullong    = atomic<unsigned long long>;

using atomic_bool      = atomic<bool>;

using atomic_char      = atomic<char>;
using atomic_char8_t   = atomic<char8_t>;
using atomic_char16_t  = atomic<char16_t>;
using atomic_char32_t  = atomic<char32_t>;
using atomic_wchar_t   = atomic<wchar_t>;

using pvoid            = void*;                 //<       pointer to       void
using cpvoid           = void* const;           //< const pointer to       void
using pcvoid           = const void*;           //<       pointer to const void
using cpcvoid          = const void* const;     //< const pointer to const void

using byte             = std::byte;

using pbyte            = byte*;                 //<       pointer to       byte
using cpbyte           = byte* const;           //< const pointer to       byte
using pcbyte           = const byte*;           //<       pointer to const byte
using cpcbyte          = const byte* const;     //< const pointer to const byte

using pstr             = char*;                 //<       pointer to       ordinary string
using cpstr            = char* const;           //< const pointer to       ordinary string
using pcstr            = const char*;           //<       pointer to const ordinary string
using cpcstr           = const char* const;     //< const pointer to const ordinary string

using pwstr            = wchar_t*;              //<       pointer to       wide string
using cpwstr           = wchar_t* const;        //< const pointer to       wide string
using pcwstr           = const wchar_t*;        //<       pointer to const wide string
using cpcwstr          = const wchar_t* const;  //< const pointer to const wide string

using pu8str           = char8_t*;              //<       pointer to       UTF-8 string
using cpu8str          = char8_t* const;        //< const pointer to       UTF-8 string
using pcu8str          = const char8_t*;        //<       pointer to const UTF-8 string
using cpcu8str         = const char8_t* const;  //< const pointer to const UTF-8 string

using pu16str          = char16_t*;             //<       pointer to       UTF-16 string
using cpu16str         = char16_t* const;       //< const pointer to       UTF-16 string
using pcu16str         = const char16_t*;       //<       pointer to const UTF-16 string
using cpcu16str        = const char16_t* const; //< const pointer to const UTF-16 string

using pu32str          = char32_t*;             //<       pointer to       UTF-32 string
using cpu32str         = char32_t* const;       //< const pointer to       UTF-32 string
using pcu32str         = const char32_t*;       //<       pointer to const UTF-32 string
using cpcu32str        = const char32_t* const; //< const pointer to const UTF-32 string

inline constexpr size_t PATH_BUFFER_SIZE = XEYDAY_PATH_BUFFER_SIZE;

using string8          = char[8];
using string16         = char[16];
using string32         = char[32];
using string64         = char[64];
using string128        = char[128];
using string256        = char[256];
using string512        = char[512];
using string1024       = char[1024];
using string2048       = char[2048];
using string4096       = char[4096];
using string8192       = char[8192];
using string_path      = char[PATH_BUFFER_SIZE];

using wstring8         = wchar_t[8];
using wstring16        = wchar_t[16];
using wstring32        = wchar_t[32];
using wstring64        = wchar_t[64];
using wstring128       = wchar_t[128];
using wstring256       = wchar_t[256];
using wstring512       = wchar_t[512];
using wstring1024      = wchar_t[1024];
using wstring2048      = wchar_t[2048];
using wstring4096      = wchar_t[4096];
using wstring8192      = wchar_t[8192];
using wstring_path     = wchar_t[PATH_BUFFER_SIZE];

using u8string8        = char8_t[8];
using u8string16       = char8_t[16];
using u8string32       = char8_t[32];
using u8string64       = char8_t[64];
using u8string128      = char8_t[128];
using u8string256      = char8_t[256];
using u8string512      = char8_t[512];
using u8string1024     = char8_t[1024];
using u8string2048     = char8_t[2048];
using u8string4096     = char8_t[4096];
using u8string8192     = char8_t[8192];
using u8string_path    = char8_t[PATH_BUFFER_SIZE];

using u16string8       = char16_t[8];
using u16string16      = char16_t[16];
using u16string32      = char16_t[32];
using u16string64      = char16_t[64];
using u16string128     = char16_t[128];
using u16string256     = char16_t[256];
using u16string512     = char16_t[512];
using u16string1024    = char16_t[1024];
using u16string2048    = char16_t[2048];
using u16string4096    = char16_t[4096];
using u16string8192    = char16_t[8192];
using u16string_path   = char16_t[PATH_BUFFER_SIZE];

using u32string8       = char32_t[8];
using u32string16      = char32_t[16];
using u32string32      = char32_t[32];
using u32string64      = char32_t[64];
using u32string128     = char32_t[128];
using u32string256     = char32_t[256];
using u32string512     = char32_t[512];
using u32string1024    = char32_t[1024];
using u32string2048    = char32_t[2048];
using u32string4096    = char32_t[4096];
using u32string8192    = char32_t[8192];
using u32string_path   = char32_t[PATH_BUFFER_SIZE];
} // namespace xeyday
