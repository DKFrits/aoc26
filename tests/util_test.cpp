#include "core/util.hpp"

#include <catch2/catch_test_macros.hpp>

#include <map>
#include <string>
#include <unordered_map>

TEST_CASE("trim strips surrounding whitespace", "[util]") {
    CHECK(aoc::trim("  a b \r\n") == "a b");
    CHECK(aoc::trim(" \t ").empty());
    CHECK(aoc::trim("") == "");
}

TEST_CASE("try_parse accepts well formed numbers", "[util]") {
    CHECK(aoc::try_parse("42") == 42);
    CHECK(aoc::try_parse<int>(" -7 ") == -7);
    CHECK(aoc::try_parse<int>("+5") == 5);
    CHECK(aoc::try_parse<double>("1.5") == 1.5);
}

TEST_CASE("try_parse rejects bad input", "[util]") {
    CHECK_FALSE(aoc::try_parse("").has_value());
    CHECK_FALSE(aoc::try_parse("12abc").has_value());
    CHECK_FALSE(aoc::try_parse("+-3").has_value());
    CHECK_FALSE(aoc::try_parse<std::uint8_t>("300").has_value()); // overflow
}

TEST_CASE("to_int returns value or throws", "[util]") {
    CHECK(aoc::to_int("123") == 123);
    CHECK(aoc::to_int<int>("-9") == -9);
    CHECK_THROWS_AS(aoc::to_int("x"), std::invalid_argument);
}

TEST_CASE("sorted_by_value orders by value, then key", "[util]") {
    const std::unordered_map<std::string, int> counts{{"b", 2}, {"a", 2}, {"c", 5}, {"d", 1}};

    const auto asc = aoc::sorted_by_value(counts);
    REQUIRE(asc.size() == 4);
    CHECK(asc[0] == std::pair<std::string, int>{"d", 1});
    CHECK(asc[1].first == "a"); // tie on 2, key order
    CHECK(asc[2].first == "b");
    CHECK(asc[3].first == "c");

    const auto desc = aoc::sorted_by_value(counts, std::ranges::greater{});
    CHECK(desc.front().first == "c");
    CHECK(desc.back().first == "d");
}
