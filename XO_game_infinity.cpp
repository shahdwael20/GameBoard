#include "INFINITY_XO_CLASSES.h"
#include "BoardGame_Framework.h"
#include <cctype>
#include <iostream>
#include <limits>

using namespace std;

Infinity_Board::Infinity_Board() : bgf::Board<char>(3, 3, '.') {}

bool Infinity_Board::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = static_cast<char>(toupper(static_cast<unsigned char>(move.get_symbol())));

    if (!in_bounds(x, y) || board[x][y] != blank_symbol)
        return false;

    auto& player_queue = (sym == 'X') ? x_moves : o_moves;

    // Remove the player's oldest mark before/when placing their 4th mark
    if (player_queue.size() == 3) {
        auto oldest = player_queue.front();
        player_queue.pop();
        board[oldest.first][oldest.second] = blank_symbol;
    }

    board[x][y] = sym;
    player_queue.push({ x, y });
    n_moves++;

    return true;
}

bool Infinity_Board::is_win(const bgf::Player<char>& player) const {
    char sym = static_cast<char>(toupper(static_cast<unsigned char>(player.get_symbol())));

    auto all_equal = [&](char a, char b, char c) {
        return a == sym && b == sym && c == sym;
    };

    for (int i = 0; i < 3; ++i) {
        if (all_equal(board[i][0], board[i][1], board[i][2]) ||
            all_equal(board[0][i], board[1][i], board[2][i]))
            return true;
    }

    if (all_equal(board[0][0], board[1][1], board[2][2]) ||
        all_equal(board[0][2], board[1][1], board[2][0]))
        return true;

    return false;
}

bool Infinity_Board::is_draw(const bgf::Player<char>& player) const {
    // Since at most 6 cells are ever occupied, the board never fills up.
    // Cap at 100 total moves so bot-vs-bot matches cannot loop forever.
    return !is_win(player) && n_moves >= 100;
}

bool Infinity_Board::game_is_over(const bgf::Player<char>& player) const {
    return is_win(player) || is_draw(player);
}

vector<bgf::Move<char>> Infinity_Board::get_valid_moves(char symbol) const {
    vector<bgf::Move<char>> valid_moves;
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == blank_symbol) {
                valid_moves.emplace_back(i, j, symbol);
            }
        }
    }
    return valid_moves;
}

Infinity_UI::Infinity_UI() : bgf::ConsoleUI<char>(3) {
    display_message("Welcome to Infinity Tic-Tac-Toe!");
}

array<shared_ptr<bgf::Player<char>>, 2> Infinity_UI::setup_players() {
    array<shared_ptr<bgf::Player<char>>, 2> players;
    char symbols[2] = { 'X', 'O' };

    for (int i = 0; i < 2; ++i) {
        string label = "Player " + to_string(i + 1) + " (" + symbols[i] + ")";
        string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::HUMAN) {
            players[i] = make_shared<bgf::Player<char>>(name, symbols[i], bgf::PlayerType::HUMAN);
        } else {

            players[i] = make_shared<bgf::RandomPlayer<char>>(name, symbols[i]);
        }
    }
    return players;
}

optional<bgf::Move<char>> Infinity_UI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    cout << "\n" << player.get_name() << " (" << player.get_symbol() << "), enter your move (row col): ";
    if (!(cin >> x >> y)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return nullopt;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return bgf::Move<char>(x, y, player.get_symbol());
}