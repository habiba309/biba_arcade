/**
 * @file TTTDiamondMinimaxStrategy.cpp
 * @brief Implements the Negamax algorithm with alpha-beta pruning.
 * References: https://en.wikipedia.org/wiki/Negamax
 */

#include "ai/TTTDiamondMinimaxStrategy.h"
#include "ai/AIStrategyHelper.h"
#include <vector>

const int INF = 1e9;

Move<char>* TTTDiamondMinimaxStrategy::getBestMove(Board<char>* board, Player<char>* aiPlayer, Player<char>* opponentPlayer) {
    std::vector<Move<char>*> validMoves = generate_all_valid_moves(board, aiPlayer);

    Move<char>* bestMove = nullptr;
    int maxVal = -INF;

    for(Move<char>* move : validMoves) {
        board->update_board(move);
        
        int val = -negamax(board, 2, -INF, INF, opponentPlayer, aiPlayer);

        Move<char>* testMove = new Move<char>(move->get_x(), move->get_y(), char(1));
        board->update_board(testMove); 
        delete testMove;

        if(val > maxVal) {
            maxVal = val;
            if(bestMove) delete bestMove;
            bestMove = new Move<char>(move->get_x(), move->get_y(), aiPlayer->get_symbol());
        }
        delete move;
    }
    
    return bestMove;
}

int TTTDiamondMinimaxStrategy::negamax(Board<char>* board, int depth, int alpha, int beta, Player<char>* currentPlayer, Player<char>* opponentPlayer) {
    // Simple evaluation for now
    if(board->is_win(opponentPlayer)) return -1000 - depth;
    if(board->is_lose(opponentPlayer)) return 1000 + depth;

    // If we reached the maximum depth then we return 0 meaning we assume the current evaluation is equal
    // We will adjust this later for Evaluatable boards
    if(board->is_draw(currentPlayer) || depth == 0) return 0;

    int maxVal = -INF;
    std::vector<Move<char>*> validMoves = generate_all_valid_moves(board, currentPlayer);

    // This should not happen, but better be safe than sorry
    if(validMoves.empty()) return 0;

    for(Move<char>* move : validMoves) {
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
    return maxVal;
}