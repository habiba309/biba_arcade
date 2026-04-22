/**
 * @file TTTNumMinimaxStrategy.h
 * @brief Defines the Minimax AI strategy using the Negamax algorithm specific to Tic-Tac-Toe Numerical.
 */

#pragma once
#include "AIStrategy.h"

/**
 * @class TTTNumMinimaxStrategy
 * @brief An AI strategy for TTT Numerical that uses the Minimax algorithm (implemented as Negamax)
 * to determine the best move.
 */
class TTTNumMinimaxStrategy : public AIStrategy<int> {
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
    int negamax(Board<int>* board, int depth, int alpha, int beta, Player<int>* currentPlayer, Player<int>* opponentPlayer);
    
    /**
     * @brief Generate a list of valid numbers that can be played on the current board.
     * In TTT Numerical, valid numbers depend on the player, Player 1 uses odd numbers and Player 2 uses even numbers.
     * And each number can only be used once.
     * @param board The current game board.
     * @return A vector of integers representing valid numbers for moves.
     */
    std::vector <int> get_valid_numbers(Board<int>* board);
    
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
     * @return A new `Move<int>` object representing the calculated best move.
     */
    Move<int>* getBestMove(Board<int>* board, Player<int>* aiPlayer, Player<int>* opponentPlayer) override;
};