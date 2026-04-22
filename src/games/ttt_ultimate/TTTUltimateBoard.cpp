#include "games/ttt_ultimate/TTTUltimateBoard.h"

TTTUltimateBoard::TTTUltimateBoard() : Board<char>(9, 9) {
    // Initialize all cells with blank_symbol
    for (auto& row : board)
        for (auto& cell : row)
            cell = blank_symbol;

    // Initialize main_board to track sub-board winners
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            main_board[i][j] = blank_symbol;
}

bool TTTUltimateBoard::valid_move(Move<char>* move) {
    int x = move->get_x();
    int y = move->get_y();
    if (x < 0 || x >= rows || y < 0 || y >= columns) return false;

    // Check if the corresponding sub-board is still playable
    int sub_row = x / 3;
    int sub_col = y / 3;
    
    if(board[x][y] == blank_symbol && main_board[sub_row][sub_col] == blank_symbol) return true;

    return false;
}

bool TTTUltimateBoard::update_board(Move<char>* move) {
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

    int sub_row = x / 3;
    int sub_col = y / 3;

    // Check if the sub-board has a winner or is a draw
    char status = check_sub_board_status(sub_row * 3, sub_col * 3);
    main_board[sub_row][sub_col] = status;

    if(status != '.') {
        sub_boards_completed++;
        for(int i = sub_row * 3; i < sub_row * 3 + 3; ++i) {
            for(int j = sub_col * 3; j < sub_col * 3 + 3; ++j) {
                board[i][j] = status;
            }
        }
    }

    return true;
}

char TTTUltimateBoard::check_sub_board_status(int start_row, int start_col) {
    // Check rows and columns for a win
    for (int i = 0; i < 3; ++i) {
        if (board[start_row + i][start_col] != blank_symbol &&
            board[start_row + i][start_col] == board[start_row + i][start_col + 1] &&
            board[start_row + i][start_col] == board[start_row + i][start_col + 2]) {
            return board[start_row + i][start_col];
        }
        if (board[start_row][start_col + i] != blank_symbol &&
            board[start_row][start_col + i] == board[start_row + 1][start_col + i] &&
            board[start_row][start_col + i] == board[start_row + 2][start_col + i]) {
            return board[start_row][start_col + i];
        }
    }

    // Check diagonals for a win
    if (board[start_row][start_col] != blank_symbol &&
        board[start_row][start_col] == board[start_row + 1][start_col + 1] &&
        board[start_row][start_col] == board[start_row + 2][start_col + 2]) {
        return board[start_row][start_col];
    }
    if (board[start_row][start_col + 2] != blank_symbol &&
        board[start_row][start_col + 2] == board[start_row + 1][start_col + 1] &&
        board[start_row][start_col + 2] == board[start_row + 2][start_col]) {
        return board[start_row][start_col + 2];
    }

    // Check for draw or ongoing
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            if (board[start_row + i][start_col + j] == blank_symbol)
                return blank_symbol; // Still ongoing

    return 'D'; // Draw
}

bool TTTUltimateBoard::is_win(Player<char>* player) {
    const char sym = player->get_symbol();
    
    for(int i = 0; i < 3; ++i) {
        // Check rows
        if(main_board[i][0] == sym && main_board[i][1] == sym && main_board[i][2] == sym)
            return true;
        // Check columns
        if(main_board[0][i] == sym && main_board[1][i] == sym && main_board[2][i] == sym)
            return true;
    }

    // Check diagonals
    if(main_board[0][0] == sym && main_board[1][1] == sym && main_board[2][2] == sym)
        return true;
    if(main_board[0][2] == sym && main_board[1][1] == sym && main_board[2][0] == sym)
        return true;

    return false;
}

bool TTTUltimateBoard::is_lose(Player<char>* player) {
    // We always return false here as losing is not explicitly defined in Tic-Tac-Toe Ultimate
    // A player only wins; the other does not "lose" in the traditional sense.
    // The game continues until someone wins.
    return false;
}

bool TTTUltimateBoard::is_draw(Player<char>* player) {
    // In Ultimate Tic-Tac-Toe, a draw occurs when the board is full without any player winning
    return sub_boards_completed == 9 && !is_win(player);
}

bool TTTUltimateBoard::game_is_over(Player<char>* player) {
    return is_draw(player) || is_win(player);
}