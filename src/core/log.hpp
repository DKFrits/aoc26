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

#include <format>
#include <string_view>
#include <utility>

namespace aoc::log {

enum class Level { Debug, Info, Success, Warning, Error };

// Messages below this level are dropped without being formatted.
// Default: Debug in debug builds, Info otherwise.
void set_level(Level level) noexcept;
[[nodiscard]] auto level() noexcept -> Level;
[[nodiscard]] inline auto enabled(Level l) noexcept -> bool { return l >= level(); }

// Writes one already formatted line.
void write(Level level, std::string_view message);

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
