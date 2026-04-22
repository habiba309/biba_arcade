/**
 * @file TTTUltimateUI.h
 * @brief Declares the game's specific UI class
 */

#pragma once
#include "../../core/BoardGame_Classes.h"
#include "../../ai/AIStrategy.h"
#include "TTTUltimateBoard.h"

/**
 * @class TTTUltimateUI
 * @brief Represents the user interface for the Tic-Tac-Toe Ultimate game.
 *
 * This class inherits from the generic UI<char> class and implements
 * the specific UI logic required for the Tic-Tac-Toe Ultimate game, including
 * game setup and player interaction.
 *
 * @see UI<char>
 */

class TTTUltimateUI : public UI<char> {
private:
	Player<char>** game_players = new Player<char>*[2];
	AIStrategy<char>** ai_strategies = new AIStrategy<char>*[2];

public:
    /**
     * @brief Construct the TTTUltimateUI and display a welcome message.
     */
    TTTUltimateUI();
    
    /**
     * @brief Destructor for TTTUltimateUI.
     */
    ~TTTUltimateUI();

    /**
     * @brief Set up players for the Tic-Tac-Toe Ultimate game and their AI strategies.
     */
    Player<char>** setup_players() override;

    /**
    * @brief Create a player object based on input name, symbol, and type.
    * @param name Reference to the player's name.
    * @param symbol Character symbol for the player.
    * @param type Type of the player (HUMAN or COMPUTER or RANDOM).
    * @return Pointer to the created Player<char> object.
    */
    Player<char>* create_player(string& name, char symbol, PlayerType type) override;
    
    /**
     * @brief Ask the user (or AI) to make a move.
     * @param player Pointer to the player making the move.
     * @return Pointer to a Move<char> object representing the player's move.
     */
    Move<char>* get_move(Player<char>* currentPlayer) override;

    /**
     * @brief Ask the user to choose the player type from a list (Human, Computer Random).
     * @param player_label Label for the player (e.g., "Player 1").
     * @param options List of player type options.
     * @return The selected PlayerType.
     */
    PlayerType get_player_type_choice(string player_label, const vector<string>& options);

    /**
     * Cells containing 'X' or 'O' are hidden and shown as '*'.
     * @param matrix A 2D vector representing the board state.
     */
    void display_board_matrix(const vector<vector<char>>& matrix) const; 
};