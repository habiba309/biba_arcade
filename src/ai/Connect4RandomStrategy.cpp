/**
 * @file Connect4RandomStrategy.cpp
 * @brief Implements the simple "Random Move" AI strategy for Connect 4.
 */

#include "ai/Connect4RandomStrategy.h"
#include <vector>

Move<char>* Connect4RandomStrategy::getBestMove(Board<char>* board, Player<char>* aiPlayer, Player<char>* opponentPlayer) {
    std::vector <int> valid_columns;
    int rows = board->get_rows();
    int columns = board->get_columns();

    for(int c = 0; c < columns; ++c) {
        // Check if the top cell in the column is empty (indicating the column is not full)
        if (board->get_cell(0, c) == '.') 
            valid_columns.push_back(c);
    }

    if(valid_columns.empty()) {
        return nullptr; // No valid moves available
    }

    int randColumn = valid_columns[rand() % (int)valid_columns.size()];

    int validRow = -1;
    for(int r = rows - 1; r >= 0; --r) {
        if(board->get_cell(r, randColumn) == '.') {
            validRow = r;
            break;
        }
    }

    return new Move<char>(validRow, randColumn, aiPlayer->get_symbol());
}