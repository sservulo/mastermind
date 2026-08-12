#include "core/CodeMaker.h"

namespace mastermind {

RandomCodeMaker::RandomCodeMaker(GameConfig config, std::uint32_t seed) : config_(config), rng_(seed) {}

Code RandomCodeMaker::chooseSecretCode() {
    std::uniform_int_distribution<int> distribution(0, config_.numColors - 1);

    std::vector<Peg> pegs;
    pegs.reserve(static_cast<std::size_t>(config_.codeLength));
    for (int i = 0; i < config_.codeLength; ++i) {
        pegs.push_back(distribution(rng_));
    }
    return Code(std::move(pegs));
}

} // namespace mastermind
