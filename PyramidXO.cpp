#include "PyramidXO.h"

using namespace std;
using namespace bgf;

Pyramid_Board::Pyramid_Board() : Board<char>(3, 5, OUTSIDE) {
    for (int r = 0; r < rows; ++r)
        for (int c = 2 - r; c <= 2 + r; ++c)
            board[r][c] = BLANK;
}

bool Pyramid_Board::update_board(const Move<char>& move) {
    int r = move.get_x(), c = move.get_y();
    if (!in_bounds(r, c) || board[r][c] != BLANK) return false;

    board[r][c] = move.get_symbol();
    ++n_moves;
    return true;
}

bool Pyramid_Board::is_win(const Player<char>& player) const {

    static const int lines[7][3][2] = {
        { {1, 1}, {1, 2}, {1, 3} },
        { {2, 0}, {2, 1}, {2, 2} }, { {2, 1}, {2, 2}, {2, 3} },
        { {2, 2}, {2, 3}, {2, 4} },
        { {0, 2}, {1, 2}, {2, 2} },
        { {0, 2}, {1, 1}, {2, 0} }, { {0, 2}, {1, 3}, {2, 4} }
    };

    char s = player.get_symbol();
    for (const auto& line : lines) {
        if (board[line[0][0]][line[0][1]] == s &&
            board[line[1][0]][line[1][1]] == s &&
            board[line[2][0]][line[2][1]] == s)
            return true;
    }
    return false;
}

bool Pyramid_Board::is_draw(const Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}

vector<Move<char>> Pyramid_Board::get_valid_moves(char symbol) const {
    vector<Move<char>> moves;
    for (int r = 0; r < rows; ++r)
        for (int c = 0; c < columns; ++c)
            if (board[r][c] == BLANK)
                moves.emplace_back(r, c, symbol);
    return moves;
}

Pyramid_UI::Pyramid_UI() : ConsoleUI<char>(3) {}

array<shared_ptr<Player<char>>, 2> Pyramid_UI::setup_players() {
    array<shared_ptr<Player<char>>, 2> players;
    const char symbols[2] = { 'X', 'O' };

    for (int i = 0; i < 2; ++i) {
        string label = "Player " + to_string(i + 1) + " (" + symbols[i] + ")";
        string name = prompt_player_name(label);

        cout << "Choose " << label << " type (1. Human, 2. Random Computer): ";
        int choice = 0;
        while (!(cin >> choice) || (choice != 1 && choice != 2)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid choice. Enter 1 or 2: ";
        }

        if (choice == 2)
            players[i] = make_shared<RandomPlayer<char>>(name, symbols[i]);
        else
            players[i] = make_shared<Player<char>>(name, symbols[i], PlayerType::HUMAN);
    }
    return players;
}

optional<Move<char>> Pyramid_UI::get_human_move(const Player<char>& player) {
    int r, c;
    cout << player.get_name() << " (" << player.get_symbol()
              << "), enter row (0-2) and column (0-4): ";
    if (!(cin >> r >> c)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return nullopt;
    }
    return Move<char>(r, c, player.get_symbol());
}
