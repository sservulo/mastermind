add_library(mastermind_core
    core/Code.cpp
    core/Feedback.cpp
    core/CodeMaker.cpp
    core/Game.cpp
)
target_include_directories(mastermind_core PUBLIC ${CMAKE_SOURCE_DIR}/include/mastermind)

add_library(mastermind_cli
    cli/ColorPalette.cpp
    cli/InputParser.cpp
    cli/ConsoleGameRunner.cpp
)
target_link_libraries(mastermind_cli PUBLIC mastermind_core)

include(FetchContent)
FetchContent_Declare(
    cli11
    GIT_REPOSITORY https://github.com/CLIUtils/CLI11.git
    GIT_TAG v2.7.2
)
FetchContent_MakeAvailable(cli11)

add_executable(mastermind main.cpp)
target_link_libraries(mastermind PRIVATE mastermind_cli CLI11::CLI11)
