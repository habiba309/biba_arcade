/**
 * @file TTT5x5Board.h
 * @brief Declares the game's specific Board class
 */

#pragma once
#include "../../core/BoardGame_Classes.h"

/**
 * @class TTT5x5Board
 * @brief Represents the Tic-Tac-Toe 5x5 game board.
 *
 * This class inherits from the generic Board<char> class and implements
 * the specific logic required for the Tic-Tac-Toe 5x5 game, including
 * move updates, win/draw detection, and display functions.
 *
 * @see Board<char>
 */
class TTT5x5Board : public Board<char> {
private:
    /**
     * @brief Symbol representing an empty cell on the board.
     */
    const char blank_symbol = '.';

    /**
     * @brief Counts the number of 3-in-a-row lines for a given symbol.
     * @param sym The player symbol to check (e.g., 'X' or 'O').
     * @return The count of valid lines.
     */
    int count_lines(char sym);

public:
    /**
     * @brief Default constructor that initializes a Tic-Tac-Toe 5x5 board.
     */
    TTT5x5Board();

    /**
     * @brief Updates the board with a player's move.
     * @param move Pointer to a Move<char> object containing move coordinates and symbol.
     * @return true if the move is valid and successfully applied, false otherwise.
     */
    bool update_board(Move<char>* move);

    /**
     * @brief Checks if the given player has won the game.
     * @param player Pointer to the player being checked.
     */
    bool is_win(Player<char>* player);

    /**
     * @brief Checks if the given player has lost the game.
     * @param player Pointer to the player being checked.
     * * @return True if the player has formed three in a row and thus loses

     */
    bool is_lose(Player<char>* player);

    /**
     * @brief Checks if the game has ended in a draw.
     * @param player Pointer to the player being checked.
     * @return True if a player loses; draw possible if board fills without losing.
     */
    bool is_draw(Player<char>* player);

    /**
     * @brief Determines if the game is over.
     * @param player Pointer to the player to evaluate.
     * @return True if the game has ended, False otherwise.
     */
    bool game_is_over(Player<char>* player);

    /**
    * @brief Determines if the move is valid
    * @param move Pointer to the move to evaluate.
    * @return True if the move is valid, False otherwise.
    */
    bool valid_move(Move<char>* move);
};