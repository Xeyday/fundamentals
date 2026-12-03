add_library(xeyday.fundamentals.headers INTERFACE)
add_library(xeyday::fundamentals::headers ALIAS xeyday.fundamentals.headers)

target_sources(xeyday.fundamentals.headers
    INTERFACE
    FILE_SET HEADERS
    BASE_DIRS "${XEYDAY_FUNDAMENTALS_INCLUDE_DIR}"
    FILES
    "${XEYDAY_FUNDAMENTALS_INCLUDE_DIR}/xeyday/xeyday_target_environment.hpp"
    "${XEYDAY_FUNDAMENTALS_INCLUDE_DIR}/xeyday/xeyday_types.hpp"
    "${XEYDAY_FUNDAMENTALS_INCLUDE_DIR}/xeyday/xeyday_alloca.hpp"
    "${XEYDAY_FUNDAMENTALS_INCLUDE_DIR}/xeyday/xeyday_prefetch.hpp"
    "${XEYDAY_FUNDAMENTALS_INCLUDE_DIR}/xeyday/xeyday_debug_break.hpp"
)

if (XEYDAY_FUNDAMENTALS_ENABLE_CXX20_MODULE)
    add_library(xeyday.fundamentals.module.objects OBJECT EXCLUDE_FROM_ALL)

    target_compile_features(xeyday.fundamentals.module.objects
        PUBLIC
        cxx_std_20
    )

    target_compile_definitions(xeyday.fundamentals.module.objects
        PRIVATE
        XEYDAY_FUNDAMENTALS_EXPORTS
    )

    target_link_libraries(xeyday.fundamentals.module.objects
        PRIVATE
        xeyday::fundamentals::headers
    )

    target_sources(xeyday.fundamentals.module.objects
        PUBLIC
        FILE_SET CXX_MODULES
        FILES
        "${CMAKE_CURRENT_SOURCE_DIR}/xeyday.fundamentals.ixx"
    )

    add_library(xeyday.fundamentals.module INTERFACE)
    add_library(xeyday::fundamentals::module ALIAS xeyday.fundamentals.module)

    target_link_libraries(xeyday.fundamentals.module
        INTERFACE
        xeyday.fundamentals.module.objects
        $<TARGET_OBJECTS:xeyday.fundamentals.module.objects>
    )
endif()

add_library(xeyday.fundamentals INTERFACE)
add_library(xeyday::fundamentals ALIAS xeyday.fundamentals)

target_link_libraries(xeyday.fundamentals
    INTERFACE
    xeyday::fundamentals::headers
)

if (XEYDAY_FUNDAMENTALS_ENABLE_CXX20_MODULE)
    target_link_libraries(xeyday.fundamentals
        INTERFACE
        xeyday::fundamentals::module
    )
endif()
