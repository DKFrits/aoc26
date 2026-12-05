#include "core/registry.hpp"

#include <catch2/catch_test_macros.hpp>

namespace {
// Paste the puzzle example between the raw-string delimiters.
constexpr std::string_view example = R"(
)";
} // namespace

TEST_CASE("day05 part 1", "[day05]") {
    CHECK(aoc::solve(5, 1, example.substr(1)) == "0");
}

TEST_CASE("day05 part 2", "[day05]") {
    CHECK(aoc::solve(5, 2, example.substr(1)) == "0");
}