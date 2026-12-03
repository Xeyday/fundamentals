# SPDX-FileCopyrightText: 2026 Sultan Luchezarniy and Xeyday contributors <https://github.com/Xeyday>
# SPDX-License-Identifier: UPL-1.0

cmake_minimum_required(VERSION 4.2)

project(xeyday.fundamentals
    DESCRIPTION "Fundamental types, constants, target environment detection, intrinsics, compiler abstractions and CMake support."
    HOMEPAGE_URL "https://github.com/Xeyday/fundamentals"
    LANGUAGES CXX
)

function(xeyday_require_cxx20)
    if (NOT DEFINED CMAKE_CXX_STANDARD)
        set(CMAKE_CXX_STANDARD 20 PARENT_SCOPE)
        set(CMAKE_CXX_STANDARD_REQUIRED ON PARENT_SCOPE)
    elseif (CMAKE_CXX_STANDARD LESS 20 OR CMAKE_CXX_STANDARD STREQUAL "98")
        message(FATAL_ERROR "C++20 or later is required.")
    endif()
endfunction()

xeyday_require_cxx20()

include(cmake/target_sources_grouped.cmake)

set(XEYDAY_FUNDAMENTALS_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}")
set(XEYDAY_FUNDAMENTALS_INCLUDE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/include")
set(XEYDAY_FUNDAMENTALS_MODULES_DIR "${CMAKE_CURRENT_SOURCE_DIR}/modules")

add_subdirectory(src)
