#include "games/ttt_5x5/TTT5x5Board.h"

TTT5x5Board::TTT5x5Board() : Board<char>(5, 5) {
    // Initialize all cells with blank_symbol
    for (auto& row : board)
        for (auto& cell : row)
            cell = blank_symbol;
}

bool TTT5x5Board::valid_move(Move<char>* move) {
    int x = move->get_x();
    int y = move->get_y();
    if (x < 0 || x >= rows || y < 0 || y >= columns) return false;
    if (board[x][y] == blank_symbol) return true;
    return false;
}

bool TTT5x5Board::update_board(Move<char>* move) {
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

int TTT5x5Board::count_lines(char sym) {
    int line_count = 0;

    // Check rows and columns for 3 in a row
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j <= columns - 3; ++j) {
            if (board[i][j] == sym && board[i][j + 1] == sym && board[i][j + 2] == sym)
                line_count++;
            if (board[j][i] == sym && board[j + 1][i] == sym && board[j + 2][i] == sym)
                line_count++;
        }
    }

    // Check diagonals for 3 in a row
    for (int i = 0; i <= rows - 3; ++i) {
        for (int j = 0; j <= columns - 3; ++j) {
            if (board[i][j] == sym && board[i + 1][j + 1] == sym && board[i + 2][j + 2] == sym)
                line_count++;
            if (board[i][j + 2] == sym && board[i + 1][j + 1] == sym && board[i + 2][j] == sym)
                line_count++;
        }
    }

    return line_count;
}

bool TTT5x5Board::is_win(Player<char>* player) {
    // Game ends when 24 moves have been made (one square will be empty)
    if(n_moves < 24) return false;

    char mySym = player->get_symbol();
    char oppSym = (mySym == 'X') ? 'O' : 'X';

    return count_lines(mySym) > count_lines(oppSym);
}

bool TTT5x5Board::is_lose(Player<char>* player) {
    // Game ends when 24 moves have been made (one square will be empty)
    if(n_moves < 24) return false;

    char mySym = player->get_symbol();
    char oppSym = (mySym == 'X') ? 'O' : 'X';

    return count_lines(mySym) < count_lines(oppSym);
}

bool TTT5x5Board::is_draw(Player<char>* player) {
    // Game ends when 24 moves have been made (one square will be empty)
    if(n_moves < 24) return false;

    char mySym = player->get_symbol();
    char oppSym = (mySym == 'X') ? 'O' : 'X';

    return count_lines(mySym) == count_lines(oppSym);
}

bool TTT5x5Board::game_is_over(Player<char>* player) {
    return n_moves == 24;
}

