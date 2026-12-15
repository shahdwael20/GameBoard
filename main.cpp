#include "BoardGame_Framework.h"
#include "INFINITY_XO_CLASSES.h"
#include "NumericalXOConsoleUI.h"
#include "Numericalboard.h"
#include "FourByFourXO.h"
#include "PyramidXO.h"

#include <array>
#include <iostream>
#include <memory>
#include <string>

namespace {

int read_menu_choice(int min_choice, int max_choice) {
    std::string line;
    while (true) {
      if (!std::getline(std::cin >> std::ws, line)) {
        return -1;
      }
      try {
        std::size_t pos = 0;
        int choice = std::stoi(line, &pos);
        while (pos < line.size() &&
               (line[pos] == ' ' || line[pos] == '\t' || line[pos] == '\r')) {
          ++pos;
        }
        if (pos == line.size() && choice >= min_choice &&
            choice <= max_choice) {
          return choice;
        }
      } catch (...) {
      }
      std::cout << "Invalid choice. Enter a number between " << min_choice
                << " and " << max_choice << ": ";
    }
  }

  void display_welcome_screen() {
    std::cout << "========================================\n"
              << "      CS213 Board Games Collection      \n"
              << "========================================\n"
              << "Human and Computer Players\n\n";
  }

  int display_main_menu() {
    std::cout << "Select a game to play:\n"
              << "1. Infinity Tic-Tac-Toe\n"
              << "2. Numerical Tic-Tac-Toe\n"
              << "3. 4x4 Tic-Tac-Toe\n"
              << "4. Pyramid Tic-Tac-Toe\n"
              << "5. Exit\n"
              << "Enter your choice (1-5): ";
    return read_menu_choice(1, 5);
  }

  int display_post_game_menu() {
    std::cout << "\nWhat would you like to do next?\n"
              << "1. Play Again\n"
              << "2. Return to Main Menu\n"
              << "3. Exit\n"
              << "Enter your choice (1-3): ";
    return read_menu_choice(1, 3);
  }

  template <typename T, typename BoardType, typename UIType>
  void run_game(const std::string &title) {
    auto board = std::make_shared<BoardType>();
    auto ui = std::make_shared<UIType>();
    std::cout << "\n--- " << title << " ---\n";

    bgf::GameEngine<T> engine(board, ui->setup_players(), ui);
    engine.run();
  }
}

int main() {
  display_welcome_screen();

  bool running = true;
  while (running) {
    int game_choice = display_main_menu();
    if (game_choice == -1 || game_choice == 5) {
      break;
    }

    bool replay = true;
    while (replay) {
      if (game_choice == 1) {
        run_game<char, Infinity_Board, Infinity_UI>("Infinity Tic-Tac-Toe");
      } else if (game_choice == 2) {
        run_game<int, Numericalboard, NumericalXOConsoleUI>("Numerical Tic-Tac-Toe");
      } else if (game_choice == 3) {
        run_game<char, FourByFour_Board, FourByFour_UI>("4x4 Tic-Tac-Toe");
      } else if (game_choice == 4) {
        run_game<char, Pyramid_Board, Pyramid_UI>("Pyramid Tic-Tac-Toe");
      }

      int next_action = display_post_game_menu();
      if (next_action == 1) {
        replay = true;
      } else if (next_action == 2) {
        replay = false;
      } else {
        replay = false;
        running = false;
      }
    }
  }

  std::cout << "Goodbye!\n";
  return 0;
}
