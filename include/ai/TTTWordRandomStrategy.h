/**
 * @file TTTWordRandomStrategy.h
 * @brief Declares a random strategy specific to Tic-Tac-Toe Word.
 */

#pragma once
#include "AIStrategy.h"

/**
 * @class TTTWordRandomStrategy
 * @brief An AI strategy for TTT Word that picks a random cell and a random letter.
 * @see AIStrategy
 */
class TTTWordRandomStrategy : public AIStrategy<char> {
public:
    /**
     * @brief Picks a random valid move from the board.
     *
     * This function works by repeatedly trying random (x, y) coordinates
     * until it finds one that is a valid move (i.e., `board->update_board()`
     * returns true).
     * 
     * When it finds a valid cell, it assigns a random letter (A-Z) to it.
     *
     * @param board A pointer to the current game board state.
     * @param aiPlayer A pointer to the AI player (to know its symbol).
     * @param opponentPlayer (Unused) A pointer to the opponent player.
     * @return A new `Move<char>` object representing the chosen random move.
     */
    Move<char>* getBestMove(Board<char>* board, Player<char>* aiPlayer, Player<char>* opponentPlayer) override;
};