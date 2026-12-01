#include "core/input.hpp"
#include "core/registry.hpp"
#include "core/log.hpp"

#include <algorithm>
#include <cstdint>
#include <ranges>

namespace aoc::day01 {

static auto toSortedVector(std::unordered_map<int64_t, int64_t>& M, bool desc = false) {

    std::vector<std::pair<int64_t, int64_t>> A;

    for (auto& it : M)
        A.push_back(it);

    sort(A.begin(), A.end(),
        [desc](std::pair<int64_t, int64_t>& a, std::pair<int64_t, int64_t>& b)
        {
             return desc ? a.second > b.second : a.second < b.second;
        });

    return A;
} 

namespace {

auto part1(std::string_view input) -> std::int64_t {
    [[maybe_unused]] const auto rows = ints(input);

    std::unordered_map<int64_t, int64_t> idMap;

    for (auto row : rows)
        idMap.contains(row) ? idMap[row] = idMap[row] + 1 : idMap[row] = 1;

    auto sorted = toSortedVector(idMap, true);

    //for (auto x : sorted)
    //    aoc::log::debug("{}, {}", x.first, x.second);

    return sorted[0].first * sorted[1].first * sorted[2].first;
}

auto part2(std::string_view input) -> std::int64_t {
    [[maybe_unused]] const auto rows = ints(input);

    std::unordered_map<int64_t, int64_t> idMap;

    for (auto row : rows)
        idMap.contains(row) ? idMap[row] = idMap[row] + 1 : idMap[row] = 1;

    auto sorted = toSortedVector(idMap);

    //for (auto x : sorted)
    //    aoc::log::debug("{}, {}", x.first, x.second);

    return sorted[0].first * sorted[1].first * sorted[2].first;
}

} // namespace


AOC_REGISTER_DAY(1, part1, part2);

} // namespace aoc::day01
