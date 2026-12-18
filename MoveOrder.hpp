#pragma once
#include <climits>
#include <cmath>
#include <utility>
#include <vector>
#include "Eval.hpp"
#include "Search.hpp"
#include "chess.hpp"


/*

Ballright guys, we're gonna have a few ways that we're gonna order the moves.
(THESE ARE RANKED)
1. Captures
2. Pawn promotion
3. Checks
4. Moving to square controlled by enemy (BAD)

*/

static const int PVBonus = 500;
static const int captureBonus = 100;
static const int promotionBonus = 80;
static const int checkBonus = 30;

int scoreMove(Board& board, Move& move, const Move& TTMove) {
    int score = 0;

    //For PV Move
    if (TTMove == move && TTMove != Move::NULL_MOVE) {
        score += PVBonus;
    }

    //Get if it's a capture
    if (board.isCapture(move)) {
        score += captureBonus;
    }

    //Now for the promotion
    if (move.typeOf() == chess::Move::PROMOTION) {
        score += promotionBonus;
    }

    board.makeMove(move);

    //Get if it's check
    if (board.inCheck()) {
        score += checkBonus;
    }

    //Unmake the move, otherwise a whole lot of shii will go down D:
    board.unmakeMove(move);

    return score;
}

void swapMoves(Movelist& moves, int i, int j) {
    Move temp = moves[i];
    moves[i] = moves[j];
    moves[j] = temp;
}

void reorderMovelist(Movelist& moves, std::vector<int>& scores, int currentIndex) {
    Move bestMove;
    int bestScore = -INT_MAX;
    int bestIndex = 0;
    for (int i=currentIndex;i<scores.size();++i) {
        if (scores[i] > bestScore) {
            bestScore = scores[i];
            bestMove = moves[i];
            bestIndex = i;
        }
    }
    std::swap(scores[currentIndex], scores[bestIndex]);
    swapMoves(moves, currentIndex, bestIndex);
    if (!(bestMove == moves[currentIndex])) {
        std::cout << uci::moveToUci(moves[currentIndex]) << " ";
        std::cout << uci::moveToUci(bestMove);
        assert(bestMove == moves[currentIndex]);
        std::abort();
    }
}

std::vector<int> generateMoveScores(Board& board, const Move& TTMove) {
    Movelist moves;
    chess::movegen::legalmoves(moves, board);
    int moveCount = moves.size();
    std::vector<int> moveScores(moveCount);

    //Score em up
    for (int i=0;i<moveCount;i++) {
        moveScores[i] = scoreMove(board, moves[i], TTMove);
    }
    return moveScores;

}