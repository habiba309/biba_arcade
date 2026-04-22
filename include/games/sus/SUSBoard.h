/**
 * @file SUS.h
 * @brief Declares the game's specific Board class
 */

#pragma once
#include "../../core/BoardGame_Classes.h"


/**
 * @class SUSBoard
 * @brief Represents the SUS game board.
 * 
 * This class inherits from the generic Board<char> class and implements
 * the specific logic required for the SUS game, including
 * move updates, win/draw detection, and display functions.
 * 
 * @see Board<char>
 */
class SUSBoard : public Board<char> {
private:
    /**
     * @brief Symbol representing an empty cell on the board.
     */
    const char blank_symbol = '.'; 

    /**
     * @brief integer saving the value of the score of S player
     */
    int score_S = 0;
    /**
     * @brief integer saving the value of the score of U player
     */
    int score_U = 0;
    
public:
    /**
     * @brief Default constructor that initializes a Tic-Tac-Toe Infinity board.
     */
    SUSBoard();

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
     * @return True if the player has lost the game. False otherwise
     */
    bool is_lose(Player<char>* player);

    /**
     * @brief Checks if the game has ended in a draw.
     * @param player Pointer to the player being checked.
     * @return True if the board is full, False otherwise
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