#pragma once
#ifndef INFINITY_XO_CLASSES_H
#define INFINITY_XO_CLASSES_H

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <queue>
#include <string>
#include <utility>
#include <vector>
using namespace std;

class Infinity_Board : public bgf::Board<char> {
private:
    char blank_symbol = '.';
    queue<pair<int, int>> x_moves;
    queue<pair<int, int>> o_moves;

public:
    Infinity_Board();

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override { return false; }
    bool is_draw(const bgf::Player<char>& player) const override;
    bool game_is_over(const bgf::Player<char>& player) const override;


    vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class Infinity_UI : public bgf::ConsoleUI<char> {
public:
    Infinity_UI();
    ~Infinity_UI() override = default;

    array<shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

#endif

