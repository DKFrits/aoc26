// Sample day that proves the setup works. New days: ./scripts/new-day.ps1 <N>
// Part 1 sums every integer, part 2 sums the largest integer of each line.
#include "core/input.hpp"
#include "core/registry.hpp"

#include <algorithm>
#include <cstdint>
#include <functional>

namespace aoc::day00 {
namespace {

auto part1(std::string_view input) -> std::int64_t {
    return std::ranges::fold_left(ints(input), std::int64_t{0}, std::plus{});
}

auto part2(std::string_view input) -> std::int64_t {
    std::int64_t total = 0;
    for (const auto line : lines(input)) {
        if (const auto values = ints(line); !values.empty()) {
            total += std::ranges::max(values);
        }
    }
    return total;
}

} // namespace

//AOC_REGISTER_DAY(0, part1, part2);

} // namespace aoc::day00
