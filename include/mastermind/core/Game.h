#pragma once

#include <expected>
#include <memory>
#include <vector>

#include "core/Code.h"
#include "core/CodeMaker.h"
#include "core/Feedback.h"
#include "core/GameConfig.h"

namespace mastermind {

// Main error types for game input validation
enum class GuessError {
    WrongLength,
    ColorOutOfRange,
    GameAlreadyOver,
};

struct GuessRecord {
    Code guess;
    Feedback feedback;
};

// Main game handler: holds the secret code/solution and enforces rules 
// (guess shape, attempt limit, win condition).
class Game {
public:
    Game(GameConfig config, std::unique_ptr<CodeMaker> codeMaker);

    std::expected<Feedback, GuessError> submitGuess(const Code& guess);

    bool isOver() const;
    bool isWon() const;
    int attemptsUsed() const;
    int attemptsRemaining() const;

    const GameConfig& config() const;
    const std::vector<GuessRecord>& history() const;

    // Saved to be shown to player in case of loss.
    const Code& secretCode() const;

private:
    GameConfig config_;
    Code secret_;
    std::vector<GuessRecord> history_;
    bool won_ = false;
};

} // namespace mastermind
