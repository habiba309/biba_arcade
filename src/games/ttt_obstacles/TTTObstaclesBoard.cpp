#include "games/ttt_obstacles/TTTObstaclesBoard.h"

TTTObstaclesBoard::TTTObstaclesBoard() : Board<char>(6, 6) {
    // Initialize all cells with blank_symbol
    for (auto& row : board)
        for (auto& cell : row)
            cell = blank_symbol;
}

bool TTTObstaclesBoard::valid_move(Move<char>* move) {
    int x = move->get_x();
    int y = move->get_y();
    if (x < 0 || x >= rows || y < 0 || y >= columns) return false;
    if (board[x][y] == blank_symbol) return true;
    return false;
}

bool TTTObstaclesBoard::update_board(Move<char>* move) {
    int x = move->get_x();
    int y = move->get_y();
    char mark = move->get_symbol();

    // Validate move and apply if valid
    if (!valid_move(move)) return false;

    // If the move is valid and we do not wish to apply it now we return true
    if (mark == 0) return true;

    // Apply new move
    player_moves++;
    n_moves++;
    board[x][y] = mark;

    if(player_moves % 2 == 0)
        add_obstacles();

    return true;
}

void TTTObstaclesBoard::add_obstacles() {
    vector<pair <int, int>> empty_cells;
    for(int i = 0; i < rows; ++i) {
        for(int j = 0; j < columns; ++j) {
            if(board[i][j] == blank_symbol)
                empty_cells.push_back({i, j});
        }
    }

    // Add 2 random obstacles to the board
    for(int i = 0; i < 2; ++i) {
        int cell_idx = rand() % (int)empty_cells.size();
        pair <int, int> chosen_cell = empty_cells[cell_idx];

        board[chosen_cell.first][chosen_cell.second] = obstacle_symbol;
        empty_cells.erase(empty_cells.begin() + cell_idx);

        n_moves++;
    }
}

int TTTObstaclesBoard::count_lines(char sym) {
    int line_count = 0;

    // Check rows and columns for 4 in a row
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j <= columns - 4; ++j) {
            if (board[i][j] == sym && board[i][j + 1] == sym && board[i][j + 2] == sym && board[i][j + 3] == sym)
                line_count++;
            if (board[j][i] == sym && board[j + 1][i] == sym && board[j + 2][i] == sym && board[j + 3][i] == sym)
                line_count++;
        }
    }

    // Check diagonals for 4 in a row
    for (int i = 0; i <= rows - 4; ++i) {
        for (int j = 0; j <= columns - 4; ++j) {
            if (board[i][j] == sym && board[i + 1][j + 1] == sym && board[i + 2][j + 2] == sym && board[i + 3][j + 3] == sym)
                line_count++;
            if (board[i][j + 3] == sym && board[i + 1][j + 2] == sym && board[i + 2][j + 1] == sym && board[i + 3][j] == sym)
                line_count++;
        }
    }

    return line_count;
}

bool TTTObstaclesBoard::is_win(Player<char>* player) {
    return count_lines(player->get_symbol()) >= 1;
}

bool TTTObstaclesBoard::is_lose(Player<char>* player) {
    // We always return false here as losing is not explicitly defined in Tic-Tac-Toe Infinity
    // A player only wins; the other does not "lose" in the traditional sense.
    // The game continues until someone wins.
    return false;
}

bool TTTObstaclesBoard::is_draw(Player<char>* player) {
    // In Obstacles Tic-Tac-Toe, a draw occurs when the board is full without any player losing
    return n_moves == rows * columns && !is_lose(player) && !is_win(player);
}

bool TTTObstaclesBoard::game_is_over(Player<char>* player) {
    return is_lose(player) || is_draw(player) || is_win(player);
}

