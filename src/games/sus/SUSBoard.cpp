#include "games/sus/SUSBoard.h"

SUSBoard::SUSBoard() : Board<char>(3, 3) {
    // Initialize all cells with blank_symbol
    for (auto& row : board)
        for (auto& cell : row)
            cell = blank_symbol;
}

bool SUSBoard::valid_move(Move<char>* move) {
    int x = move->get_x();
    int y = move->get_y();
    if (x < 0 || x >= rows || y < 0 || y >= columns) return false;
    if (board[x][y] == blank_symbol) return true;
    return false;
}

bool SUSBoard::update_board(Move<char>* move) {
    int x = move->get_x();
    int y = move->get_y();
    char mark = move->get_symbol();

    if(mark == 1) {
        if(x >= 0 && x < rows && y >= 0 && y < columns && board[x][y] != blank_symbol) {
            // Before removing, check if this piece formed any sequences and deduct score
            char current_val = board[x][y];
            int sequences_found = 0;

            // Rows
            if(board[x][0] == board[x][2] && board[x][0] == 'S' && board[x][1] == 'U') sequences_found++;
            // Columns
            if(board[0][y] == board[2][y] && board[0][y] == 'S' && board[1][y] == 'U') sequences_found++;
            // Main diagonal
            if(x == y && board[0][0] == board[2][2] && board[0][0] == 'S' && board[1][1] == 'U') sequences_found++;
            // Anti diagonal
            if((x + y == 2) && board[0][2] == board[2][0] && board[0][2] == 'S' && board[1][1] == 'U') sequences_found++;

            // Revert score
            if (current_val == 'S') score_S -= sequences_found;
            else score_U -= sequences_found;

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

    // Count the number of "SUS" containing the letter at position (x, y)
    // then update the score of the last player

    // Rows
    if(board[x][0] == board[x][2] && board[x][0] == 'S' && board[x][1] == 'U') {
        if(mark == 'S') score_S++;
        else score_U++;
    }

    // Columns
    if(board[0][y] == board[2][y] && board[0][y] == 'S' && board[1][y] == 'U') {
        if(mark == 'S') score_S++;
        else score_U++;
    }

    // Main diagonal
    if(x == y && board[0][0] == board[2][2] && board[0][0] == 'S' && board[1][1] == 'U') {
        if(mark == 'S') score_S++;
        else score_U++;        
    }

    // Seconday diagonal
    if((x + y == 2) && board[0][2] == board[2][0] && board[0][2] == 'S' && board[1][1] == 'U') {
        if(mark == 'S') score_S++;
        else score_U++;       
    }

    return true;
}

bool SUSBoard::is_win(Player<char>* player) {
    // Return false if the game is not over, otherwise check if player has a better score than his opponent
    if(n_moves != rows * columns) return false;

    // If tie return false
    if(score_S == score_U) return false;

    int score = 0;

    // Get the score of the current player
    if(player -> get_symbol() == 'S') score = score_S;
    else score = score_U;

    // Get the score of the other player
    int other_score = 0;

    if(score == score_S) other_score = score_U;
    else other_score = score_S;
    
    if(score > other_score) return true;

    return false;
}

bool SUSBoard::is_lose(Player<char>* player) {
    // Return false if the game is not over, otherwise check if player has a better score than his opponent
    if(n_moves != rows * columns) return false;

    // If tie return false
    if(score_S == score_U) return false;

    int score = 0;

    // Get the score of the current player
    if(player -> get_symbol() == 'S') score = score_S;
    else score = score_U;

    // Get the score of the other player
    int other_score = 0;

    if(score == score_S) other_score = score_U;
    else other_score = score_S;
    
    if(score < other_score) return true;

    return false;
}

bool SUSBoard::is_draw(Player<char>* player) {
    // In SUS, a draw occurs when the board is full without any player losing
    return (n_moves == rows * columns) && !is_lose(player) && !is_win(player);
}

bool SUSBoard::game_is_over(Player<char>* player) {
    // returns true if a move has been made in every cell
    return n_moves == rows * columns;
}

