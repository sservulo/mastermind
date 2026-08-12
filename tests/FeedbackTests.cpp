#include <catch2/catch_test_macros.hpp>

#include "core/Feedback.h"

using mastermind::Code;
using mastermind::Feedback;

TEST_CASE("Exact match yields all black pegs", "[Feedback]") {
    Code secret({0, 1, 2, 3});
    Code guess({0, 1, 2, 3});

    REQUIRE(Feedback::evaluate(secret, guess) == Feedback{4, 0});
}

TEST_CASE("Completely wrong colors yield no pegs at all", "[Feedback]") {
    Code secret({0, 0, 0, 0});
    Code guess({1, 1, 1, 1});

    REQUIRE(Feedback::evaluate(secret, guess) == Feedback{0, 0});
}

TEST_CASE("Right colors in wrong positions yield only white pegs", "[Feedback]") {
    Code secret({0, 1, 2, 3});
    Code guess({3, 2, 1, 0});

    REQUIRE(Feedback::evaluate(secret, guess) == Feedback{0, 4});
}

TEST_CASE("A mix of black and white pegs is evaluated correctly", "[Feedback]") {
    Code secret({0, 1, 2, 3});
    Code guess({0, 2, 1, 4});

    REQUIRE(Feedback::evaluate(secret, guess) == Feedback{1, 2});
}

TEST_CASE("Duplicate colors in the guess are not over-counted as white pegs", "[Feedback]") {
    // Secret has exactly one red (0); a guess with two reds should only earn
    // one peg for that color, not two - this is the classic Mastermind edge
    // case that a naive per-color-count algorithm gets wrong.
    Code secret({0, 1, 2, 3});
    Code guess({0, 0, 4, 5});

    REQUIRE(Feedback::evaluate(secret, guess) == Feedback{1, 0});
}

TEST_CASE("Duplicate colors in the secret cap how many white pegs a guess can earn", "[Feedback]") {
    Code secret({0, 0, 1, 2});
    Code guess({0, 3, 3, 0});

    // Position 0 matches exactly (black). The remaining secret pegs are {0, 1, 2}
    // and the remaining guess pegs are {3, 3, 0}; only one further 0 can be
    // matched as white.
    REQUIRE(Feedback::evaluate(secret, guess) == Feedback{1, 1});
}

TEST_CASE("Feedback reports a win only when every peg is black", "[Feedback]") {
    REQUIRE(Feedback{4, 0}.isWon(4));
    REQUIRE_FALSE(Feedback{3, 1}.isWon(4));
}
