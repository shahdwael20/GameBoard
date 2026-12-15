#ifndef SUS_H
#define SUS_H

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <vector>

class SUS_Board : public bgf::Board<char> {
private:
    char blank_symbol = '.';
    int score_S = 0;
    int score_U = 0;
    std::vector<std::vector<int>> move_order;
    std::vector<std::pair<int, int>> score_history;
    int lastx = -1;
    int lasty = -1;

    int count_sus_patterns() const;

public:
    SUS_Board();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    int get_score_for_symbol(char sym) const {
        if (sym == 'S') return score_S;
        if (sym == 'U') return score_U;
        return 0;
    }
};

class SUS_AI_Player : public bgf::Player<char> {
private:
    char opponent_symbol() const;
    int minimax(bgf::Board<char>& sim_board, bool is_maximizing) const;

public:
    SUS_AI_Player(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};

class SUS_UI : public bgf::ConsoleUI<char> {
public:
    SUS_UI();
    ~SUS_UI() override = default;

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

#endif