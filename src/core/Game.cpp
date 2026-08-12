#include "core/Game.h"

namespace mastermind {

Game::Game(GameConfig config, std::unique_ptr<CodeMaker> codeMaker)
    : config_(config), secret_(codeMaker->chooseSecretCode()) {}

std::expected<Feedback, GuessError> Game::submitGuess(const Code& guess) {
    if (isOver()) {
        return std::unexpected(GuessError::GameAlreadyOver);
    }
    if (guess.size() != static_cast<std::size_t>(config_.codeLength)) {
        return std::unexpected(GuessError::WrongLength);
    }
    for (Peg peg : guess.pegs()) {
        if (peg < 0 || peg >= config_.numColors) {
            return std::unexpected(GuessError::ColorOutOfRange);
        }
    }

    Feedback feedback = Feedback::evaluate(secret_, guess);
    history_.push_back(GuessRecord{guess, feedback});
    if (feedback.isWon(config_.codeLength)) {
        won_ = true;
    }
    return feedback;
}

bool Game::isOver() const {
    return isWon() || attemptsUsed() >= config_.maxAttempts;
}

bool Game::isWon() const {
    return won_;
}

int Game::attemptsUsed() const {
    return static_cast<int>(history_.size());
}

int Game::attemptsRemaining() const {
    return config_.maxAttempts - attemptsUsed();
}

const GameConfig& Game::config() const {
    return config_;
}

const std::vector<GuessRecord>& Game::history() const {
    return history_;
}

const Code& Game::secretCode() const {
    return secret_;
}

} // namespace mastermind
