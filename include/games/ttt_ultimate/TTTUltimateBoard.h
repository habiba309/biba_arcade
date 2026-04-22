/**
 * @file TTTUltimateBoard.h
 * @brief Declares the game's specific Board class
 */

#pragma once
#include "../../core/BoardGame_Classes.h"

/**
 * @class TTTUltimateBoard
 * @brief Represents the Tic-Tac-Toe Ultimate game board.
 *
 * This class inherits from the generic Board<char> class and implements
 * the specific logic required for the Tic-Tac-Toe Ultimate game, including
 * move updates, win/draw detection, and display functions.
 *
 * @see Board<char>
 */
class TTTUltimateBoard : public Board<char> {
private:
    /**
     * @brief Symbol representing an empty cell on the board.
     */
    const char blank_symbol = '.';

    /**
     * @brief Stores the number of full sub boards. Used to check for a draw
     */
    int sub_boards_completed = 0;

    /**
     * @brief Stores the winner of each 3x3 sub-board ('.', 'X', 'O', or 'D' for draw)
     */
    char main_board[3][3];

    /**
     * @brief Checks if a specific 3x3 sub-board has a winner.
     * @param start_row Top-left row index of the sub-board (0, 3, or 6).
     * @param start_col Top-left column index of the sub-board (0, 3, or 6).
     * @return 'X' if player X has won, 'O' if player O has won, 'D' if it's a draw, or '.' if still ongoing.
     */
    char check_sub_board_status(int start_row, int start_col);

public:
    /**
     * @brief Default constructor that initializes a Tic-Tac-Toe Ultimate board.
     */
    TTTUltimateBoard();

    /**
     * @brief Updates the board with a player's move.
     * @param move Pointer to a Move<char> object containing move coordinates and symbol.
     * @return true if the move is valid and successfully applied, false otherwise.
     */
    bool update_board(Move<char>* move);

    /**
     * @brief Checks if the given player has won the game.
     * @param player Pointer to the player being checked.
     * @return True if the player has won the game. False otherwise
     */
    bool is_win(Player<char>* player);

    /**
     * @brief Checks if the given player has lost the game.
     * @param player Pointer to the player being checked.
     * @return Always returns false as losing is not explicitly defined in Tic-Tac-Toe Ultimate.
     */
    bool is_lose(Player<char>* player);

    /**
     * @brief Checks if the game has ended in a draw.
     * @param player Pointer to the player being checked.
     * @return True if the board is full and no player has won, False otherwise.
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