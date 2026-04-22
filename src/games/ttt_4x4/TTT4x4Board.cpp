#include "games/ttt_4x4/TTT4x4Board.h"

TTT4x4Board::TTT4x4Board() : Board<char>(4, 4) {
    // Initialize all cells with blank_symbol
    for (auto& row : board)
        for (auto& cell : row)
            cell = blank_symbol;

    // modify first and last row to match initial board
    // from the game rules
    board[0] = {'O', 'X', 'O', 'X'};
    board[3] = {'X', 'O', 'X', 'O'};
}


bool TTT4x4Board::valid_move(Move<char>* move) {
    // directional arrays from the directions Up, Down, Left, Right.
    int dx[] = {-1, 1, 0, 0};
    int dy[] = {0, 0, -1, 1};
    char mark = move->get_symbol();
    string direction = "UDLR";
    int dir = direction.find(mark);
    if(mark >= '0' && mark <= '3') {
        dir = mark - '0';
        return true;
    }
    
    // dir is the index of the direction of the player's move
    
    // this is the cell the player wants to move his token to
    int x = move->get_x() + dx[dir];
    int y = move->get_y() + dy[dir];

    if (x < 0 || x >= rows || y < 0 || y >= columns) return false;
    if (board[x][y] == blank_symbol) return true;
    return false;
}

bool TTT4x4Board::update_board(Move<char>* move) {
    int x = move->get_x();
    int y = move->get_y();
    char mark = move->get_symbol();
    int dx[] = {-1, 1, 0, 0};
    int dy[] = {0, 0, -1, 1};
    string direction = "UDLR";
    
    // Handle undo logic first (Digits '0'-'3')
    if(mark >= '0' && mark <= '3') {
        int dir = mark - '0';
        board[x][y] =  board[x + dx[dir]][y + dy[dir]];
        board[x + dx[dir]][y + dy[dir]] = blank_symbol;
        n_moves--;
        return true;
    }

    // Then validate the move
    Move<char>* test = new Move<char>(x, y, toupper(mark));
    
    if (!valid_move(test)) {
        delete test;
        return false;
    }
    delete test;

    // If the move is valid and we do not wish to apply it now we return true
    if (islower(mark)) return true; 
    
    // Apply new move
    int dir = direction.find(mark);
    n_moves++; 

    // Move the token then clear current cell
    board[x + dx[dir]][y + dy[dir]] = board[x][y];
    board[x][y] = '.';

    return true;
}

bool TTT4x4Board::is_win(Player<char>* player) {
    const char sym = player->get_symbol();

    // dx and dy are directional arrays
    // they control traversal of the grid
    // we are using them to check if three sym characters are lined up 
    // in the same row diagonal or column
    // columns, rows, diagonal one(down-right), diag two (up-right)
    // note that these are different from the other directional arrays
    int dx[] = {1, 0, 1, 1}; 
    int dy[] = {0, 1, 1, -1};

    // Check rows and columns
    for(int i = 0; i < rows; i++) {
        for(int j = 0; j < columns; j++) {
            for(int t = 0; t < 4; t++) {
                bool three = 1;
                for(int m = 0; m < 3; m++) {
                    int x = i + dx[t] * m;
                    int y = j + dy[t] * m;
                    if(x < 0 || x >= rows || y < 0 || y >= columns || board[x][y] != sym) {
                        three = 0;
                        break;
                    }
                }
                if(three) return true;
            }
        }
    }
    return false;
}

bool TTT4x4Board::is_lose(Player<char>* player) {
    // We always return false here as losing is not explicitly defined in 4x4 Tic-Tac-Toe
    // A player only wins; the other does not "lose" in the traditional sense.
    // The game continues until someone wins.
    return false;
}

bool TTT4x4Board::is_draw(Player<char>* player) {
    // In 4x4 Tic-Tac-Toe, a draw never occurs as we only move pieces around
    return false;
}

bool TTT4x4Board::game_is_over(Player<char>* player) {
    return is_lose(player) || is_draw(player) || is_win(player);
}

