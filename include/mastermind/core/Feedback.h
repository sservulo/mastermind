#pragma once

#include "core/Code.h"

namespace mastermind {

// Result of comparing a guess against the secret/solution code (Value Pattern).
//   blackPegs: correct color in the correct position.
//   whitePegs: correct color, but in the wrong position.
struct Feedback {
    int blackPegs = 0;
    int whitePegs = 0;

    // Feedback Factory pattern for game's guess evaluation algorithm,
    // judges whether a player guess is correct and, if not,
    //  how far from the solution it is.
    static Feedback evaluate(const Code& secret, const Code& guess);

    bool operator==(const Feedback& other) const {
        return blackPegs == other.blackPegs && whitePegs == other.whitePegs;
    }
    bool operator!=(const Feedback& other) const {
        return !(*this == other);
    }

    bool isWon(int codeLength) const {
        return blackPegs == codeLength;
    }
};

} // namespace mastermind
