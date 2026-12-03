// SPDX-FileCopyrightText: 2026 Sultan Luchezarniy and Xeyday contributors <https://github.com/Xeyday>
// SPDX-License-Identifier: UPL-1.0

/**
 * @file
 * @copyright Copyright (c) 2026 Sultan Luchezarniy and Xeyday contributors <https://github.com/Xeyday>
 */
#pragma once

#include "xeyday_target_environment.hpp"

// Stack allocation
#ifndef XEYDAY_ALLOCA
#   if XEYDAY_HAS_BUILTIN(__builtin_alloca)
#       define XEYDAY_ALLOCA __builtin_alloca
#   elif defined(XEYDAY_COMPILER_MSVC_COMPATIBLE)
#       if defined(_PREFAST_)
#           include <malloc.h> // Bring in original declaration with SAL when /analyze is enabled
#       else
            extern "C" void* __cdecl _alloca(decltype(sizeof(0)) size);
#       endif
#       define XEYDAY_ALLOCA _alloca
#   elif defined(alloca)
#      define XEYDAY_ALLOCA alloca
#   elif __has_include(<alloca.h>)
#       include <alloca.h>
#       define XEYDAY_ALLOCA alloca
#   endif
#endif
