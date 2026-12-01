cmake_minimum_required(VERSION 3.28)

project(aoc26
    VERSION 0.1.0
    DESCRIPTION "Advent of Code 2026"
    LANGUAGES CXX)

# ---- Language standard -------------------------------------------------------
# 23 is the default. With MSVC, CMake already maps C++23 to /std:c++latest,
# which also enables every C++26 feature MSVC has implemented, so 26 is only
# meaningful for clang-cl / GCC / Clang.
set(AOC_CXX_STANDARD 23 CACHE STRING "C++ standard to use (23 or 26)")
if(MSVC AND NOT CMAKE_CXX_COMPILER_ID STREQUAL "Clang" AND AOC_CXX_STANDARD GREATER 23)
    message(STATUS "MSVC has no C++26 mode; using C++23 (/std:c++latest)")
    set(AOC_CXX_STANDARD 23)
endif()
set(CMAKE_CXX_STANDARD ${AOC_CXX_STANDARD})
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(AOC_BUILD_TESTS "Build unit tests" ON)
option(AOC_WARNINGS_AS_ERRORS "Treat compiler warnings as errors" OFF)

include(cmake/CompilerOptions.cmake)

# ---- Core helpers ------------------------------------------------------------
add_library(aoc_core STATIC
    src/core/input.cpp
    src/core/log.cpp
    src/core/registry.cpp)
target_include_directories(aoc_core PUBLIC src)
target_link_libraries(aoc_core PUBLIC aoc_options)
target_compile_definitions(aoc_core PUBLIC
    AOC_INPUT_DIR="${CMAKE_CURRENT_SOURCE_DIR}/inputs")

# ---- Days --------------------------------------------------------------------
# Every days/dayNN.cpp is picked up automatically. OBJECT library so the
# self-registration statics are never dropped by the linker.
file(GLOB AOC_DAY_SOURCES CONFIGURE_DEPENDS days/day*.cpp)
add_library(aoc_days OBJECT ${AOC_DAY_SOURCES})
target_link_libraries(aoc_days PUBLIC aoc_core)

# ---- Runner ------------------------------------------------------------------
add_executable(aoc src/main.cpp)
target_link_libraries(aoc PRIVATE aoc_days aoc_core)

# ---- Tests -------------------------------------------------------------------
if(AOC_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
