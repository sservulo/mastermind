#pragma once

#include <iosfwd>

#include "cli/ColorPalette.h"
#include "core/Game.h"

namespace mastermind::cli {

// Handles game IO using std::istream/std::ostream, this is the only IO aware class,
// relies on InputParser and ColorPalette to derive canonical play representation, then
// handled by Game. An abstraction could be extracted from which specialized implementations
// could be set, such as one for GUI vs CLI.
class ConsoleGameRunner {
public:
    ConsoleGameRunner(Game& game, const ColorPalette& palette, std::istream& in, std::ostream& out);

    // Runs the full REPL loop until the game ends.
    void run();

private:
    void printWelcome() const;
    void printLastPlayFeedback() const;
    void printOutcome() const;

    Game& game_;
    const ColorPalette& palette_;
    std::istream& in_;
    std::ostream& out_;
};

} // namespace mastermind::cli
