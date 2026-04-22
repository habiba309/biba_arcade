#include "games/ttt_misere/TTTMisereBoard.h"

TTTMisereBoard::TTTMisereBoard() : Board<char>(3, 3) {
    // Initialize all cells with blank_symbol
    for (auto& row : board)
        for (auto& cell : row)
            cell = blank_symbol;
}

bool TTTMisereBoard::valid_move(Move<char>* move) {
    int x = move->get_x();
    int y = move->get_y();
    if (x < 0 || x >= rows || y < 0 || y >= columns) return false;
    if (board[x][y] == blank_symbol) return true;
    return false;
}

bool TTTMisereBoard::update_board(Move<char>* move) {
    int x = move->get_x();
    int y = move->get_y();
    char mark = move->get_symbol();

    if(mark == 1) {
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

bool TTTMisereBoard::is_win(Player<char>* player) {
    // We always return false here as winning is not explicitly defined in Tic-Tac-Toe Misere
    // A player only loses; the other does not "win" in the traditional sense.
    // The game continues until someone loses.
    return false;
}

bool TTTMisereBoard::is_lose(Player<char>* player) {
    const char sym = player->get_symbol();
    
    auto all_equal = [&](char a, char b, char c) {
        return a == b && b == c && a != blank_symbol;
    };

    // Check rows and columns
    for (int i = 0; i < rows; ++i) {
        if ((all_equal(board[i][0], board[i][1], board[i][2]) && board[i][0] == sym) ||
            (all_equal(board[0][i], board[1][i], board[2][i]) && board[0][i] == sym))
            return true;
    }

    // Check diagonals
    if ((all_equal(board[0][0], board[1][1], board[2][2]) && board[1][1] == sym) ||
        (all_equal(board[0][2], board[1][1], board[2][0]) && board[1][1] == sym))
        return true;

    return false;
}

bool TTTMisereBoard::is_draw(Player<char>* player) {
    // In Misere Tic-Tac-Toe, a draw occurs when the board is full without any player losing
    return n_moves == rows * columns && !is_lose(player);
}

bool TTTMisereBoard::game_is_over(Player<char>* player) {
    return is_lose(player) || is_draw(player) || is_win(player);
}

