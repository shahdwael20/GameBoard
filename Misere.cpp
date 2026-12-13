#include "Misere.h"
#include <iostream>
#include <limits>
using namespace std;

Misere_Board::Misere_Board() : bgf::Board<char>(3, 3, BLANK) {}

bool Misere_Board::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    n_moves++;
    return true;
}

bool Misere_Board::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    n_moves--;
    return true;
}

bool Misere_Board::is_lose(const bgf::Player<char>& player) const {
    char sym = player.get_symbol();

    for (int i = 0; i < 3; i++) {
        if ((board[i][0] == sym && board[i][1] == sym && board[i][2] == sym) ||
            (board[0][i] == sym && board[1][i] == sym && board[2][i] == sym)) {
            return true;
        }
    }

    return (board[0][0] == sym && board[1][1] == sym && board[2][2] == sym) ||
           (board[0][2] == sym && board[1][1] == sym && board[2][0] == sym);
}

bool Misere_Board::is_win(const bgf::Player<char>& player) const {
    char opp_sym = (player.get_symbol() == 'X') ? 'O' : 'X';
    bgf::Player<char> other("tmp", opp_sym, bgf::PlayerType::HUMAN);
    return is_lose(other);
}

bool Misere_Board::is_draw(const bgf::Player<char>& player) const {
    return (n_moves == 9 && !is_lose(player) && !is_win(player));
}

std::unique_ptr<bgf::Board<char>> Misere_Board::clone() const {
    return std::make_unique<Misere_Board>(*this);
}

std::vector<bgf::Move<char>> Misere_Board::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

Misere_UI::Misere_UI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> Misere_UI::setup_players() {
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

std::optional<bgf::Move<char>> Misere_UI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    cout << "\n" << player.get_name() << " (" << player.get_symbol() << "), please enter row and col (0 to 2): ";

    while (!(cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}