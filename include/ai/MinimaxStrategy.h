/**
 * @file MinimaxStrategy.h
 * @brief Defines the Minimax AI strategy using the Negamax algorithm.
 */

#pragma once
#include "AIStrategy.h"

/**
 * @class MinimaxStrategy
 * @brief An AI strategy that uses the Minimax algorithm (implemented as Negamax)
 * to determine the best move.
 * @tparam T The type of the symbol used on the game board.
 */
template<typename T>
class MinimaxStrategy : public AIStrategy<T> {
private:
/**
     * @brief Recursive Negamax function to evaluate board states.
     * This function explores the game tree to a specified depth, swapping the 
     * roles of current and opponent players at each step (Negamax convention). 
     * It uses Alpha-Beta pruning to optimize the search by ignoring branches 
     * that cannot influence the final decision.
     * @param board The board state to evaluate.
     * @param depth The current depth of recursion (0 indicates the leaf node).
     * @param alpha The best value that the maximization player is assured of.
     * @param beta The best value that the minimization player is assured of.
     * @param currentPlayer The player whose turn it is in the current recursive step.
     * @param opponentPlayer The other player.
     * @return The score of the board from the currentPlayer's perspective.
     */
    int negamax(Board<T>* board, int depth, int alpha, int beta, Player<T>* currentPlayer, Player<T>* opponentPlayer);
    
public:
/**
     * @brief Determines the best possible move for the AI using the Negamax algorithm.
     *
     * This function generates all valid moves for the AI player and evaluates 
     * each one using the recursive Negamax function. It selects the move that 
     * yields the highest score, ensuring the AI plays optimally according to 
     * the defined heuristic and search depth.
     *
     * @param board A pointer to the current game board state.
     * @param aiPlayer A pointer to the AI player (maximizing player).
     * @param opponentPlayer A pointer to the opponent player (minimizing player).
     * @return A new `Move<T>` object representing the calculated best move.
     */
    Move<T>* getBestMove(Board<T>* board, Player<T>* aiPlayer, Player<T>* opponentPlayer) override;
};