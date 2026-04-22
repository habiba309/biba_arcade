/**
 * @file TTT4x4RandomStrategy.h
 * @brief Declares a random strategy specific to Tic-Tac-Toe 4x4.
 */

#pragma once
#include "AIStrategy.h"

 /**
  * @class TTT4x4
  * @brief An AI strategy for TTT 4x4 that picks a random cell and a direction
  * @see AIStrategy
  */
class TTT4x4RandomStrategy : public AIStrategy<char> {
public:
    /**
     * @brief Picks a random valid move from the board.
     *
     * This function works by reading the board to find all valid moves.
     * It then chooses one move ranodmly. 
     * 
     *
     * @param board A pointer to the current game board state.
     * @param aiPlayer A pointer to the AI player (to know its symbol).
     * @param opponentPlayer (Unused) A pointer to the opponent player.
     * @return A new `Move<int>` object representing the chosen random move.
     */
    Move<char>* getBestMove(Board<char>* board, Player<char>* aiPlayer, Player<char>* opponentPlayer) override;
};