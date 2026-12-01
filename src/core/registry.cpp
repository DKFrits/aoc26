#include "core/registry.hpp"

#include <stdexcept>

namespace aoc {

auto registry() -> std::map<int, Day>& {
    static std::map<int, Day> days;
    return days;
}

auto solve(int day, int part, std::string_view input) -> std::string {
    const auto it = registry().find(day);
    if (it == registry().end()) {
        throw std::out_of_range{std::format("day {} is not implemented", day)};
    }
    return part == 1 ? it->second.part1(input) : it->second.part2(input);
}

} // namespace aoc
