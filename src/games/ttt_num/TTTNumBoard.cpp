#include "games/ttt_num/TTTNumBoard.h"

TTTNumBoard::TTTNumBoard() : Board<int>(3, 3) {
    // Initialize all cells with blank_symbol
    for (auto& row : board)
        for (auto& cell : row)
            cell = blank_symbol;
}

bool TTTNumBoard::valid_move(Move<int>* move) {
    int x = move->get_x();
    int y = move->get_y();
    if (x < 0 || x >= rows || y < 0 || y >= columns) return false;
    if (board[x][y] == blank_symbol) return true;
    return false;
}

bool TTTNumBoard::update_board(Move<int>* move) {
    int x = move->get_x();
    int y = move->get_y();
    int mark = move->get_symbol();

    if(mark == 10) {
        if(x >= 0 && x < rows && y >= 0 && y < columns && board[x][y] != blank_symbol) {
            board[x][y] = blank_symbol;
            n_moves--;
            return true;
        }
        return false;
    }

    // Validate move and apply if valid
    if (!valid_move(move)) return false;

    // If the move is valid and we do not wish to apply it now we return true
    if (mark == 0) return true;

    // Apply new move
    n_moves++;
    board[x][y] = mark;
 
    return true;
}

bool TTTNumBoard::is_win(Player<int>* player) {
    // Check rows and columns
    for (int i = 0; i < rows; ++i) {
        if ((((board[i][0] + board[i][1] + board[i][2]) == 15) && 
            (board[i][0] != blank_symbol && board[i][1] != blank_symbol && board[i][2] != blank_symbol)) ||
            (((board[0][i] + board[1][i] + board[2][i]) == 15) && 
            (board[0][i] != blank_symbol && board[1][i] != blank_symbol && board[2][i] != blank_symbol)))
            return true;
    }

    // Check diagonals
    if ((((board[0][0] + board[1][1] + board[2][2]) == 15) && 
        (board[0][0] != blank_symbol && board[1][1] != blank_symbol && board[2][2] != blank_symbol)) ||
        (((board[0][2] + board[1][1] + board[2][0]) == 15) && 
        (board[0][2] != blank_symbol && board[1][1] != blank_symbol && board[2][0] != blank_symbol)))
        return true;

    return false;
}

bool TTTNumBoard::is_lose(Player<int>* player) {
    // Player loses if the opponent has a winning line (sum = 15)
    return false;
}

bool TTTNumBoard::is_draw(Player<int>* player) {
    //If all moves have been made and no one won it's a draw
    return n_moves == rows * columns && !is_win(player);
}

bool TTTNumBoard::game_is_over(Player<int>* player) {
    return is_win(player) || is_draw(player);
}