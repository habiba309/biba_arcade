#include "games/ttt_pyramid/TTTPyramidBoard.h"

TTTPyramidBoard::TTTPyramidBoard() : Board<char>(3, 5) {
    // Initialize all cells with blank_symbol
    for (auto& row : board)
        for (auto& cell : row)
            cell = blank_symbol;
}

bool TTTPyramidBoard::valid_move(Move<char>* move) {
    int x = move->get_x();
    int y = move->get_y();
    if (x < 0 || x >= rows || y < 0 || y >= columns) return false;

    // Check for pyramid shape
    // We'll be represnting the pyramid geometry in the following way:
    /*      0  1  2  3  4
        0         x
        1      x  x  x
        2   x  x  x  x  x
        Cells:  (0, 2), (1, 1), (1, 2), (1, 3), 
                (2, 0), (2, 1), (2, 2), (2, 3), (2, 4)
    */

    if(x == 0 && y != 2) return false;
    if(x == 1 && (y < 1 || y > 3)) return false;
    // The last condition is already checked

    if (board[x][y] == blank_symbol) return true;
    return false;
}

bool TTTPyramidBoard::update_board(Move<char>* move) {
    int x = move->get_x();
    int y = move->get_y();
    char mark = move->get_symbol();

    if(mark == 1) {
        if(x >= 0 && x < rows && y >= 0 && y < columns && board[x][y] != blank_symbol && (x != 0 || y == 2) && (x != 1 || (y >= 1 && y <= 3))) {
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

bool TTTPyramidBoard::is_win(Player<char>* player) {
    const char sym = player->get_symbol();
    
    auto is_winning_line = [&](int r1, int c1, int r2, int c2, int r3, int c3) {
        return board[r1][c1] == sym && board[r2][c2] == sym && board[r3][c3] == sym;
    };

    // Check the middle row
    if(is_winning_line(1, 1, 1, 2, 1, 3)) return true;

    // Check the bottom row
    if( is_winning_line(2, 0, 2, 1, 2, 2) || 
        is_winning_line(2, 1, 2, 2, 2, 3) ||
        is_winning_line(2, 2, 2, 3, 2, 4)) return true;

    // Check the middle column
    if(is_winning_line(0, 2, 1, 2, 2, 2)) return true;

    // Check the main diagonal
    if(is_winning_line(0, 2, 1, 3, 2, 4)) return true;

    // Check the anti-diagonal
    if(is_winning_line(0, 2, 1, 1, 2, 0)) return true;

    return false;
}

bool TTTPyramidBoard::is_lose(Player<char>* player) {
    // We always return false here as losing is not explicitly defined in Tic-Tac-Toe Pyramid
    // A player only wins; the other does not "lose" in the traditional sense.
    // The game continues until someone wins.
    return false;
}

bool TTTPyramidBoard::is_draw(Player<char>* player) {
    // In Pyramid Tic-Tac-Toe, a draw occurs when the board is full without any player losing
    return n_moves == 9 && !is_win(player);
}

bool TTTPyramidBoard::game_is_over(Player<char>* player) {
    return is_draw(player) || is_win(player);
}

