#include "games/ttt_num/TTTNumUI.h"
#include "ai/TTTNumRandomStrategy.h"
#include "ai/TTTNumMinimaxStrategy.h"
#include <limits>
#include <algorithm>

TTTNumUI::TTTNumUI() : UI<int>("Welcome to Tic-Tac-Toe Numerical!", 3) {
    game_players[0] = nullptr;
    game_players[1] = nullptr;
    ai_strategies[0] = nullptr;
    ai_strategies[1] = nullptr;
}

TTTNumUI::~TTTNumUI() {
    for (int i = 0; i < 2; ++i) {
        if (ai_strategies[i]) delete ai_strategies[i];
    }
    delete[] ai_strategies;
}

Player<int>* TTTNumUI::create_player(string& name, int symbol, PlayerType type) {
    cout << "Creating " << (type == PlayerType::HUMAN ? "human" :
        type == PlayerType::COMPUTER ? "computer" : "random")
        << " player: " << name << " (" << symbol << ")\n";

    return new Player<int>(name, symbol, type);
}

Player<int>** TTTNumUI::setup_players() {
    string name1 = get_player_name("Player 1 (odd)");
    PlayerType type1 = get_player_type_choice("Player 1", { "Human", "Computer", "Random" });
    game_players[0] = create_player(name1, 1, type1);

    string name2 = get_player_name("Player 2 (even)");
    PlayerType type2 = get_player_type_choice("Player 2", { "Human", "Computer", "Random" });
    game_players[1] = create_player(name2, 0, type2);

    if (type1 != PlayerType::HUMAN) {
        ai_strategies[0] = (type1 == PlayerType::RANDOM) ?
            static_cast<AIStrategy<int>*>(new TTTNumRandomStrategy()) :
            static_cast<AIStrategy<int>*>(new TTTNumMinimaxStrategy());

        cout << "Assigned AI strategy to Player 1: " << (type1 == PlayerType::RANDOM ? "Random Strategy" : "Minimax Strategy") << "\n";
    }

    if (type2 != PlayerType::HUMAN) {
        ai_strategies[1] = (type2 == PlayerType::RANDOM) ?
            static_cast<AIStrategy<int>*>(new TTTNumRandomStrategy()) :
            static_cast<AIStrategy<int>*>(new TTTNumMinimaxStrategy());

        cout << "Assigned AI strategy to Player 2: " << (type2 == PlayerType::RANDOM ? "Random Strategy" : "Minimax Strategy") << "\n";
    }

    return game_players;
}

Move<int>* TTTNumUI::get_move(Player<int>* currentPlayer) {
    int player_index = (currentPlayer->get_name() == game_players[0]->get_name()) ? 0 : 1;
    Player<int>* opponentPlayer = game_players[1 - player_index];
    AIStrategy<int>* strategy = ai_strategies[player_index];
    vector<int>& allowed = (player_index == 0 ? p1_numbers : p2_numbers);

    if (strategy == nullptr) {
        // Human player
        int x, y, num;        
        Board<int>* board = currentPlayer->get_board_ptr();

        while (true) {
            cout << "\nAllowed numbers for you: ";
            for (int n : allowed) cout << n << " ";
            cout << "\n";
            cout << "\n" << currentPlayer->get_name() << ", enter your move (row and column) and the number: ";
            if (!(cin >> x >> y >> num) || x < 0 || x >= 3 || y < 0 || y >= 3 || num < 1 || num > 9) {
                cout << "Invalid input. Please enter two numbers between 0 and 2 for row and column and a number between 1 and 9: ";
                cin.clear();
                // This prevents infinite loop on invalid input
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                continue;
            }
            if (find(allowed.begin(), allowed.end(), num) == allowed.end()) {
                cout << "Invalid number! Allowed numbers are: ";
                for (int n : allowed) cout << n << " ";
                cout << "\n";
                continue;
            }

            Move<int> testMove(x, y, 0);
            if (board->update_board(&testMove)) {
                allowed.erase(remove(allowed.begin(), allowed.end(), num), allowed.end());
                return new Move<int>(x, y, num);
            }
            else {
                cout << "Invalid move. That spot is already occupied. Please try again.\n";
            }
        }
    }
    else {
        // AI player
        cout << "\n" << currentPlayer->get_name() << " (" << currentPlayer->get_symbol() << ") is thinking..." << endl;
        return strategy->getBestMove(currentPlayer->get_board_ptr(), currentPlayer, opponentPlayer);
    }
}

PlayerType TTTNumUI::get_player_type_choice(string player_label, const vector<string>& options) {
    cout << "Choose " << player_label << " type:\n";
    for (int i = 0; i < (int)options.size(); ++i)
        cout << i + 1 << ". " << options[i] << "\n";

    int choice;
    while (!(cin >> choice) || choice < 1 || choice >(int)options.size()) {
        cout << "Invalid input. Please enter a number between 1 and" << options.size() << ": ";
        cin.clear();
        // This prevents infinite loop on invalid input
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    if (choice == 2) {
        return PlayerType::COMPUTER;
    }
    else if (choice == 3) {
        return PlayerType::RANDOM;
    }
    else {
        return PlayerType::HUMAN;
    }
}