#pragma once

#include <format>
#include <functional>
#include <map>
#include <string>
#include <string_view>

namespace aoc {

using Solver = std::function<std::string(std::string_view)>;

struct Day {
    Solver part1;
    Solver part2;
};

[[nodiscard]] auto registry() -> std::map<int, Day>&;

// Runs one part of a day on the given input. Throws if the day is unknown.
[[nodiscard]] auto solve(int day, int part, std::string_view input) -> std::string;

template <typename F>
[[nodiscard]] auto make_solver(F f) -> Solver {
    return [f](std::string_view input) { return std::format("{}", f(input)); };
}

struct Registrar {
    template <typename P1, typename P2>
    Registrar(int day, P1 p1, P2 p2) {
        registry()[day] = Day{make_solver(p1), make_solver(p2)};
    }
};

} // namespace aoc

// Use once at the bottom of each days/dayNN.cpp.
// Part functions take std::string_view and return anything std::format can print.
#define AOC_REGISTER_DAY(day, part1, part2) \
    static const ::aoc::Registrar aoc_registrar_day_##day{day, part1, part2}
