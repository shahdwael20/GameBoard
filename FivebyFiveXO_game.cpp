#include "FivebyFiveXO_game.h"
#include <iostream>
#include <limits>
using namespace std;
using namespace bgf;



FiveByFiveBoard::FiveByFiveBoard() : Board<char>(5, 5, BLANK) {}

bool FiveByFiveBoard::update_board(const Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] != BLANK || n_moves >= 24) {
        return false;
    }

    board[x][y] = move.get_symbol();
    n_moves++;
    return true;
}

int FiveByFiveBoard::count_three_in_a_row(char sym) const {
    int count = 0;

    // Horizontal (rows 0..4, cols 0..2)
    for (int r = 0; r < 5; r++) {
        for (int c = 0; c <= 2; c++) {
            if (board[r][c] == sym && board[r][c + 1] == sym && board[r][c + 2] == sym) {
                count++;
            }
        }
    }

    // Vertical (rows 0..2, cols 0..4)
    for (int r = 0; r <= 2; r++) {
        for (int c = 0; c < 5; c++) {
            if (board[r][c] == sym && board[r + 1][c] == sym && board[r + 2][c] == sym) {
                count++;
            }
        }
    }

    // Both Diagonals (rows 0..2, cols 0..2)
    for (int r = 0; r <= 2; r++) {
        for (int c = 0; c <= 2; c++) {
            if (board[r][c] == sym && board[r + 1][c + 1] == sym && board[r + 2][c + 2] == sym) {
                count++;
            }
            if (board[r][c + 2] == sym && board[r + 1][c + 1] == sym && board[r + 2][c] == sym) {
                count++;
            }
        }
    }

    return count;
}

int FiveByFiveBoard::score_diff(const Player<char>& player) const {
    char me = player.get_symbol();
    char opp;
    if (me == 'X') {
        opp = 'O';
    }
    else {
        opp = 'X';
    }
    return count_three_in_a_row(me) - count_three_in_a_row(opp);
}

bool FiveByFiveBoard::is_win(const Player<char>& player) const {
    return n_moves == 24 && score_diff(player) > 0;
}

bool FiveByFiveBoard::is_lose(const Player<char>& player) const {
    return n_moves == 24 && score_diff(player) < 0;
}

bool FiveByFiveBoard::is_draw(const Player<char>& player) const {
    return n_moves == 24 && score_diff(player) == 0;
}

vector<Move<char>> FiveByFiveBoard::get_valid_moves(char symbol) const {
    vector<Move<char>> moves;
    if (n_moves >= 24) {
        return moves;
    }

    for (int r = 0; r < 5; r++) {
        for (int c = 0; c < 5; c++) {
            if (board[r][c] == BLANK) {
                moves.push_back(Move<char>(r, c, symbol));
            }
        }
    }
    return moves;
}

// ========================================================================
// ========================================================================
// ========================================================================
// ========================================================================
// ========================================================================
// ========================================================================
// ========================================================================

FiveByFiveConsoleUI::FiveByFiveConsoleUI() : ConsoleUI<char>(3) {}

array<shared_ptr<Player<char>>, 2> FiveByFiveConsoleUI::setup_players() {
    array<shared_ptr<Player<char>>, 2> players;
    string labels[2] = { "Player X", "Player O" };
    char symbols[2] = { 'X', 'O' };

    for (int i = 0; i < 2; i++) {
        string name = prompt_player_name(labels[i]);
        PlayerType type = prompt_player_type(labels[i]);

        if (type == PlayerType::RANDOM) {
            players[i] = make_shared<RandomPlayer<char>>(name, symbols[i]);
        }
        else {
            players[i] = make_shared<Player<char>>(name, symbols[i], PlayerType::HUMAN);
        }
    }
    return players;
}

optional<Move<char>> FiveByFiveConsoleUI::get_human_move(const Player<char>& player) {
    int x, y;
    cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter row (0-4) and col (0-4): ";

    while (!(cin >> x >> y) || x < 0 || x > 4 || y < 0 || y > 4) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Enter two numbers between 0 and 4: ";
    }
    return Move<char>(x, y, player.get_symbol());
}