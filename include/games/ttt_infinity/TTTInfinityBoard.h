/**
 * @file TTTInfinityBoard.h
 * @brief Declares the game's specific Board class
 */

#pragma once
#include "../../core/BoardGame_Classes.h"
#include <queue>

/**
 * @class TTTInfinityBoard
 * @brief Represents the Tic-Tac-Toe Infinity game board.
 * 
 * This class inherits from the generic Board<char> class and implements
 * the specific logic required for the Tic-Tac-Toe Infinity game, including
 * move updates, win/draw detection, and display functions.
 * 
 * @see Board<char>
 */
class TTTInfinityBoard : public Board<char> {
private:
    /**
     * @brief Symbol representing an empty cell on the board.
     */
    const char blank_symbol = '.'; 

    /**
     * @brief FIFO structure of moves made, storing (row, column) pairs in placement order.
     * 
     * This is used to manage the infinite board by removing the oldest moves when necessary.
     */
    std::queue<std::pair<int, int>> move_history;
    
public:
    /**
     * @brief Default constructor that initializes a Tic-Tac-Toe Infinity board.
     */
    TTTInfinityBoard();

    /**
     * @brief Updates the board with a player's move.
     * @param move Pointer to a Move<char> object containing move coordinates and symbol.
     * @return true if the move is valid and successfully applied, false otherwise.
     */
    bool update_board(Move<char>* move);

    /**
     * @brief Checks if the given player has won the game.
     * @param player Pointer to the player being checked.
     * @return True if the player has a winning line, False otherwise.
     */
    bool is_win(Player<char>* player);

    /**
     * @brief Checks if the given player has lost the game.
     * @param player Pointer to the player being checked.
     * @return Always returns false as losing is not explicitly defined in Tic-Tac-Toe Infinity.
     */
    bool is_lose(Player<char>* player);

    /**
     * @brief Checks if the game has ended in a draw.
     * @param player Pointer to the player being checked.
     * @return Always returns false as Tic-Tac-Toe Infinity cannot end in a draw.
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
    bool valid_move(Move<char>* move) ;
};