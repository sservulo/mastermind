#pragma once

#include <cstdint>
#include <random>

#include "core/Code.h"
#include "core/GameConfig.h"

namespace mastermind {

// Abstract secret solution creator. Strategy pattern for potential different setups.
class CodeMaker {
public:
    virtual ~CodeMaker() = default;
    virtual Code chooseSecretCode() = 0;
};

// Concrete implementation of CodeMaker, picks a random secret
// based on a seed. Constant seed values can be used for test setup or validation
class RandomCodeMaker : public CodeMaker {
public:
    RandomCodeMaker(GameConfig config, std::uint32_t seed = std::random_device{}());

    Code chooseSecretCode() override;

private:
    GameConfig config_;
    std::mt19937 rng_;
};

} // namespace mastermind
