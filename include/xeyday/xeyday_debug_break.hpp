// SPDX-FileCopyrightText: 2026 Sultan Luchezarniy and Xeyday contributors <https://github.com/Xeyday>
// SPDX-License-Identifier: UPL-1.0

/**
 * @file
 * @copyright Copyright (c) 2026 Sultan Luchezarniy and Xeyday contributors <https://github.com/Xeyday>
 */
#pragma once

#include "xeyday_target_environment.hpp"

// Debugger breakpoint
// Triggers a breakpoint intended to be handled by a debugger.
// XEYDAY_DEBUG_BREAK remains undefined if unsupported.
#if !defined(XEYDAY_DEBUG_BREAK)
#   if defined(XEYDAY_COMPILER_MSVC_COMPATIBLE)
        extern "C" void __cdecl __debugbreak(void);
#       define XEYDAY_DEBUG_BREAK __debugbreak()
#   elif defined(XEYDAY_COMPILER_GNU_COMPATIBLE) || defined(XEYDAY_COMPILER_CLANG_COMPATIBLE)
#       if defined(XEYDAY_ARCHITECTURE_X86) || defined(XEYDAY_ARCHITECTURE_X64)
#           if defined(XEYDAY_COMPILER_GNU_COMPATIBLE)
//              The NOP works around GDB bug 31194:
//              https://sourceware.org/bugzilla/show_bug.cgi?id=31194
#               define XEYDAY_DEBUG_BREAK __asm__ volatile ("int {$0x3|0x3}\n\tnop" : : )
#           else // e.g. match Clang's __builtin_debugtrap codegen.
#               define XEYDAY_DEBUG_BREAK __asm__ volatile ("int {$0x3|0x3}" : : )
#           endif
#       elif defined(XEYDAY_ARCHITECTURE_IA64)
#           define XEYDAY_DEBUG_BREAK __asm__ volatile ("break 0xccccc")
#       elif defined(XEYDAY_ARCHITECTURE_ARM64)
//          1. ARM64 breakpoint handling is currently implemented in the
//          haiku-rpi fork but limited to BRK #0; upstream Haiku still
//          panics on any BRK instruction.
//          2. GDB versions prior to 10.1 do not correctly recognise
//          AArch64 permanent breakpoints with non-zero BRK immediates.
#           if defined(XEYDAY_PLATFORM_HAIKU) || defined(XEYDAY_WORKAROUND_GDB_PRE_10_1_ARM64_BREAKPOINT)
#               define XEYDAY_DEBUG_BREAK __asm__ volatile ("brk #0")
#           else // widely used and supported elsewhere.
#               define XEYDAY_DEBUG_BREAK __asm__ volatile ("brk #0xf000")
#           endif
#       elif defined(XEYDAY_ARCHITECTURE_ARM32)
#           if defined(XEYDAY_PLATFORM_WINDOWS)
//              Windows on ARM recognises UDF #0xfe as a software breakpoint.
#               define XEYDAY_DEBUG_BREAK __asm__ volatile ("udf #0xfe")
#           elif defined(__linux__) // Linux, including Android, OHOS
//              Linux recognises these UDF instructions as software breakpoints.
//              BKPT is not officially supported by the 32-bit ARM Linux kernel.
#               if defined(XEYDAY_ARCHITECTURE_ARM_THUMB)
#                   define XEYDAY_DEBUG_BREAK __asm__ volatile ("udf #1")
#               else
#                   define XEYDAY_DEBUG_BREAK __asm__ volatile ("udf #16")
#               endif
#           elif defined(__OpenBSD__) || defined(__NetBSD__)
//              OpenBSD and NetBSD recognise UDF #0xfdee as a GDB breakpoint in ARM mode.
//              NetBSD also recognises UDF #0xfe in Thumb mode.
//              OpenBSD lacks Thumb breakpoint handling, although GDB uses SVC #0xfe for it.
#               if defined(XEYDAY_ARCHITECTURE_ARM_THUMB)
#                   define XEYDAY_DEBUG_BREAK __asm__ volatile ("udf #0xfe")
#               else
#                   define XEYDAY_DEBUG_BREAK __asm__ volatile ("udf #0xfdee")
#               endif
#           else
#               define XEYDAY_DEBUG_BREAK __asm__ volatile ("bkpt #0")
#           endif
#       elif defined(XEYDAY_ARCHITECTURE_POWERPC)
#           if defined(XEYDAY_COMPILER_CLANG_COMPATIBLE)
#               define XEYDAY_DEBUG_BREAK __asm__ volatile ("trap")
#           else
#               define XEYDAY_DEBUG_BREAK __asm__ volatile ("tw 12, 2, 2")
#           endif
#       elif defined(XEYDAY_ARCHITECTURE_MIPS)
#           define XEYDAY_DEBUG_BREAK __asm__ volatile ("break 0")
#       elif defined(XEYDAY_ARCHITECTURE_SPARC)
#           define XEYDAY_DEBUG_BREAK __asm__ volatile ("ta 1")
#       elif defined(XEYDAY_ARCHITECTURE_S390)
#           if defined(XEYDAY_PLATFORM_ZOS) // z/OS ptrace software breakpoint convention.
#               define XEYDAY_DEBUG_BREAK __asm__ volatile ("svc 144")
#           else // Generic debugtrap emitted by LLVM and GCC and recognizable by Linux.
#               define XEYDAY_DEBUG_BREAK __asm__ volatile ("j .+2")
#           endif
#       elif defined(XEYDAY_ARCHITECTURE_RISCV)
#           define XEYDAY_DEBUG_BREAK __asm__ volatile ("ebreak")
#       elif defined(XEYDAY_ARCHITECTURE_E2K)
#           define XEYDAY_DEBUG_BREAK __asm__ volatile ("setsft")
#       elif defined(XEYDAY_ARCHITECTURE_LOONGARCH)
#           define XEYDAY_DEBUG_BREAK __asm__ volatile ("break 4")
#       endif
#   endif
//  __builtin_debugtrap is a last-resort fallback because its target-specific
//  implementation may not follow the operating system's breakpoint convention
//  (e.g. z/Architecture on z/OS and ARM32 on Linux, NetBSD and OpenBSD)
//  or may emit a non-resumable execution trap (e.g. unreachable on WebAssembly).
#   if !defined(XEYDAY_DEBUG_BREAK) && !defined(XEYDAY_ARCHITECTURE_WASM) && XEYDAY_HAS_BUILTIN(__builtin_debugtrap)
#       define XEYDAY_DEBUG_BREAK __builtin_debugtrap()
#   endif
#endif

// Execution trap
// Intended to terminate execution abnormally.
// Falls back to XEYDAY_DEBUG_BREAK if no dedicated trap intrinsic is available,
// or to undefined behaviour if neither mechanism is supported.
#ifndef XEYDAY_DEBUG_TRAP
#   if defined(XEYDAY_COMPILER_MSVC_COMPATIBLE) && \
        (defined(XEYDAY_ARCHITECTURE_X86) || defined(XEYDAY_ARCHITECTURE_X64))
        extern "C" void __cdecl __ud2(void);
#       define XEYDAY_DEBUG_TRAP __ud2()
#   elif defined(XEYDAY_COMPILER_MSVC_COMPATIBLE) && defined(XEYDAY_ARCHITECTURE_ARM32)
        extern "C" void __cdecl __emit(unsigned int);
#       define XEYDAY_DEBUG_TRAP __emit(0xde00)
#   elif XEYDAY_HAS_BUILTIN(__builtin_trap)
#       define XEYDAY_DEBUG_TRAP __builtin_trap()
#   elif defined(XEYDAY_DEBUG_BREAK)
#       define XEYDAY_DEBUG_TRAP XEYDAY_DEBUG_BREAK
#   else
#       define XEYDAY_DEBUG_TRAP static_cast<void>(*static_cast<volatile unsigned char*>(nullptr) = 0)
#   endif
#endif
