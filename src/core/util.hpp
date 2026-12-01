#pragma once

// General-purpose helpers: string trimming, number parsing, container sorting.

#include <algorithm>
#include <charconv>
#include <concepts>
#include <cstdint>
#include <format>
#include <functional>
#include <optional>
#include <ranges>
#include <stdexcept>
#include <string_view>
#include <utility>
#include <vector>

namespace aoc {

// ---- Strings -----------------------------------------------------------------

// Removes leading and trailing whitespace.
[[nodiscard]] constexpr auto trim(std::string_view s) noexcept -> std::string_view {
    constexpr std::string_view whitespace = " \t\r\n\v\f";
    const auto first = s.find_first_not_of(whitespace);
    if (first == std::string_view::npos) {
        return {};
    }
    const auto last = s.find_last_not_of(whitespace);
    return s.substr(first, last - first + 1);
}

// ---- Number parsing ----------------------------------------------------------

// Parses a whole string as a number. Surrounding whitespace and a leading '+'
// are allowed; anything else (trailing junk, overflow, empty) gives nullopt.
//
//   try_parse("42")          -> 42 (std::int64_t)
//   try_parse<int>(" -7 ")   -> -7
//   try_parse<double>("1.5") -> 1.5
//   try_parse("12abc")       -> nullopt
template <typename T = std::int64_t>
    requires std::integral<T> || std::floating_point<T>
[[nodiscard]] auto try_parse(std::string_view s) -> std::optional<T> {
    s = trim(s);
    if (s.starts_with('+')) {
        s.remove_prefix(1);
        if (s.starts_with('-')) {
            return std::nullopt;
        }
    }
    T value{};
    const auto* const end = s.data() + s.size();
    const auto [ptr, ec] = std::from_chars(s.data(), end, value);
    if (ec != std::errc{} || ptr != end || s.empty()) {
        return std::nullopt;
    }
    return value;
}

// Like try_parse, but throws std::invalid_argument on failure. Use when the
// input is known to be well formed and a bad value is a bug.
//
//   const auto n = to_int(token);        // std::int64_t
//   const auto x = to_int<int>(token);   // int
template <std::integral T = std::int64_t>
[[nodiscard]] auto to_int(std::string_view s) -> T {
    if (const auto value = try_parse<T>(s)) {
        return *value;
    }
    throw std::invalid_argument{std::format("not a valid integer: '{}'", s)};
}

// ---- Containers --------------------------------------------------------------

// Copies a map's entries into a vector sorted by value (ascending by default).
// Equal values are ordered by key when keys are comparable, so the result is
// deterministic even for an unordered_map.
//
//   for (const auto& [word, count] : sorted_by_value(counts, std::ranges::greater{})) { ... }
template <typename Map, typename Compare = std::ranges::less>
[[nodiscard]] auto sorted_by_value(const Map& map, Compare comp = {})
    -> std::vector<std::pair<typename Map::key_type, typename Map::mapped_type>> {
    using Key = typename Map::key_type;
    using Entry = std::pair<Key, typename Map::mapped_type>;

    auto entries = map | std::ranges::to<std::vector<Entry>>();
    std::ranges::sort(entries, [&comp](const Entry& a, const Entry& b) {
        if (std::invoke(comp, a.second, b.second)) {
            return true;
        }
        if (std::invoke(comp, b.second, a.second)) {
            return false;
        }
        if constexpr (std::totally_ordered<Key>) {
            return a.first < b.first;
        } else {
            return false;
        }
    });
    return entries;
}

} // namespace aoc
