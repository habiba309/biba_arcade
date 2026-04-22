/**
 * @file AIStrategy.h
 * @brief Defines the abstract interface for all AI "brains".
 * 
 * This file contains the declaration of the AIStrategy class, which serves as
 * an abstract base class for implementing various AI strategies (Random, Minimax, etc.) for game players.
 */

#pragma once
#include "../core/BoardGame_Classes.h"

/**
 * @class AIStrategy
 * @brief Abstract base class for an AI player's logic.
 * @tparam T The type of the symbol used on the game board (e.g., char, int).
 */
template<typename T>
class AIStrategy {
public:
    /**
     * @brief Virtual destructor.
     */
    virtual ~AIStrategy() {}

    /**
     * @brief The core AI function that every strategy must implement
     * 
     * @param board A pointer to the current game board state.
     * @param aiPlayer A pointer to the AI player (to know its symbol).
     * @param opponentPlayer A pointer to the opponent player (to know their symbol).
     * @return A new `Move<T>` object representing the chosen best move.
     * The caller (the UI) is responsible for deleting this object.
     */
    virtual Move<T>* getBestMove(Board<T>* board, Player<T>* aiPlayer, Player<T>* opponentPlayer) = 0;
};
