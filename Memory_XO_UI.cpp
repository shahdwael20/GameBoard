#include "Memory_XO_UI.h"
#include <iostream>
#include <limits>

Memory_XO_UI::Memory_XO_UI() : bgf::ConsoleUI<char>(3) {}

std::optional<bgf::Move<char>> Memory_XO_UI::get_human_move(const bgf::Player<char>& player) {
    int x = -1, y = -1;
    std::cout << player.get_name() << " (" << player.get_symbol() << ") enter x y: ";
    if (!(std::cin >> x >> y)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return bgf::Move<char>(x, y, player.get_symbol());
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> Memory_XO_UI::setup_players() {
    std::string n1 = prompt_player_name("Player X");
    bgf::PlayerType t1 = prompt_player_type("Player X");

    std::string n2 = prompt_player_name("Player O");
    bgf::PlayerType t2 = prompt_player_type("Player O");

    auto make_p = [](const std::string& name, char sym, bgf::PlayerType type) -> std::shared_ptr<bgf::Player<char>> {
        if (type == bgf::PlayerType::RANDOM) {
            return std::make_shared<bgf::RandomPlayer<char>>(name, sym);
        }
        return std::make_shared<bgf::Player<char>>(name, sym, bgf::PlayerType::HUMAN);
    };

    return { make_p(n1, 'X', t1), make_p(n2, 'O', t2) };
}