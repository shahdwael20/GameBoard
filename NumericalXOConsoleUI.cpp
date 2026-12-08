#include "NumericalXOConsoleUI.h"
#include "NumericalXOConsoleUI.h"
#include <iostream>
#include <limits>

using namespace std;
using namespace bgf;

NumericalXOConsoleUI::NumericalXOConsoleUI() : ConsoleUI<int>(3)
{
}


array<shared_ptr<Player<int>>, 2> NumericalXOConsoleUI::setup_players() {
    array<shared_ptr<Player<int>>, 2> players;
    string labels[2] = { "Player 1 (Odd)", "Player 2 (Even)" };

    for (int i = 0; i < 2; ++i) {
        int parity = i + 1; // 1 = Odd, 2 = Even
        string name = prompt_player_name(labels[i]);

        cout << "Choose " << labels[i] << " type (1. Human, 2. Random Computer): ";
        int choice;
        while (!(cin >> choice) || (choice != 1 && choice != 2)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid choice. Enter 1 or 2: ";
        }

        if (choice == 2)
            players[i] = make_shared<RandomPlayer<int>>(name, parity);
        else
            players[i] = make_shared<Player<int>>(name, parity, PlayerType::HUMAN);
    }

    return players;
}




optional<Move<int>> NumericalXOConsoleUI::get_human_move(const Player<int>& player) {
    int x, y, num;
    bool is_odd = (player.get_symbol() == 1);

    cout << "\n" << player.get_name()
        << (is_odd ? " (Odd: 1,3,5,7,9)" : " (Even: 2,4,6,8)")
        << ", enter x (0-2), y (0-2), and number: ";

    while (!(cin >> x >> y >> num) ||
        x < 0 || x > 2 || y < 0 || y > 2 ||
        num < 1 || num > 9 ||
        (is_odd && num % 2 == 0) || (!is_odd && num % 2 != 0)) {

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Enter valid x (0-2), y (0-2), and your number: ";
    }

    return Move<int>(x, y, num);
}