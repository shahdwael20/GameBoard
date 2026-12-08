#ifndef NUMERICAL_H
#define NUMERICAL_H

#include "BoardGame_Framework.h"
#include <set>
#include <vector>

class Numericalboard : public bgf::Board<int> {
private:
    int blank_symbol = 0;
    std::set<int> used_numbers;

public:
    Numericalboard();

    bool update_board(const bgf::Move<int>& move) override;
    bool is_win(const bgf::Player<int>& player) const override;
    bool is_draw(const bgf::Player<int>& player) const override;
    std::vector<bgf::Move<int>> get_valid_moves(int symbol) const override;
};

#endif
