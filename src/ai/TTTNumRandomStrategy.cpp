/**
 * @file TTTNumRandomStrategy.cpp
 * @brief Implements the simple "Random Move" AI strategy for TTT numerical.
 */

#include "ai/TTTNumRandomStrategy.h"
#include <vector>

Move<int>* TTTNumRandomStrategy::getBestMove(Board<int>* board, Player<int>* aiPlayer, Player<int>* opponentPlayer) {
    std::vector<pair <int, int>> valid_moves;
    int rows = board->get_rows();
    int columns = board->get_columns();
    vector<vector<int>> matrix = board->get_board_matrix();

    vector<bool> allowed(10, true); // Index 0-9, true means the number is allowed
    
    for (int x = 0; x < rows; ++x) {
        for (int y = 0; y < columns; ++y) {
            // Find all empty cells
            if(matrix[x][y] == 0) {
                valid_moves.push_back({x, y});
            }
            else {
                // This number is already used
                allowed[matrix[x][y]] = false;
            }
        }
    }
    
    if (valid_moves.empty())
        return nullptr;

    // Odd player can use odd numbers he didn't use yet
    vector<int> allowed_odd;
    for(int i = 1; i <= 9; i += 2) {
        if(allowed[i]) allowed_odd.push_back(i);
    }

    // Even player can use even numbers he didn't use yet
    vector<int> allowed_even;
    for(int i = 2; i <= 8; i += 2) {
        if(allowed[i]) allowed_even.push_back(i);
    }

    // Pick a random valid cell
    int randomIndex = rand() % (int)valid_moves.size();
    std::pair <int, int> chosenPos = valid_moves[randomIndex];

    // Pick a random number from the allowed numbers
    int randomNumber = 0;
    if(aiPlayer->get_symbol() == 0) {
        // If this player doesn't have any allowed moves return nullptr
        if(allowed_even.empty()) 
            return nullptr;

        // Choose a random number out of the allowed moves
        int idx = rand() % (int)allowed_even.size();
        randomNumber = allowed_even[idx];
    }
    else {
        // If this player doesn't have any allowed moves return nullptr
        if(allowed_odd.empty()) 
            return nullptr;

        // Choose a random number out of the allowed moves
        int idx = rand() % (int)allowed_odd.size();
        randomNumber = allowed_odd[idx];
    }

    return new Move<int>(chosenPos.first, chosenPos.second, randomNumber);
}