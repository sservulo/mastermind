#include <catch2/catch_test_macros.hpp>

#include "core/CodeMaker.h"

using mastermind::GameConfig;
using mastermind::RandomCodeMaker;

TEST_CASE("RandomCodeMaker produces a code of the configured length and color range", "[RandomCodeMaker]") {
    GameConfig config;
    config.codeLength = 4;
    config.numColors = 6;

    RandomCodeMaker maker(config, /*seed=*/42);
    auto code = maker.chooseSecretCode();

    REQUIRE(code.size() == 4);
    for (auto peg : code.pegs()) {
        REQUIRE(peg >= 0);
        REQUIRE(peg < config.numColors);
    }
}

TEST_CASE("RandomCodeMaker is deterministic for a given seed", "[RandomCodeMaker]") {
    GameConfig config;

    RandomCodeMaker first(config, /*seed=*/1234);
    RandomCodeMaker second(config, /*seed=*/1234);

    REQUIRE(first.chooseSecretCode() == second.chooseSecretCode());
}
