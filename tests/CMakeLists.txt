find_package(Catch2 3 CONFIG REQUIRED)

file(GLOB AOC_TEST_SOURCES CONFIGURE_DEPENDS *.cpp)
add_executable(aoc_tests ${AOC_TEST_SOURCES})
target_link_libraries(aoc_tests PRIVATE aoc_days aoc_core Catch2::Catch2WithMain)

include(Catch)
catch_discover_tests(aoc_tests)
