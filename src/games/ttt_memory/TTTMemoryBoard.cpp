#include "games/ttt_memory/TTTMemoryBoard.h"

TTTMemoryBoard::TTTMemoryBoard() : Board<char>(3, 3) {
    // Initialize all cells with blank_symbol
    for (auto& row : board)
        for (auto& cell : row)
            cell = blank_symbol;
}

bool TTTMemoryBoard::valid_move(Move<char>* move) {
    int x = move->get_x();
    int y = move->get_y();
    if (x < 0 || x >= rows || y < 0 || y >= columns) return false;
    if (board[x][y] == blank_symbol) return true;
    return false;
}

bool TTTMemoryBoard::update_board(Move<char>* move) {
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

bool TTTMemoryBoard::is_win(Player<char>* player) {
    const char sym = player->get_symbol();

    auto all_equal = [&](char a, char b, char c) {
        char ua = toupper(a);
        char ub = toupper(b);
        char uc = toupper(c);
        return ua == ub && ub == uc && ua != blank_symbol;
    };

    // Check rows and columns
    for (int i = 0; i < rows; ++i) {
        if ((all_equal(board[i][0], board[i][1], board[i][2]) && toupper(board[i][0]) == sym) ||
            (all_equal(board[0][i], board[1][i], board[2][i]) && toupper(board[0][i]) == sym))
            return true;
    }

    // Check diagonals
    if ((all_equal(board[0][0], board[1][1], board[2][2]) && toupper(board[1][1]) == sym) ||
        (all_equal(board[0][2], board[1][1], board[2][0]) && toupper(board[1][1]) == sym))
        return true;

    return false;
}

bool TTTMemoryBoard::is_lose(Player<char>* player) {
    // We always return false here as losing is not explicitly defined in Tic-Tac-Toe Memory
    // A player only wins; the other does not "lose" in the traditional sense.
    // The game continues until someone wins.
    return false;
}

bool TTTMemoryBoard::is_draw(Player<char>* player) {
    return (n_moves == 9 && !is_win(player));
}

bool TTTMemoryBoard::game_is_over(Player<char>* player) {
    return is_win(player) || is_draw(player);
}
