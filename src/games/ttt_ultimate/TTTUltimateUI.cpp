#include "games/ttt_ultimate/TTTUltimateUI.h"
#include "ai/RandomStrategy.h"
#include "ai/MinimaxStrategy.h"
#include <limits>

TTTUltimateUI::TTTUltimateUI() : UI<char>("Welcome to Ultimate Tic-Tac-Toe!", 3) {
    game_players[0] = nullptr;
    game_players[1] = nullptr;
    ai_strategies[0] = nullptr;
    ai_strategies[1] = nullptr;
}

TTTUltimateUI::~TTTUltimateUI() {
    for (int i = 0; i < 2; ++i) {
        if (ai_strategies[i]) delete ai_strategies[i];
    }
    delete[] ai_strategies;
}

Player<char>* TTTUltimateUI::create_player(string& name, char symbol, PlayerType type) {
    cout << "Creating " << (type == PlayerType::HUMAN ? "human" :
        type == PlayerType::COMPUTER ? "computer" : "random")
        << " player: " << name << " (" << symbol << ")\n";

    return new Player<char>(name, symbol, type);
}

Player<char>** TTTUltimateUI::setup_players() {
    string nameX = get_player_name("Player 1 (X)");
    PlayerType typeX = get_player_type_choice("Player 1", { "Human", "Computer", "Random" });
    game_players[0] = create_player(nameX, 'X', typeX);

    string nameO = get_player_name("Player 2 (O)");
    PlayerType typeO = get_player_type_choice("Player 2", { "Human", "Computer", "Random" });
    game_players[1] = create_player(nameO, 'O', typeO);

    if (typeX != PlayerType::HUMAN) {
        ai_strategies[0] = (typeX == PlayerType::RANDOM) ?
            static_cast<AIStrategy<char>*>(new RandomStrategy<char>()) :
            static_cast<AIStrategy<char>*>(new RandomStrategy<char>()); // We'll leave this Random for now

        cout << "Assigned AI strategy to Player 1: " << (typeX == PlayerType::RANDOM ? "Random Strategy" : "Minimax Strategy") << "\n";
    }

    if (typeO != PlayerType::HUMAN) {
        ai_strategies[1] = (typeO == PlayerType::RANDOM) ?
            static_cast<AIStrategy<char>*>(new RandomStrategy<char>()) :
            static_cast<AIStrategy<char>*>(new RandomStrategy<char>()); // We'll leave this Random for now

        cout << "Assigned AI strategy to Player 2: " << (typeO == PlayerType::RANDOM ? "Random Strategy" : "Minimax Strategy") << "\n";
    }

    return game_players;
}

Move<char>* TTTUltimateUI::get_move(Player<char>* currentPlayer) {
    int player_index = (currentPlayer == game_players[0]) ? 0 : 1;
    Player<char>* opponentPlayer = game_players[1 - player_index];

    AIStrategy<char>* strategy = ai_strategies[player_index];

    if (strategy == nullptr) {
        // Human player
        int x, y;
        Board<char>* board = currentPlayer->get_board_ptr();

        while (true) {
            cout << "\n" << currentPlayer->get_name() << " (" << currentPlayer->get_symbol() << "), enter your move (row and column): ";
            if (!(cin >> x >> y) || x < 0 || x >= 9 || y < 0 || y >= 9) {
                cout << "Invalid input. Please enter two numbers between 0 and 8 for row and column: ";
                cin.clear();
                // This prevents infinite loop on invalid input
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                continue;
            }

            Move<char> testMove(x, y, 0);
            if (board->update_board(&testMove))
                return new Move<char>(x, y, currentPlayer->get_symbol());
            else
                cout << "Invalid move. That spot is already occupied. Please try again.\n";
        }
    }
    else {
        // AI player
        cout << "\n" << currentPlayer->get_name() << " (" << currentPlayer->get_symbol() << ") is thinking..." << endl;
        return strategy->getBestMove(currentPlayer->get_board_ptr(), currentPlayer, opponentPlayer);
    }
}

PlayerType TTTUltimateUI::get_player_type_choice(string player_label, const vector<string>& options) {
    cout << "Choose " << player_label << " type:\n";
    for (size_t i = 0; i < options.size(); ++i)
        cout << i + 1 << ". " << options[i] << "\n";
        
    int choice;
    while (!(cin >> choice) || choice < 1 || choice >(int)options.size()) {
        cout << "Invalid input. Please enter a number between 1 and " << options.size() << ": ";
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

void TTTUltimateUI::display_board_matrix(const vector<vector<char>>& matrix) const {
    if (matrix.empty() || matrix[0].empty()) return;

    int rows = matrix.size();
    int cols = matrix[0].size();

    cout << "\n  ";
    cout << "   0 1 2   3 4 5   6 7 8\n";
    cout << "   -------------------------\n";
    for(int i = 0; i < 9; ++i) {
        cout << " " << i << " | ";
        for(int j = 0; j < 9; ++j) {
            cout << matrix[i][j] << " ";
            if ((j + 1) % 3 == 0 && j != 8) cout << "| ";
        }
        cout << "|\n";
        if ((i + 1) % 3 == 0 && i < 8) cout << "   -------------------------\n";
    }
    cout << "   -------------------------\n";
}