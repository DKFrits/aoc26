#pragma once

// Small colored console logger.
//
//   aoc::log::info("parsed {} lines", n);
//   aoc::log::error("cannot open {}", path);
//
// Format strings are checked at compile time (std::format_string), so a
// mismatched "{}" is a build error instead of a runtime exception.
// Info/debug/success go to stdout, warnings/errors to stderr. Colors are only
// emitted when the stream is a terminal and NO_COLOR is not set.
//
// Part of a line can have its own color; the line's color resumes after it:
//
//   aoc::log::success("{} done", aoc::log::paint(aoc::log::Color::Aqua, "[Day 01]"));

#include <algorithm>
#include <format>
#include <string_view>
#include <utility>

namespace aoc::log {

enum class Level { Debug, Info, Success, Warning, Error };

enum class Color { Grey, Aqua, Green, Yellow, Red };

[[nodiscard]] constexpr auto ansi_code(Color color) noexcept -> std::string_view {
    switch (color) {
    case Color::Grey:   return "\033[90m";
    case Color::Aqua:   return "\033[36m";
    case Color::Green:  return "\033[92m";
    case Color::Yellow: return "\033[33m";
    case Color::Red:    return "\033[91m";
    }
    return "";
}

inline constexpr std::string_view ansi_reset = "\033[0m";

// Text shown in its own color inside a log message. Holds a view: pass the
// result straight to a log call (temporaries live until the call returns).
struct Painted {
    Color color;
    std::string_view text;
};

[[nodiscard]] constexpr auto paint(Color color, std::string_view text) noexcept -> Painted {
    return {color, text};
}

// Messages below this level are dropped without being formatted.
// Default: Debug in debug builds, Info otherwise.
void set_level(Level level) noexcept;
[[nodiscard]] auto level() noexcept -> Level;
[[nodiscard]] inline auto enabled(Level l) noexcept -> bool { return l >= level(); }

// Writes one already formatted line.
void write(Level level, std::string_view message);

// Writes an empty line to stdout (no timestamp/tag), e.g. as a separator.
void newline();

template <typename... Args>
void debug(std::format_string<Args...> fmt, Args&&... args) {
    if (enabled(Level::Debug)) {
        write(Level::Debug, std::format(fmt, std::forward<Args>(args)...));
    }
}

template <typename... Args>
void info(std::format_string<Args...> fmt, Args&&... args) {
    if (enabled(Level::Info)) {
        write(Level::Info, std::format(fmt, std::forward<Args>(args)...));
    }
}

template <typename... Args>
void success(std::format_string<Args...> fmt, Args&&... args) {
    if (enabled(Level::Success)) {
        write(Level::Success, std::format(fmt, std::forward<Args>(args)...));
    }
}

template <typename... Args>
void warning(std::format_string<Args...> fmt, Args&&... args) {
    if (enabled(Level::Warning)) {
        write(Level::Warning, std::format(fmt, std::forward<Args>(args)...));
    }
}

template <typename... Args>
void error(std::format_string<Args...> fmt, Args&&... args) {
    if (enabled(Level::Error)) {
        write(Level::Error, std::format(fmt, std::forward<Args>(args)...));
    }
}

} // namespace aoc::log

// Format specs apply to the text, e.g. "{:<10}" pads the painted text.
template <>
struct std::formatter<aoc::log::Painted> : std::formatter<std::string_view> {
    auto format(const aoc::log::Painted& p, std::format_context& ctx) const {
        auto out = std::ranges::copy(aoc::log::ansi_code(p.color), ctx.out()).out;
        ctx.advance_to(out);
        out = std::formatter<std::string_view>::format(p.text, ctx);
        return std::ranges::copy(aoc::log::ansi_reset, out).out;
    }
};
