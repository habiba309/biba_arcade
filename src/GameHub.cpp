/**
 * @file GameHub.cpp
 * @brief Implements the main menu logic for the Game Arena.
 * This is where you will integrate all 13+ games.
 */

#include "GameHub.h"
#include <limits>

 void GameHub::run() {
    while(true) {
        int choice = displayMainMenu();
        if(choice == 0) {
            cout << "Thank you for playing!" << endl;
            break;
        }
        launchGame(choice);
    }
 }

 int GameHub::displayMainMenu() {
    cout << "\n=== Game Arena Main Menu ===" << endl;
    cout << "Select a game to play:" << endl;
    cout << "1. Tic-Tac-Toe Infinity" << endl;
    cout << "2. Tic-Tac-Toe Word" << endl;
	cout << "3. Tic-Tac-Toe Misere" << endl;
    cout << "4. SUS" << endl;
	cout << "5. Tic-Tac-Toe Numerical" << endl;
    cout << "6. Tic-Tac-Toe Pyramid" << endl;
    cout << "7. Tic-Tac-Toe 5x5" << endl;
    cout << "8. Connect 4" << endl;
    cout << "9. Tic-Tac-Toe Diamond" << endl;
    cout << "10. Tic-Tac-Toe Memory" << endl;
    cout << "11. Tic-Tac-Toe Obstacles" << endl;
    cout << "12. Tic-Tac-Toe 4x4" << endl;
    cout << "13. Tic-Tac-Toe Ultimate" << endl;
    // Future games will be listed here
    cout << "-------------------------------" << endl;
    cout << "0. Exit" << endl;

    int choice;
    while(!(cin >> choice) || (choice < 0 || choice > 13)) {
        cout << "Invalid choice. Please enter a number between 0 and 13: " << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    return choice;
 }

 void GameHub::launchGame(int gameID) {
    Board<char>* board = nullptr;
    UI<char>* ui = nullptr;
    Player<char>** players = nullptr;
    GameManager<char>* game = nullptr;

    switch(gameID) {
        case 1:
            // Infinity Tic-Tac-Toe
            cout << "Launching Infinity Tic-Tac-Toe..." << endl;
            board = new TTTInfinityBoard();
            ui = new TTTInfinityUI();
            players = ui->setup_players();
            game = new GameManager<char>(board, players, ui);
            game->run();
            break;
        case 2:
            // Word Tic-Tac-Toe
            cout << "Launching Word Tic-Tac-Toe..." << endl;
            board = new TTTWordBoard();
            ui = new TTTWordUI();
            players = ui->setup_players();
            game = new GameManager<char>(board, players, ui);
            game->run();
            break;
        case 3:
            // Misere Tic-Tac-Toe
            cout << "Launching Misere Tic-Tac-Toe..." << endl;
            board = new TTTMisereBoard();
            ui = new TTTMisereUI();
            players = ui->setup_players();
            game = new GameManager<char>(board, players, ui);
            game->run();
            break;
        case 4:
            // SUS
            cout << "Launching SUS..." << endl;
            board = new SUSBoard();
            ui = new SUSUI();
            players = ui->setup_players();
            game = new GameManager<char>(board, players, ui);
            game->run();
            cout << board -> is_win(players[0]);
            break;
        case 5:
            // Numerical Tic-Tac-Toe
            cout << "Launching Numerical Tic-Tac-Toe..." << endl;
            {
                Board<int>* num_board = new TTTNumBoard();
                UI<int>* num_ui = new TTTNumUI();
                Player<int>** num_players = num_ui->setup_players();
                GameManager<int>* num_game = new GameManager<int>(num_board, num_players, num_ui);
                num_game->run();
              
                // Cleanup for numerical Tic-Tac-Toe
                delete num_game;
                delete num_ui;  
              
                for(int i = 0; i < 2; ++i)
                    delete num_players[i];
                delete[] num_players;
              
                delete num_board;
            }
            break;
        case 6:
            // Pyramid Tic-Tac-Toe game
            cout << "Launching Pyramid Tic-Tac-Toe..." << endl;
            board = new TTTPyramidBoard();
            ui = new TTTPyramidUI();
            players = ui->setup_players();
            game = new GameManager<char>(board, players, ui);
            game->run();
            break;
        case 7:
            // 5x5 Tic-Tac-Toe game
            cout << "Launching 5x5 Tic-Tac-Toe..." << endl;
            board = new TTT5x5Board();
            ui = new TTT5x5UI();
            players = ui->setup_players();
            game = new GameManager<char>(board, players, ui);
            game->run();
            break;
        case 8:
            // Connect 4 game
            cout << "Launching Connect 4..." << endl;
            board = new Connect4Board();
            ui = new Connect4UI();
            players = ui->setup_players();
            game = new GameManager<char>(board, players, ui);
            game->run();
            break;
        case 9:
            // Diamond Tic-Tac-Toe game
            cout << "Launching Diamond Tic-Tac-Toe..." << endl;
            board = new TTTDiamondBoard();
            ui = new TTTDiamondUI();
            players = ui->setup_players();
            game = new GameManager<char>(board, players, ui);
            game->run();
            break;
        case 10:
            // Memory Tic_Tac_Toe game
            cout << "Launching Memory Tic-Tac-Toe..." << endl;
            board = new TTTMemoryBoard();
            ui = new TTTMemoryUI();
            players = ui->setup_players();
            game = new GameManager<char>(board, players, ui);
            game->run();
            break;
        case 11:
            // Obstacles Tic-Tac-Toe game
            cout << "Launching Obstacles Tic-Tac-Toe..." << endl;
            board = new TTTObstaclesBoard();
            ui = new TTTObstaclesUI();
            players = ui->setup_players();
            game = new GameManager<char>(board, players, ui);
            game->run();
            break;        
        case 12:
            // 4x4 Tic-Tac-Toe game
            cout << "Launching 4x4 Tic-Tac-Toe..." << endl;
            board = new TTT4x4Board();
            ui = new TTT4x4UI();
            players = ui->setup_players();
            game = new GameManager<char>(board, players, ui);
            game->run();
            break;
        case 13:
            // Ultimate Tic-Tac-Toe game
            cout << "Launching Ultimate Tic-Tac-Toe..." << endl;
            board = new TTTUltimateBoard();
            ui = new TTTUltimateUI();
            players = ui->setup_players();
            game = new GameManager<char>(board, players, ui);
            game->run();
            break;   
        default:
            cout << "\nThis game is not implemented yet. Please try again." << endl;
            break;
    }

    // Here we will cleanup everything
    if(game) delete game;
    if(ui) delete ui;
    if(players) {
        for(int i = 0; i < 2; ++i)
            delete players[i];
        delete[] players;
    }
    if(board) delete board;

    cout << "\nGame over. Press Enter to return to the main menu...";
    // Clear buffer first
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    // Wait for the user to press Enter
    cin.get();
}