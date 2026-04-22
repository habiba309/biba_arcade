#include "games/connect4/Connect4Board.h"

Connect4Board::Connect4Board() : Board<char>(6, 7) {
    // Initialize all cells with blank_symbol
    for (auto& row : board)
        for (auto& cell : row)
            cell = blank_symbol;
}

bool Connect4Board::valid_move(Move<char>* move) {
    int x = move->get_x();
    int y = move->get_y();
    if (x < 0 || x >= rows || y < 0 || y >= columns) return false;
    // Check if cell below is empty
    if (x + 1 < rows && board[x + 1][y] == blank_symbol) return false; 
    if (board[x][y] == blank_symbol) return true;
    return false;
}

bool Connect4Board::update_board(Move<char>* move) {
    int x = move->get_x();
    int y = move->get_y();
    char mark = move->get_symbol();

    // Validate move and apply if valid
    if (!valid_move(move)) return false;

    // If the move is valid and we do not wish to apply it now we return true
    if (mark == 0) return true;

    // Apply new move
    n_moves++;
    board[x][y] = mark;

    return true;
}

bool Connect4Board::is_win(Player<char>* player) {
    const char sym = player->get_symbol();
    
    // Check all possible directions for four in a row
    // Horizontal, Vertical, Diagonal (both directions)
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            // Check horizontal
            if(board[r][c] == sym) {
                if(c + 3 < columns && board[r][c + 1] == sym && board[r][c + 2] == sym && board[r][c + 3] == sym)
                    return true;
            }
            // Check vertical
            if(board[r][c] == sym) {
                if(r + 3 < rows && board[r + 1][c] == sym && board[r + 2][c] == sym && board[r + 3][c] == sym)
                    return true;
            }
            // Check diagonal (top-left to bottom-right)
            if(board[r][c] == sym) {
                if(r + 3 < rows && c + 3 < columns && board[r + 1][c + 1] == sym && board[r + 2][c + 2] == sym && board[r + 3][c + 3] == sym)
                    return true;
            }
            // Check diagonal (top-right to bottom-left)
            if(board[r][c] == sym) {
                if(r + 3 < rows && c - 3 >= 0 && board[r + 1][c - 1] == sym && board[r + 2][c - 2] == sym && board[r + 3][c - 3] == sym)
                    return true;
            }
        }
    }

    return false;
}

bool Connect4Board::is_lose(Player<char>* player) {
    // We always return false here as losing is not explicitly defined in Connect 4.
    // A player only wins; the other does not "lose" in the traditional sense.
    // The game continues until someone wins.
    return false;
}

bool Connect4Board::is_draw(Player<char>* player) {
    // In Connect 4, a draw occurs when the board is full without any player losing
    return (n_moves == rows * columns) && !is_win(player);
}

bool Connect4Board::game_is_over(Player<char>* player) {
    return is_draw(player) || is_win(player);
}

