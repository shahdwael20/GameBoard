#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>

class NumericalXOConsoleUI : public bgf::ConsoleUI<int> {

public:
    NumericalXOConsoleUI();

    std::array<std::shared_ptr<bgf::Player<int>>, 2> setup_players() override;



    std::optional<bgf::Move<int>> get_human_move(const bgf::Player<int>& player) override;



};

