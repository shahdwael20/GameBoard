#include "SUS.h"
#include <algorithm>
#include <iostream>
#include <limits>

using namespace std;

SUS_Board::SUS_Board() : bgf::Board<char>(3, 3, '.'), move_order(3, vector<int>(3, 0)) {
    score_S = 0;
    score_U = 0;
    for (auto& row : board) {
        for (auto& cell : row) {
            cell = blank_symbol;
        }
    }
}

int SUS_Board::count_sus_patterns() const {
    int cnt = 0;
    auto is_sus = [&](int a, int b, int c, int d, int e, int f) {
        return board[a][b] == 'S' &&
               board[c][d] == 'U' &&
               board[e][f] == 'S';
    };

    for (int r = 0; r < 3; r++) {
        if (is_sus(r, 0, r, 1, r, 2)) cnt++;
    }

    for (int c = 0; c < 3; c++) {
        if (is_sus(0, c, 1, c, 2, c)) cnt++;
    }

    if (is_sus(0, 0, 1, 1, 2, 2)) cnt++;
    if (is_sus(0, 2, 1, 1, 2, 0)) cnt++;

    return cnt;
}

bool SUS_Board::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != blank_symbol) {
        return false;
    }

    int before = count_sus_patterns();

    board[x][y] = sym;
    n_moves++;
    move_order[x][y] = n_moves;
    lastx = x;
    lasty = y;

    int after = count_sus_patterns();
    int gain = after - before;
    int add_s = 0;
    int add_u = 0;

    if (gain > 0) {
        if (sym == 'S') {
            score_S += gain;
            add_s = gain;
        } else if (sym == 'U') {
            score_U += gain;
            add_u = gain;
        }
    }

    score_history.push_back({add_s, add_u});
    return true;
}

bool SUS_Board::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == blank_symbol || n_moves <= 0 || score_history.empty()) {
        return false;
    }

    pair<int, int> added = score_history.back();
    score_history.pop_back();
    score_S -= added.first;
    score_U -= added.second;

    board[x][y] = blank_symbol;
    move_order[x][y] = 0;
    n_moves--;
    return true;
}

bool SUS_Board::is_win(const bgf::Player<char>& player) const {
    if (n_moves != 9) return false;
    char sym = player.get_symbol();
    int player_score = (sym == 'S' ? score_S : score_U);
    int opponent_score = (sym == 'S' ? score_U : score_S);
    return (player_score > opponent_score);
}

bool SUS_Board::is_lose(const bgf::Player<char>& player) const {
    if (n_moves != 9) return false;
    char sym = player.get_symbol();
    int player_score = (sym == 'S' ? score_S : score_U);
    int opponent_score = (sym == 'S' ? score_U : score_S);
    return (player_score < opponent_score);
}

bool SUS_Board::is_draw(const bgf::Player<char>& player) const {
    (void)player;
    return (n_moves == 9 && score_S == score_U);
}

unique_ptr<bgf::Board<char>> SUS_Board::clone() const {
    return make_unique<SUS_Board>(*this);
}

vector<bgf::Move<char>> SUS_Board::get_valid_moves(char symbol) const {
    vector<bgf::Move<char>> moves;
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == blank_symbol) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

SUS_AI_Player::SUS_AI_Player(string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {}

char SUS_AI_Player::opponent_symbol() const {
    return (this->symbol == 'S') ? 'U' : 'S';
}

int SUS_AI_Player::minimax(bgf::Board<char>& sim_board, bool is_maximizing) const {
    const SUS_Board* sus_b = dynamic_cast<const SUS_Board*>(&sim_board);
    if (!sus_b) return 0;

    if (sus_b->get_n_moves() == 9) {
        int my_score = sus_b->get_score_for_symbol(this->symbol);
        int opp_score = sus_b->get_score_for_symbol(opponent_symbol());
        return my_score - opp_score;
    }

    char turn_sym = is_maximizing ? this->symbol : opponent_symbol();
    vector<bgf::Move<char>> moves = sim_board.get_valid_moves(turn_sym);

    if (is_maximizing) {
        int best = numeric_limits<int>::min();
        for (const auto& move : moves) {
            sim_board.update_board(move);
            best = max(best, minimax(sim_board, false));
            sim_board.undo_move(move);
        }
        return best;
    } else {
        int best = numeric_limits<int>::max();
        for (const auto& move : moves) {
            sim_board.update_board(move);
            best = min(best, minimax(sim_board, true));
            sim_board.undo_move(move);
        }
        return best;
    }
}

optional<bgf::Move<char>> SUS_AI_Player::choose_move() {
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
        int score = minimax(*sim_board, false);
        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}

SUS_UI::SUS_UI() : bgf::ConsoleUI<char>(3) {}

optional<bgf::Move<char>> SUS_UI::get_human_move(const bgf::Player<char>& player) {
    int x = -1, y = -1;
    cout << player.get_name() << " (" << player.get_symbol() << ") enter x y: ";
    if (!(cin >> x >> y)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return nullopt;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return bgf::Move<char>(x, y, player.get_symbol());
}

array<shared_ptr<bgf::Player<char>>, 2> SUS_UI::setup_players() {
    string n1 = prompt_player_name("Player S");
    bgf::PlayerType t1 = prompt_player_type("Player S");

    string n2 = prompt_player_name("Player U");
    bgf::PlayerType t2 = prompt_player_type("Player U");

    auto make_p = [](const string& name, char sym, bgf::PlayerType type) -> shared_ptr<bgf::Player<char>> {
        if (type == bgf::PlayerType::RANDOM) {
            return make_shared<bgf::RandomPlayer<char>>(name, sym);
        }
        if (type == bgf::PlayerType::AI) {
            return make_shared<SUS_AI_Player>(name, sym);
        }
        return make_shared<bgf::Player<char>>(name, sym, type);
    };

    return { make_p(n1, 'S', t1), make_p(n2, 'U', t2) };
}