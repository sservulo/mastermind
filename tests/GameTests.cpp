#include <catch2/catch_test_macros.hpp>

#include "core/Game.h"

using namespace mastermind;

namespace {

// Test double: always hands out a predetermined code, so game outcomes are
// deterministic instead of depending on real randomness.
class FixedCodeMaker : public CodeMaker {
public:
    explicit FixedCodeMaker(Code code) : code_(std::move(code)) {}
    Code chooseSecretCode() override { return code_; }

private:
    Code code_;
};

GameConfig testConfig(int maxAttempts = 3) {
    GameConfig config;
    config.codeLength = 4;
    config.numColors = 6;
    config.maxAttempts = maxAttempts;
    return config;
}

Game makeGame(Code secret, int maxAttempts = 3) {
    return Game(testConfig(maxAttempts), std::make_unique<FixedCodeMaker>(std::move(secret)));
}

} // namespace

TEST_CASE("A correct guess wins the game immediately", "[Game]") {
    Game game = makeGame(Code({0, 1, 2, 3}));

    auto feedback = game.submitGuess(Code({0, 1, 2, 3}));

    REQUIRE(feedback.has_value());
    REQUIRE(*feedback == Feedback{4, 0});
    REQUIRE(game.isWon());
    REQUIRE(game.isOver());
    REQUIRE(game.attemptsUsed() == 1);
}

TEST_CASE("An incorrect guess consumes an attempt but keeps the game going", "[Game]") {
    Game game = makeGame(Code({0, 1, 2, 3}));

    auto feedback = game.submitGuess(Code({5, 5, 5, 5}));

    REQUIRE(feedback.has_value());
    REQUIRE_FALSE(game.isWon());
    REQUIRE_FALSE(game.isOver());
    REQUIRE(game.attemptsUsed() == 1);
    REQUIRE(game.attemptsRemaining() == 2);
}

TEST_CASE("The game ends, unwon, once the attempt limit is reached", "[Game]") {
    Game game = makeGame(Code({0, 1, 2, 3}), /*maxAttempts=*/2);

    game.submitGuess(Code({5, 5, 5, 5}));
    game.submitGuess(Code({4, 4, 4, 4}));

    REQUIRE(game.isOver());
    REQUIRE_FALSE(game.isWon());
    REQUIRE(game.attemptsRemaining() == 0);
    REQUIRE(game.secretCode() == Code({0, 1, 2, 3}));
}

TEST_CASE("A guess with the wrong number of pegs is rejected without consuming an attempt", "[Game]") {
    Game game = makeGame(Code({0, 1, 2, 3}));

    auto feedback = game.submitGuess(Code({0, 1, 2}));

    REQUIRE_FALSE(feedback.has_value());
    REQUIRE(feedback.error() == GuessError::WrongLength);
    REQUIRE(game.attemptsUsed() == 0);
}

TEST_CASE("A guess with an out-of-range color is rejected without consuming an attempt", "[Game]") {
    Game game = makeGame(Code({0, 1, 2, 3}));

    auto feedback = game.submitGuess(Code({0, 1, 2, 99}));

    REQUIRE_FALSE(feedback.has_value());
    REQUIRE(feedback.error() == GuessError::ColorOutOfRange);
    REQUIRE(game.attemptsUsed() == 0);
}

TEST_CASE("Submitting a guess after the game is over is rejected", "[Game]") {
    Game game = makeGame(Code({0, 1, 2, 3}));
    game.submitGuess(Code({0, 1, 2, 3})); // wins immediately

    auto feedback = game.submitGuess(Code({0, 1, 2, 3}));

    REQUIRE_FALSE(feedback.has_value());
    REQUIRE(feedback.error() == GuessError::GameAlreadyOver);
}

TEST_CASE("History records every accepted guess and its feedback", "[Game]") {
    Game game = makeGame(Code({0, 1, 2, 3}));

    game.submitGuess(Code({5, 5, 5, 5}));
    game.submitGuess(Code({0, 1, 2, 3}));

    REQUIRE(game.history().size() == 2);
    REQUIRE(game.history()[0].feedback == Feedback{0, 0});
    REQUIRE(game.history()[1].feedback == Feedback{4, 0});
}
