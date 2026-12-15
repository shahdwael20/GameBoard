#ifndef Four_in_a_row_h
#define Four_in_a_row_h

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <vector>

class Four_in_a_row_Board : public bgf::Board<char> {
private:
    char blank_symbol = '.';
    std::vector<std::pair<int, int>> move_history;

public:
    Four_in_a_row_Board();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override {
        (void)player;
        return false;
    }
    bool is_draw(const bgf::Player<char>& player) const override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class Four_in_a_row_AI_Player : public bgf::Player<char> {
private:
    static constexpr int MAX_DEPTH = 4;

    char opponent_symbol() const;
    int evaluate_line(char a, char b, char c, char d) const;
    int evaluate_board(const bgf::Board<char>& board) const;
    int minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const;

public:
    Four_in_a_row_AI_Player(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};

class Four_in_a_row_UI : public bgf::ConsoleUI<char> {
public:
    Four_in_a_row_UI();
    ~Four_in_a_row_UI() override = default;

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

#endif