#include "core/registry.hpp"

#include <catch2/catch_test_macros.hpp>

namespace {
// Paste the puzzle example between the raw-string delimiters.
constexpr std::string_view example = R"(
)";
} // namespace

TEST_CASE("day04 part 1", "[day04]") {
    CHECK(aoc::solve(4, 1, example.substr(1)) == "0");
}

TEST_CASE("day04 part 2", "[day04]") {
    CHECK(aoc::solve(4, 2, example.substr(1)) == "0");
}