/**
 * @file colosseumOfFools.cpp
 * @brief this is the arena where we measure the successrate of our AI's
 * 
 */


#include "colosseumOfFools.h"
#include <iostream>
#include <fstream>
#include <string>
#include <limits>


template<typename boardType, typename UIType, typename T>
void run_colosseum(int N) {
    srand(static_cast<unsigned int>(time(0)));
    
    Board<T>* board = nullptr;
    UI<T>* ui = nullptr;
    Player<T>** players = nullptr; // zotelings
    GameManager<T>* game = nullptr;

    // initalize UI and players once before the N matches
    ui = new UIType();
    players = ui->setup_players();

    // redirects output to output.txt to seperate data from the games
    std::streambuf* original_cout_buffer = std::cout.rdbuf();
    std::ofstream file("matches.txt");
    std::cout.rdbuf(file.rdbuf());

    int wins1 = 0;
    int wins2 = 0;
    int draws = 0;

    for(int j = 0; j < N; j++) 
    {
        cout << "==============Game: " << j << "==============" << '\n';
        board = new boardType();
        game = new GameManager<T>(board, players, ui);
        game->run();
        if(board -> is_win(players[0]) || board -> is_lose(players[1])) {
        wins1++;
        }else if(board -> is_win(players[1]) || board -> is_lose(players[0])) {
        wins2++;
        }else {
        draws++;
        }
        if(game) delete game;
        if(board) delete board;
    }

    if(ui) delete ui;
    if(players) {
        for(int i = 0; i < 2; ++i)
            delete players[i];
        delete[] players;
    }

    double p1, p2, p_draw;
    p1 = wins1; p1 /= N; p1 *= 100;
    p2 = wins2; p2 /= N; p2 *= 100;
    p_draw = draws; p_draw /= N; p_draw *= 100;
    cout <<  fixed << setprecision(2);

    // redirects input back to terminal or back to your default
    std::cout.rdbuf(original_cout_buffer);
    file.close(); 

    cout << "\n=== Finals results ===\n";
    cout << "player 1 wins : " << wins1 << " (" << p1 << ")%\n";
    cout << "player 2 wins : " << wins2 << " (" << p2 << ")%\n";
    cout << "draws : " << draws << " (" << p_draw << ")%\n";
} 

int displayMainMenu() {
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
int main() {   
    
    int N; 
    cout << "How many matches will our statistic have ?\n";
    cin >> N;
    int gameId = displayMainMenu();

    switch(gameId) {
        case 1:
            run_colosseum<TTTInfinityBoard, TTTInfinityUI, char>(N);
            break;
        case 2:
            run_colosseum<TTTWordBoard, TTTWordUI, char>(N);
            break;
        case 3:
            run_colosseum<TTTMisereBoard, TTTMemoryUI, char>(N);
            break;
        case 4:
            run_colosseum<SUSBoard, SUSUI, char>(N);
            break;
        case 5:
            // Numerical Tic-Tac-Toe
            run_colosseum<TTTNumBoard, TTTNumUI, int>(N);
            break;
        case 6:
            // Pyramid Tic-Tac-Toe game
            run_colosseum<TTTPyramidBoard, TTTPyramidUI, char>(N);
            break;
        case 7:
            // 5x5 Tic-Tac-Toe game
            run_colosseum<TTT5x5Board, TTT5x5UI, char>(N);
            break;
        case 8:
            // Connect 4 game
            run_colosseum<Connect4Board, Connect4UI, char>(N);
            break;
        case 9:
            // Diamond Tic-Tac-Toe game
            run_colosseum<TTTDiamondBoard, TTTDiamondUI, char>(N);
            break;
      case 10:
          // Memory Tic_Tac_Toe game
            run_colosseum<TTTMemoryBoard, TTTMemoryUI, char>(N);
          break;
        case 11:
            // Obstacles Tic-Tac-Toe game
            run_colosseum<TTTObstaclesBoard, TTTObstaclesUI, char>(N);
            break;
        case 12:
            // 4x4 Tic-Tac-Toe
            run_colosseum<TTT4x4Board, TTT4x4UI, char> (N);
            break;
        case 13:
            // Ultimate Tic-Tac-Toe
            run_colosseum<TTTUltimateBoard, TTTInfinityUI, char> (N);
            break;
        default:
            cout << "\nThis game is not implemented yet. Please try again." << endl;
            break;
    }
}
