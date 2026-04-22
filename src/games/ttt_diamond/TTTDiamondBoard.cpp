#include "games/ttt_diamond/TTTDiamondBoard.h"

TTTDiamondBoard::TTTDiamondBoard() : Board<char>(7, 7) {
    // Initialize all cells with blank_symbol
    for (auto& row : board)
        for (auto& cell : row)
            cell = blank_symbol;
}

bool TTTDiamondBoard::is_valid_cell(int x, int y) {
    return (abs(x - 3) + abs(y - 3) <= 3);
}

bool TTTDiamondBoard::valid_move(Move<char>* move) {
    int x = move->get_x();
    int y = move->get_y();
    if (x < 0 || x >= rows || y < 0 || y >= columns) return false;
    // Outside diamond shape
    if (!is_valid_cell(x, y)) return false; 
    if (board[x][y] == blank_symbol) return true;
    return false;
}

bool TTTDiamondBoard::update_board(Move<char>* move) {
    int x = move->get_x();
    int y = move->get_y();
    char mark = move->get_symbol();

    if(mark == 1) {
        if(x >= 0 && x < rows && y >= 0 && y < columns && board[x][y] != blank_symbol && is_valid_cell(x, y)) {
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

bool TTTDiamondBoard::is_win(Player<char>* player) {
    const char sym = player->get_symbol();
    
    // Flags for each direction, 0: Horizontal, 1: Vertical, 2: Main Diagonal, 3: Anti Diagonal
    bool has_3[4] = {false, false, false, false};
    bool has_4[4] = {false, false, false, false};

    // Check rows
    for(int r = 0; r < rows; ++r) {
        int count = 0;
        for(int c = 0; c < columns; ++c) {
            if(!is_valid_cell(r, c) || board[r][c] != sym) 
                count = 0;
            else
                count++;

            if(count >= 3) has_3[0] = true;
            if(count >= 4) has_4[0] = true;
        } 
    }

    // Check columns
    for(int c = 0; c < columns; ++c) {
        int count = 0;
        for(int r = 0; r < rows; ++r) {
            if(!is_valid_cell(r, c) || board[r][c] != sym) 
                count = 0;
            else
                count++;

            if(count >= 3) has_3[1] = true;
            if(count >= 4) has_4[1] = true;
        }
    }

    /**
     * Diamond shape:
     *      0 1 2 3 4 5 6
     * 0          X
     * 1        X X X
     * 2      X X X X X
     * 3    X X X X X X X
     * 4      X X X X X
     * 5        X X X
     * 6          X
     */
    const std::vector <vector <pair <int, int>>> main_diag = {
        {{0, 3}, {1, 4}, {2, 5}, {3, 6}},
        {{1, 3}, {2, 4}, {3, 5}},
        {{1, 2}, {2, 3}, {3, 4}, {4, 5}},
        {{2, 2}, {3, 3}, {4, 4}},
        {{2, 1}, {3, 2}, {4, 3}, {5, 4}},
        {{3, 1}, {4, 2}, {5, 3}},
        {{3, 0}, {4, 1}, {5, 2}, {6, 3}}
    };
    // Check main diagonals
    for(auto diag : main_diag) {
        int count = 0;
        for(auto [r, c] : diag) {
            if(board[r][c] != sym)
                count = 0;
            else
                count++;

            if(count >= 3) has_3[2] = true;
            if(count >= 4) has_4[2] = true;
        }
    }
    const std::vector <vector <pair <int, int>>> anti_diag = {
        {{0, 3}, {1, 2}, {2, 1}, {3, 0}},
        {{1, 3}, {2, 2}, {3, 1}},
        {{1, 4}, {2, 3}, {3, 2}, {4, 1}},
        {{2, 4}, {3, 3}, {4, 2}},
        {{2, 5}, {3, 4}, {4, 3}, {5, 2}},
        {{3, 5}, {4, 4}, {5, 3}},
        {{3, 6}, {4, 5}, {5, 4}, {6, 3}}
    };
    // Check anti diagonals
    for(auto diag : anti_diag) {
        int count = 0;
        for(auto [r, c] : diag) {
            if(board[r][c] != sym)
                count = 0;
            else
                count++;

            if(count >= 3) has_3[3] = true;
            if(count >= 4) has_4[3] = true;
        }
    }

    for(int i = 0; i < 4; ++i) {
        if(has_4[i]) {
            for(int j = 0; j < 4; ++j) {
                if(i != j && has_3[j]) return true;
            }
        }
    }

    return false;
}

bool TTTDiamondBoard::is_lose(Player<char>* player) {
    // We always return false here as losing is not explicitly defined in Tic-Tac-Toe Diamond
    // A player only wins; the other does not "lose" in the traditional sense.
    // The game continues until someone wins.
    return false;
}

bool TTTDiamondBoard::is_draw(Player<char>* player) {
    // In Misere Tic-Tac-Toe, a draw occurs when the board is full without any player losing
    return n_moves == 25 && !is_lose(player);
}

bool TTTDiamondBoard::game_is_over(Player<char>* player) {
    return is_draw(player) || is_win(player);
}