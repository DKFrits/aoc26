# Shared warning / conformance flags, applied through an INTERFACE target.
add_library(aoc_options INTERFACE)

if(MSVC)
    # Understood by both cl.exe and clang-cl.
    target_compile_options(aoc_options INTERFACE
        /W4                 # high warning level
        /permissive-        # strict standard conformance
        /utf-8)             # source and execution charset UTF-8

    if(CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
        # clang-cl: extra Clang diagnostics; vcpkg headers come in via -imsvc,
        # which clang already treats as system headers.
        target_compile_options(aoc_options INTERFACE
            -Wshadow -Wconversion -Wno-sign-conversion)
    else()
        # cl.exe only.
        target_compile_options(aoc_options INTERFACE
            /Zc:__cplusplus     # report real __cplusplus value
            /Zc:preprocessor    # conforming preprocessor
            /external:anglebrackets
            /external:W0)       # silence warnings from third-party headers
    endif()
else()
    target_compile_options(aoc_options INTERFACE
        -Wall -Wextra -Wpedantic -Wconversion -Wshadow)
endif()

if(AOC_WARNINGS_AS_ERRORS)
    set(CMAKE_COMPILE_WARNING_AS_ERROR ON)
endif()
