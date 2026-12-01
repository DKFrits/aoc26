#include "core/log.hpp"

#include <catch2/catch_test_macros.hpp>

#include <format>

using aoc::log::Color;
using aoc::log::paint;

TEST_CASE("paint wraps text in color and reset codes", "[log]") {
    CHECK(std::format("{}", paint(Color::Aqua, "[Day 01]")) == "\033[36m[Day 01]\033[0m");
}

TEST_CASE("paint applies format spec to the text only", "[log]") {
    CHECK(std::format("{:<4}", paint(Color::Red, "ab")) == "\033[91mab  \033[0m");
}
