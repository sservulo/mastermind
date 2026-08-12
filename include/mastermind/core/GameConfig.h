#pragma once

namespace mastermind {

// Main game configuration, standard values set below.
struct GameConfig {
    int codeLength = 4;
    int numColors = 6;
    int maxAttempts = 10;
};

} // namespace mastermind
