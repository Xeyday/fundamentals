# SPDX-FileCopyrightText: 2026 Sultan Luchezarniy and Xeyday contributors <https://github.com/Xeyday>
# SPDX-License-Identifier: UPL-1.0

add_library(xeyday.fundamentals STATIC)
add_library(xeyday::fundamentals ALIAS xeyday.fundamentals)

target_sources_grouped(xeyday.fundamentals
    PUBLIC
    FILE_SET HEADERS
    BASE_DIRS "${XEYDAY_FUNDAMENTALS_INCLUDE_DIR}"
    SOURCE_GROUP "Headers"
    FILES
    "${XEYDAY_FUNDAMENTALS_INCLUDE_DIR}/xeyday/xeyday_target_environment.hpp"
    "${XEYDAY_FUNDAMENTALS_INCLUDE_DIR}/xeyday/xeyday_alloca.hpp"
    "${XEYDAY_FUNDAMENTALS_INCLUDE_DIR}/xeyday/xeyday_prefetch.hpp"
    "${XEYDAY_FUNDAMENTALS_INCLUDE_DIR}/xeyday/xeyday_debug_break.hpp"

    FILE_SET CXX_MODULES
    BASE_DIRS "${XEYDAY_FUNDAMENTALS_SOURCE_DIR}/modules"
    SOURCE_GROUP "Modules"
    FILES
    "${XEYDAY_FUNDAMENTALS_MODULES_DIR}/xeyday/atomic.ixx"
    "${XEYDAY_FUNDAMENTALS_MODULES_DIR}/xeyday/typedefs.ixx"
    "${XEYDAY_FUNDAMENTALS_MODULES_DIR}/xeyday/xeyday.fundamentals.ixx"
)
