/**
 * @file TTTNumBoard.h
 * @brief Declares the game's specific Board class
 */

#pragma once
#include "../../core/BoardGame_Classes.h"

/**
 * @class TTTNumBoard
 * @brief Represents the Tic-Tac-Toe Numerical game board.
 *
 * This class inherits from the generic Board<int> class and implements
 * the specific logic required for the Tic-Tac-Toe Numerical game, including
 * move updates, win/draw detection, and display functions.
 *
 * @see Board<int>
 */
class TTTNumBoard : public Board<int> {
private:
    /**
     * @brief Symbol representing an empty cell on the board.
     */
    const int blank_symbol = 0;

public:
    /**
     * @brief Default constructor that initializes a Tic-Tac-Toe Numerical board.
     */
    TTTNumBoard();

    /**
     * @brief Updates the board with a player's move.
     * @param move Pointer to a Move<int> object containing move coordinates and symbol.
     * @return true if the move is valid and successfully applied, false otherwise.
     */
    bool update_board(Move<int>* move);

    /**
     * @brief Checks if the given player has won the game.
     * @param player Pointer to the player being checked.
     * @return True if the player has any row, column, or diagonal summing exactly 15.
     */
    bool is_win(Player<int>* player);

    /**
     * @brief Checks if the given player has lost the game.
     * @param player Pointer to the player being checked.
     * @return Always returns false .

        */
    bool is_lose(Player<int>* player);

    /**
     * @brief Checks if the game has ended in a draw.
     * @param player Pointer to the player being checked.
     */
    bool is_draw(Player<int>* player);

    /**
     * @brief Determines if the game is over.
     * @param player Pointer to the player to evaluate.
     * @return True if the game has ended, False otherwise.
     */
    bool game_is_over(Player<int>* player);

    /**
    * @brief Determines if the move is valid
    * @param move Pointer to the move to evaluate.
    * @return True if the move is valid, False otherwise.
    */
    bool valid_move(Move<int>* move);
};