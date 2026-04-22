/**
 * @file TTTNumRandomStrategy.h
 * @brief Declares a random strategy specific to Tic-Tac-Toe Numerical.
 */

#pragma once
#include "AIStrategy.h"

 /**
  * @class TTTNumRandomStrategy
  * @brief An AI strategy for TTT Numerical that picks a random cell and a random number.
  * @see AIStrategy
  */
class TTTNumRandomStrategy : public AIStrategy<int> {
public:
    /**
     * @brief Picks a random valid move from the board.
     *
     * This function works by repeatedly trying random (x, y) coordinates
     * until it finds one that is a valid move (i.e., `board->update_board()`
     * returns true).
     *
     * When it finds a valid cell, it assigns a random number  to it.
     *
     * @param board A pointer to the current game board state.
     * @param aiPlayer A pointer to the AI player (to know its symbol).
     * @param opponentPlayer (Unused) A pointer to the opponent player.
     * @return A new `Move<int>` object representing the chosen random move.
     */
    Move<int>* getBestMove(Board<int>* board, Player<int>* aiPlayer, Player<int>* opponentPlayer) override;
};