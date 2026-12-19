I built this customizable C++ console Tic-Tac-Toe game to take the classic grid game far beyond a simple three-by-three board. Right from startup, players can choose between single-player mode against the computer or multiplayer mode for two or more players. Before a match begins, everyone gets to configure the board's rows and columns, decide how many matching symbols in a row are needed to win, enter their names, and pick custom characters. Randomized starting turns keep every round unpredictable, while clean win and draw detection accurately tracks outcomes across the board.

One of the standout features is the computer AI opponent, designed to actively stop you from winning. Rather than relying solely on random placements, the Compmove function copies the current board onto a temporary grid and tests every valid open cell before taking a turn. First, it checks whether placing your symbol in any spot would let you win and immediately blocks that move. Next, it scans for a spot where its own symbol secures victory, falling back to a random valid move only when no immediate win or threat exists. Under the hood, I structured the project with 2D arrays and modular helper functions covering board initialization, input validation, turn rotation, and four-direction win checks: horizontal, vertical, diagonal-up, and diagonal-down. Finally, I used the Windows color function with SetConsoleTextAttribute to assign distinct hues to players, symbols, prompts, and the board itself, turning a plain command prompt into a lively, interactive game.
## Gameplay Videos
- [Watch gameplay 1](media/gameplay1.mp4)
- [Watch gameplay 2](media/gameplay2.mp4)

## Built With
- C++
- Visual Studio
