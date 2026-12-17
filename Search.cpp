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

const uint8_t TABLE_SIZE = 8;

TT table = TT(TABLE_SIZE);

struct MoveScorePair {
    Move move;
    int score;
    MoveScorePair(Move m, int s) : move(m), score(s) {}
};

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
int negamax(Board& board, int depth, int alpha=-INF, int beta=INF) {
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
    }

    if (bestScore <= alpha) {
        table.addEntry(TTEntry(hash, bestMove, depth, bestScore, UPPERBOUND));
    } else {
        table.addEntry(TTEntry(hash, bestMove, depth, bestScore, EXACT));
    }

    return bestScore;
}

//Iterative deepening
MoveScorePair findBestMove(Board& board, int maxDepth=4) {
    Move bestMove = Move::NULL_MOVE;
    int depth = 1; 
    int bestScore;

    Movelist moves;
    movegen::legalmoves(moves, board);
    if (moves.empty()) {
        return MoveScorePair(Move::NO_MOVE, board.inCheck() ? -MATE_SCORE : 0);
    }

    for (int i=0;i<maxDepth;++i) {
        Move currentBestMove = Move::NULL_MOVE;
        int alpha = -INF;
        int beta = INF;

        if (bestMove != Move::NULL_MOVE) {
            for (int i=1;i<moves.size();++i) {
                if (bestMove == moves[i]) {
                    std::swap(moves[0], moves[i]);
                    break;
                }
            }
        }

        for (Move& move : moves) {
            board.makeMove(move);
            int eval = -negamax(board, i+1, -beta, -alpha);
            if (eval > alpha) {
                alpha = eval;
                currentBestMove = move;
            }
            board.unmakeMove(move);

        }
        bestScore = alpha;
        bestMove = currentBestMove;
    }
    return MoveScorePair(bestMove, bestScore);
}

const int MAX_DEPTH = 6;

int main() {
    Stopwatch stopwatch;
    

    Board board = Board(testFEN);
    stopwatch.start();
    //int eval = negamax(board, 6 + 1);
    MoveScorePair pair = findBestMove(board, MAX_DEPTH);


    auto ms_elapsed = stopwatch.elapsed();
    std::cout << "Best move: " << uci::moveToSan(board, pair.move) << ".\n";
    std::cout << "Engine's eval: " << pair.score << ".\n";
    std::cout << "Milliseconds elapsed: " << ms_elapsed << "ms.\n";
    std::cout << "Table filled: " << table.getPercentageFilled() << "%";
}