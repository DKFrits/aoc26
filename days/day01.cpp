#include "core/input.hpp"
#include "core/registry.hpp"
#include "core/util.hpp"

#include <cstdint>
#include <functional>
#include <stdexcept>
#include <unordered_map>
#include <string_view>

namespace aoc::day01 {
namespace {

auto part1(std::string_view input) -> std::int64_t {
    const auto rows = ints(input);

    std::unordered_map<int64_t, int64_t> idMap;

    for (auto row : rows)
        ++idMap[row];

    auto sorted = sorted_by_value(idMap, std::ranges::greater{});
    if (sorted.size() < 3)
        throw std::runtime_error{"need at least 3 distinct IDs"};

    return sorted[0].first * sorted[1].first * sorted[2].first;
}

auto part2(std::string_view input) -> std::int64_t {
    const auto rows = ints(input);

    std::unordered_map<int64_t, int64_t> idMap;

    for (auto row : rows)
        ++idMap[row];

    auto sorted = sorted_by_value(idMap, std::ranges::less{});
    if (sorted.size() < 3)
        throw std::runtime_error{"need at least 3 distinct IDs"};

    return sorted[0].first * sorted[1].first * sorted[2].first;
}

} // namespace

AOC_REGISTER_DAY(1, part1, part2);

} // namespace aoc::day01
