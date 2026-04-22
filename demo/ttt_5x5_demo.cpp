/**
 * @file ttt_5x5_demo.cpp
 * @brief Entry point for the Tic-Tac-Toe 5x5 game.
 *
 * This file initializes the Tic-Tac-Toe 5x5 game by creating the
 * user interface (TTT5x5UI), the board (TTT5x5Board), and the players.
 * It then launches the game loop via the GameManager class.
 * All dynamically allocated objects are properly deleted at the end.
 */

#include "core/BoardGame_Classes.h"
#include "../include/games/ttt_5x5/TTT5x5Board.h"
#include "../include/games/ttt_5x5/TTT5x5UI.h"

/**
 * @brief Main function to run the Tic-Tac-Toe 5x5 game.
 *
 * This function orchestrates the game by:
 * - Initializing the random number generator
 * - Creating the TTT5x5UI and TTT5x5Board
 * - Setting up players using the UI (which can create AI or human players)
 * - Running the main game loop through the GameManager
 * - Performing cleanup of dynamically allocated memory
 *
 * @return int Returns 0 on successful execution.
*/
int main() {
    // Seed the random number generator
    srand(static_cast<unsigned int>(time(0)));

    // Create an instance of the specific UI for TTT 5x5
    UI<char>* game_ui = new TTT5x5UI();

    // Create the game board
    Board<char>* game_board = new TTT5x5Board();

    // Use the UI to set up the players for the game.
    // The UI returns a dynamically allocated array of 2 Player pointers.
    Player<char>** players = game_ui->setup_players();

    // Create the game manager with the board, players, and UI
    GameManager<char> ttt_5x5_game(game_board, players, game_ui);

    // Run the game loop.
    ttt_5x5_game.run();

    // --- Cleanup ---
    // Delete the dynamically allocated objects
    delete game_board;
    delete game_ui;

    // Delete the individual player objects
    for (int i = 0; i < 2; ++i) {
        delete players[i];
    }
    // Delete the array of player pointers
    delete[] players;

    return 0; // Exit successfully
}