/**
 * @file TTTWordMinimaxStrategy.cpp
 * @brief Implements the Negamax algorithm with alpha-beta pruning.
 * References: https://en.wikipedia.org/wiki/Negamax
 */

#include "ai/TTTWordMinimaxStrategy.h"
#include "ai/AIStrategyHelper.h"
#include <vector>

const int INF = 1e9;

Move<char>* TTTWordMinimaxStrategy::getBestMove(Board<char>* board, Player<char>* aiPlayer, Player<char>* opponentPlayer) {
    int rows = board->get_rows();
    int columns = board->get_columns();
    Move<char>* bestMove = nullptr;
    int maxVal = -INF;

    for(int i = 0; i < rows; ++i) {
        for(int j = 0; j < columns; ++j) {
            if(board->get_cell(i, j) != '.') continue;
            for(char c = 'A'; c <= 'Z'; ++c) {
                Move<char>* move = new Move<char>(i, j, c);
                board->update_board(move);
            
                int val = -negamax(board, 2, -INF, INF, opponentPlayer, aiPlayer);

                Move<char>* testMove = new Move<char>(move->get_x(), move->get_y(), char(1));
                board->update_board(testMove); 
                delete testMove;

                if(val > maxVal) {
                    maxVal = val;
                    if(bestMove) delete bestMove;
                    bestMove = new Move<char>(move->get_x(), move->get_y(), c);
                }
                delete move;
            }
        }
    }
    
    return bestMove;
}

int TTTWordMinimaxStrategy::negamax(Board<char>* board, int depth, int alpha, int beta, Player<char>* currentPlayer, Player<char>* opponentPlayer) {
    // Simple evaluation for now
    if(board->is_win(opponentPlayer)) return -1000 - depth;
    if(board->is_lose(opponentPlayer)) return 1000 + depth;

    // If we reached the maximum depth then we return 0 meaning we assume the current evaluation is equal
    // We will adjust this later for Evaluatable boards
    if(board->is_draw(currentPlayer) || depth == 0) return 0;

    int maxVal = -INF;
    int rows = board->get_rows();
    int columns = board->get_columns();
    bool hasMoves = false;

    for(int i = 0; i < rows; ++i) {
        for(int j = 0; j < columns; ++j) {
            if(board->get_cell(i, j) != '.') continue;
            for(char c = 'A'; c <= 'Z'; ++c) {
                hasMoves = true;
                Move<char>* move = new Move<char>(i, j, c);
                board->update_board(move);

                int val = -negamax(board, depth - 1, -beta, -alpha, opponentPlayer, currentPlayer);

                Move<char>* testMove = new Move<char>(move->get_x(), move->get_y(), char(1));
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