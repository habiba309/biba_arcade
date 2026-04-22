#include "games/sus/SUSUI.h"
#include "ai/RandomStrategy.h"
#include "ai/MinimaxStrategy.h"
#include <limits>

SUSUI::SUSUI() : UI<char>("Welcome to SUS!", 3) {
    game_players[0] = nullptr;
    game_players[1] = nullptr;
    ai_strategies[0] = nullptr;
    ai_strategies[1] = nullptr;
}

SUSUI::~SUSUI() {
    for (int i = 0; i < 2; ++i) {
        if (ai_strategies[i]) delete ai_strategies[i];
    }
    delete[] ai_strategies;
}

Player<char>* SUSUI::create_player(string& name, char symbol, PlayerType type) {
    cout << "Creating " << (type == PlayerType::HUMAN ? "human" :
        type == PlayerType::COMPUTER ? "computer" : "random")
        << " player: " << name << " (" << symbol << ")\n";

    return new Player<char>(name, symbol, type);
}

Player<char>** SUSUI::setup_players() {
    string nameS = get_player_name("Player 1 (S)");
    PlayerType typeS = get_player_type_choice("Player 1", { "Human", "Computer", "Random" });
    game_players[0] = create_player(nameS, 'S', typeS);

    string nameU = get_player_name("Player 2 (U)");
    PlayerType typeU = get_player_type_choice("Player 2", { "Human", "Computer", "Random" });
    game_players[1] = create_player(nameU, 'U', typeU);

    if (typeS != PlayerType::HUMAN) {
        ai_strategies[0] = (typeS == PlayerType::RANDOM) ?
            static_cast<AIStrategy<char>*>(new RandomStrategy<char>()) :
            static_cast<AIStrategy<char>*>(new MinimaxStrategy<char>());

        cout << "Assigned AI strategy to Player 1: " << (typeS == PlayerType::RANDOM ? "Random Strategy" : "Minimax Strategy") << "\n";
    }

    if (typeU != PlayerType::HUMAN) {
        ai_strategies[1] = (typeU == PlayerType::RANDOM) ?
            static_cast<AIStrategy<char>*>(new RandomStrategy<char>()) :
            static_cast<AIStrategy<char>*>(new MinimaxStrategy<char>());

        cout << "Assigned AI strategy to Player 2: " << (typeU == PlayerType::RANDOM ? "Random Strategy" : "Minimax Strategy") << "\n";
    }

    return game_players;
}

Move<char>* SUSUI::get_move(Player<char>* currentPlayer) {
    int player_index = (currentPlayer == game_players[0]) ? 0 : 1;
    Player<char>* opponentPlayer = game_players[1 - player_index];

    AIStrategy<char>* strategy = ai_strategies[player_index];

    if (strategy == nullptr) {
        // Human player
        int x, y;
        Board<char>* board = currentPlayer->get_board_ptr();
        while (true) {
            cout << "\n" << currentPlayer->get_name() << " (" << currentPlayer->get_symbol() << "), enter your move (row and column): ";
            if (!(cin >> x >> y) || x < 0 || x >= 3 || y < 0 || y >= 3) {
                cout << "Invalid input. Please enter two numbers between 0 and 2 for row and column: ";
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

PlayerType SUSUI::get_player_type_choice(string player_label, const vector<string>& options) {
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