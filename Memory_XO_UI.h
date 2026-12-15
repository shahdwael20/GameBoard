#ifndef MEMORY_XO_UI_H
#define MEMORY_XO_UI_H

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>

class Memory_XO_UI : public bgf::ConsoleUI<char> {
public:
    Memory_XO_UI();
    ~Memory_XO_UI() override = default;

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

#endif