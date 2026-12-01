#include "core/input.hpp"
#include "core/registry.hpp"

#include <catch2/catch_test_macros.hpp>

#include <filesystem>
#include <stdexcept>
#include <string>

namespace {

// Counts: 7 x4, 5 x3, 9 x2, 3 x1  (no ties at the cut-off)
constexpr std::string_view example = "7\n7\n7\n7\n5\n5\n5\n9\n9\n3\n";

auto part1(std::string_view input) { return aoc::solve(1, 1, input); }
auto part2(std::string_view input) { return aoc::solve(1, 2, input); }

} // namespace

TEST_CASE("day01 part 1 multiplies the three most frequent IDs", "[day01]") {
    CHECK(part1(example) == "315"); // 7 * 5 * 9
}

TEST_CASE("day01 part 2 multiplies the three least frequent IDs", "[day01]") {
    CHECK(part2(example) == "135"); // 3 * 9 * 5
}

TEST_CASE("day01 result does not depend on input order", "[day01]") {
    constexpr std::string_view shuffled = "9\n7\n5\n3\n7\n5\n9\n7\n5\n7\n";
    CHECK(part1(shuffled) == "315");
    CHECK(part2(shuffled) == "135");
}

TEST_CASE("day01 handles CRLF and a missing trailing newline", "[day01]") {
    constexpr std::string_view crlf = "7\r\n7\r\n7\r\n7\r\n5\r\n5\r\n5\r\n9\r\n9\r\n3";
    CHECK(part1(crlf) == "315");
    CHECK(part2(crlf) == "135");
}

TEST_CASE("day01 breaks count ties by lowest ID", "[day01]") {
    // 10 x5, then 1/2/3/4 all x2
    constexpr std::string_view ties = "4\n3\n2\n1\n4\n3\n2\n1\n10\n10\n10\n10\n10\n";
    CHECK(part1(ties) == "20"); // 10 * 1 * 2
    CHECK(part2(ties) == "6");  // 1 * 2 * 3
}

TEST_CASE("day01 with exactly three distinct IDs uses all of them", "[day01]") {
    constexpr std::string_view three = "2\n3\n3\n5\n5\n5\n";
    CHECK(part1(three) == "30");
    CHECK(part2(three) == "30");
}

TEST_CASE("day01 large IDs do not overflow", "[day01]") {
    constexpr std::string_view big = "100000\n200000\n200000\n300000\n300000\n300000\n";
    CHECK(part1(big) == "6000000000000000");
}

TEST_CASE("day01 rejects input with fewer than three distinct IDs", "[day01]") {
    CHECK_THROWS_AS(part1("1\n1\n2\n"), std::runtime_error);
    CHECK_THROWS_AS(part2("1\n1\n2\n"), std::runtime_error);
    CHECK_THROWS_AS(part1(""), std::runtime_error);
}

// Regression test against the real puzzle input. Inputs are git-ignored, so
// this is skipped on machines (e.g. CI) that do not have inputs/day01.txt.
TEST_CASE("day01 real input", "[day01][input]") {
    const auto path = aoc::input_path(1);
    if (!std::filesystem::exists(path)) {
        SKIP("inputs/day01.txt not present");
    }
    const std::string input = aoc::read_file(path);
    CHECK(part1(input) == "128108430");
    CHECK(part2(input) == "511511116");
}
