/**
 * @file RandomStrategy.cpp
 * @brief Implements the simple "Random Move" AI strategy.
 */

#include "ai/RandomStrategy.h"
#include "ai/AIStrategyHelper.h"
#include <vector>

template<typename T>
Move<T>* RandomStrategy<T>::getBestMove(Board<T>* board, Player<T>* aiPlayer, Player<T>* opponentPlayer) {
    std::vector<Move<T>*> validMoves = generate_all_valid_moves(board, aiPlayer);

    if(validMoves.empty()) 
        return nullptr;

    int randomIndex = rand() % (int)validMoves.size();
    Move<T>* chosenMove = validMoves[randomIndex];

    for(int i = 0; i < (int)validMoves.size(); ++i) {
        if(i != randomIndex) 
            delete validMoves[i];
    }

    return chosenMove;
}

// We need to explicitly instantiate the template for the types we plan to use.
template class RandomStrategy<char>;