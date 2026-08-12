#include "core/Code.h"

namespace mastermind {

Code::Code(std::vector<Peg> pegs) : pegs_(std::move(pegs)) {}

std::size_t Code::size() const {
    return pegs_.size();
}

const std::vector<Peg>& Code::pegs() const {
    return pegs_;
}

Peg Code::operator[](std::size_t index) const {
    return pegs_[index];
}

bool Code::operator==(const Code& other) const {
    return pegs_ == other.pegs_;
}

bool Code::operator!=(const Code& other) const {
    return !(*this == other);
}

} // namespace mastermind
