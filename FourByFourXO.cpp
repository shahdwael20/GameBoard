#include "FourByFourXO.h"

using namespace std;
using namespace bgf;

bool FourByFour_Board::has_three(char s) const {

    const int dr[4] = { 0, 1, 1, 1 };
    const int dc[4] = { 1, 0, 1, -1 };

    for (int r = 0; r < rows; ++r)
        for (int c = 0; c < columns; ++c)
            for (int d = 0; d < 4; ++d) {
                int count = 0;
                for (int k = 0; k < 3; ++k) {
                    int nr = r + k * dr[d], nc = c + k * dc[d];
                    if (in_bounds(nr, nc) && board[nr][nc] == s) ++count;
                }
                if (count == 3) return true;
            }
    return false;
}

FourByFour_Board::FourByFour_Board() : Board<char>(4, 4, BLANK) {
    board[0] = { 'O', 'X', 'O', 'X' };
    board[3] = { 'X', 'O', 'X', 'O' };
}

bool FourByFour_Board::update_board(const Move<char>& move) {
    if (!move.has_origin()) return false;

    int fr = *move.get_from_x(), fc = *move.get_from_y();
    int tr = move.get_x(), tc = move.get_y();

    if (!in_bounds(fr, fc) || !in_bounds(tr, tc)) return false;
    if (board[fr][fc] != move.get_symbol()) return false;
    if (board[tr][tc] != BLANK) return false;
    if (abs(tr - fr) + abs(tc - fc) != 1) return false;

    board[tr][tc] = move.get_symbol();
    board[fr][fc] = BLANK;
    ++n_moves;
    return true;
}

vector<Move<char>> FourByFour_Board::get_valid_moves(char symbol) const {
    vector<Move<char>> moves;
    const int dr[4] = { -1, 1, 0, 0 };
    const int dc[4] = { 0, 0, -1, 1 };

    for (int r = 0; r < rows; ++r)
        for (int c = 0; c < columns; ++c) {
            if (board[r][c] != symbol) continue;
            for (int d = 0; d < 4; ++d) {
                int nr = r + dr[d], nc = c + dc[d];
                if (in_bounds(nr, nc) && board[nr][nc] == BLANK)
                    moves.emplace_back(nr, nc, symbol, r, c);
            }
        }
    return moves;
}

bool FourByFour_Board::is_win(const Player<char>& player) const {
    return has_three(player.get_symbol());
}

bool FourByFour_Board::is_draw(const Player<char>& player) const {
    if (is_win(player)) return false;
    char opponent = (player.get_symbol() == 'X') ? 'O' : 'X';
    return n_moves >= MAX_MOVES || get_valid_moves(opponent).empty();
}

FourByFour_UI::FourByFour_UI() : ConsoleUI<char>(3) {}

array<shared_ptr<Player<char>>, 2> FourByFour_UI::setup_players() {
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

optional<Move<char>> FourByFour_UI::get_human_move(const Player<char>& player) {
    int fr, fc, tr, tc;
    cout << player.get_name() << " (" << player.get_symbol()
              << "), enter from_row from_col to_row to_col (0-3): ";
    if (!(cin >> fr >> fc >> tr >> tc)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return nullopt;
    }
    return Move<char>(tr, tc, player.get_symbol(), fr, fc);
}
