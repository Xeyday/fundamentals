#pragma once

#include <cstddef>
#include <cstdint>

#include "xeyday_target_environment.hpp"

#ifdef XEYDAY_FUNDAMENTALS_EXPORTS
#   define XEYDAY_FUNDAMENTALS_EXPORT export extern "C++"
#else
#   define XEYDAY_FUNDAMENTALS_EXPORT
#endif

XEYDAY_FUNDAMENTALS_EXPORT namespace xeyday
{
using int8_t      = std::int8_t;
using uint8_t     = std::uint8_t;
using int16_t     = std::int16_t;
using uint16_t    = std::uint16_t;
using int32_t     = std::int32_t;
using uint32_t    = std::uint32_t;
using int64_t     = std::int64_t;
using uint64_t    = std::uint64_t;

using size_t      = std::size_t;
using ptrdiff_t   = std::ptrdiff_t;
using intptr_t    = std::intptr_t;
using uintptr_t   = std::uintptr_t;

using pvoid       = void*;                 //<       pointer to       void
using cpvoid      = void* const;           //< const pointer to       void
using pcvoid      = const void*;           //<       pointer to const void
using cpcvoid     = const void* const;     //< const pointer to const void

#if XEYDAY_CPLUSPLUS >= 201703L && defined(__cpp_lib_byte) && __cpp_lib_byte >= 201603L
using byte        = std::byte;
#else
using byte        = uint8_t;
#endif

using pbyte       = byte*;                 //<       pointer to       byte
using cpbyte      = byte* const;           //< const pointer to       byte
using pcbyte      = const byte*;           //<       pointer to const byte
using cpcbyte     = const byte* const;     //< const pointer to const byte

using pstr        = char*;                 //<       pointer to       ordinary string
using cpstr       = char* const;           //< const pointer to       ordinary string
using pcstr       = const char*;           //<       pointer to const ordinary string
using cpcstr      = const char* const;     //< const pointer to const ordinary string

using pwstr       = wchar_t*;              //<       pointer to       wide string
using cpwstr      = wchar_t* const;        //< const pointer to       wide string
using pcwstr      = const wchar_t*;        //<       pointer to const wide string
using cpcwstr     = const wchar_t* const;  //< const pointer to const wide string

#if XEYDAY_CPLUSPLUS >= 202002L && defined(__cpp_char8_t)
using pu8str      = char8_t*;              //<       pointer to       UTF-8 string
using cpu8str     = char8_t* const;        //< const pointer to       UTF-8 string
using pcu8str     = const char8_t*;        //<       pointer to const UTF-8 string
using cpcu8str    = const char8_t* const;  //< const pointer to const UTF-8 string
#else
using pu8str      = pstr;
using cpu8str     = cpstr;
using pcu8str     = pcstr;
using cpcu8str    = cpcstr;
#endif

using pu16str     = char16_t*;             //<       pointer to       UTF-16 string
using cpu16str    = char16_t* const;       //< const pointer to       UTF-16 string
using pcu16str    = const char16_t*;       //<       pointer to const UTF-16 string
using cpcu16str   = const char16_t* const; //< const pointer to const UTF-16 string

using pu32str     = char32_t*;             //<       pointer to       UTF-32 string
using cpu32str    = char32_t* const;       //< const pointer to       UTF-32 string
using pcu32str    = const char32_t*;       //<       pointer to const UTF-32 string
using cpcu32str   = const char32_t* const; //< const pointer to const UTF-32 string

#if XEYDAY_CPLUSPLUS >= 201703L
inline constexpr size_t PATH_BUFFER_SIZE = XEYDAY_PATH_BUFFER_SIZE;
#else
constexpr size_t PATH_BUFFER_SIZE = XEYDAY_PATH_BUFFER_SIZE;
#endif

using string8        = char[8];
using string16       = char[16];
using string32       = char[32];
using string64       = char[64];
using string128      = char[128];
using string256      = char[256];
using string512      = char[512];
using string1024     = char[1024];
using string2048     = char[2048];
using string4096     = char[4096];
using string8192     = char[8192];
using string_path    = char[PATH_BUFFER_SIZE];

using wstring8       = wchar_t[8];
using wstring16      = wchar_t[16];
using wstring32      = wchar_t[32];
using wstring64      = wchar_t[64];
using wstring128     = wchar_t[128];
using wstring256     = wchar_t[256];
using wstring512     = wchar_t[512];
using wstring1024    = wchar_t[1024];
using wstring2048    = wchar_t[2048];
using wstring4096    = wchar_t[4096];
using wstring8192    = wchar_t[8192];
using wstring_path   = wchar_t[PATH_BUFFER_SIZE];

#if XEYDAY_CPLUSPLUS >= 202002L && defined(__cpp_char8_t)
using u8string8      = char8_t[8];
using u8string16     = char8_t[16];
using u8string32     = char8_t[32];
using u8string64     = char8_t[64];
using u8string128    = char8_t[128];
using u8string256    = char8_t[256];
using u8string512    = char8_t[512];
using u8string1024   = char8_t[1024];
using u8string2048   = char8_t[2048];
using u8string4096   = char8_t[4096];
using u8string8192   = char8_t[8192];
using u8string_path  = char8_t[PATH_BUFFER_SIZE];
#else
using u8string8      = string8;
using u8string16     = string16;
using u8string32     = string32;
using u8string64     = string64;
using u8string128    = string128;
using u8string256    = string256;
using u8string512    = string512;
using u8string1024   = string1024;
using u8string2048   = string2048;
using u8string4096   = string4096;
using u8string8192   = string8192;
using u8string_path  = string_path;
#endif

using u16string8     = char16_t[8];
using u16string16    = char16_t[16];
using u16string32    = char16_t[32];
using u16string64    = char16_t[64];
using u16string128   = char16_t[128];
using u16string256   = char16_t[256];
using u16string512   = char16_t[512];
using u16string1024  = char16_t[1024];
using u16string2048  = char16_t[2048];
using u16string4096  = char16_t[4096];
using u16string8192  = char16_t[8192];
using u16string_path = char16_t[PATH_BUFFER_SIZE];

using u32string8     = char32_t[8];
using u32string16    = char32_t[16];
using u32string32    = char32_t[32];
using u32string64    = char32_t[64];
using u32string128   = char32_t[128];
using u32string256   = char32_t[256];
using u32string512   = char32_t[512];
using u32string1024  = char32_t[1024];
using u32string2048  = char32_t[2048];
using u32string4096  = char32_t[4096];
using u32string8192  = char32_t[8192];
using u32string_path = char32_t[PATH_BUFFER_SIZE];
} // namespace xeyday
