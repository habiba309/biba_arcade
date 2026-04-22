/**
 * @file TTTNumMinimaxStrategy.cpp
 * @brief Implements the Negamax algorithm with alpha-beta pruning.
 * References: https://en.wikipedia.org/wiki/Negamax
 */

#include "ai/TTTNumMinimaxStrategy.h"
#include "ai/AIStrategyHelper.h"
#include <vector>

const int INF = 1e9;

std::vector<int> TTTNumMinimaxStrategy::get_valid_numbers(Board<int>* board) {
    // Track used numbers from 1 to 9
    std::vector<bool> used(10, false); 
    int odds = 0, evens = 0;

    auto matrix = board->get_board_matrix();
    for (const auto& row : matrix) {
        for (int cell : row) {
            if (cell != 0) {
                used[cell] = true;
                if(cell % 2 == 0) evens++;
                else odds++;
            }
        }
    }

    std::vector <int> validNumbers;
    // If odds == evens, it's Player 1's turn (odd numbers)
    // If odds > evens, it's Player 2's turn (even numbers)
    bool isOddTurn = (odds == evens);   

    for(int i = 1; i <= 9; ++i) {
        if(!used[i]) {
            if(isOddTurn && (i % 2 == 1)) {
                validNumbers.push_back(i);
            }
            else if(!isOddTurn && (i % 2 == 0)) {
                validNumbers.push_back(i);
            }
        }
    }

    return validNumbers;
}

Move<int>* TTTNumMinimaxStrategy::getBestMove(Board<int>* board, Player<int>* aiPlayer, Player<int>* opponentPlayer) {
    int rows = board->get_rows();
    int columns = board->get_columns();
    Move<int>* bestMove = nullptr;
    int maxVal = -INF;

    std::vector<int> validNumbers = get_valid_numbers(board);

    for(int i = 0; i < rows; ++i) {
        for(int j = 0; j < columns; ++j) {
            if(board->get_cell(i, j) != 0) continue;
            for(int num : validNumbers) {
                Move<int>* move = new Move<int>(i, j, num);
                board->update_board(move);
            
                int val = -negamax(board, 2, -INF, INF, opponentPlayer, aiPlayer);

                Move<int>* testMove = new Move<int>(move->get_x(), move->get_y(), 10);
                board->update_board(testMove); 
                delete testMove;

                if(val > maxVal) {
                    maxVal = val;
                    if(bestMove) delete bestMove;
                    bestMove = new Move<int>(move->get_x(), move->get_y(), num);
                }
                delete move;
            }
        }
    }
    
    return bestMove;
}

int TTTNumMinimaxStrategy::negamax(Board<int>* board, int depth, int alpha, int beta, Player<int>* currentPlayer, Player<int>* opponentPlayer) {
    // Simple evaluation for now
    if(board->is_win(opponentPlayer)) return -1000 - depth;
    if(board->is_lose(opponentPlayer)) return 1000 + depth;

    // If we reached the maximum depth then we return 0 meaning we assume the current evaluation is equal
    // We will adjust this later for Evaluatable boards
    if(board->is_draw(currentPlayer) || depth == 0) return 0;

    int maxVal = -INF;
    int rows = board->get_rows();
    int columns = board->get_columns();

    std::vector<int> validNumbers = get_valid_numbers(board);
    
    bool hasMoves = !validNumbers.empty();

    for(int i = 0; i < rows; ++i) {
        for(int j = 0; j < columns; ++j) {
            if(board->get_cell(i, j) != 0) continue;
            for(int num : validNumbers) {
                Move<int>* move = new Move<int>(i, j, num);
                board->update_board(move);

                int val = -negamax(board, depth - 1, -beta, -alpha, opponentPlayer, currentPlayer);

                Move<int>* testMove = new Move<int>(move->get_x(), move->get_y(), 10);
                board->update_board(testMove); 
                delete testMove;
                delete move;

                maxVal = std::max(maxVal, val);
                alpha = std::max(alpha, val);

                if(alpha >= beta) break;
            }
        }
    }
    return (hasMoves ? maxVal : 0);
}