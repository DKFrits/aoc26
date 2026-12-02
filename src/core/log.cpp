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

struct Style {
    std::string_view color;
    std::string_view tag;
};

constexpr auto style(Level level) noexcept -> Style {
    switch (level) {
    case Level::Debug:   return {ansi_code(Color::Grey), "DBG"};
    case Level::Info:    return {ansi_code(Color::Aqua), "LOG"};
    case Level::Success: return {ansi_code(Color::Green), "SCS"};
    case Level::Warning: return {ansi_code(Color::Yellow), "WRN"};
    case Level::Error:   return {ansi_code(Color::Red), "ERR"};
    }
    return {"", "???"};
}

// Handles color codes embedded in a message (from paint()):
//  - color on:  after each reset, switch back to the line's own color
//  - color off: remove every escape sequence
auto resolve_colors(std::string_view message, std::string_view line_color, bool color)
    -> std::string {
    std::string out;
    out.reserve(message.size() + 16);
    while (true) {
        const auto esc = message.find('\033');
        out += message.substr(0, esc);
        if (esc == std::string_view::npos) {
            break;
        }
        const auto end = message.find('m', esc);
        if (end == std::string_view::npos) {
            break; // malformed sequence: drop the rest
        }
        const auto sequence = message.substr(esc, end - esc + 1);
        if (color) {
            out += sequence;
            if (sequence == ansi_reset) {
                out += line_color;
            }
        }
        message.remove_prefix(end + 1);
    }
    return out;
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
    std::string resolved;
    if (message.find('\033') != std::string_view::npos) {
        resolved = resolve_colors(message, code, color);
        message = resolved;
    }
    // One print call per line so concurrent writers never interleave.
    std::print(stream, "{}[{}] [{}] {}{}\n", color ? code : "", timestamp(), tag, message,
               color ? ansi_reset : "");
}

void newline() { std::print(stdout, "\n"); }

} // namespace aoc::log
