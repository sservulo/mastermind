#include "cli/ColorPalette.h"

#include <cctype>
#include <utility>

namespace mastermind::cli {

ColorPalette::ColorPalette(std::vector<std::string> color_names) : color_names_(std::move(color_names)) {}

int ColorPalette::size() const {
    return static_cast<int>(color_names_.size());
}

const std::string& ColorPalette::nameOf(Peg peg) const {
    return color_names_.at(static_cast<std::size_t>(peg));
}

char ColorPalette::letterOf(Peg peg) const {
    return static_cast<char>(std::toupper(static_cast<unsigned char>(nameOf(peg).front())));
}

std::optional<Peg> ColorPalette::pegFromLetter(char letter) const {
    //TODO: potential improvement use algorithm::find instead of linear search
    const char upper = static_cast<char>(std::toupper(static_cast<unsigned char>(letter)));
    for (std::size_t i = 0; i < color_names_.size(); ++i) {
        if (letterOf(static_cast<Peg>(i)) == upper) {
            return static_cast<Peg>(i);
        }
    }
    return std::nullopt;
}

} // namespace mastermind::cli
