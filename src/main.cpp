#include "core/input.hpp"
#include "core/log.hpp"
#include "core/registry.hpp"
#include "core/util.hpp"

#include <chrono>
#include <exception>
#include <format>
#include <span>
#include <string>

namespace {

void run_day(int day, const std::string& input) {
    for (const int part : {1, 2}) {
        const auto start = std::chrono::steady_clock::now();
        const auto answer = aoc::solve(day, part, input);
        const std::chrono::duration<double, std::milli> elapsed =
            std::chrono::steady_clock::now() - start;
        aoc::log::success("{} part {}: {:<20} ({:.3f} ms)",
                          aoc::log::paint(aoc::log::Color::Aqua, std::format("[Day {:02}]", day)),
                          part, answer, elapsed.count());
    }
    aoc::log::newline(); // blank line between days
}

} // namespace

// Usage: aoc                 run every implemented day
//        aoc <day>           run one day with inputs/dayNN.txt
//        aoc <day> <file>    run one day with a custom input file
int main(int argc, char** argv) {
    try {
        const std::span args{argv, static_cast<std::size_t>(argc)};
        if (args.size() == 1) {
            if (aoc::registry().empty()) {
                aoc::log::warning("no days registered");
            }
            for (const auto& [day, _] : aoc::registry()) {
                run_day(day, aoc::read_file(aoc::input_path(day)));
            }
            return 0;
        }
        const auto day = aoc::try_parse<int>(args[1]);
        if (!day) {
            aoc::log::error("invalid day '{}'", args[1]);
            return 1;
        }
        const auto path =
            args.size() > 2 ? std::filesystem::path{args[2]} : aoc::input_path(*day);
        aoc::log::debug("reading {}", path.string());
        run_day(*day, aoc::read_file(path));
    } catch (const std::exception& e) {
        aoc::log::error("{}", e.what());
        return 1;
    }
    return 0;
}
