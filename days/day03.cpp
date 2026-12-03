#include "core/input.hpp"
#include "core/registry.hpp"
#include "core/util.hpp"
#include "core/log.hpp"

#include <algorithm>
#include <cstdint>
#include <ranges>

namespace aoc::day03 {
namespace {

auto part1(std::string_view input) -> std::int64_t {
    const auto rows = lines(input);
    int squares = 0;

    for (int y = 0; y < rows.size(); y++) {
        for (int x = 0; x < rows[y].size(); x++) {
            auto& c = rows[x][y];

            if (c == '#') {
                int maxSteps = rows.size() - 1 - std::max(x, y);

                for (int s = 1; s <= maxSteps; s++) {
                    if (rows[x+s][y] == '#' && rows[x][y+s] == '#' && rows[x+s][y+s] == '#')
                        ++squares;
                }
            }
        }
    }

    return squares;
}

auto part2(std::string_view input) -> std::int64_t {
    const auto rows = lines(input);
    int squares = 0;

    for (int y = 0; y < rows.size(); y++) {
        for (int x = 0; x < rows[y].size(); x++) {
            auto& c = rows[y][x];

            if (c == '#') {
                int maxStepsRotated = std::max(rows.size() - x, rows.size() - y) - 1;

                for (int r = 2; r <= maxStepsRotated; r++) {
                    for (int a = 0; a < r; a++) {
                        int x1 = x + r - a;
                        int y1 = y + a;

                        int x2 = x - a;
                        int y2 = y + r - a;

                        int x3 = x + r - 2 * a;
                        int y3 = y + r;

                        if (x1 >= 0 && x1 < rows.size() && y1 >= 0 && y1 < rows.size() &&
                            x2 >= 0 && x2 < rows.size() && y2 >= 0 && y2 < rows.size() && 
                            x3 >= 0 && x3 < rows.size() && y3 >= 0 && y3 < rows.size()) {
                            if (rows[y1][x1] == '#' && rows[y2][x2] == '#' && rows[y3][x3] == '#')
                                ++squares;
                        }
                    }
                }
            }
        }
    }

    return squares;
}

} // namespace

AOC_REGISTER_DAY(3, part1, part2);

} // namespace aoc::day03
