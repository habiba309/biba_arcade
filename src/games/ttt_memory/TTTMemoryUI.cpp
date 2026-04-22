#include "games/ttt_memory/TTTMemoryUI.h"
#include "ai/RandomStrategy.h"
#include "ai/MinimaxStrategy.h"
#include <limits>

TTTMemoryUI::TTTMemoryUI() : UI<char>("Welcome to Memory Tic-Tac-Toe!", 3) {
    game_players[0] = nullptr;
    game_players[1] = nullptr;
    ai_strategies[0] = nullptr;
    ai_strategies[1] = nullptr;
}

TTTMemoryUI::~TTTMemoryUI() {
    for (int i = 0; i < 2; ++i) {
        if (ai_strategies[i]) delete ai_strategies[i];
    }
    delete[] ai_strategies;
}

Player<char>* TTTMemoryUI::create_player(string& name, char symbol, PlayerType type) {
    cout << "Creating " << (type == PlayerType::HUMAN ? "human" :
        type == PlayerType::COMPUTER ? "computer" : "random")
        << " player: " << name << " (" << symbol << ")\n";

    return new Player<char>(name, symbol, type);
}

Player<char>** TTTMemoryUI::setup_players() {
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

Move<char>* TTTMemoryUI::get_move(Player<char>* currentPlayer) {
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


PlayerType TTTMemoryUI::get_player_type_choice(string player_label, const vector<string>& options) {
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

void TTTMemoryUI::display_board_matrix(const vector<vector<char>>& board) const {
    int rows = board.size();
    int cols = board[0].size();

    // Print column numbers
    cout << "\n    0   1   2\n";

    // Top border
    cout << "  -------------\n";

    // Row 0
    cout << "0 | "
        << (board[0][0] == 'X' || board[0][0] == 'O' ? '*' : board[0][0]) << " | "
        << (board[0][1] == 'X' || board[0][1] == 'O' ? '*' : board[0][1]) << " | "
        << (board[0][2] == 'X' || board[0][2] == 'O' ? '*' : board[0][2]) << " |\n";
    cout << "  -------------\n";

    // Row 1
    cout << "1 | "
        << (board[1][0] == 'X' || board[1][0] == 'O' ? '*' : board[1][0]) << " | "
        << (board[1][1] == 'X' || board[1][1] == 'O' ? '*' : board[1][1]) << " | "
        << (board[1][2] == 'X' || board[1][2] == 'O' ? '*' : board[1][2]) << " |\n";
    cout << "  -------------\n";

    // Row 2
    cout << "2 | "
        << (board[2][0] == 'X' || board[2][0] == 'O' ? '*' : board[2][0]) << " | "
        << (board[2][1] == 'X' || board[2][1] == 'O' ? '*' : board[2][1]) << " | "
        << (board[2][2] == 'X' || board[2][2] == 'O' ? '*' : board[2][2]) << " |\n";
    cout << "  -------------\n";
}
