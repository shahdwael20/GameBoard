#include "Numericalboard.h"

Numerical_Board::Numerical_Board() : bgf::Board<int>(3, 3, 0) {
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            board[i][j] = blank_symbol;
        }
    }
}

bool Numerical_Board::update_board(const bgf::Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();
    int num = move.get_symbol();

    if (x < 0 || x >= 3 || y < 0 || y >= 3)
        return false;

    if (board[x][y] != blank_symbol || used_numbers.count(num))
        return false;

    if (num < 1 || num > 9)
        return false;

    if (n_moves % 2 == 0 && num % 2 == 0)
        return false;

    if (n_moves % 2 == 1 && num % 2 != 0)
        return false;

    board[x][y] = num;
    used_numbers.insert(num);
    n_moves++;
    return true;
}

bool Numerical_Board::is_win(const bgf::Player<int>&) const {
    for (int i = 0; i < 3; ++i) {
        if (board[i][0] && board[i][1] && board[i][2] &&
            board[i][0] + board[i][1] + board[i][2] == 15)
            return true;

        if (board[0][i] && board[1][i] && board[2][i] &&
            board[0][i] + board[1][i] + board[2][i] == 15)
            return true;
    }

    if (board[0][0] && board[1][1] && board[2][2] &&
        board[0][0] + board[1][1] + board[2][2] == 15)
        return true;

    if (board[0][2] && board[1][1] && board[2][0] &&
        board[0][2] + board[1][1] + board[2][0] == 15)
        return true;

    return false;
}

bool Numerical_Board::is_draw(const bgf::Player<int>& player) const {
    return (n_moves == 9 && !is_win(player));
}

std::vector<bgf::Move<int>> Numerical_Board::get_valid_moves(int) const {
    std::vector<bgf::Move<int>> moves;

    for (int num = 1; num <= 9; ++num) {
        if (used_numbers.count(num))
            continue;
        if (n_moves % 2 == 0 && num % 2 == 0)
            continue;
        if (n_moves % 2 == 1 && num % 2 != 0)
            continue;

        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                if (board[i][j] == blank_symbol) {
                    moves.push_back(bgf::Move<int>(i, j, num));
                }
            }
        }
    }

    return moves;
}


