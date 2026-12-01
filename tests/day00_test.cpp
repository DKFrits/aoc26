#include "core/input.hpp"
#include "core/registry.hpp"

#include <catch2/catch_test_macros.hpp>

namespace {
constexpr std::string_view example = "1 2 3\n-4 5\n10\n";
}

TEST_CASE("day00 part 1", "[day00]") {
    REQUIRE(aoc::solve(0, 1, example) == "17");
}

TEST_CASE("day00 part 2", "[day00]") {
    REQUIRE(aoc::solve(0, 2, example) == "18");
}

TEST_CASE("ints parses signed numbers", "[core]") {
    REQUIRE(aoc::ints("a-3,b4 x-y 12") == std::vector<std::int64_t>{-3, 4, 12});
}

TEST_CASE("lines handles CRLF", "[core]") {
    REQUIRE(aoc::lines("a\r\nb\r\n") == std::vector<std::string_view>{"a", "b"});
}
