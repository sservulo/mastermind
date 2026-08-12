# Mastermind — sequence diagram

Workflow of player input: once a secret code is chosen as the solution of the game at startup. The player provides a string input, which is parsed, tokenized and validated into a Code object. The guess is the evaluated into a Feedback object, which is then handled by the game main controller, the Game object. If the guess is accepted (correct size and colors), Game will give feedback and loop until the game is over (won or number of attempts is exhausted).

```mermaid
sequenceDiagram
    actor Player
    participant Runner as ConsoleGameRunner
    participant Parser as InputParser
    participant Palette as ColorPalette
    participant Game
    participant Feedback as Feedback::evaluate()
    participant Maker as RandomCodeMaker

    Note over Game,Maker: startup, in main()
    Game->>Maker: chooseSecretCode()
    Maker-->>Game: secret: Code

    loop until isOver()
        Runner->>Player: "Guess"
        Player->>Runner: raw input line
        Runner->>Parser: parseGuess(line, palette, length)
        Parser->>Palette: pegFromLetter(letter), per char
        Palette-->>Parser: Peg
        alt unparseable (bad input)
            Parser-->>Runner: error: string
            Runner->>Player: print parse error
        else parses cleanly
            Parser-->>Runner: guess: Code
            Runner->>Game: submitGuess(guess)
            alt guess fails Game's own validation
                Game-->>Runner: unexpected(GuessError)
                Runner->>Player: print error, attempt not consumed
            else guess accepted
                Game->>Feedback: evaluate(secret, guess)
                Feedback-->>Game: {blackPegs, whitePegs}
                Game-->>Runner: Feedback
                Runner->>Player: "b black, w white"
            end
        end
    end

    Runner->>Player: print outcome (win, or secret revealed)
```
