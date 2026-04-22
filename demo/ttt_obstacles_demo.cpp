/**
 * @file ttt_obstacles_demo.cpp
 * @brief Entry point for the Tic-Tac-Toe Obstacles game.
 *
 * This file initializes the Tic-Tac-Toe Obstacles game by creating the
 * user interface (TTTObstaclesUI), the board (TTTObstaclesBoard), and the players.
 * It then launches the game loop via the GameManager class.
 * All dynamically allocated objects are properly deleted at the end.
 */

#include "core/BoardGame_Classes.h"
#include "../include/games/ttt_obstacles/TTTObstaclesBoard.h"
#include "../include/games/ttt_obstacles/TTTObstaclesUI.h"

/**
 * @brief Main function to run the Tic-Tac-Toe Obstacles game.
 *
 * This function orchestrates the game by:
 * - Initializing the random number generator
 * - Creating the TTTObstaclesUI and TTTObstaclesBoard
 * - Setting up players using the UI (which can create AI or human players)
 * - Running the main game loop through the GameManager
 * - Performing cleanup of dynamically allocated memory
 *
 * @return int Returns 0 on successful execution.
*/
int main() {
    // Seed the random number generator
    srand(static_cast<unsigned int>(time(0)));

    // Create an instance of the specific UI for TTT Obstacles
    UI<char>* game_ui = new TTTObstaclesUI();

    // Create the game board
    Board<char>* game_board = new TTTObstaclesBoard();

    // Use the UI to set up the players for the game.
    // The UI returns a dynamically allocated array of 2 Player pointers.
    Player<char>** players = game_ui->setup_players();

    // Create the game manager with the board, players, and UI
    GameManager<char> ttt_obstacles_game(game_board, players, game_ui);

    // Run the game loop.
    ttt_obstacles_game.run();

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