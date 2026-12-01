#include "core/input.hpp"

#include <format>
#include <fstream>
#include <sstream>
#include <stdexcept>

namespace aoc {

auto read_file(const std::filesystem::path& path) -> std::string {
    std::ifstream file{path, std::ios::binary};
    if (!file) {
        throw std::runtime_error{std::format("cannot open '{}'", path.string())};
    }
    std::ostringstream buffer;
    buffer << file.rdbuf();
    return std::move(buffer).str();
}

auto input_path(int day) -> std::filesystem::path {
    return std::filesystem::path{AOC_INPUT_DIR} / std::format("day{:02}.txt", day);
}

auto lines(std::string_view text) -> std::vector<std::string_view> {
    std::vector<std::string_view> result;
    while (!text.empty()) {
        const auto pos = text.find('\n');
        auto line = text.substr(0, pos);
        if (line.ends_with('\r')) {
            line.remove_suffix(1);
        }
        result.push_back(line);
        if (pos == std::string_view::npos) {
            break;
        }
        text.remove_prefix(pos + 1);
    }
    return result;
}

auto split(std::string_view text, std::string_view delim) -> std::vector<std::string_view> {
    std::vector<std::string_view> result;
    std::size_t start = 0;
    while (true) {
        const auto pos = text.find(delim, start);
        result.push_back(text.substr(start, pos - start));
        if (pos == std::string_view::npos) {
            break;
        }
        start = pos + delim.size();
    }
    return result;
}

auto ints(std::string_view text) -> std::vector<std::int64_t> {
    std::vector<std::int64_t> result;
    const char* p = text.data();
    const char* const end = p + text.size();
    while (p < end) {
        const bool digit = *p >= '0' && *p <= '9';
        const bool negative = *p == '-' && p + 1 < end && p[1] >= '0' && p[1] <= '9';
        if (!digit && !negative) {
            ++p;
            continue;
        }
        std::int64_t value{};
        const auto [next, ec] = std::from_chars(p, end, value);
        if (ec == std::errc{}) {
            result.push_back(value);
        }
        p = next == p ? p + 1 : next;
    }
    return result;
}

} // namespace aoc
