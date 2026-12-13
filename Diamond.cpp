#include "Diamond.h"
#include <cctype>
#include <cstdlib>
#include <iostream>
#include <limits>
using namespace std;

namespace {
    bool line_has_len(const vector<char>& line, char sym, int target) {
        int count = 0;
        for (char ch : line) {
            if (ch == sym) {
                ++count;
                if (count >= target) return true;
            } else {
                count = 0;
            }
        }
        return false;
    }
}

Diamond_Board::Diamond_Board() : bgf::Board<char>(7, 7, '@') {
    for (int row = 0; row < 7; ++row) {
        for (int c = 0; c < 7; ++c) {
            if (allowed[row][c]) {
                board[row][c] = BLANK;
                ++playable_total;
            } else {
                board[row][c] = BLOCKED;
            }
        }
    }
    n_moves = 0;
}

bool Diamond_Board::update_board(const bgf::Move<char>& move) {
    int row = move.get_x();
    int c = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(row, c)) return false;
    if (!allowed[row][c]) return false;
    if (board[row][c] != BLANK) return false;

    board[row][c] = static_cast<char>(toupper(static_cast<unsigned char>(sym)));
    ++n_moves;
    return true;
}

bool Diamond_Board::undo_move(const bgf::Move<char>& move) {
    int row = move.get_x();
    int c = move.get_y();

    if (!in_bounds(row, c) || !allowed[row][c] || board[row][c] == BLANK) {
        return false;
    }

    board[row][c] = BLANK;
    --n_moves;
    return true;
}

bool Diamond_Board::has_line(char sym, int len, int forbidden_dir, int& used_dir) const {
    if (forbidden_dir != 0) {
        for (int row = 0; row < 7; ++row) {
            vector<char> line;
            for (int c = 0; c < 7; ++c) {
                if (allowed[row][c]) line.push_back(board[row][c]);
            }
            if (!line.empty() && line_has_len(line, sym, len)) {
                used_dir = 0;
                return true;
            }
        }
    }

    if (forbidden_dir != 1) {
        for (int c = 0; c < 7; ++c) {
            vector<char> line;
            for (int row = 0; row < 7; ++row) {
                if (allowed[row][c]) line.push_back(board[row][c]);
            }
            if (!line.empty() && line_has_len(line, sym, len)) {
                used_dir = 1;
                return true;
            }
        }
    }

    if (forbidden_dir != 2) {
        for (int diff = -6; diff <= 6; ++diff) {
            vector<char> line;
            for (int row = 0; row < 7; ++row) {
                int c = row - diff;
                if (c < 0 || c >= 7) continue;
                if (allowed[row][c]) line.push_back(board[row][c]);
            }
            if (!line.empty() && line_has_len(line, sym, len)) {
                used_dir = 2;
                return true;
            }
        }
    }

    if (forbidden_dir != 3) {
        for (int sum = 0; sum <= 12; ++sum) {
            vector<char> line;
            for (int row = 0; row < 7; ++row) {
                int c = sum - row;
                if (c < 0 || c >= 7) continue;
                if (allowed[row][c]) line.push_back(board[row][c]);
            }
            if (!line.empty() && line_has_len(line, sym, len)) {
                used_dir = 3;
                return true;
            }
        }
    }

    return false;
}

bool Diamond_Board::is_win(const bgf::Player<char>& player) const {
    char sym = static_cast<char>(toupper(static_cast<unsigned char>(player.get_symbol())));
    int d3 = -1;
    int d4 = -1;

    if (has_line(sym, 3, -1, d3) && has_line(sym, 4, d3, d4)) {
        return true;
    }

    d4 = -1;
    d3 = -1;
    if (has_line(sym, 4, -1, d4) && has_line(sym, 3, d4, d3)) {
        return true;
    }

    return false;
}

bool Diamond_Board::is_draw(const bgf::Player<char>& player) const {
    return (n_moves >= playable_total && !is_win(player));
}

std::unique_ptr<bgf::Board<char>> Diamond_Board::clone() const {
    return std::make_unique<Diamond_Board>(*this);
}

std::vector<bgf::Move<char>> Diamond_Board::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int row = 0; row < 7; ++row) {
        for (int c = 0; c < 7; ++c) {
            if (allowed[row][c] && board[row][c] == BLANK) {
                moves.emplace_back(row, c, symbol);
            }
        }
    }
    return moves;
}

Diamond_UI::Diamond_UI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> Diamond_UI::setup_players() {
    auto create_player = [this](const string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::RANDOM) {
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        }
        return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> Diamond_UI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    cout << "\n" << player.get_name() << " (" << player.get_symbol() << ") please enter row and col (0 to 6): ";

    while (!(cin >> x >> y) || x < 0 || x >= 7 || y < 0 || y >= 7) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Enter row and col (0 to 6): ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}