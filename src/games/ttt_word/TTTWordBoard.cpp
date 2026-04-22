#include "games/ttt_word/TTTWordBoard.h"
#include <fstream>

TTTWordBoard::TTTWordBoard() : Board<char>(3, 3) {
    // Initialize all cells with blank_symbol
    for (auto& row : board)
        for (auto& cell : row)
            cell = blank_symbol;

    load_dictionary("res/dic.txt");
}

void TTTWordBoard::load_dictionary(const std::string& filename) {
    std::ifstream file(filename);
    std::string word;

    if(file.is_open()) {
        while(file >> word) {
            dictionary.insert(word);
        }
    }
    else {
        std::cerr << "Error. Could not load dictionary.\n";
    }
}

bool TTTWordBoard::valid_move(Move<char>* move) {
    int x = move->get_x();
    int y = move->get_y();
    if(x < 0 || x >= rows || y < 0 || y >= columns) return false;
    if(board[x][y] == blank_symbol) return true;
    return false;
}

bool TTTWordBoard::update_board(Move<char>* move) {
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
    if(!valid_move(move)) return false;

    // If the move is valid and we do not wish to apply it now we return true
    if(mark == 0) return true;

    // Apply new move
    n_moves++;
    board[x][y] = mark;

    return true;
}

bool TTTWordBoard::is_win(Player<char>* player) {
    /**
     * @brief Checks if a word in a line exist in the dictionary.
     * @param a, b, c the characters of the word in the line respectively.
     * @return True if the current word in the line exists in the dictionary, False otherwise.
     */

     // these two conditions prevent is_win() from returning true
     // when it isn't player's turn
     if(((n_moves & 1) == 1) && player -> get_symbol() != '1') return false;
     if(((n_moves & 1) == 0) && player -> get_symbol() != '2') return false;

    auto is_winning_line = [&](char a, char b, char c) -> bool {
        if(a == blank_symbol || b == blank_symbol || c == blank_symbol) return false;

        std::string word_forward;
        word_forward += a;
        word_forward += b;
        word_forward += c;

        std::string word_reverse;
        word_reverse += c;
        word_reverse += b;
        word_reverse += a;

        // Check BOTH directions:
        // 1. Forward (e.g., C-A-T -> CAT)
        // 2. Reverse (e.g., T-A-C -> CAT) - Essential for winning Bottom-to-Top or Right-to-Left
        return  (dictionary.find(word_forward) != dictionary.end()) || 
                (dictionary.find(word_reverse) != dictionary.end());
    };

    // Check rows and columns
    for (int i = 0; i < rows; ++i) {
        if ((is_winning_line(board[i][0], board[i][1], board[i][2]) ||
            (is_winning_line(board[0][i], board[1][i], board[2][i])))) return true;
    }

    // Check diagonals
    if ((is_winning_line(board[0][0], board[1][1], board[2][2]) ||
        (is_winning_line(board[0][2], board[1][1], board[2][0])))) return true;

    return false;
}

bool TTTWordBoard::is_lose(Player<char>* player) {
    // We always return false here as losing is not explicitly defined in Tic-Tac-Toe Word
    // A player only wins; the other does not "lose" in the traditional sense.
    // The game continues until someone wins.
    return false;
}

bool TTTWordBoard::is_draw(Player<char>* player) {
    return n_moves == rows * columns && !is_win(player);
}

bool TTTWordBoard::game_is_over(Player<char>* player) {
    return is_win(player) || is_lose(player) || is_draw(player);
}