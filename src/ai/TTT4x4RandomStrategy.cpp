/**
 * @file TTTNumRandomStrategy.cpp
 * @brief Implements the simple "Random Move" AI strategy for TTT 4x4.
 */

#include "ai/TTT4x4RandomStrategy.h"
#include <vector>
#include <array>
#include <algorithm>
#include <string>

Move<char>* TTT4x4RandomStrategy::getBestMove(Board<char>* board, Player<char>* aiPlayer, Player<char>* opponentPlayer) {
    std::vector<std::array<int, 3>> valid_moves;
    int rows = board->get_rows();
    int columns = board->get_columns();
    std::vector<std::vector<char>> matrix = board->get_board_matrix();

    // UDLR
    int dx[] = {-1, 1, 0, 0};
    int dy[] = {0, 0, -1, 1};

    // A move is valid if the current cell matches the player's symbol
    // and an adjacent cell is empty(blank)
    for (int x = 0; x < rows; ++x) {
        for (int y = 0; y < columns; ++y) {
            // Find all of this Player's tokens
            if(matrix[x][y] == aiPlayer -> get_symbol()) {
                // check all directions for an empty cell
                for(int t = 0; t < 4; t++) {
                    int nx = x + dx[t];
                    int ny = y + dy[t];
                    if(nx < 0 || nx > 3 || ny < 0 || ny > 3) continue;
                    if(matrix[nx][ny] == '.') {
                        valid_moves.push_back({x, y, t});
                    }
                }
            }
            
        }
    }
    
    if (valid_moves.empty())
        return nullptr;

   
    // Pick a random valid move
    int randomIndex = rand() % (int)valid_moves.size();
    std::array<int, 3> chosenPos = valid_moves[randomIndex];

    string letters = "UDLR";

    return new Move<char>(chosenPos[0], chosenPos[1], letters[chosenPos[2]]);
}