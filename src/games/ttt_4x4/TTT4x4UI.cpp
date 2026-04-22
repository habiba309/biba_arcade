#include "games/ttt_4x4/TTT4x4UI.h"
#include "ai/MinimaxStrategy.h"
#include "ai/TTT4x4RandomStrategy.h"
#include "ai/TTT4x4MinimaxStrategy.h"
#include <limits>
#include <set>

TTT4x4UI::TTT4x4UI() : UI<char>("Welcome to Tic-Tac-Toe 4x4!", 3) {
    game_players[0] = nullptr;
    game_players[1] = nullptr;
    ai_strategies[0] = nullptr;
    ai_strategies[1] = nullptr;
}

TTT4x4UI::~TTT4x4UI() {
    for (int i = 0; i < 2; ++i) {
        if (ai_strategies[i]) delete ai_strategies[i];
    }
    delete[] ai_strategies;
}

Player<char>* TTT4x4UI::create_player(string& name, char symbol, PlayerType type) {
    cout << "Creating " << (type == PlayerType::HUMAN ? "human" :
        type == PlayerType::COMPUTER ? "computer" : "random")
        << " player: " << name << " (" << symbol << ")\n";

    return new Player<char>(name, symbol, type);
}

Player<char>** TTT4x4UI::setup_players() {
    string nameX = get_player_name("Player 1 (X)");
    PlayerType typeX = get_player_type_choice("Player 1", { "Human", "Computer", "Random" });
    game_players[0] = create_player(nameX, 'X', typeX);

    string nameO = get_player_name("Player 2 (O)");
    PlayerType typeO = get_player_type_choice("Player 2", { "Human", "Computer", "Random" });
    game_players[1] = create_player(nameO, 'O', typeO);

    if (typeX != PlayerType::HUMAN) {
        ai_strategies[0] = (typeX == PlayerType::RANDOM) ?
            static_cast<AIStrategy<char>*>(new TTT4x4RandomStrategy()) :
            static_cast<AIStrategy<char>*>(new TTT4x4MinimaxStrategy()); // We'll leave this Random for now

        cout << "Assigned AI strategy to Player 1: " << (typeX == PlayerType::RANDOM ? "Random Strategy" : "Minimax Strategy") << "\n";
    }

    if (typeO != PlayerType::HUMAN) {
        ai_strategies[1] = (typeO == PlayerType::RANDOM) ?
            static_cast<AIStrategy<char>*>(new TTT4x4RandomStrategy()) :
            static_cast<AIStrategy<char>*>(new TTT4x4MinimaxStrategy()); // We'll leave this Random for now

        cout << "Assigned AI strategy to Player 2: " << (typeO == PlayerType::RANDOM ? "Random Strategy" : "Minimax Strategy") << "\n";
    }

    return game_players;
}

Move<char>* TTT4x4UI::get_move(Player<char>* currentPlayer) {
    int player_index = (currentPlayer == game_players[0]) ? 0 : 1;
    Player<char>* opponentPlayer = game_players[1 - player_index];

    AIStrategy<char>* strategy = ai_strategies[player_index];

    if (strategy == nullptr) {
        // Human player
        int x, y;
        char d;
        string allowed_characters = "UDLR";

        Board<char>* board = currentPlayer->get_board_ptr();
        auto matrix = board -> get_board_matrix();
        int columns = board -> get_columns();
        int rows = board -> get_rows();
        set<pair<int,int>> tokens;

        for(int i = 0; i < rows; i++) {
            for(int j = 0; j < columns; j++) {
                if(matrix[i][j] == currentPlayer -> get_symbol()) {
                    tokens.insert({i, j});
                }
            }
        }

        while (true) {
            cout << "\n" << currentPlayer->get_name() << " (" << currentPlayer->get_symbol() 
                 << "), enter your move (direction, row, column): ";
            if (!(cin >> d >> x >> y) || x < 0 || x > 3 || y < 0 || y > 3 || 
              allowed_characters.find(d) == string::npos|| tokens.find({x, y}) == tokens.end()) {
                cout << "Invalid input. Please the position of your token (enter a letter (U, D, L, R) for direction)and two numbers between 0 and 3 for row and column): ";
                cin.clear();
                // This prevents infinite loop on invalid input
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                continue;
            }
            Move<char> testMove(x, y, tolower(d));
            if (board->update_board(&testMove))
                return new Move<char>(x, y, d);
            else
                cout << "Invalid move. That spot is already occupied or you tried to move outside the board. Please try again.\n";
        }
    }
    else {
        // AI player
        cout << "\n" << currentPlayer->get_name() << " (" << currentPlayer->get_symbol() << ") is thinking..." << endl;
        return strategy->getBestMove(currentPlayer->get_board_ptr(), currentPlayer, opponentPlayer);
    }
}

PlayerType TTT4x4UI::get_player_type_choice(string player_label, const vector<string>& options) {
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