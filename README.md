# 🎮 CS213 Board Games Collection

A two-player C++17 console application integrating two Tic-Tac-Toe variants into a single unified CLI menu using `bgf::GameEngine` from `BoardGame_Framework.h`.

## 📸 Preview

![Main Menu](menu.png)

## 🕹️ Games Included

1. **♾️ Infinity Tic-Tac-Toe** (`Infinity_Board`, `Infinity_UI`)
   - Played on a 3×3 grid with `'X'` and `'O'`.
   - Each player can have at most 3 marks on the board at once; placing a 4th mark removes that player's oldest mark.
   - First player to align 3 marks horizontally, vertically, or diagonally wins.

2. **🔢 Numerical Tic-Tac-Toe** (`Numericalboard`, `NumericalXOConsoleUI`)
   - Played on a 3×3 grid using numbers `1`–`9` (each number can be used only once).
   - Player 1 plays odd numbers (`1, 3, 5, 7, 9`); Player 2 plays even numbers (`2, 4, 6, 8`).
   - First player to complete a row, column, or diagonal of 3 non-zero numbers summing to `15` wins.

## 📁 Project Structure

- `main.cpp` — Unified CLI menu, two-human-player setup, and post-game navigation.
- `BoardGame_Framework.h` — Core framework (`bgf::Board`, `bgf::Player`, `bgf::ConsoleUI`, `bgf::GameEngine`).
- `INFINITY_XO_CLASSES.h` / `XO_game_infinity.cpp` — Infinity Tic-Tac-Toe board and UI.
- `Numericalboard.h` / `Numericalboard.cpp` — Numerical Tic-Tac-Toe board logic.
- `NumericalXOConsoleUI.h` / `NumericalXOConsoleUI.cpp` — Numerical Tic-Tac-Toe console UI.
- `MENU_DESC.md` — Short description of the menu flow.

## 🛠️ Build & Run

Requires a C++17-compatible compiler (tested with `g++` 16.2.0):

```bash
g++ -std=c++17 main.cpp XO_game_infinity.cpp Numericalboard.cpp NumericalXOConsoleUI.cpp -o gameboard.exe
./gameboard.exe
```

## 🚀 Usage

1. Choose a game from the main menu (`1` for Infinity Tic-Tac-Toe, `2` for Numerical Tic-Tac-Toe, `3` to Exit).
2. Enter names for both human players.
3. Enter moves when prompted:
   - **Infinity Tic-Tac-Toe**: `row col` (each `0`–`2`)
   - **Numerical Tic-Tac-Toe**: `x y number` (`x` and `y` in `0`–`2`, `number` in `1`–`9` matching your parity)
4. After a match ends, choose `1` to play again, `2` to return to the main menu, or `3` to exit.
