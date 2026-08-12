#include "cli/ConsoleGameRunner.h"

#include <istream>
#include <ostream>
#include <print>
#include <string>

#include "cli/InputParser.h"

namespace mastermind::cli {

namespace {

std::string formatCode(const Code& code, const ColorPalette& palette) {
    std::string result;
    for (Peg peg : code.pegs()) {
        result.push_back(palette.letterOf(peg));
    }
    return result;
}

std::string describeError(GuessError error) {
    switch (error) {
        case GuessError::WrongLength:
            return "Wrong number of pegs.";
        case GuessError::ColorOutOfRange:
            return "Guess contains an invalid color.";
        case GuessError::GameAlreadyOver:
            return "The game is already over.";
    }
    return "Unknown error.";
}

} // namespace

ConsoleGameRunner::ConsoleGameRunner(Game& game, const ColorPalette& palette, std::istream& in, std::ostream& out)
    : game_(game), palette_(palette), in_(in), out_(out) {}

void ConsoleGameRunner::printWelcome() const {
    const GameConfig& config = game_.config();
    std::println(out_, "Mastermind");
    std::print(out_, "A secret code of {} colors has been picked, chosen from: ", config.codeLength);
    for (int i = 0; i < config.numColors; ++i) {
        if (i > 0) {
            std::print(out_, ", ");
        }
        std::print(out_, "{} ({})", palette_.nameOf(i), palette_.letterOf(i));
    }
    std::println(out_, ".");
    std::println(out_, "Colors may repeat. You have {} guesses.", config.maxAttempts);
    std::println(out_, "Enter a guess as letters, e.g. \"RGBY\".\n");
}

void ConsoleGameRunner::printLastPlayFeedback() const {
    const auto& last = game_.history().back();
    std::println(out_, "  {}  ->  {} black, {} white", formatCode(last.guess, palette_), last.feedback.blackPegs,
                 last.feedback.whitePegs);
}

void ConsoleGameRunner::printOutcome() const {
    if (game_.isWon()) {
        std::println(out_, "\nYou win! You found the code in {} guesses!", game_.attemptsUsed());
    } else {
        std::println(out_, "\nOut of guesses. The secret code was {}.", formatCode(game_.secretCode(), palette_));
    }
}

void ConsoleGameRunner::run() {
    printWelcome();

    while (!game_.isOver()) {
        std::print(out_, "Guess {}/{}> ", game_.attemptsUsed() + 1, game_.config().maxAttempts);

        std::string line;
        if (!std::getline(in_, line)) {
            std::println(out_, "\nNo more input, ending game.");
            return;
        }

        auto guess = parseGuess(line, palette_, game_.config().codeLength);
        if (!guess) {
            std::println(out_, "{}", guess.error());
            continue;
        }

        auto feedback = game_.submitGuess(*guess);
        if (!feedback) {
            std::println(out_, "{}", describeError(feedback.error()));
            continue;
        }

        printLastPlayFeedback();
    }

    printOutcome();
}

} // namespace mastermind::cli
