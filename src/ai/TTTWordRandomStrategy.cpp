/**
 * @file TTTWordRandomStrategy.cpp
 * @brief Implements the simple "Random Move" AI strategy for TTT Word.
 */

#include "ai/TTTWordRandomStrategy.h"
#include <vector>

Move<char>* TTTWordRandomStrategy::getBestMove(Board<char>* board, Player<char>* aiPlayer, Player<char>* opponentPlayer) {
    std::vector<pair <int, int>> valid_moves;
    int rows = board->get_rows();
    int columns = board->get_columns();

    // 0 is a "check-only" symbol. update_move() should confirm this by doing `if(mark == 0)`.
    char emptySymbol = 0;

    for(int x = 0; x < rows; ++x) {
        for(int y = 0; y < columns; ++y) {
            // First we create a "check-only" move
            Move<char>* checkMove = new Move<char>(x, y, emptySymbol);

            // This will check the move and return true without any side effects.
            if(board->update_board(checkMove)) {
                valid_moves.push_back({x, y});
            }

            delete checkMove;
        }
    }

    if(valid_moves.empty()) 
        return nullptr;

    // Pick a random valid cell
    int randomIndex = rand() % (int)valid_moves.size();
    std::pair <int, int> chosenPos = valid_moves[randomIndex];

    // Pick a random letter from A to Z
    char randomLetter = 'A' + (rand() % 26);

    return new Move<char>(chosenPos.first, chosenPos.second, randomLetter);
}