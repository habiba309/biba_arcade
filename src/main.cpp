/**
 * @file main.cpp
 * @brief The main entry point for the entire Game Arena application.
 * 
 * This file is responsible for initializing the application, seeding 
 * the random number generator, and starting the main GameHub menu.
 */

#include "GameHub.h"
#include <cstdlib>
#include <ctime>

int main() {
    // Seed the random number generator at the start of the app
    // This is to ensure that the RandomStrategy AI doesn't make 
    // the same "random" moves every game.
    srand(static_cast<unsigned int>(time(0)));

    // Create the main menu object
    GameHub gameHub;

    // The GameHub object will take over from here
    gameHub.run();

    return 0;
}