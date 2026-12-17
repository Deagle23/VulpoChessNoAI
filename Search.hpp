#pragma once

#include "Eval.hpp"
#include "MoveOrder.hpp"
#include "Stopwatch.hpp"
#include "chess.hpp"
#include <climits>
#include <cstddef>
#include <cstdint>
#include <string>
#include "TT.hpp"

using namespace stopwatch;

const int INF = INT_MAX;

const std::string testFEN = "rnb1kbnr/pp2pppp/2pq4/3pP3/3P4/8/PPP2PPP/RNBQKBNR w KQkq - 1 4";

const uint8_t TABLE_SIZE = 64;

TT table = TT(TABLE_SIZE);

struct MoveScorePair {
    Move move;
    int score;
    MoveScorePair(Move m, int s) : move(m), score(s) {}
};

//Centipawns
int WINDOW_SIZE = 40;

//For stats
int positionsSearched = 0;

bool DISPLAY_STATS = true;

//For search
const int MAX_DEPTH = 9;
Stopwatch timer = Stopwatch();


int qSearch(Board& board, int alpha=-INF, int beta=INF) {
    //Stand pat bc f it why not
    int staticEval = evalBoard(board);
    int bestScore = staticEval;
    if (bestScore >= beta) { 
        return bestScore;
    }
    if (bestScore > alpha) {
        alpha = bestScore;
    }

    //I have no idea how ts works, just copied it off CPW.
    Movelist moves;
    chess::movegen::legalmoves<chess::movegen::MoveGenType::CAPTURE>(moves, board);
    if (moves.empty()) {
        return staticEval;
    }
    for (const Move& move : moves) {
        board.makeMove(move);
        int score = -qSearch(board, -beta, -alpha);
        board.unmakeMove(move);
        if (score > bestScore) {
            bestScore = score;
            if (score > alpha) {
                alpha = score;
            }
        }
        //Opponent would never allow this, prune it *snip*
        if (score > beta) {
            return bestScore;
        }
    }
    return bestScore;
}


//NOTE: IMPLEMENT THE TTMOVE AS FIRST IN MOVE ORDERING, OR UR GAY
int negamax(Board& board, int depth, int alpha=-INF, int beta=INF, int timeLimit=5000) {
    //I have no idea how ts works, just copied it off CPW.
    if (depth == 0 || board.isGameOver().second != GameResult::NONE) {
        return qSearch(board);
    }

    //First, we get if a TT exists (saves us time)
    U64 hash = board.hash();
    TTEntry* entry = table.probeEntry(hash);
    Move TTMove;
    if (entry) {
        //Only use it if it's been searched to a greater or the same depth
        if (entry->depth >= depth) {
            int bestScore = entry->score;
            if (entry->type == EXACT) {
                return bestScore;
            } else if (entry->type == LOWERBOUND && bestScore >= beta) {
                return bestScore;
            } else if (entry->type == UPPERBOUND && bestScore <= alpha) {
                return bestScore;
            }
        }
        TTMove = entry->bestMove;
    }

    Movelist moves;
    chess::movegen::legalmoves(moves, board);
    int moveCount = moves.size();
    std::vector<int> moveScores;
    if (entry) {
        moveScores = generateMoveScores(board, entry->bestMove);
    } else {
        moveScores = generateMoveScores(board, Move::NULL_MOVE);
    }
        
    Move bestMove;
    int bestScore = -INF;

    for (int i=0;i<moveCount;i++) {
        reorderMovelist(moves, moveScores, i);
        const Move& move = moves[i];
        board.makeMove(move);
        int score = -negamax(board, depth-1, -beta, -alpha);
        board.unmakeMove(move);
        if (score > bestScore) {
            bestScore = score;
            bestMove = move;
            if (score > alpha) {
                alpha = score;
            }
        }
        //Opponent would never allow this, prune it *snip*
        if (score > beta) {
            bestMove = move;
            table.addEntry(TTEntry(hash, bestMove, depth, bestScore, LOWERBOUND));
            return bestScore;
        }

        //Timeup: we return a quiescence eval bc we have no more time, so we don't waste any more time searching other moves bc they might not be complete yet
        if (timer.elapsed<Stopwatch::MILLISECONDS>() >= timeLimit) {
            return qSearch(board);
        }
    }

    if (bestScore <= alpha) {
        table.addEntry(TTEntry(hash, bestMove, depth, bestScore, UPPERBOUND));
    } else {
        table.addEntry(TTEntry(hash, bestMove, depth, bestScore, EXACT));
    }

    positionsSearched += 1;

    return bestScore;
}

//Iterative deepening
//timeLeft is in milliseconds
MoveScorePair findBestMove(Board& board, int timeLimit, int maxDepth=MAX_DEPTH) {
    Move bestMove = Move::NULL_MOVE;
    int depth = 1; 
    int bestScore = -INF;

    Movelist moves;
    movegen::legalmoves(moves, board);
    if (moves.empty()) {
        return MoveScorePair(Move::NO_MOVE, board.inCheck() ? -MATE_SCORE : 0);
    }

    timer.start();
    int i;
    for (i=0;i<maxDepth;++i) {
        Move currentBestMove = Move::NULL_MOVE;

        int alpha, beta;
        //It's first search, full window

        if (bestMove != Move::NULL_MOVE) {
            for (int j=1;j<moves.size();++j) {
                if (bestMove == moves[j]) {
                    std::swap(moves[0], moves[j]);
                    break;
                }
            }
        }


        int currentBestEval;

        int aWindow, bWindow;
        
        if (i == 0) {
            aWindow = bWindow = INF;
        } else {
            aWindow = bWindow = WINDOW_SIZE;
        }

        while (true) {
            if (i == 0) {
                alpha = 0 - aWindow;
                beta = 0 + bWindow;
            } else {
                alpha = bestScore - aWindow;
                beta = bestScore + bWindow;
            }

            currentBestEval = -INF;
            for (const Move& move : moves) {
                board.makeMove(move);
                int eval = -negamax(board, i, -beta, -alpha, timeLimit);
                board.unmakeMove(move);
                if (eval > currentBestEval) {
                    currentBestEval = eval;
                    if (eval > alpha) {
                        alpha = eval;
                    }
                    currentBestMove = move;
                }
                if (timer.elapsed<Stopwatch::MILLISECONDS>() >= timeLimit && i > 0) {
                    if (DISPLAY_STATS) {
                        std::cout << "Positions searched: " << positionsSearched << "\n";
                        std::cout << "Depth searched to: " << i+1 << ".\n";
                        std::cout << "Engine's best move" << uci::moveToSan(board, bestMove) << ".\n";
                        std::cout << "Engine's eval: " << bestScore << ".\n";
                        std::cout << "Table filled: " << table.getPercentageFilled() << "%\n";
                    }
                    return MoveScorePair(bestMove, bestScore);
                }

            }
            //Check if the score was within the window
            if (alpha <= currentBestEval && currentBestEval < beta) {
                break;
            } else {
                if (currentBestEval < alpha) {
                    aWindow *= 2;
                    aWindow = std::clamp(aWindow, -INF, INF);
                } else {
                    bWindow *= 2;
                    bWindow = std::clamp(bWindow, -INF, INF);
                }
            }
        }

        bestScore = currentBestEval;
        bestMove = currentBestMove;
    }
    return MoveScorePair(bestMove, bestScore);
}

void testSearch() {
    positionsSearched = 0;
    Stopwatch stopwatch;
    

    Board board = Board(testFEN);
    stopwatch.start();
    //int eval = negamax(board, 6 + 1);
    MoveScorePair pair = findBestMove(board, 5000);


    auto ms_elapsed = stopwatch.elapsed();

    std::cout << "Positions searched: " << positionsSearched << "\n";
    std::cout << "Best move: " << uci::moveToSan(board, pair.move) << ".\n";
    std::cout << "Engine's eval: " << pair.score << ".\n";
    std::cout << "Milliseconds elapsed: " << ms_elapsed << "ms.\n";
    std::cout << "Table filled: " << table.getPercentageFilled() << "%";
}

int main() {
    testSearch();
}