#pragma once

#include "core/BoardGame_Classes.h"
#include <vector>

/**
 * @brief Generates a list of all possible valid moves for a given player.
 *
 * This function works by trying to place an "empty" symbol (T(0)) in every
 * possible cell.
 *
 * For boards like TTTInfinity, update_board(move_with_empty_symbol) is
 * designed to be a "check-only" operation.
 * It returns true if the move is valid (by calling valid_move) but
 * *before* any side effects (like updating move_history) occur.
 *
 * If the check is successful, we then create and store a new Move
 * object with the *actual* player's symbol for that valid location.
 *
 * @tparam T The type of the symbol used on the game board (e.g., char, int).
 * @param board A pointer to the current game board state.
 * @param player A pointer to the player for whom to generate moves.
 * @return A `std::vector<Move<T>*>` containing all valid moves.
 * @note The caller is responsible for deleting the Move pointers in the returned vector.
 */
template<typename T>
std::vector<Move<T>*> generate_all_valid_moves(Board<T>* board, Player<T>* player) {
    std::vector<Move<T>*> valid_moves;
    int rows = board->get_rows();
    int columns = board->get_columns();
    T playerSymbol = player->get_symbol();

    // T(0) is a "check-only" symbol. update_move() should confirm this by doing `if(mark == 0)`.
    T emptySymbol = T(0);

    for(int x = 0; x < rows; ++x) {
        for(int y = 0; y < columns; ++y) {
            // First we create a "check-only" move
            Move<T>* checkMove = new Move<T>(x, y, emptySymbol);

            // This will check the move and return true without any side effects.
            if(board->update_board(checkMove)) {
                valid_moves.push_back(new Move<T>(x, y, playerSymbol));
            }

            delete checkMove;
        }
    }

    return valid_moves;
}