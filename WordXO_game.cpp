#include "WordXO_game.h"
#include <cctype>
#include <fstream>
#include <iostream>
#include <limits>
using namespace std;
using namespace bgf;



WordBoard::WordBoard() : Board<char>(3, 3, BLANK) {
    ifstream file("dic.txt");
    if (!file.is_open()) {
        cout << "Warning: Could not open dic.txt!\n";
        return;
    }

    string word;
    while (file >> word) {
        dictionary.insert(word);
    }
}

bool WordBoard::check_three(char a, char b, char c) const {
    string forward = { a, b, c };
    string backward = { c, b, a };
    return dictionary.count(forward) > 0 || dictionary.count(backward) > 0;
}

bool WordBoard::update_board(const Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char letter = toupper(move.get_symbol());

    if (!in_bounds(x, y) || board[x][y] != BLANK || !isalpha(letter)) {
        return false;
    }

    board[x][y] = letter;
    n_moves++;
    return true;
}

bool WordBoard::is_win(const Player<char>& player) const {
    
    for (int i = 0; i < 3; i++) {
        if (check_three(board[i][0], board[i][1], board[i][2]) ||
            check_three(board[0][i], board[1][i], board[2][i])) {
            return true;
        }
    }

 
    if (check_three(board[0][0], board[1][1], board[2][2]) ||
        check_three(board[0][2], board[1][1], board[2][0])) {
        return true;
    }

    return false;
}

bool WordBoard::is_draw(const Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}

vector<Move<char>> WordBoard::get_valid_moves(char symbol) const {
    vector<Move<char>> moves;
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            if (board[r][c] == BLANK) {
                for (char ch = 'A'; ch <= 'Z'; ch++) {
                    moves.push_back(Move<char>(r, c, ch));
                }
            }
        }
    }
    return moves;
}

// ========================================================================
// ========================================================================
// ========================================================================
// ========================================================================
// ========================================================================

WordConsoleUI::WordConsoleUI() : ConsoleUI<char>(3) {}

array<shared_ptr<Player<char>>, 2> WordConsoleUI::setup_players() {
    array<shared_ptr<Player<char>>, 2> players;
    string labels[2] = { "Player 1", "Player 2" };
    char symbols[2] = { '1', '2' };

    for (int i = 0; i < 2; i++) {
        string name = prompt_player_name(labels[i]);
        PlayerType type = prompt_player_type(labels[i]);

        if (type == PlayerType::RANDOM) {
            players[i] = make_shared<RandomPlayer<char>>(name, symbols[i]);
        }
        else {
            players[i] = make_shared<Player<char>>(name, symbols[i], PlayerType::HUMAN);
        }
    }
    return players;
}

optional<Move<char>> WordConsoleUI::get_human_move(const Player<char>& player) {
    int x, y;
    char letter;
    cout << "\n" << player.get_name()
        << ", enter row (0-2), col (0-2), and a letter (A-Z): ";

    while (!(cin >> x >> y >> letter) || x < 0 || x > 2 || y < 0 || y > 2 || !isalpha(letter)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Enter row (0-2), col (0-2), and a letter (A-Z): ";
    }

    letter = toupper(letter);
    return Move<char>(x, y, letter);
}