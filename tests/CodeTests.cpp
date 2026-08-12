#include <catch2/catch_test_macros.hpp>

#include "core/Code.h"

using mastermind::Code;

TEST_CASE("Code stores pegs and reports its size", "[Code]") {
    Code code({0, 1, 2, 3});

    REQUIRE(code.size() == 4);
    REQUIRE(code[0] == 0);
    REQUIRE(code[3] == 3);
}

TEST_CASE("Codes with identical pegs compare equal", "[Code]") {
    Code a({0, 1, 2, 3});
    Code b({0, 1, 2, 3});
    Code c({3, 2, 1, 0});

    REQUIRE(a == b);
    REQUIRE(a != c);
}
