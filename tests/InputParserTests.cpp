#include <catch2/catch_test_macros.hpp>

#include "cli/InputParser.h"

using mastermind::Code;
using mastermind::cli::ColorPalette;
using mastermind::cli::parseGuess;

namespace {
ColorPalette makePalette() {
    return ColorPalette({"Red", "Green", "Blue", "Yellow", "Orange", "Purple"});
}
} // namespace

TEST_CASE("parseGuess accepts a compact string of letters", "[InputParser]") {
    auto result = parseGuess("RGBY", makePalette(), 4);

    REQUIRE(result.has_value());
    REQUIRE(*result == Code({0, 1, 2, 3}));
}

TEST_CASE("parseGuess accepts space-separated letters and is case-insensitive", "[InputParser]") {
    auto result = parseGuess(" r g b y ", makePalette(), 4);

    REQUIRE(result.has_value());
    REQUIRE(*result == Code({0, 1, 2, 3}));
}

TEST_CASE("parseGuess rejects the wrong number of colors", "[InputParser]") {
    auto result = parseGuess("RGB", makePalette(), 4);

    REQUIRE_FALSE(result.has_value());
}

TEST_CASE("parseGuess rejects an unknown color letter", "[InputParser]") {
    auto result = parseGuess("RGBZ", makePalette(), 4);

    REQUIRE_FALSE(result.has_value());
}
