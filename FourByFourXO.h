#ifndef FOURBYFOURXO_H
#define FOURBYFOURXO_H

#include "BoardGame_Framework.h"
#include <array>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <memory>
#include <optional>
#include <string>
#include <vector>

class FourByFour_Board : public bgf::Board<char> {
private:
    static constexpr char BLANK = '.';
    static constexpr int MAX_MOVES = 100;

    bool has_three(char s) const;

public:
    FourByFour_Board();

    bool update_board(const bgf::Move<char>& move) override;

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    bool is_win(const bgf::Player<char>& player) const override;

    bool is_draw(const bgf::Player<char>& player) const override;
};

class FourByFour_UI : public bgf::ConsoleUI<char> {
public:
    FourByFour_UI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;

    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

#endif
