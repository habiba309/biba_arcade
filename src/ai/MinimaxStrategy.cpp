/**
 * @file MinimaxStrategy.cpp
 * @brief Implements the Negamax algorithm with alpha-beta pruning.
 * References: https://en.wikipedia.org/wiki/Negamax
 */

#include "ai/MinimaxStrategy.h"
#include "ai/AIStrategyHelper.h"
#include <vector>

const int INF = 1e9;

template<typename T>
Move<T>* MinimaxStrategy<T>::getBestMove(Board<T>* board, Player<T>* aiPlayer, Player<T>* opponentPlayer) {
    std::vector<Move<T>*> validMoves = generate_all_valid_moves(board, aiPlayer);

    Move<T>* bestMove = nullptr;
    int maxVal = -INF;

    for(Move<T>* move : validMoves) {
        board->update_board(move);
        
        int val = -negamax(board, 9, -INF, INF, opponentPlayer, aiPlayer);

        Move<T>* testMove = new Move<T>(move->get_x(), move->get_y(), T(1));
        board->update_board(testMove); 
        delete testMove;

        if(val > maxVal) {
            maxVal = val;
            if(bestMove) delete bestMove;
            bestMove = new Move<T>(move->get_x(), move->get_y(), aiPlayer->get_symbol());
        }
        delete move;
    }
    
    return bestMove;
}

template<typename T>
int MinimaxStrategy<T>::negamax(Board<T>* board, int depth, int alpha, int beta, Player<T>* currentPlayer, Player<T>* opponentPlayer) {
    // Simple evaluation for now
    if(board->is_win(opponentPlayer)) return -1000 - depth;
    if(board->is_lose(opponentPlayer)) return 1000 + depth;

    // If we reached the maximum depth then we return 0 meaning we assume the current evaluation is equal
    // We will adjust this later for Evaluatable boards
    if(board->is_draw(currentPlayer) || depth == 0) return 0;

    int maxVal = -INF;
    std::vector<Move<T>*> validMoves = generate_all_valid_moves(board, currentPlayer);

    // This should not happen, but better be safe than sorry
    if(validMoves.empty()) return 0;

    for(Move<T>* move : validMoves) {
        board->update_board(move);

        int val = -negamax(board, depth - 1, -beta, -alpha, opponentPlayer, currentPlayer);

        Move<T>* testMove = new Move<T>(move->get_x(), move->get_y(), T(1));
        board->update_board(testMove); 
        delete testMove;
        delete move;

        maxVal = std::max(maxVal, val);
        alpha = std::max(alpha, val);

        if(alpha >= beta) break;
    }
    return maxVal;
}

// We need to explicitly instantiate the template for the types we plan to use.
template class MinimaxStrategy<char>;