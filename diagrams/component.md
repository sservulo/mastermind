# Mastermind — component diagram

Main components built by the system: core, cli, bundle and tests. Core is the internal and GUI agnostic component, to which other components can be coupled to, such as CLI and a potential GUI. Communication is handled between primary components by value objects such as `Code`, and `Feedback`.

```mermaid
flowchart TB
    subgraph CORE["core"]
        direction TB
        Game["Game"]
        CodeMaker["«interface» CodeMaker"]
        RandomCodeMaker["RandomCodeMaker"]
        CodeT["Code"]
        FeedbackT["Feedback::evaluate()"]

        Game -->|"holds secret unique_ptr<>"| CodeMaker
        RandomCodeMaker -.->|implements| CodeMaker
        RandomCodeMaker -->|produces| CodeT
        Game -->|"submitGuess() delegates to"| FeedbackT
        Game -->|"stores secret + guesses as"| CodeT
        FeedbackT -->|"compares secret vs. guess"| CodeT
    end

    subgraph CLI["cli"]
        direction TB
        Runner["ConsoleGameRunner"]
        InputParser["InputParser"]
        Palette["ColorPalette"]

        Runner -->|"parses each line via"| InputParser
        Runner -->|"formats output via"| Palette
        InputParser -->|"letter ↔ peg lookup"| Palette
    end

    subgraph EXE["binary"]
        Main["main.cpp (composition root)"]
    end

    subgraph TESTS["tests"]
        TestFiles["24 test cases"]
    end

    subgraph EXT["External dependencies"]
        direction TB
        CLI11lib["CLI11"]
        Catch2lib["Catch2"]
    end

    CLI ==>|"uses Code, Feedback, Game, GuessError"| CORE
    EXE ==>|"constructs & runs"| CLI
    EXE -->|"parses --length / --colors / ..."| CLI11lib
    TESTS ==>|"links, to test both layers"| CLI
    TESTS -->|"TEST_CASE / REQUIRE"| Catch2lib
```
