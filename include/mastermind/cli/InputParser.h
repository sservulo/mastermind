#pragma once

#include <expected>
#include <string>

#include "cli/ColorPalette.h"
#include "core/Code.h"

namespace mastermind::cli {

// Parses raw player input (e.g. "RGBY" or "R G B Y") into a Code representation, translating the 
// color input using the given palette to translate letters into peg indices.
std::expected<Code, std::string> parseGuess(const std::string& line, const ColorPalette& palette, int expectedLength);

} // namespace mastermind::cli
