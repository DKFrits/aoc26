#pragma once

#include <cstdint>
#include <filesystem>
#include <string>
#include <string_view>
#include <vector>

namespace aoc {

// Reads a whole file. Throws std::runtime_error on failure.
[[nodiscard]] auto read_file(const std::filesystem::path& path) -> std::string;

// inputs/dayNN.txt
[[nodiscard]] auto input_path(int day) -> std::filesystem::path;

// Splits on '\n', strips '\r', drops a trailing empty line.
[[nodiscard]] auto lines(std::string_view text) -> std::vector<std::string_view>;

[[nodiscard]] auto split(std::string_view text, std::string_view delim)
    -> std::vector<std::string_view>;

// Extracts every (optionally negative) integer in the text.
[[nodiscard]] auto ints(std::string_view text) -> std::vector<std::int64_t>;

} // namespace aoc
