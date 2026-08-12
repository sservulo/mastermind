#include <catch2/catch_test_macros.hpp>

#include "cli/ColorPalette.h"

using mastermind::cli::ColorPalette;

TEST_CASE("ColorPalette maps pegs to names and letters", "[ColorPalette]") {
    ColorPalette palette({"Red", "Green", "Blue"});

    REQUIRE(palette.size() == 3);
    REQUIRE(palette.nameOf(0) == "Red");
    REQUIRE(palette.letterOf(1) == 'G');
}

TEST_CASE("ColorPalette resolves letters back to pegs, case-insensitively", "[ColorPalette]") {
    ColorPalette palette({"Red", "Green", "Blue"});

    REQUIRE(palette.pegFromLetter('B') == 2);
    REQUIRE(palette.pegFromLetter('b') == 2);
    REQUIRE_FALSE(palette.pegFromLetter('Z').has_value());
}
