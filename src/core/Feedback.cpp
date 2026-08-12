#include "core/Feedback.h"

#include <algorithm>
#include <unordered_map>

namespace mastermind {

Feedback Feedback::evaluate(const Code& secret, const Code& guess) {
    const std::size_t length = std::min(secret.size(), guess.size());

    int black = 0;
    std::unordered_map<Peg, int> unmatchedSecret;
    std::unordered_map<Peg, int> unmatchedGuess;

    for (std::size_t i = 0; i < length; ++i) {
        if (secret[i] == guess[i]) {
            ++black;
        } else {
            ++unmatchedSecret[secret[i]];
            ++unmatchedGuess[guess[i]];
        }
    }

    int white = 0;
    for (const auto& [color, guessCount] : unmatchedGuess) {
        auto it = unmatchedSecret.find(color);
        if (it != unmatchedSecret.end()) {
            white += std::min(guessCount, it->second);
        }
    }

    return Feedback{black, white};
}

} // namespace mastermind
