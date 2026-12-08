#include "BoardGame_Framework.h"
#include "INFINITY_XO_CLASSES.h"
#include "NumericalXOConsoleUI.h"
#include "Numericalboard.h"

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

  std::string prompt_human_name(const std::string &label) {
    std::string name;
    while (true) {
      std::cout << "Enter " << label << " name: ";
      if (!std::getline(std::cin >> std::ws, name)) {
        return label;
      }
      if (!name.empty()) {
        return name;
      }
    }
  }

  void display_welcome_screen() {
    std::cout << "========================================\n"
              << "      CS213 Board Games Collection      \n"
              << "========================================\n"
              << "Two-Player Human Mode\n\n";
  }

  int display_main_menu() {
    std::cout << "Select a game to play:\n"
              << "1. Infinity Tic-Tac-Toe\n"
              << "2. Numerical Tic-Tac-Toe\n"
              << "3. Exit\n"
              << "Enter your choice (1-3): ";
    return read_menu_choice(1, 3);
  }

  int display_post_game_menu() {
    std::cout << "\nWhat would you like to do next?\n"
              << "1. Play Again\n"
              << "2. Return to Main Menu\n"
              << "3. Exit\n"
              << "Enter your choice (1-3): ";
    return read_menu_choice(1, 3);
  }

  void run_infinity_xo() {
    auto board = std::make_shared<Infinity_Board>();
    auto ui = std::make_shared<Infinity_UI>();

    std::string p1_name = prompt_human_name("Player 1 (X)");
    std::string p2_name = prompt_human_name("Player 2 (O)");

    std::array<std::shared_ptr<bgf::Player<char>>, 2> players = {
        std::make_shared<bgf::Player<char>>(p1_name, 'X',
                                            bgf::PlayerType::HUMAN),
        std::make_shared<bgf::Player<char>>(p2_name, 'O',
                                            bgf::PlayerType::HUMAN)};

    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
  }

  void run_numerical_xo() {
    auto board = std::make_shared<Numericalboard>();
    auto ui = std::make_shared<NumericalXOConsoleUI>();
    ui->display_message("Welcome to Numerical Tic-Tac-Toe!");

    std::string p1_name = prompt_human_name("Player 1 (Odd: 1,3,5,7,9)");
    std::string p2_name = prompt_human_name("Player 2 (Even: 2,4,6,8)");

    std::array<std::shared_ptr<bgf::Player<int>>, 2> players = {
        std::make_shared<bgf::Player<int>>(p1_name, 1, bgf::PlayerType::HUMAN),
        std::make_shared<bgf::Player<int>>(p2_name, 2, bgf::PlayerType::HUMAN)};

    bgf::GameEngine<int> engine(board, players, ui);
    engine.run();
  }
}

int main() {
  display_welcome_screen();

  bool running = true;
  while (running) {
    int game_choice = display_main_menu();
    if (game_choice == -1 || game_choice == 3) {
      break;
    }

    bool replay = true;
    while (replay) {
      if (game_choice == 1) {
        run_infinity_xo();
      } else if (game_choice == 2) {
        run_numerical_xo();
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
