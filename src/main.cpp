#include <cstdint>
#include <iostream>
#include <memory>
#include <optional>

#include <CLI/CLI.hpp>

#include "cli/ColorPalette.h"
#include "cli/ConsoleGameRunner.h"
#include "core/CodeMaker.h"
#include "core/Game.h"
#include "core/GameConfig.h"

int main(int argc, char** argv) {
    using namespace mastermind;

    // Fixed set of colors with unique starting letters (options capped at 8 to potentially fit in a single byte)
    const cli::ColorPalette palette({"Red", "Green", "Blue", "Yellow", "Orange", "Purple", "Cyan", "Magenta"});

    GameConfig config;
    std::optional<std::uint32_t> seed;

    CLI::App app{"---Mastermind---"};
    app.add_option("-l,--length", config.codeLength, "Number of pegs in the secret code")
        ->capture_default_str()
        ->check(CLI::Range(2, palette.size()));
    app.add_option("-c,--colors", config.numColors, "Number of distinct colors to choose from")
        ->capture_default_str()
        ->check(CLI::Range(2, palette.size()));
    app.add_option("-a,--attempts", config.maxAttempts, "Number of attempts allowed")
        ->capture_default_str()
        ->check(CLI::Range(2, 50));
    app.add_option("-s,--seed", seed, "Set game seed to force a specific secret code");

    CLI11_PARSE(app, argc, argv);

    auto codeMaker = seed ? std::make_unique<RandomCodeMaker>(config, *seed) : std::make_unique<RandomCodeMaker>(config);
    Game game(config, std::move(codeMaker));

    cli::ConsoleGameRunner runner(game, palette, std::cin, std::cout);
    runner.run();

    return 0;
}
