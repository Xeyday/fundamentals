// SPDX-FileCopyrightText: 2026 Sultan Luchezarniy and Xeyday contributors <https://github.com/Xeyday>
// SPDX-License-Identifier: UPL-1.0

/**
 * @file
 * @copyright Copyright (c) 2026 Sultan Luchezarniy and Xeyday contributors <https://github.com/Xeyday>
 */
#pragma once

// Compiler detection
// Minimum versions: CMake 4.5, GCC 15, Clang 16, MSVC 19.52.
// Provisional minimum versions: Apple Clang 16.0.0, EDG 6.7,
// Intel C++ 2023.2, AMD AOCC 4.1, Embarcadero RAD Studio 13 (BCC64X),
// Arm Toolchain for Linux 20.1.0.
// AMD AOCC and Arm Toolchain for Linux are detected as Clang unless a
// vendor-specific predefined macro can be identified.
#if defined(__clang__)
#   if defined(__INTEL_LLVM_COMPILER)
#       define XEYDAY_COMPILER_INTEL_LLVM
#   elif defined(__open_xl__)
#       define XEYDAY_COMPILER_IBM_OPEN_XL
#   elif defined(__apple_build_version__)
#       define XEYDAY_COMPILER_APPLE_CLANG
#   elif defined(__CODEGEARC__)
#       define XEYDAY_COMPILER_BCC_CLANG
#   elif defined(__ARMCOMPILER_VERSION) || defined(__armclang_version__)
#       define XEYDAY_COMPILER_ARM_CLANG
#   else
#       define XEYDAY_COMPILER_CLANG
#   endif
#   define XEYDAY_COMPILER_CLANG_COMPATIBLE
#elif defined(__LCC__) && defined(__MCST__)
#   define XEYDAY_COMPILER_MCST_LCC
#elif defined(_MSC_VER)
#   define XEYDAY_COMPILER_MSVC
#elif defined(__GNUC__)
#   define XEYDAY_COMPILER_GCC
#else
#   define XEYDAY_COMPILER_UNKNOWN
#endif

#if defined(_MSC_VER)
#   define XEYDAY_COMPILER_MSVC_COMPATIBLE
#endif

#if defined(__GNUC__)
#   define XEYDAY_COMPILER_GNU_COMPATIBLE
#endif

#if defined(__EDG__)
#   define XEYDAY_COMPILER_EDG_FRONTEND
#endif

#if defined(__MINGW64__)
#   define XEYDAY_COMPILER_MINGW64
#elif defined(__MINGW32__)
#   define XEYDAY_COMPILER_MINGW32
#endif

// Compiler feature detection
#ifndef XEYDAY_CPLUSPLUS
#   if defined(_MSVC_LANG)
#       define XEYDAY_CPLUSPLUS _MSVC_LANG
#   else
#       define XEYDAY_CPLUSPLUS __cplusplus
#   endif
#endif

#ifdef __has_attribute
#   define XEYDAY_HAS_ATTRIBUTE(attribute) __has_attribute(attribute)
#else
#   define XEYDAY_HAS_ATTRIBUTE(attribute) 0
#endif

#ifdef __has_cpp_attribute
#   define XEYDAY_HAS_CPP_ATTRIBUTE(cpp_attribute) __has_cpp_attribute(cpp_attribute)
#else
#   define XEYDAY_HAS_CPP_ATTRIBUTE(cpp_attribute) 0
#endif

#ifdef __has_builtin
#   define XEYDAY_HAS_BUILTIN(builtin) __has_builtin(builtin)
#else
#   define XEYDAY_HAS_BUILTIN(builtin) 0
#endif

#if defined(__cpp_exceptions) || defined(__EXCEPTIONS) || defined(_CPPUNWIND)
#   define XEYDAY_HAS_EXCEPTIONS 1
#else
#   define XEYDAY_HAS_EXCEPTIONS 0
#endif

#if defined(__cpp_rtti) || defined(__GXX_RTTI) || defined(_CPPRTTI)
#   define XEYDAY_HAS_RTTI 1
#else
#   define XEYDAY_HAS_RTTI 0
#endif

// Architecture detection
#if defined(_M_ARM64EC) || defined(__arm64ec__)
#   define XEYDAY_ARCHITECTURE_UNKNOWN // Deliberately unsupported: use native ARM64.
#elif defined(_M_X64) || defined(_M_AMD64) || defined(__amd64__) || defined(__x86_64__)
#   define XEYDAY_ARCHITECTURE_X64
#   define XEYDAY_ARCHITECTURE_64_BIT
#elif defined(_M_IX86) || defined(__i386__) || defined(_X86_)
#   define XEYDAY_ARCHITECTURE_X86
#   define XEYDAY_ARCHITECTURE_32_BIT
#elif defined(_M_IA64) || defined(__IA64__) || defined(_IA64) || \
      defined(__ia64__) || defined(__ia64) || defined(__itanium__)
#   define XEYDAY_ARCHITECTURE_IA64
#   define XEYDAY_ARCHITECTURE_64_BIT
#elif defined(_M_ARM64) || defined(__aarch64__)
#   define XEYDAY_ARCHITECTURE_ARM
#   define XEYDAY_ARCHITECTURE_ARM64
#   define XEYDAY_ARCHITECTURE_64_BIT
#elif defined(_M_ARM) || defined(__arm__)
#   define XEYDAY_ARCHITECTURE_ARM
#   define XEYDAY_ARCHITECTURE_ARM32
#   if defined(__thumb2__) || (defined(XEYDAY_COMPILER_MSVC_COMPATIBLE) && defined(_M_ARM))
#       define XEYDAY_ARCHITECTURE_ARM_THUMB
#       define XEYDAY_ARCHITECTURE_ARM_THUMB2
#   elif defined(_M_ARMT) || defined(__thumb__)
#       define XEYDAY_ARCHITECTURE_ARM_THUMB
#   endif
#   define XEYDAY_ARCHITECTURE_32_BIT
#elif defined(__powerpc64__) || defined(__ppc64__) || defined(_ARCH_PPC64)
#   define XEYDAY_ARCHITECTURE_POWERPC
#   define XEYDAY_ARCHITECTURE_PPC64
#   define XEYDAY_ARCHITECTURE_64_BIT
#elif defined(_M_PPC) || defined(__powerpc__) || defined(__ppc__) || defined(_ARCH_PPC)
#   define XEYDAY_ARCHITECTURE_POWERPC
#   define XEYDAY_ARCHITECTURE_PPC32
#   define XEYDAY_ARCHITECTURE_32_BIT
#elif defined(__mips__) || defined(__mips) || defined(__mips64__) || defined(__mips64) || defined(_M_MRX000)
#   define XEYDAY_ARCHITECTURE_MIPS
#   if defined(__mips64__) || defined(__mips64) || \
       (defined(__mips) && (__mips == 3 || __mips == 4 || __mips == 5 || __mips == 64))
#       define XEYDAY_ARCHITECTURE_MIPS64
#       define XEYDAY_ARCHITECTURE_64_BIT
#   else
#       define XEYDAY_ARCHITECTURE_MIPS32
#       define XEYDAY_ARCHITECTURE_32_BIT
#   endif
#elif defined(__sparc__) || defined(__sparc) || defined(__sparc64__) || \
      defined(__sparcv9) || defined(__sparcv9__) || defined(__sparc_v9__)
#   define XEYDAY_ARCHITECTURE_SPARC
#   if defined(__sparc64__) || defined(__sparcv9) || defined(__sparcv9__) || \
       defined(__sparc_v9__) || defined(__arch64__)
#       define XEYDAY_ARCHITECTURE_SPARC64
#       define XEYDAY_ARCHITECTURE_64_BIT
#   else
#       define XEYDAY_ARCHITECTURE_SPARC32
#       define XEYDAY_ARCHITECTURE_32_BIT
#   endif
#elif defined(__s390__) || defined(__s390x__) || defined(__zarch__) || \
      (defined(__THW_370__) && defined(__ARCH__) && __ARCH__ >= 5)
#   define XEYDAY_ARCHITECTURE_S390
#   if defined(__zarch__) || defined(__s390x__) || \
       (defined(__THW_370__) && defined(__ARCH__) && __ARCH__ >= 5)
#       define XEYDAY_ARCHITECTURE_ZARCH
#       define XEYDAY_ARCHITECTURE_64_BIT
#   else
#       define XEYDAY_ARCHITECTURE_32_BIT
#   endif
#   if defined(__s390x__) || (defined(__THW_370__) && defined(__64BIT__))
#       define XEYDAY_ARCHITECTURE_S390X
#   endif
#elif defined(__riscv) && defined(__riscv_xlen)
#   define XEYDAY_ARCHITECTURE_RISCV
#   if __riscv_xlen == 32
#       define XEYDAY_ARCHITECTURE_RISCV32
#       define XEYDAY_ARCHITECTURE_32_BIT
#   elif __riscv_xlen == 64
#       define XEYDAY_ARCHITECTURE_RISCV64
#       define XEYDAY_ARCHITECTURE_64_BIT
#   else
#       define XEYDAY_ARCHITECTURE_UNKNOWN
#   endif
#elif defined(__e2k__)
#   define XEYDAY_ARCHITECTURE_E2K
#   define XEYDAY_ARCHITECTURE_64_BIT
#elif defined(__loongarch__) && defined(__loongarch_grlen)
#   define XEYDAY_ARCHITECTURE_LOONGARCH
#   if __loongarch_grlen == 32
#       define XEYDAY_ARCHITECTURE_LOONGARCH32
#       define XEYDAY_ARCHITECTURE_32_BIT
#   elif __loongarch_grlen == 64
#       define XEYDAY_ARCHITECTURE_LOONGARCH64
#       define XEYDAY_ARCHITECTURE_64_BIT
#   else
#       define XEYDAY_ARCHITECTURE_UNKNOWN
#   endif
#elif defined(__alpha__) || defined(__alpha)
#   define XEYDAY_ARCHITECTURE_ALPHA
#   define XEYDAY_ARCHITECTURE_64_BIT
#elif defined(__hppa__) || defined(__hppa)
#   define XEYDAY_ARCHITECTURE_PARISC
#   if defined(__LP64__) || defined(_LP64)
#       define XEYDAY_ARCHITECTURE_PARISC64
#       define XEYDAY_ARCHITECTURE_64_BIT
#   else
#       define XEYDAY_ARCHITECTURE_PARISC32
#       define XEYDAY_ARCHITECTURE_32_BIT
#   endif
#elif defined(__arc__) || defined(__ARC64__)
#   define XEYDAY_ARCHITECTURE_ARC
#   if defined(__ARC64_ARCH64__)
#       define XEYDAY_ARCHITECTURE_ARC64
#       define XEYDAY_ARCHITECTURE_64_BIT
#   elif defined(__ARC64_ARCH32__) || !defined(__ARC64__)
#       define XEYDAY_ARCHITECTURE_ARC32
#       define XEYDAY_ARCHITECTURE_32_BIT
#   else
#       define XEYDAY_ARCHITECTURE_UNKNOWN
#   endif
#elif defined(__wasm64__)
#   define XEYDAY_ARCHITECTURE_WASM
#   define XEYDAY_ARCHITECTURE_WASM64
#   define XEYDAY_ARCHITECTURE_64_BIT
#elif defined(__wasm32__)
#   define XEYDAY_ARCHITECTURE_WASM
#   define XEYDAY_ARCHITECTURE_WASM32
#   define XEYDAY_ARCHITECTURE_32_BIT
#else
#   define XEYDAY_ARCHITECTURE_UNKNOWN
#endif

// Platform detection
#if defined(__CYGWIN__)
#   define XEYDAY_PLATFORM_CYGWIN
#   define XEYDAY_PLATFORM_POSIX
#elif defined(__EMSCRIPTEN__)
#   define XEYDAY_PLATFORM_EMSCRIPTEN
#elif defined(__wasi__)
#   define XEYDAY_PLATFORM_WASI
#elif defined(__PS3__) || defined(__PSL1GHT__) || defined(__lv2__)
#   define XEYDAY_PLATFORM_SONY
#   define XEYDAY_PLATFORM_CELLOS
#elif defined(__ORBIS__)
#   define XEYDAY_PLATFORM_SONY
#   define XEYDAY_PLATFORM_ORBIS
#elif defined(__PROSPERO__)
#   define XEYDAY_PLATFORM_SONY
#   define XEYDAY_PLATFORM_PROSPERO
#elif defined(__vita__) || defined(__psp2__)
#   define XEYDAY_PLATFORM_SONY
#   define XEYDAY_PLATFORM_PSP2
#elif defined(__XSDK__)
#   define XEYDAY_PLATFORM_MICROSOFT
#   define XEYDAY_PLATFORM_XENON
#elif defined(_GAMING_XBOX_SCARLETT)
#   define XEYDAY_PLATFORM_MICROSOFT
#   define XEYDAY_PLATFORM_SCARLETT
#elif defined(_GAMING_XBOX_XBOXONE)
#   define XEYDAY_PLATFORM_MICROSOFT
#   define XEYDAY_PLATFORM_DURANGO
#elif defined(__WIIU__) || defined(__WUT__)
#   define XEYDAY_PLATFORM_NINTENDO
#   define XEYDAY_PLATFORM_CAFE
#elif defined(__SWITCH2__)
#   define XEYDAY_PLATFORM_NINTENDO
#   define XEYDAY_PLATFORM_OUNCE
#elif defined(__SWITCH__)
#   define XEYDAY_PLATFORM_NINTENDO
#   define XEYDAY_PLATFORM_NX
#elif defined(_WIN32)
#   define XEYDAY_PLATFORM_MICROSOFT
#   define XEYDAY_PLATFORM_WINDOWS
#elif (defined(__OHOS__) || defined(__OHOS_FAMILY__)) && defined(__linux__)
#   define XEYDAY_PLATFORM_OHOS
#   define XEYDAY_PLATFORM_POSIX
#elif defined(__ANDROID__)
#   define XEYDAY_PLATFORM_ANDROID
#   define XEYDAY_PLATFORM_POSIX
#elif defined(__linux__)
#   define XEYDAY_PLATFORM_LINUX
#   define XEYDAY_PLATFORM_POSIX
#elif defined(__FreeBSD__)
#   define XEYDAY_PLATFORM_BSD
#   define XEYDAY_PLATFORM_FREEBSD
#   define XEYDAY_PLATFORM_POSIX
#elif defined(__OpenBSD__)
#   define XEYDAY_PLATFORM_BSD
#   define XEYDAY_PLATFORM_OPENBSD
#   define XEYDAY_PLATFORM_POSIX
#elif defined(__NetBSD__)
#   define XEYDAY_PLATFORM_BSD
#   define XEYDAY_PLATFORM_NETBSD
#   define XEYDAY_PLATFORM_POSIX
#elif defined(__DragonFly__)
#   define XEYDAY_PLATFORM_BSD
#   define XEYDAY_PLATFORM_DRAGONFLYBSD
#   define XEYDAY_PLATFORM_POSIX
#elif defined(__APPLE__)
#   if __has_include(<TargetConditionals.h>)
#       include <TargetConditionals.h>
#   endif
#   define XEYDAY_PLATFORM_APPLE
#   if (defined(TARGET_OS_OSX) && TARGET_OS_OSX)
#       define XEYDAY_PLATFORM_MACOS
#   elif defined(TARGET_OS_VISION) && TARGET_OS_VISION
#       define XEYDAY_PLATFORM_VISIONOS
#   elif defined(TARGET_OS_TV) && TARGET_OS_TV
#       define XEYDAY_PLATFORM_TVOS
#   elif defined(TARGET_OS_MACCATALYST) && TARGET_OS_MACCATALYST // prevent detection as iOS
#       define XEYDAY_PLATFORM_UNKNOWN // Deliberately unsupported: Xeyday is a desktop-first engine.
#   elif defined(TARGET_OS_IOS) && TARGET_OS_IOS
#       define XEYDAY_PLATFORM_IOS
#   else
#       define XEYDAY_PLATFORM_UNKNOWN
#   endif
#   define XEYDAY_PLATFORM_POSIX
#elif defined(__illumos__) || ((defined(__sun) || defined(__sun__)) && (defined(__SVR4) || defined(__svr4__)))
#   define XEYDAY_PLATFORM_SOLARIS
#   if defined(__illumos__)
#       define XEYDAY_PLATFORM_ILLUMOS
#   endif
#   define XEYDAY_PLATFORM_POSIX
#elif defined(_AIX)
#   define XEYDAY_PLATFORM_AIX
#   define XEYDAY_PLATFORM_POSIX
#elif defined(__hpux) || defined(__hpux__)
#   define XEYDAY_PLATFORM_HPUX
#   define XEYDAY_PLATFORM_POSIX
#elif defined(__QNXNTO__) || (defined(__QNX__) && __QNX__ >= 800)
#   define XEYDAY_PLATFORM_QNX
#   define XEYDAY_PLATFORM_POSIX
#elif defined(__MVS__) || defined(__TOS_MVS__) || defined(__TOS_390__)
#   define XEYDAY_PLATFORM_ZOS
#elif defined(__Fuchsia__)
#   define XEYDAY_PLATFORM_FUCHSIA
#elif defined(__MORPHOS__) || defined(__morphos__)
#   define XEYDAY_PLATFORM_MORPHOS
#elif defined(__HAIKU__)
#   define XEYDAY_PLATFORM_HAIKU
#   define XEYDAY_PLATFORM_POSIX
#else
#   define XEYDAY_PLATFORM_UNKNOWN
#endif

// Endianness detection
#if defined(__BYTE_ORDER__)
#   if defined(__ORDER_LITTLE_ENDIAN__) && __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
#       define XEYDAY_ENDIAN_LITTLE
#   elif defined(__ORDER_BIG_ENDIAN__) && __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__
#       define XEYDAY_ENDIAN_BIG
#   else
#       define XEYDAY_ENDIAN_UNKNOWN
#   endif
#elif defined(__ARMEL__) || defined(__THUMBEL__) || defined(__AARCH64EL__) || \
      (defined(XEYDAY_ARCHITECTURE_MIPS) && (defined(__MIPSEL__) || defined(__MIPSEL) || defined(_MIPSEL))) || \
      (defined(XEYDAY_ARCHITECTURE_SPARC) && defined(__LITTLE_ENDIAN_DATA__))
#   define XEYDAY_ENDIAN_LITTLE
#elif defined(__ARMEB__) || defined(__THUMBEB__) || defined(__AARCH64EB__) || defined(__ARM_BIG_ENDIAN) || \
      (defined(XEYDAY_ARCHITECTURE_MIPS) && (defined(__MIPSEB__) || defined(__MIPSEB) || defined(_MIPSEB)))
#   define XEYDAY_ENDIAN_BIG
#elif defined(__LITTLE_ENDIAN__) && !defined(__BIG_ENDIAN__)
#   define XEYDAY_ENDIAN_LITTLE
#elif defined(__BIG_ENDIAN__) && !defined(__LITTLE_ENDIAN__)
#   define XEYDAY_ENDIAN_BIG
#elif defined(XEYDAY_ARCHITECTURE_X86) || defined(XEYDAY_ARCHITECTURE_X64) || \
      defined(XEYDAY_ARCHITECTURE_E2K) || defined(XEYDAY_ARCHITECTURE_LOONGARCH) || \
      defined(XEYDAY_ARCHITECTURE_WASM) || defined(XEYDAY_ARCHITECTURE_ALPHA)
#   define XEYDAY_ENDIAN_LITTLE
#elif defined(XEYDAY_ARCHITECTURE_S390) || defined(XEYDAY_ARCHITECTURE_PARISC)
#   define XEYDAY_ENDIAN_BIG
#elif defined(XEYDAY_PLATFORM_WINDOWS) && \
      (defined(XEYDAY_ARCHITECTURE_ARM) || defined(XEYDAY_ARCHITECTURE_IA64) || defined(_M_MRX000))
#   define XEYDAY_ENDIAN_LITTLE
#elif defined(XEYDAY_ARCHITECTURE_SPARC) && (defined(__sun) || defined(__sun__))
#   define XEYDAY_ENDIAN_BIG
#elif defined(XEYDAY_ARCHITECTURE_IA64) && defined(XEYDAY_PLATFORM_HPUX) && \
      defined(_BIG_ENDIAN) && !defined(_LITTLE_ENDIAN)
#   define XEYDAY_ENDIAN_BIG
#else
#   define XEYDAY_ENDIAN_UNKNOWN
#endif

// Compiler attributes
#if defined(XEYDAY_COMPILER_MSVC_COMPATIBLE)
#   define XEYDAY_NOVTABLE     __declspec(novtable)
#   define XEYDAY_FORCE_INLINE __forceinline
#   define XEYDAY_NOINLINE     __declspec(noinline)
#   define XEYDAY_ALLOCATOR    __declspec(allocator) __declspec(restrict)
#   define XEYDAY_RESTRICT     __restrict
#elif defined(XEYDAY_COMPILER_GNU_COMPATIBLE) || defined(XEYDAY_COMPILER_CLANG_COMPATIBLE)
#   define XEYDAY_NOVTABLE
#   define XEYDAY_FORCE_INLINE __attribute__((__always_inline__)) inline
#   define XEYDAY_NOINLINE     __attribute__((__noinline__))
#   define XEYDAY_ALLOCATOR    __attribute__((__malloc__))
#   define XEYDAY_RESTRICT     __restrict__
#else
#   define XEYDAY_NOVTABLE
#   define XEYDAY_FORCE_INLINE inline
#   define XEYDAY_NOINLINE
#   define XEYDAY_ALLOCATOR
#   define XEYDAY_RESTRICT
#endif

#if XEYDAY_HAS_CPP_ATTRIBUTE(clang::always_inline)
#    define XEYDAY_ALWAYS_INLINE [[clang::always_inline]]
#elif XEYDAY_HAS_CPP_ATTRIBUTE(gnu::always_inline)
#    define XEYDAY_ALWAYS_INLINE [[gnu::always_inline]]
#elif XEYDAY_HAS_CPP_ATTRIBUTE(msvc::forceinline)
#    define XEYDAY_ALWAYS_INLINE [[msvc::forceinline]]
#else
#    define XEYDAY_ALWAYS_INLINE
#endif

#if XEYDAY_HAS_ATTRIBUTE(__nodebug__)
#   define XEYDAY_NODEBUG __attribute__((__nodebug__))
#else
#   define XEYDAY_NODEBUG
#endif

#if XEYDAY_HAS_CPP_ATTRIBUTE(clang::trivial_abi)
#   define XEYDAY_TRIVIAL_ABI [[clang::trivial_abi]]
#else
#   define XEYDAY_TRIVIAL_ABI
#endif

// Symbol visibility
#if defined(XEYDAY_PLATFORM_MICROSOFT) || defined(XEYDAY_PLATFORM_CYGWIN)
#   if defined(XEYDAY_COMPILER_MSVC_COMPATIBLE)
#       define XEYDAY_DLL_IMPORT __declspec(dllimport)
#       define XEYDAY_DLL_EXPORT __declspec(dllexport)
#       define XEYDAY_DLL_LOCAL
#   elif defined(XEYDAY_COMPILER_GNU_COMPATIBLE) || defined(XEYDAY_COMPILER_CLANG_COMPATIBLE)
#       define XEYDAY_DLL_IMPORT __attribute__((dllimport))
#       define XEYDAY_DLL_EXPORT __attribute__((dllexport))
#       define XEYDAY_DLL_LOCAL  __attribute__((__visibility__("hidden")))
#   else
#       define XEYDAY_DLL_IMPORT
#       define XEYDAY_DLL_EXPORT
#       define XEYDAY_DLL_LOCAL
#   endif
#elif defined(XEYDAY_COMPILER_GNU_COMPATIBLE) || defined(XEYDAY_COMPILER_CLANG_COMPATIBLE)
#   define XEYDAY_DLL_IMPORT __attribute__((__visibility__("default")))
#   define XEYDAY_DLL_EXPORT __attribute__((__visibility__("default")))
#   define XEYDAY_DLL_LOCAL  __attribute__((__visibility__("hidden")))
#else
#   define XEYDAY_DLL_IMPORT
#   define XEYDAY_DLL_EXPORT
#   define XEYDAY_DLL_LOCAL
#endif

// This macro conveys the following **decision made by a developer**
// to the compiler and other developers:
// **The function is expected to be executed frequently.**
// The compiler may optimise the function for execution speed
// and place it alongside other frequently executed functions.
// The macro expands to nothing if unsupported.
#if XEYDAY_HAS_CPP_ATTRIBUTE(gnu::hot)
#   define XEYDAY_HOT [[gnu::hot]]
#else
#   define XEYDAY_HOT
#endif

// This macro conveys the following **decision made by a developer**
// to the compiler and other developers:
// **The function is expected to be executed infrequently.**
// The compiler may optimise the function for code size
// and place it alongside other infrequently executed functions.
// The macro expands to nothing if unsupported.
#if XEYDAY_HAS_CPP_ATTRIBUTE(gnu::cold)
#   define XEYDAY_COLD [[gnu::cold]]
#else
#   define XEYDAY_COLD
#endif

// This macro conveys the following **decision made by a developer**
// to the compiler and other developers:
// **The expression is expected to evaluate to the specified Boolean value,
// and violating this expectation is well-defined behaviour.**
// The expression is evaluated exactly once.
// The expected value must be a Boolean constant expression.
// The macro falls back to ordinary Boolean conversion if unsupported.
#if XEYDAY_HAS_BUILTIN(__builtin_expect) || defined(XEYDAY_COMPILER_GCC)
#   define XEYDAY_EXPECT(expression, expected) \
        static_cast<bool>(__builtin_expect(static_cast<bool>((expression)), static_cast<bool>((expected))))
#else
#   define XEYDAY_EXPECT(expression, expected) static_cast<bool>((expression))
#endif

#define XEYDAY_LIKELY(...)   XEYDAY_EXPECT((__VA_ARGS__), true)
#define XEYDAY_UNLIKELY(...) XEYDAY_EXPECT((__VA_ARGS__), false)

// This macro conveys the following **decision made by a developer**
// to the compiler and other developers:
// **The expression is assumed to be true at this point, and
// violating this assumption is undefined behaviour.**
// It is not intended as an explicit runtime check, and the expression is not evaluated.
// The macro falls back to compile-time expression validation if unsupported.
#if XEYDAY_CPLUSPLUS >= 202302L && XEYDAY_HAS_CPP_ATTRIBUTE(assume) >= 202207L
#   define XEYDAY_ASSUME(...) [[assume((__VA_ARGS__))]]
#elif XEYDAY_HAS_BUILTIN(__builtin_assume)
#   define XEYDAY_ASSUME(...) __builtin_assume((__VA_ARGS__))
#elif defined(XEYDAY_COMPILER_MSVC_COMPATIBLE)
#   define XEYDAY_ASSUME(...) __assume((__VA_ARGS__))
#elif defined(XEYDAY_COMPILER_GCC) && __GNUC__ >= 13
#   define XEYDAY_ASSUME(...) __attribute__((assume((__VA_ARGS__))))
// This implementation is explicitly excluded because it evaluates
// the expression at runtime, possibly causing side effects.
//#elif defined(XEYDAY_COMPILER_GCC)
//#   define XEYDAY_ASSUME(...) if (!(__VA_ARGS__)) __builtin_unreachable()
#else
#   define XEYDAY_ASSUME(...) static_cast<void>(sizeof(static_cast<bool>((__VA_ARGS__))))
#endif

// This macro conveys the following **decision made by a developer**
// to the compiler and other developers:
// **Reaching this point is undefined behaviour.**
// It is not intended as an explicit runtime check; however,
// compiler instrumentation may still introduce runtime diagnostics.
// The macro is undefined if unsupported.
#if XEYDAY_HAS_BUILTIN(__builtin_unreachable)
#   define XEYDAY_UNREACHABLE __builtin_unreachable()
#elif defined(XEYDAY_COMPILER_MSVC_COMPATIBLE)
#   define XEYDAY_UNREACHABLE __assume(0)
#elif XEYDAY_CPLUSPLUS >= 202302L && XEYDAY_HAS_CPP_ATTRIBUTE(assume) >= 202207L
//  Dedicated compiler intrinsics above are preferred over the generic attribute.
#   define XEYDAY_UNREACHABLE [[assume(false)]]
#endif

// Native path buffer size, including the terminating null character.
// Measured in native path character units, not necessarily bytes.
// Based on platform-specific system limits (e.g. PATH_MAX, MAX_PATH)
// and deliberately rounded down to the nearest power of two.
#ifndef XEYDAY_PATH_BUFFER_SIZE
#   if defined(XEYDAY_PLATFORM_MICROSOFT)
#       define XEYDAY_PATH_BUFFER_SIZE 256
#   elif defined(XEYDAY_PLATFORM_LINUX) || defined(XEYDAY_PLATFORM_ANDROID) || \
         defined(XEYDAY_PLATFORM_OHOS) || defined(XEYDAY_PLATFORM_CYGWIN) || \
         defined(XEYDAY_PLATFORM_FUCHSIA) || defined(XEYDAY_PLATFORM_EMSCRIPTEN) || \
         defined(XEYDAY_PLATFORM_WASI)
#       define XEYDAY_PATH_BUFFER_SIZE 4096
#   elif defined(XEYDAY_PLATFORM_BSD) || defined(XEYDAY_PLATFORM_APPLE) || \
         defined(XEYDAY_PLATFORM_SONY) || defined(XEYDAY_PLATFORM_SOLARIS) || \
         defined(XEYDAY_PLATFORM_AIX) || defined(XEYDAY_PLATFORM_ZOS) || \
         defined(XEYDAY_PLATFORM_HPUX) || defined(XEYDAY_PLATFORM_HAIKU) || \
         defined(XEYDAY_PLATFORM_QNX)
#       define XEYDAY_PATH_BUFFER_SIZE 1024
#   elif defined(XEYDAY_PLATFORM_NINTENDO)
#       define XEYDAY_PATH_BUFFER_SIZE 512
#   else
#       define XEYDAY_PATH_BUFFER_SIZE 256 // the most conservative value
#   endif
#endif
