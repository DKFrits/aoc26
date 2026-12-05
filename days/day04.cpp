#include "core/input.hpp"
#include "core/registry.hpp"
#include "core/util.hpp"
#include "core/log.hpp"

#include <algorithm>
#include <cstdint>
#include <unordered_set>
#include <ranges>

namespace aoc::day04 {
namespace {

auto shortest_period(std::string_view barcode) -> std::size_t {
    for (std::size_t p = 1; p <= barcode.size(); ++p) {
        std::string slots(p, '?');
        std::ranges::fill(slots, '?');
        bool fits = true;

        for (std::size_t i = 0; i < barcode.size(); ++i) {
            const char c = barcode[i];
            if (c == '?')
                continue;

            char& slot = slots[i % p];

            if (slot == '?') {
                slot = c;
            } else if (slot != c) {
                fits = false;
                break;
            }
        }

        if (fits)
            return p;
    }
    return barcode.size();
}

auto part1(std::string_view input) -> std::int64_t {
    const auto rows = lines(input);
    int total{0};

    for (auto barcode : rows) {
        std::unordered_set<char> chars{};

        for (auto c : barcode) {
            if (c != '?') {
                chars.insert(c);
            }
        }

        if (chars.size() < 2) {
            ++total;
            continue;
        }

        total += shortest_period(barcode);
    }

    return total;
}

auto part2(std::string_view input) -> std::int64_t {
    const auto rows = lines(input);
    std::string barcode{};

    for (auto c : rows) {
        barcode.append(c);
    }

    int total{0};

    std::unordered_set<char> chars{};

    total += shortest_period(barcode);

    return total;
}

} // namespace

AOC_REGISTER_DAY(4, part1, part2);

} // namespace aoc::day04
