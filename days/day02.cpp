#include "core/input.hpp"
#include "core/registry.hpp"
#include "core/util.hpp"
#include "core/log.hpp"

#include <cstdint>
#include <ranges>

namespace aoc::day02 {
namespace {

static std::unordered_map<char, std::int64_t> pattern =
{
    {'r', 0},
    {'o', 1},
    {'y', 2},
    {'g', 3},
    {'b', 4},
    {'v', 5}
};

auto part1(std::string_view input) -> std::int64_t {
    const auto rows = lines(input);
    auto program = rows[0];

    int64_t currentPos = 0;
    int64_t distance = 0;

    for (auto c : program) {
        auto nextPos = pattern.at(c);

        if (nextPos == currentPos)
            distance += pattern.size();

        if (nextPos < currentPos)
            distance += (pattern.size() - currentPos) + nextPos;

        if (nextPos > currentPos)
            distance += nextPos - currentPos;

        currentPos = nextPos;
    }

    return distance;
}

auto part2(std::string_view input) -> std::int64_t {
    const auto rows = lines(input);
    auto program = rows[0];

    constexpr std::string_view order = "rvbgyo";

    std::string sorted{program};
    std::ranges::sort(sorted, {}, [&](char c) {
        return order.find(c);
    });

    int64_t currentPos = 0;
    int64_t distance = 0;

    for (auto c : sorted) {
        auto nextPos = pattern.at(c);

        if (nextPos == currentPos)
            distance += pattern.size();

        if (nextPos < currentPos)
            distance += (pattern.size() - currentPos) + nextPos;

        if (nextPos > currentPos)
            distance += nextPos - currentPos;

        currentPos = nextPos;
    }

    return distance;
}

} // namespace

AOC_REGISTER_DAY(2, part1, part2);

} // namespace aoc::day02
