# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

if(BEMAN_ENUM_FORMATTING_USE_MODULES)
    target_sources(
        beman.enum_formatting
        PUBLIC
            FILE_SET CXX_MODULES FILES enum_formatting.cppm
            FILE_SET HEADERS
                FILES
                    config.hpp
                    enum_formatting.hpp
                    annotations.hpp
                    detail_unexported/concepts.hpp
                    detail_unexported/format_specification.hpp
                    detail_unexported/meta.hpp
                    detail_unexported/to_string.hpp
                    format.hpp
                    string.hpp
                    utility.hpp
                    "${PROJECT_BINARY_DIR}/include/beman/enum_formatting/config_generated.hpp"
    )
else()
    target_sources(
        beman.enum_formatting
        PUBLIC
            FILE_SET HEADERS
                FILES
                    config.hpp
                    enum_formatting.hpp
                    annotations.hpp
                    detail_unexported/concepts.hpp
                    detail_unexported/format_specification.hpp
                    detail_unexported/meta.hpp
                    detail_unexported/to_string.hpp
                    format.hpp
                    string.hpp
                    utility.hpp
                    "${PROJECT_BINARY_DIR}/include/beman/enum_formatting/config_generated.hpp"
    )
endif()

if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    if(BEMAN_ENUM_FORMATTING_USE_MODULES)
        target_compile_options(beman.enum_formatting PUBLIC -freflection)
    else()
        target_compile_options(beman.enum_formatting INTERFACE -freflection)
    endif()
else()
    message(
        WARNING
        "Compiler may need manual arguments to enable reflection support."
    )
endif()
