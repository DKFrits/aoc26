#include "core/registry.hpp"

#include <catch2/catch_test_macros.hpp>
#include <catch2/generators/catch_generators.hpp>

#include <string>
#include <string_view>

namespace {

auto part1(std::string_view input) { return aoc::solve(2, 1, input); }

} // namespace

// Examples from the puzzle text. Each program is one line of input.
TEST_CASE("day02 part 1 examples", "[day02]") {
    const auto [program, distance] = GENERATE(table<std::string_view, std::string>({
        {"roygbv", "11"},
        {"vbgyor", "30"},
        {"vvvvvv", "35"},
    }));
    CAPTURE(program);

    CHECK(part1(program) == distance);
}

TEST_CASE("day02 part 1 accepts a trailing newline", "[day02]") {
    CHECK(part1("roygbv\n") == "11");
    CHECK(part1("roygbv\r\n") == "11");
}

// TODO: add part 2 once its example is known.
