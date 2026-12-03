# SPDX-FileCopyrightText: 2026 Sultan Luchezarniy and Xeyday contributors <https://github.com/Xeyday>
# SPDX-License-Identifier: UPL-1.0

# Minimum supported CMake version: 3.18.
# SOURCE_GROUP applies to the current source section, or to the entire
# FILE_SET on CMake 4.5 and newer. PROPERTIES is terminal within a FILE_SET.
# Each property takes exactly one value argument (quote list values).
function(target_sources_grouped target)
    if (CMAKE_VERSION VERSION_LESS 3.18)
        message(FATAL_ERROR "target_sources_grouped requires CMake 3.18 or newer")
    endif()

    if (NOT TARGET "${target}")
        message(FATAL_ERROR "target_sources_grouped: unknown target '${target}'")
    endif()

    get_property(aliased_target TARGET "${target}" PROPERTY ALIASED_TARGET)
    if (NOT "${aliased_target}" STREQUAL "")
        string(CONCAT target "${aliased_target}")
    endif()

    if (ARGC LESS 2)
        message(FATAL_ERROR "target_sources_grouped: expected a source scope")
    endif()

    set(index 1)
    set(scope "")
    set(code "")
    set(group_file_index 0)

    while (index LESS ARGC)
        string(CONCAT arg "${ARGV${index}}")

        if ("${arg}" MATCHES "^(PRIVATE|PUBLIC|INTERFACE)$")
            set(scope "${arg}")
            math(EXPR index "${index} + 1")

            if (index EQUAL ARGC OR "${ARGV${index}}" MATCHES "^(PRIVATE|PUBLIC|INTERFACE)$")
                message(FATAL_ERROR "target_sources_grouped: empty ${scope} section")
            endif()
        elseif ("${scope}" STREQUAL "" OR NOT "${arg}" STREQUAL "FILE_SET")
            message(FATAL_ERROR "target_sources_grouped: expected a source scope, got '${arg}'")
        endif()

        set(set_index -1)
        set(group_index -1)
        set(source_args "")
        set(file_indices "")
        set(property_code "")
        set(collect_files TRUE)
        set(set_type "")

        if ("${ARGV${index}}" STREQUAL "FILE_SET")
            if (CMAKE_VERSION VERSION_LESS 3.23)
                message(FATAL_ERROR "target_sources_grouped: FILE_SET requires CMake 3.23 or newer")
            endif()

            math(EXPR index "${index} + 1")
            if (index EQUAL ARGC OR "${ARGV${index}}" MATCHES "^(PRIVATE|PUBLIC|INTERFACE|FILE_SET|TYPE|BASE_DIRS|FILES|SOURCE_GROUP|PROPERTIES)?$")
                message(FATAL_ERROR "target_sources_grouped: expected a FILE_SET name")
            endif()

            set(set_index ${index})
            string(CONCAT set_type "${ARGV${index}}")
            set(collect_files FALSE)
            math(EXPR index "${index} + 1")
        endif()

        while (index LESS ARGC)
            string(CONCAT arg "${ARGV${index}}")

            if ("${arg}" MATCHES "^(PRIVATE|PUBLIC|INTERFACE|FILE_SET)$")
                break()
            elseif ("${arg}" STREQUAL "SOURCE_GROUP")
                math(EXPR index "${index} + 1")
                if (index EQUAL ARGC)
                    message(FATAL_ERROR "target_sources_grouped: expected a source group name")
                endif()
                if (group_index GREATER_EQUAL 0)
                    message(FATAL_ERROR "target_sources_grouped: duplicate SOURCE_GROUP")
                endif()

                set(group_index ${index})
                math(EXPR index "${index} + 1")
            elseif ("${arg}" STREQUAL "PROPERTIES")
                if (set_index LESS 0)
                    message(FATAL_ERROR "target_sources_grouped: PROPERTIES requires FILE_SET")
                endif()

                math(EXPR index "${index} + 1")
                set(property_count 0)

                while (index LESS ARGC)
                    string(CONCAT arg "${ARGV${index}}")
                    if ("${arg}" MATCHES "^(PRIVATE|PUBLIC|INTERFACE|FILE_SET)$")
                        break()
                    endif()

                    math(EXPR value_index "${index} + 1")
                    if (value_index GREATER_EQUAL ARGC OR "${arg}" STREQUAL "")
                        message(FATAL_ERROR "target_sources_grouped: expected a property name/value pair")
                    endif()
                    if ("${arg}" MATCHES "^(TYPE|BASE_DIRS|FILES|PROPERTIES)$")
                        message(FATAL_ERROR "target_sources_grouped: PROPERTIES must be last in a FILE_SET section")
                    endif()

                    if ("${arg}" STREQUAL "SOURCE_GROUP")
                        if (group_index GREATER_EQUAL 0)
                            message(FATAL_ERROR "target_sources_grouped: duplicate SOURCE_GROUP")
                        endif()
                        set(group_index ${value_index})
                    else()
                        if (CMAKE_VERSION VERSION_LESS 4.3)
                            message(FATAL_ERROR "target_sources_grouped: FILE_SET property '${arg}' requires CMake 4.3 or newer")
                        endif()
                        if (CMAKE_VERSION VERSION_LESS 4.4 AND "${arg}" MATCHES "^(COMPILE_DEFINITIONS|COMPILE_OPTIONS|CXX_SCAN_FOR_MODULES|JOB_POOL_COMPILE|INCLUDE_DIRECTORIES|INDEPENDENT_FILES|INTERFACE_COMPILE_DEFINITIONS|INTERFACE_COMPILE_OPTIONS|INTERFACE_INCLUDE_DIRECTORIES|INTERFACE_SOURCES|SCOPE|SKIP_LINTING|SKIP_PRECOMPILE_HEADERS|SKIP_UNITY_BUILD_INCLUSION|SOURCES)$")
                            message(FATAL_ERROR "target_sources_grouped: FILE_SET property '${arg}' requires CMake 4.4 or newer")
                        endif()
                        if (CMAKE_VERSION VERSION_LESS 4.5 AND "${arg}" MATCHES "^(LANGUAGE|RULE_PATTERNS)$")
                            message(FATAL_ERROR "target_sources_grouped: FILE_SET property '${arg}' requires CMake 4.5 or newer")
                        endif()

                        string(APPEND property_code
                            "set_property(FILE_SET \"\${ARGV${set_index}}\" TARGET \"\${target}\" "
                            "PROPERTY \"\${ARGV${index}}\" \"\${ARGV${value_index}}\")\n"
                        )
                    endif()

                    math(EXPR index "${index} + 2")
                    math(EXPR property_count "${property_count} + 1")
                endwhile()

                if (property_count EQUAL 0)
                    message(FATAL_ERROR "target_sources_grouped: empty PROPERTIES section")
                endif()
            elseif (set_index GREATER_EQUAL 0 AND "${arg}" STREQUAL "TYPE")
                set(collect_files FALSE)
                string(APPEND source_args " \"\${ARGV${index}}\"")
                math(EXPR index "${index} + 1")
                if (index EQUAL ARGC OR "${ARGV${index}}" MATCHES "^(PRIVATE|PUBLIC|INTERFACE|FILE_SET|TYPE|BASE_DIRS|FILES|SOURCE_GROUP|PROPERTIES)?$")
                    message(FATAL_ERROR "target_sources_grouped: expected a FILE_SET type")
                endif()
                string(CONCAT set_type "${ARGV${index}}")
                string(APPEND source_args " \"\${ARGV${index}}\"")
                math(EXPR index "${index} + 1")
            else()
                if (set_index GREATER_EQUAL 0 AND "${arg}" STREQUAL "BASE_DIRS")
                    set(collect_files FALSE)
                elseif (set_index GREATER_EQUAL 0 AND "${arg}" STREQUAL "FILES")
                    set(collect_files TRUE)
                elseif (collect_files)
                    list(APPEND file_indices ${index})
                endif()

                string(APPEND source_args " \"\${ARGV${index}}\"")
                math(EXPR index "${index} + 1")
            endif()
        endwhile()

        if (set_index GREATER_EQUAL 0)
            if (CMAKE_VERSION VERSION_LESS 3.28 AND "${set_type}" STREQUAL "CXX_MODULES")
                message(FATAL_ERROR "target_sources_grouped: CXX_MODULES requires CMake 3.28 or newer")
            endif()
            if (CMAKE_VERSION VERSION_LESS 4.4 AND "${set_type}" STREQUAL "SOURCES")
                message(FATAL_ERROR "target_sources_grouped: SOURCES file sets require CMake 4.4 or newer")
            endif()
            if (CMAKE_VERSION VERSION_LESS 4.5 AND "${set_type}" MATCHES "^(SYCL|SYCL_HEADERS)$")
                message(FATAL_ERROR "target_sources_grouped: SYCL file sets require CMake 4.5 or newer")
            endif()

            string(APPEND code
                "target_sources(\"\${target}\" ${scope} FILE_SET \"\${ARGV${set_index}}\"${source_args})\n"
                "${property_code}"
            )
        else()
            if ("${source_args}" STREQUAL "")
                message(FATAL_ERROR "target_sources_grouped: empty ${scope} section")
            endif()
            string(APPEND code "target_sources(\"\${target}\" ${scope}${source_args})\n")
        endif()

        if (group_index GREATER_EQUAL 0)
            if (set_index GREATER_EQUAL 0 AND NOT CMAKE_VERSION VERSION_LESS 4.5)
                string(APPEND code
                    "set_property(FILE_SET \"\${ARGV${set_index}}\" TARGET \"\${target}\" "
                    "PROPERTY SOURCE_GROUP \"\${ARGV${group_index}}\")\n"
                )
            else()
                # Legacy grouping is directory-scoped and applies only to the
                # files explicitly supplied in this declaration.
                if ("${file_indices}" STREQUAL "")
                    message(FATAL_ERROR "target_sources_grouped: legacy SOURCE_GROUP requires explicit files in this declaration")
                endif()

                get_target_property(target_source_dir "${target}" SOURCE_DIR)
                if (NOT "${target_source_dir}" STREQUAL "${CMAKE_CURRENT_SOURCE_DIR}")
                    message(FATAL_ERROR "target_sources_grouped: source_group requires the target's source directory")
                endif()

                string(CONCAT group_name "${ARGV${group_index}}")
                if ("${group_name}" MATCHES "^(TREE|PREFIX|FILES|REGULAR_EXPRESSION)$" OR
                    (NOT CMAKE_VERSION VERSION_LESS 4.5 AND "${group_name}" MATCHES "^(FILE_SETS|TARGET)$"))
                    message(FATAL_ERROR "target_sources_grouped: '${group_name}' is reserved by source_group")
                endif()

                set(group_args "")
                foreach (file_index IN LISTS file_indices)
                    string(CONCAT file_arg "${ARGV${file_index}}")
                    if ("${file_arg}" MATCHES "\\$<")
                        if (CMAKE_VERSION VERSION_LESS 4.3)
                            message(FATAL_ERROR "target_sources_grouped: generator expressions in source_group require CMake 4.3 or newer")
                        endif()
                        string(APPEND group_args " \"\${ARGV${file_index}}\"")
                    else()
                        # source_group does not split a quoted literal list into
                        # individual files. Expand only non-generator lists.
                        foreach (file IN LISTS file_arg)
                            if (NOT "${file}" STREQUAL "")
                                get_filename_component(group_file_${group_file_index} "${file}" ABSOLUTE BASE_DIR "${CMAKE_CURRENT_SOURCE_DIR}")
                                string(APPEND group_args " \"\${group_file_${group_file_index}}\"")
                                math(EXPR group_file_index "${group_file_index} + 1")
                            endif()
                        endforeach()
                    endif()
                endforeach()

                if (NOT "${group_args}" STREQUAL "")
                    string(APPEND code "source_group(\"\${ARGV${group_index}}\" FILES${group_args})\n")
                endif()
            endif()
        endif()
    endwhile()

    # Evaluate only references to argument variables, never interpolated user
    # argument values. This preserves the original argument boundaries.
    cmake_language(EVAL CODE "${code}")
endfunction()
