#define _CRT_SECURE_NO_WARNINGS // std::getenv

#include "core/log.hpp"

#include <atomic>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <print>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <io.h>
#include <windows.h>
#else
#include <unistd.h>
#endif

namespace aoc::log {
namespace {

constexpr std::string_view reset = "\033[0m";

struct Style {
    std::string_view color;
    std::string_view tag;
};

constexpr auto style(Level level) noexcept -> Style {
    switch (level) {
    case Level::Debug:   return {"\033[90m", "DBG"}; // grey
    case Level::Info:    return {"\033[36m", "LOG"}; // aqua
    case Level::Success: return {"\033[92m", "SCS"}; // green
    case Level::Warning: return {"\033[33m", "WRN"}; // yellow
    case Level::Error:   return {"\033[91m", "ERR"}; // red
    }
    return {"", "???"};
}

auto is_terminal(std::FILE* stream) -> bool {
#ifdef _WIN32
    return _isatty(_fileno(stream)) != 0;
#else
    return isatty(fileno(stream)) != 0;
#endif
}

// True when ANSI colors can be written to the stream. On Windows this also
// switches the console into virtual-terminal mode (needed by old conhost).
auto supports_color(std::FILE* stream) -> bool {
    if (std::getenv("NO_COLOR") != nullptr || !is_terminal(stream)) {
        return false;
    }
#ifdef _WIN32
    auto* handle = reinterpret_cast<HANDLE>(_get_osfhandle(_fileno(stream)));
    DWORD mode = 0;
    if (GetConsoleMode(handle, &mode) == 0) {
        return false;
    }
    return SetConsoleMode(handle, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING) != 0;
#else
    return true;
#endif
}

#ifdef NDEBUG
constexpr Level default_level = Level::Info;
#else
constexpr Level default_level = Level::Debug;
#endif

std::atomic<Level> min_level{default_level};

auto timestamp() -> std::string {
    using namespace std::chrono;
    const zoned_time local{current_zone(), floor<seconds>(system_clock::now())};
    return std::format("{:%T}", local);
}

} // namespace

void set_level(Level level) noexcept { min_level.store(level, std::memory_order_relaxed); }

auto level() noexcept -> Level { return min_level.load(std::memory_order_relaxed); }

void write(Level level, std::string_view message) {
    static const bool color_out = supports_color(stdout);
    static const bool color_err = supports_color(stderr);

    const bool to_err = level >= Level::Warning;
    std::FILE* stream = to_err ? stderr : stdout;
    const bool color = to_err ? color_err : color_out;
    const auto [code, tag] = style(level);

    if (to_err) {
        std::fflush(stdout); // keep stdout/stderr lines in order
    }
    // One print call per line so concurrent writers never interleave.
    std::print(stream, "{}[{}] [{}] {}{}\n", color ? code : "", timestamp(), tag, message,
               color ? reset : "");
}

} // namespace aoc::log
