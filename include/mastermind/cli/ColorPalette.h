#pragma once

#include <optional>
#include <string>
#include <vector>

#include "core/Peg.h"

namespace mastermind::cli {

// Maps color letter/names to indexes (e.g. 'R' -> 0) and vice-versa
// TODO: do we need to store colors for convertion once the game starts?
//       Could this simply be a hashmap?
class ColorPalette {
public:
    explicit ColorPalette(std::vector<std::string> color_names);

    int size() const;
    const std::string& nameOf(Peg peg) const;
    char letterOf(Peg peg) const;
    std::optional<Peg> pegFromLetter(char letter) const;

private:
    std::vector<std::string> color_names_;
};

} // namespace mastermind::cli
