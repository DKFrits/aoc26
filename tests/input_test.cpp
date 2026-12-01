#include "core/input.hpp"

#include <catch2/catch_test_macros.hpp>

#include <cstdint>
#include <string_view>
#include <vector>

TEST_CASE("ints parses signed numbers", "[core]") {
    REQUIRE(aoc::ints("a-3,b4 x-y 12") == std::vector<std::int64_t>{-3, 4, 12});
}

TEST_CASE("lines handles CRLF", "[core]") {
    REQUIRE(aoc::lines("a\r\nb\r\n") == std::vector<std::string_view>{"a", "b"});
}
