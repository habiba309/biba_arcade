/**
 * @file GameHub.h
 * @brief Declares the main menu class for the Game Arena.
 */

#pragma once
#include "core/BoardGame_Classes.h"
#include "games/ttt_infinity/TTTInfinityBoard.h"
#include "games/ttt_infinity/TTTInfinityUI.h"
#include "games/ttt_misere/TTTMisereBoard.h"
#include "games/ttt_misere/TTTMisereUI.h"
#include "games/ttt_word/TTTWordBoard.h"
#include "games/ttt_word/TTTWordUI.h"
#include "games/sus/SUSBoard.h"
#include "games/sus/SUSUI.h"
#include "games/ttt_num/TTTNumBoard.h"
#include "games/ttt_num/TTTNumUI.h"
#include "games/ttt_pyramid/TTTPyramidBoard.h"
#include "games/ttt_pyramid/TTTPyramidUI.h"
#include "games/ttt_diamond/TTTDiamondBoard.h"
#include "games/ttt_diamond/TTTDiamondUI.h"
#include "games/ttt_5x5/TTT5x5Board.h"
#include "games/ttt_5x5/TTT5x5UI.h"
#include "games/connect4/Connect4Board.h"
#include "games/connect4/Connect4UI.h"
#include "games/ttt_4x4/TTT4x4Board.h"
#include "games/ttt_4x4/TTT4x4UI.h"
#include "games/ttt_memory/TTTMemoryBoard.h"
#include "games/ttt_memory/TTTMemoryUI.h"
#include "games/ttt_obstacles/TTTObstaclesBoard.h"
#include "games/ttt_obstacles/TTTObstaclesUI.h"
#include "games/ttt_ultimate/TTTUltimateBoard.h"
#include "games/ttt_ultimate/TTTUltimateUI.h"

/**
 * @class GameHub
 * @brief Manages the main game menu and launches selected games.
 *
 * This class is the main application class that ties everything together.
 * It is responsible for cleaning up all game objects too.
 */
class GameHub {
public:
    /**
     * @brief Starts the main application loop.
     * This loop will display the menu, launch games, and repeat.
     */
    void run();

    /**
     * @brief Displays the main menu and handles game selection.
     * @return int An integer representing the chosen game (1-13) or 0 to exit.
     */
    int displayMainMenu();

    /**
     * @brief Launches the game corresponding to the given ID.
     * @param gameID The ID of the game to launch
     * This function creates the Board, UI, and Players, runs the GameManager,
     * and cleans up all memory.
     */
    void launchGame(int gameID);
};