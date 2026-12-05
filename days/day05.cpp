#include "core/input.hpp"
#include "core/registry.hpp"
#include "core/util.hpp"
#include "core/log.hpp"

#include <algorithm>
#include <cstdint>
#include <ranges>
#include <unordered_set>

namespace aoc::day05 {
namespace {

auto press_button(std::int64_t value, std::string_view button) {
    std::string digit = std::to_string(value);

    auto content = button.substr(1, button.size() - 2);

    if (content.contains("*")) {
        auto n = aoc::to_int(digit);
        int d = content[1] - '0';
        int r = n * d;
        digit = std::to_string(r);
    } else if (content.contains("/")) {
        auto n = aoc::to_int(digit);
        int d = content[1] - '0';
        int r = std::floor(n / d);
        digit = std::to_string(r);
    } else if (content.contains("->")) {
        std::replace(digit.begin(), digit.end(), content[0], content[3]);
    } else if (content.contains("oct")) {
        auto n = aoc::to_int(digit);
        digit = std::format("{:o}", n);
    } else if (content.contains("bksp")) {
        if (digit.length() == 1)
            digit = "0";
        else
            digit.pop_back();
    } else {
        if (digit == "0")
            digit = content;
        else
            digit.append(content);
    }

    auto parsed = aoc::to_int(digit);

    return parsed > 9999 ? value : parsed;
}

auto part1(std::string_view input) -> std::int64_t {
    const auto buttons = lines(input)[0];
    auto split_buttons = aoc::split(buttons, " ");

    int total{0};

    std::unordered_set<std::int64_t> seen{0};
    std::vector<std::int64_t> level{0};

    for (int press = 0; press < 3; ++press) {
        std::vector<std::int64_t> next;
        for (const auto value : level) {
            for (const auto button : split_buttons) {
                const auto result = press_button(value, button);
                if (seen.insert(result).second)
                    next.push_back(result);
            }
        }
        level = std::move(next);
    }

    for (const auto v : seen)
        total += v;

    return total;
}

auto part2(std::string_view input) -> std::int64_t {
    const auto buttons = lines(input)[0];
    auto split_buttons = aoc::split(buttons, " ");

    int total{0};

    std::unordered_set<std::int64_t> seen{0};
    std::vector<std::int64_t> level{0};

    for (int press = 0; press < 20; ++press) {
        std::vector<std::int64_t> next;
        for (const auto value : level) {
            for (const auto button : split_buttons) {
                const auto result = press_button(value, button);
                if (seen.insert(result).second)
                    next.push_back(result);
            }
        }
        level = std::move(next);
    }

    for (const auto v : seen)
        total += v;

    return total;
}

} // namespace

AOC_REGISTER_DAY(5, part1, part2);

} // namespace aoc::day05
