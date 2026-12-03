cmake_minimum_required(VERSION 4.2)

project(xeyday.fundamentals
    DESCRIPTION "Fundamental types, constants, target environment detection, intrinsics, compiler abstractions and CMake support."
    HOMEPAGE_URL "https://github.com/Xeyday/fundamentals"
    LANGUAGES CXX
)

include(cmake/target_sources_grouped.cmake)

set(XEYDAY_FUNDAMENTALS_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}")
set(XEYDAY_FUNDAMENTALS_INCLUDE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/include")

option(XEYDAY_FUNDAMENTALS_ENABLE_CXX20_MODULE "Enable Xeyday.Fundamentals C++20 named module" OFF)

add_subdirectory(src)
