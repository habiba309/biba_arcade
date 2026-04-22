/**
 * @file TTTNumUI.h
 * @brief Declares the game's specific UI class
 */

#pragma once
#include "../../core/BoardGame_Classes.h"
#include "../../ai/AIStrategy.h"

 /**
  * @class TTTNumUI
  * @brief Represents the user interface for the Tic-Tac-Toe Numerical game.
  *
  * This class inherits from the generic UI<int> class and implements
  * the specific UI logic required for the Tic-Tac-Toe Numerical game, including
  * game setup and player interaction.
  *
  * @see UI<int>
  */
class TTTNumUI : public UI<int> {
private:
    Player<int>** game_players = new Player<int>*[2];
    AIStrategy<int>** ai_strategies = new AIStrategy<int>*[2];
    vector<int> p1_numbers = { 1, 3, 5, 7, 9 };
    vector<int> p2_numbers = { 2, 4, 6, 8 };

public:

    /**
     * @brief Construct the TTTNumUI and display a welcome message.
     */
    TTTNumUI();

    /**
     * @brief Destructor for TTTNumUI.
     */
    ~TTTNumUI();

    /**
     * @brief Set up players for the Tic-Tac-Toe Numerical game and their AI strategies.
     */
    Player<int>** setup_players() override;

    /**
     * @brief Create a player object based on player name and type.
     * @param name Reference to the player's name.
     * @param type Type of the player (HUMAN, COMPUTER, RANDOM).
     * @return Pointer to the created Player<int> object.
     *
     * Note: Numerical Tic-Tac-Toe does NOT use symbols.
     * The 'symbol' parameter is unused and only exists because of inheritance.
     */
    Player<int>* create_player(string& name, int symbol, PlayerType type) override;

    /**
     * @brief Ask the user (or AI) to make a move.
     * @param player Pointer to the player making the move.
     * @return Pointer to a Move<int> object representing the player's move.
     */
    Move<int>* get_move(Player<int>* currentPlayer) override;

    /**
     * @brief Ask the user to choose the player type from a list (Human, Computer Random).
     * @param player_label Label for the player (e.g., "Player 1").
     * @param options List of player type options.
     * @return The selected PlayerType.
     */
    PlayerType get_player_type_choice(string player_label, const vector<string>& options);
};