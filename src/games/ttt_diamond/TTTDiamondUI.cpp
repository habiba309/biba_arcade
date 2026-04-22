#include "games/ttt_diamond/TTTDiamondUI.h"
#include "ai/RandomStrategy.h"
#include "ai/TTTDiamondMinimaxStrategy.h"
#include <limits>

TTTDiamondUI::TTTDiamondUI() : UI<char>("Welcome to Tic-Tac-Toe Diamond!", 3) {
    game_players[0] = nullptr;
    game_players[1] = nullptr;
    ai_strategies[0] = nullptr;
    ai_strategies[1] = nullptr;
}

TTTDiamondUI::~TTTDiamondUI() {
    for (int i = 0; i < 2; ++i) {
        if (ai_strategies[i]) delete ai_strategies[i];
    }
    delete[] ai_strategies;
}

Player<char>* TTTDiamondUI::create_player(string& name, char symbol, PlayerType type) {
    cout << "Creating " << (type == PlayerType::HUMAN ? "human" :
        type == PlayerType::COMPUTER ? "computer" : "random")
        << " player: " << name << " (" << symbol << ")\n";

    return new Player<char>(name, symbol, type);
}

Player<char>** TTTDiamondUI::setup_players() {
    string nameX = get_player_name("Player 1 (X)");
    PlayerType typeX = get_player_type_choice("Player 1", { "Human", "Computer", "Random" });
    game_players[0] = create_player(nameX, 'X', typeX);

    string nameO = get_player_name("Player 2 (O)");
    PlayerType typeO = get_player_type_choice("Player 2", { "Human", "Computer", "Random" });
    game_players[1] = create_player(nameO, 'O', typeO);

    if (typeX != PlayerType::HUMAN) {
        ai_strategies[0] = (typeX == PlayerType::RANDOM) ?
            static_cast<AIStrategy<char>*>(new RandomStrategy<char>()) :
            static_cast<AIStrategy<char>*>(new TTTDiamondMinimaxStrategy());

        cout << "Assigned AI strategy to Player 1: " << (typeX == PlayerType::RANDOM ? "Random Strategy" : "Minimax Strategy") << "\n";
    }

    if (typeO != PlayerType::HUMAN) {
        ai_strategies[1] = (typeO == PlayerType::RANDOM) ?
            static_cast<AIStrategy<char>*>(new RandomStrategy<char>()) :
            static_cast<AIStrategy<char>*>(new TTTDiamondMinimaxStrategy());

        cout << "Assigned AI strategy to Player 2: " << (typeO == PlayerType::RANDOM ? "Random Strategy" : "Minimax Strategy") << "\n";
    }

    return game_players;
}

Move<char>* TTTDiamondUI::get_move(Player<char>* currentPlayer) {
    int player_index = (currentPlayer == game_players[0]) ? 0 : 1;
    Player<char>* opponentPlayer = game_players[1 - player_index];

    AIStrategy<char>* strategy = ai_strategies[player_index];

    if (strategy == nullptr) {
        // Human player
        int x, y;
        Board<char>* board = currentPlayer->get_board_ptr();
        while (true) {
            cout << "\n" << currentPlayer->get_name() << " (" << currentPlayer->get_symbol() << "), enter your move (row and column): ";
            if (!(cin >> x >> y) || x < 0 || x >= 7 || y < 0 || y >= 7) {
                cout << "Invalid input. Please enter two numbers between 0 and 6 for row and column: ";
                cin.clear();
                // This prevents infinite loop on invalid input
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                continue;
            }

            Move<char> testMove(x, y, 0);
            if (board->update_board(&testMove))
                return new Move<char>(x, y, currentPlayer->get_symbol());
            else
                cout << "Invalid move. That spot is already occupied or not part of the diamond. Please try again.\n";
        }
    }
    else {
        // AI player
        cout << "\n" << currentPlayer->get_name() << " (" << currentPlayer->get_symbol() << ") is thinking..." << endl;
        return strategy->getBestMove(currentPlayer->get_board_ptr(), currentPlayer, opponentPlayer);
    }
}

PlayerType TTTDiamondUI::get_player_type_choice(string player_label, const vector<string>& options) {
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

void TTTDiamondUI::display_board_matrix(const vector<vector<char>>& matrix) const {
    cout << "\n       0   1   2   3   4   5   6\n";
    cout << "                 -----\n";
    cout << " 0               | " << matrix[0][3] << " |\n";
    cout << "             -------------\n";
    cout << " 1           | " << matrix[1][2] << " | " << matrix[1][3] << " | " << matrix[1][4] << " |\n";
    cout << "         ---------------------\n";
    cout << " 2       | " << matrix[2][1] << " | " << matrix[2][2] << " | " << matrix[2][3] 
                         << " | " << matrix[2][4] << " | " << matrix[2][5] << " |\n";
    cout << "     -----------------------------\n";
    cout << " 3   | " << matrix[3][0] << " | " << matrix[3][1] << " | " << matrix[3][2] << " | " 
                      << matrix[3][3] << " | " << matrix[3][4] << " | " << matrix[3][5] << " | " << matrix[3][6] << " |\n";
    cout << "     -----------------------------\n";
    cout << " 4       | " << matrix[4][1] << " | " << matrix[4][2] << " | " << matrix[4][3] 
                         << " | " << matrix[4][4] << " | " << matrix[4][5] << " |\n";
    cout << "         ---------------------\n";
    cout << " 5           | " << matrix[5][2] << " | " << matrix[5][3] << " | " << matrix[5][4] << " |\n";
    cout << "             -------------\n";
    cout << " 6               | " << matrix[6][3] << " |\n";
    cout << "                 -----\n\n";
}