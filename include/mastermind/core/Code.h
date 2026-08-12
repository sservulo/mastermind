#pragma once

#include <cstddef>
#include <vector>

#include "core/Peg.h"

namespace mastermind {

// Internal representation of a Code (Value Pattern), can be used either as the secret
// or an attempt.
class Code {
public:
    Code() = default;
    explicit Code(std::vector<Peg> pegs);

    std::size_t size() const;
    const std::vector<Peg>& pegs() const;
    Peg operator[](std::size_t index) const;

    bool operator==(const Code& other) const;
    bool operator!=(const Code& other) const;

private:
    std::vector<Peg> pegs_;
};

} // namespace mastermind
