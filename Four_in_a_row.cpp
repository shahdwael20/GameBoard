#include "Four_in_a_row.h"
#include <algorithm>
#include <iostream>
#include <limits>

using namespace std;

Four_in_a_row_Board::Four_in_a_row_Board() : bgf::Board<char>(6, 7, '.') {
    for (auto& row : board) {
        for (auto& cell : row) {
            cell = blank_symbol;
        }
    }
}

bool Four_in_a_row_Board::update_board(const bgf::Move<char>& move) {
    int col = move.get_y();
    char sym = move.get_symbol();

    if (col < 0 || col >= columns) {
        return false;
    }

    for (int row = rows - 1; row >= 0; --row) {
        if (board[row][col] == blank_symbol) {
            board[row][col] = sym;
            move_history.push_back({row, col});
            n_moves++;
            return true;
        }
    }
    return false;
}

bool Four_in_a_row_Board::undo_move(const bgf::Move<char>& move) {
    (void)move;
    if (n_moves <= 0 || move_history.empty()) {
        return false;
    }

    pair<int, int> last = move_history.back();
    move_history.pop_back();
    board[last.first][last.second] = blank_symbol;
    n_moves--;
    return true;
}

bool Four_in_a_row_Board::is_win(const bgf::Player<char>& player) const {
    const char sym = player.get_symbol();

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns - 3; j++) {
            if (board[i][j] == sym &&
                board[i][j + 1] == sym &&
                board[i][j + 2] == sym &&
                board[i][j + 3] == sym) {
                return true;
            }
        }
    }

    for (int j = 0; j < columns; j++) {
        for (int i = 0; i < rows - 3; i++) {
            if (board[i][j] == sym &&
                board[i + 1][j] == sym &&
                board[i + 2][j] == sym &&
                board[i + 3][j] == sym) {
                return true;
            }
        }
    }

    for (int i = 0; i < rows - 3; i++) {
        for (int j = 0; j < columns - 3; j++) {
            if (board[i][j] == sym &&
                board[i + 1][j + 1] == sym &&
                board[i + 2][j + 2] == sym &&
                board[i + 3][j + 3] == sym) {
                return true;
            }
        }
    }

    for (int i = 3; i < rows; i++) {
        for (int j = 0; j < columns - 3; j++) {
            if (board[i][j] == sym &&
                board[i - 1][j + 1] == sym &&
                board[i - 2][j + 2] == sym &&
                board[i - 3][j + 3] == sym) {
                return true;
            }
        }
    }

    return false;
}

bool Four_in_a_row_Board::is_draw(const bgf::Player<char>& player) const {
    return (n_moves == 6 * 7 && !is_win(player));
}

unique_ptr<bgf::Board<char>> Four_in_a_row_Board::clone() const {
    return make_unique<Four_in_a_row_Board>(*this);
}

vector<bgf::Move<char>> Four_in_a_row_Board::get_valid_moves(char symbol) const {
    vector<bgf::Move<char>> moves;
    for (int col = 0; col < columns; ++col) {
        for (int row = rows - 1; row >= 0; --row) {
            if (board[row][col] == blank_symbol) {
                moves.emplace_back(row, col, symbol);
                break;
            }
        }
    }
    return moves;
}

Four_in_a_row_AI_Player::Four_in_a_row_AI_Player(string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {}

char Four_in_a_row_AI_Player::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

int Four_in_a_row_AI_Player::evaluate_line(char a, char b, char c, char d) const {
    int my = 0;
    int opp = 0;
    char cells[4] = {a, b, c, d};

    for (char ch : cells) {
        if (ch == this->symbol) my++;
        else if (ch == opponent_symbol()) opp++;
    }

    if (my == 4) return 1000;
    if (opp == 4) return -1000;
    if (my == 3 && opp == 0) return 20;
    if (opp == 3 && my == 0) return -30;
    if (my == 2 && opp == 0) return 5;
    return 0;
}

int Four_in_a_row_AI_Player::evaluate_board(const bgf::Board<char>& board) const {
    int rows = board.get_rows();
    int cols = board.get_columns();
    int score = 0;

    int mid = cols / 2;
    for (int r = 0; r < rows; ++r) {
        if (board.get_cell(r, mid) == this->symbol) score += 6;
    }

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c <= cols - 4; ++c) {
            score += evaluate_line(board.get_cell(r, c), board.get_cell(r, c + 1),
                                   board.get_cell(r, c + 2), board.get_cell(r, c + 3));
        }
    }

    for (int c = 0; c < cols; ++c) {
        for (int r = 0; r <= rows - 4; ++r) {
            score += evaluate_line(board.get_cell(r, c), board.get_cell(r + 1, c),
                                   board.get_cell(r + 2, c), board.get_cell(r + 3, c));
        }
    }

    for (int r = 0; r <= rows - 4; ++r) {
        for (int c = 0; c <= cols - 4; ++c) {
            score += evaluate_line(board.get_cell(r, c), board.get_cell(r + 1, c + 1),
                                   board.get_cell(r + 2, c + 2), board.get_cell(r + 3, c + 3));
        }
    }

    for (int r = 3; r < rows; ++r) {
        for (int c = 0; c <= cols - 4; ++c) {
            score += evaluate_line(board.get_cell(r, c), board.get_cell(r - 1, c + 1),
                                   board.get_cell(r - 2, c + 2), board.get_cell(r - 3, c + 3));
        }
    }

    return score;
}

int Four_in_a_row_AI_Player::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const {
    bgf::Player<char> me(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim_board.is_win(me)) return 10000 - depth;
    if (sim_board.is_win(opp)) return -10000 + depth;
    if (sim_board.is_draw(me)) return 0;
    if (depth == MAX_DEPTH) return evaluate_board(sim_board);

    char turn_sym = is_maximizing ? this->symbol : opponent_symbol();
    vector<bgf::Move<char>> moves = sim_board.get_valid_moves(turn_sym);
    if (moves.empty()) return 0;

    if (is_maximizing) {
        int best = numeric_limits<int>::min();
        for (const auto& move : moves) {
            sim_board.update_board(move);
            best = max(best, minimax(sim_board, depth + 1, false));
            sim_board.undo_move(move);
        }
        return best;
    } else {
        int best = numeric_limits<int>::max();
        for (const auto& move : moves) {
            sim_board.update_board(move);
            best = min(best, minimax(sim_board, depth + 1, true));
            sim_board.undo_move(move);
        }
        return best;
    }
}

optional<bgf::Move<char>> Four_in_a_row_AI_Player::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return nullopt;

    unique_ptr<bgf::Board<char>> sim_board = board->clone();
    if (!sim_board) return nullopt;

    vector<bgf::Move<char>> moves = sim_board->get_valid_moves(this->symbol);
    if (moves.empty()) return nullopt;

    int best_score = numeric_limits<int>::min();
    optional<bgf::Move<char>> best_move = moves.front();

    for (const auto& move : moves) {
        sim_board->update_board(move);
        int score = minimax(*sim_board, 0, false);
        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}

Four_in_a_row_UI::Four_in_a_row_UI() : bgf::ConsoleUI<char>(3) {}

optional<bgf::Move<char>> Four_in_a_row_UI::get_human_move(const bgf::Player<char>& player) {
    int y = -1;
    cout << "\n" << player.get_name() << " (" << player.get_symbol()
         << ") enter column (0->" << (player.get_board_ptr() ? player.get_board_ptr()->get_columns() - 1 : 6) << "): ";
    if (!(cin >> y)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return nullopt;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return bgf::Move<char>(0, y, player.get_symbol());
}

array<shared_ptr<bgf::Player<char>>, 2> Four_in_a_row_UI::setup_players() {
    string n1 = prompt_player_name("Player X");
    bgf::PlayerType t1 = prompt_player_type("Player X");

    string n2 = prompt_player_name("Player O");
    bgf::PlayerType t2 = prompt_player_type("Player O");

    auto make_p = [](const string& name, char sym, bgf::PlayerType type) -> shared_ptr<bgf::Player<char>> {
        if (type == bgf::PlayerType::RANDOM) {
            return make_shared<bgf::RandomPlayer<char>>(name, sym);
        }
        if (type == bgf::PlayerType::AI) {
            return make_shared<Four_in_a_row_AI_Player>(name, sym);
        }
        return make_shared<bgf::Player<char>>(name, sym, type);
    };

    return { make_p(n1, 'X', t1), make_p(n2, 'O', t2) };
}