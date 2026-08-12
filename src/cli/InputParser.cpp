#include "cli/InputParser.h"

#include <cctype>
#include <format>
#include <vector>

namespace mastermind::cli {

std::expected<Code, std::string> parseGuess(const std::string& line, const ColorPalette& palette, int expectedLength) {
    std::string letters;
    for (char c : line) {
        if (!std::isspace(static_cast<unsigned char>(c))) {
            letters.push_back(c);
        }
    }

    if (static_cast<int>(letters.size()) != expectedLength) {
        return std::unexpected(std::format("Expected {} colors, got {}.", expectedLength, letters.size()));
    }

    std::vector<Peg> pegs;
    pegs.reserve(letters.size());
    for (char letter : letters) {
        auto peg = palette.pegFromLetter(letter);
        if (!peg) {
            return std::unexpected(std::format("Unknown color '{}'.", letter));
        }
        pegs.push_back(*peg);
    }

    return Code(std::move(pegs));
}

} // namespace mastermind::cli
