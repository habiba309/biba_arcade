/**
 * @file RandomStrategy.h
 * @brief Declares the simple "Random Move" AI strategy.
 */

#pragma once
#include "AIStrategy.h"

/**
 * @class RandomStrategy
 * @brief An AI strategy that picks a random valid move.
 * @tparam T The type of the symbol used on the game board (e.g., char, int).
 * @see AIStrategy
 */
template<typename T>
class RandomStrategy : public AIStrategy<T> {
public:
    /**
     * @brief Picks a random valid move from the board.
     *
     * This function works by repeatedly trying random (x, y) coordinates
     * until it finds one that is a valid move (i.e., `board->update_board()`
     * returns true).
     *
     * @param board A pointer to the current game board state.
     * @param aiPlayer A pointer to the AI player (to know its symbol).
     * @param opponentPlayer (Unused) A pointer to the opponent player.
     * @return A new `Move<T>` object representing the chosen random move.
     */
    Move<T>* getBestMove(Board<T>* board, Player<T>* aiPlayer, Player<T>* opponentPlayer) override;
};