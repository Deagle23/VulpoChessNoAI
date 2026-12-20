#pragma once

#include "Eval.hpp"
#include "MoveOrder.hpp"
#include "Stopwatch.hpp"
#include "chess.hpp"
#include <climits>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <string>
#include "TT.hpp"
#include "Utils.hpp"

//cp ./bin/UCIWrapper /Users/zhengxinliu/Documents/cutechess/bots/Newbot 

using namespace stopwatch;

const int INF = MATE_SCORE + 10000;

const std::string testFEN = "rnb1kbnr/pp2pppp/2pq4/3pP3/3P4/8/PPP2PPP/RNBQKBNR w KQkq - 1 4";

const uint16_t TABLE_SIZE = 256;

TT table = TT(TABLE_SIZE);

struct MoveScorePair {
    Move move;
    int score;
    MoveScorePair(Move m, int s) : move(m), score(s) {}
};

//For search
Stopwatch timer = Stopwatch();
bool stopSearch;
bool completedFirstSearch = false;
const int reductionAmount = 2;
//After x moves we reduce the amount
const int reductionCutoff = 8;
const int nmpReduction = 3;


//For PV display
const int MAX_PV_DISPLAY = 10;

void getPV(Board board, std::vector<Move>& PV) {
    TTEntry* entry = table.probeEntry(board.hash());
    int i = 0;
    while (entry && i < MAX_PV_DISPLAY) {
        PV.push_back(entry->bestMove);
        board.makeMove(entry->bestMove);
        entry = table.probeEntry(board.hash());
        ++i;
    }
}

void printPV(Board board, Move bestMove=Move::NULL_MOVE) {
    std::vector<Move> PV {};
    if (bestMove != Move::NULL_MOVE) {
        board.makeMove(bestMove);
        PV.push_back(bestMove);
    }
    getPV(board, PV);
    board.unmakeMove(bestMove);
    std::cout << "pv";
    for (const Move& move : PV) {
        std::cout << " " << uci::moveToUci(move) << " ";
    }
    std::cout << "\n";
}

std::vector<Move> returnPV(Board board, const Move& bestMove=Move::NULL_MOVE) {
    std::vector<Move> PV {};
    if (bestMove != Move::NULL_MOVE) {
        board.makeMove(bestMove);
        PV.push_back(bestMove);
    }
    getPV(board, PV);
    board.unmakeMove(bestMove);
    return PV;
}

struct SearchDiagnostics {
    uint64_t positionsSearched = 0;
    uint8_t depthSearched = 0;
    uint32_t timeTaken = 0;
    std::vector<Move> PV = {};
    uint32_t nps = 0; 
    uint16_t hashFull = 0;

    void reset() {
        positionsSearched = 0;
        depthSearched = 0;
        timeTaken = 0;
        PV.clear();
    }

    void update(const Board& board, const Move& bestMove) {
        PV = returnPV(board, bestMove);
        nps = positionsSearched / (static_cast<float>(timeTaken) / 1000);
        hashFull = table.getPercentageFilled() * 10;
    }
};

//Centipawns
int WINDOW_SIZE = 40;

//For stats
SearchDiagnostics diagnostics;

bool DISPLAY_STATS = true;



int qSearch(Board& board, int alpha=-INF, int beta=INF) {
    diagnostics.positionsSearched++;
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

    //No captures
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
        if (score >= beta) {
            return bestScore;
        }
    }
    return bestScore;
}



int processEval(const int& eval) {
    //If it's a mate score, we subtract eval by 1
    if (MATE_SCORE - abs(eval) < 100) {
        return (eval > 0) ? eval - 1 : eval + 1;
    } else {
        return eval;
    }
}

void printEval(int eval) {
    if (MATE_SCORE - abs(eval) < 100) {
        //std::cout << "Engine's eval: #" << MATE_SCORE - abs(eval);
        std::cout << "Engine's eval: " << eval;
    } else {
        std::cout << "Engine's eval: " << eval;
    }
    std::cout << ".\n";   
}

void clearKillers() {
    for (int ply = 0; ply < MAX_DEPTH; ++ply) {
        killers[ply][0] = Move::NULL_MOVE;
        killers[ply][1] = Move::NULL_MOVE;
    }
}


int negamax(Board& board, int depth, int alpha=-INF, int beta=INF, int timeLimit=5000, int ply=0) {
    diagnostics.positionsSearched++;
    //I have no idea how ts works, just copied it off CPW.
    if (depth <= 0 || board.isGameOver().second != GameResult::NONE) {
        return qSearch(board, alpha, beta);
        //return evalBoard(board);
    }

    if (stopSearch && completedFirstSearch) {
        return 0;
    }

    //Get OGAlpha
    int ogAlpha = alpha;

    //First, we get if a TT exists (saves us time)
    U64 hash = board.hash();
    TTEntry* entry = table.probeEntry(hash);
    Move TTMove;
    if (entry) {
        //Only use it if it's been searched to a greater or the same depth
        if (entry->depth >= depth) {
            int bestScore = entry->score;
            if (entry->type == EXACT) {
                return processEval(bestScore);
            } else if (entry->type == LOWERBOUND && bestScore >= beta) {
                return processEval(bestScore);
            } else if (entry->type == UPPERBOUND && bestScore <= alpha) {
                return processEval(bestScore);
            }
        }
        TTMove = entry->bestMove;
    }

    //Null move pruning: if it's not zugzwang, check etc. and we skip a move and it's too good, it's defo too good!
    bool nmp = (!board.inCheck() && getEgweight(board) < 0.6 && depth > nmpReduction);
    if (nmp) {
        board.makeNullMove();
        int score = -negamax(board, depth - nmpReduction, -beta, -(beta-1));
        board.unmakeNullMove();
        if (score >= beta) {
            return score;
        }
    }

    Movelist moves;
    chess::movegen::legalmoves(moves, board);
    int moveCount = moves.size();
    std::vector<int> moveScores;
    if (entry) {
        moveScores = generateMoveScores(board, entry->bestMove, ply);
    } else {
        moveScores = generateMoveScores(board, Move::NULL_MOVE, ply);
    }
        
    Move bestMove;
    int bestScore = -INF;

    for (int i=0;i<moveCount;i++) {
        reorderMovelist(moves, moveScores, i);
        const Move& move = moves[i];

        int reduction = 0;
        bool reduced = false;
        if (depth >= 3) {
            reduction = (i > reductionCutoff) ? reductionAmount : 0;
            reduced = reduction > 0;
        }

        //LMR
        board.makeMove(move);
        int score = -negamax(board, depth-1-reduction, -beta, -alpha, timeLimit, ply + 1);
        board.unmakeMove(move);

        //If it unexpectedly goes above alpha, it's worth a re-search
        if (reduced && score > alpha) {
            board.makeMove(move);
            score = -negamax(board, depth-1, -beta, -alpha, timeLimit, ply + 1);
            board.unmakeMove(move);
        } 

        if (score > bestScore) {
            bestScore = score;
            bestMove = move;
            if (score > alpha) {
                alpha = score;
            }
        }
        //Opponent would never allow this, prune it *snip*
        if (score >= beta) {
            bestMove = move;
            table.addEntry(TTEntry(hash, bestMove, depth, bestScore, LOWERBOUND));
            //Add to kill!
            if (!board.isCapture(bestMove) && move.promotionType() == PieceType::NONE) {
                addKiller(ply, bestMove);
            }
            return processEval(bestScore);
        }

        //Timeup: we return a constant to unwind ASAP
        if (stopSearch) {
            if (completedFirstSearch) {
                stopSearch = true;
                return 0;
            }
        }
        if (timer.elapsed<Stopwatch::MILLISECONDS>() >= timeLimit) {
            if (completedFirstSearch) {
                stopSearch = true;
                return 0;
            }
        }
    }

    if (bestScore <= ogAlpha) {
        table.addEntry(TTEntry(hash, bestMove, depth, bestScore, UPPERBOUND));
    } else {
        table.addEntry(TTEntry(hash, bestMove, depth, bestScore, EXACT));
    }

    return processEval(bestScore);
}

//Iterative deepening
//timeLeft is in milliseconds
MoveScorePair findBestMove(Board& board, int timeLimit, int maxDepth=MAX_DEPTH) {
    clearKillers();
    diagnostics.reset();
    completedFirstSearch = false;
    stopSearch = false;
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
        diagnostics.depthSearched += 1;

        bool PV = (i > 0);

        while (true) {
            if (i == 0) {
                alpha = 0 - aWindow;
                beta = 0 + bWindow;
            } else {
                alpha = bestScore - aWindow;
                beta = bestScore + bWindow;
            }

            currentBestEval = -INF;
            int ogAlpha = alpha;
            for (const Move& move : moves) {
                board.makeMove(move);
                int eval;
                if (PV) {
                    eval = -negamax(board, i, -bestScore, -(bestScore-1), timeLimit);
                } else {
                    eval = -negamax(board, i, -beta, -alpha, timeLimit);
                }
                board.unmakeMove(move);
                if (eval > currentBestEval) {
                    currentBestEval = eval;
                    if (eval > alpha) {
                        alpha = eval;
                    }
                    currentBestMove = move;
                }
                
                if (stopSearch && i > 0) {
                    if (DISPLAY_STATS) {
                        std::cout << "Finished search!\n";
                        std::cout << "Positions searched: " << diagnostics.positionsSearched << "\n";
                        std::cout << "Depth searched to: " << i+1 << ".\n";
                        std::cout << "Engine's best move " << uci::moveToSan(board, bestMove) << ".\n";
                        printEval(bestScore);
                        std::cout << "Table filled: " << table.getPercentageFilled() << "%\n\n";
                    }
                    //printPV(board, bestMove);
                    diagnostics.timeTaken = timeLimit;
                    diagnostics.update(board, bestMove);
                    return MoveScorePair(bestMove, bestScore);
                }

            }
            //Check if the score was within the window
            if (ogAlpha < currentBestEval && currentBestEval < beta) {
                break;
            } else {
                PV = false;
                if (PV) {
                    aWindow = bWindow = WINDOW_SIZE;
                }
                //std::cout << "\nActual score: " << currentBestEval << "\n";
                else if (currentBestEval <= ogAlpha) {
                    aWindow = std::clamp(aWindow * 2, -INF, INF);
                    //std::cout << "\nWidening alpha! New alpha window: " << aWindow << "\n";
                } else {
                    bWindow = std::clamp(bWindow * 2, -INF, INF);
                    //std::cout << "\nWidening beta! New beta window: " << bWindow << "\n";
                }
            }
        }

        bestScore = currentBestEval;
        bestMove = currentBestMove;
        completedFirstSearch = true;

        // if (DISPLAY_STATS) {
        //     std::cout << "Finished searching depth!\n";
        //     std::cout << "Positions searched: " << positionsSearched << "\n";
        //     std::cout << "Depth searched to: " << i+1 << ".\n";
        //     std::cout << "Engine's best move " << uci::moveToSan(board, bestMove) << ".\n";
        //     std::cout << "Engine's eval: " << bestScore << ".\n";
        //     std::cout << "Table filled: " << table.getPercentageFilled() << "%\n\n";
        //     //printPV(board, bestMove);
        // }
    }
    if (DISPLAY_STATS) {
        std::cout << "Positions searched: " << diagnostics.positionsSearched << "\n";
        std::cout << "Depth searched to: " << i+1 << ".\n";
        std::cout << "Engine's best move " << uci::moveToSan(board, bestMove) << ".\n";
        printEval(bestScore);
        std::cout << "Table filled: " << table.getPercentageFilled() << "%\n\n";
    }
    return MoveScorePair(bestMove, bestScore);
}



void testSearch() {
    diagnostics.positionsSearched = 0;
    Stopwatch stopwatch;
    

    Board board = Board(testFEN);
    stopwatch.start();
    //int eval = negamax(board, 6 + 1);
    MoveScorePair pair = findBestMove(board, 5000);


    auto ms_elapsed = stopwatch.elapsed();

    std::cout << "Positions searched: " << diagnostics.positionsSearched << "\n";
    std::cout << "Best move: " << uci::moveToSan(board, pair.move) << ".\n";
    std::cout << "Engine's eval: " << pair.score << ".\n";
    std::cout << "Milliseconds elapsed: " << ms_elapsed << "ms.\n";
    std::cout << "Table filled: " << table.getPercentageFilled() << "%";
}

// int main() {
//     testSearch();
// }