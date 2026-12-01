# Usage: ./scripts/new-day.ps1 3
# Creates days/day03.cpp, tests/day03_test.cpp and an empty inputs/day03.txt.
param([Parameter(Mandatory)][ValidateRange(1, 25)][int]$Day)

$root = Split-Path $PSScriptRoot -Parent
$nn = '{0:D2}' -f $Day
$src = Join-Path $root "days/day$nn.cpp"
$test = Join-Path $root "tests/day${nn}_test.cpp"
$inputFile = Join-Path $root "inputs/day$nn.txt"

if (Test-Path $src) { throw "$src already exists" }

$utf8 = New-Object System.Text.UTF8Encoding $false

$srcText = @"
#include "core/input.hpp"
#include "core/registry.hpp"
#include "core/util.hpp"

#include <algorithm>
#include <cstdint>
#include <ranges>

namespace aoc::day$nn {
namespace {

auto part1(std::string_view input) -> std::int64_t {
    [[maybe_unused]] const auto rows = lines(input);
    return 0;
}

auto part2(std::string_view input) -> std::int64_t {
    [[maybe_unused]] const auto rows = lines(input);
    return 0;
}

} // namespace

AOC_REGISTER_DAY($Day, part1, part2);

} // namespace aoc::day$nn
"@

$testText = @"
#include "core/registry.hpp"

#include <catch2/catch_test_macros.hpp>

namespace {
// Paste the puzzle example between the raw-string delimiters.
constexpr std::string_view example = R"(
)";
} // namespace

TEST_CASE("day$nn part 1", "[day$nn]") {
    CHECK(aoc::solve($Day, 1, example.substr(1)) == "0");
}

TEST_CASE("day$nn part 2", "[day$nn]") {
    CHECK(aoc::solve($Day, 2, example.substr(1)) == "0");
}
"@

[System.IO.File]::WriteAllText($src, $srcText.Replace("`r`n", "`n"), $utf8)
[System.IO.File]::WriteAllText($test, $testText.Replace("`r`n", "`n"), $utf8)
if (-not (Test-Path $inputFile)) { [System.IO.File]::WriteAllText($inputFile, "", $utf8) }

Write-Host "Created days/day$nn.cpp, tests/day${nn}_test.cpp, inputs/day$nn.txt"
Write-Host "Re-configure CMake (Visual Studio does this automatically)."
