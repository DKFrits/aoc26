#include "core/registry.hpp"

#include <catch2/catch_test_macros.hpp>

// Day 0 is only a sample and is not registered, so these tests are hidden
// ("[.]" tag): they do not run by default or in ctest.
// Run explicitly with: aoc_tests "[day00]"

namespace {
constexpr std::string_view example = "1 2 3\n-4 5\n10\n";
}

TEST_CASE("day00 part 1", "[.][day00]") {
    REQUIRE(aoc::solve(0, 1, example) == "17");
}

TEST_CASE("day00 part 2", "[.][day00]") {
    REQUIRE(aoc::solve(0, 2, example) == "18");
}
