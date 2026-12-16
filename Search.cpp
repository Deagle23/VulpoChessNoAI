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
    std::vector<int> moveScores = generateMoveScores(board);
    int bestScore = -INF;

    for (int i=0;i<moveCount;i++) {
        reorderMovelist(moves, moveScores, i);
        Move move = moves[i];
        board.makeMove(move);
        int score = -negamax(board, depth-1, -beta, -alpha);
        board.unmakeMove(move);
        if (score > bestScore) {
            bestScore = score;
            if (score > alpha) {
                alpha = score;
            }
        }
        //Opponent would never allow this, prune it *snip*
        if (score > beta) {
            table.addEntry(TTEntry(hash, Move::NULL_MOVE, depth, bestScore, LOWERBOUND));
            return bestScore;
        }
    }

    if (bestScore <= alpha) {
        table.addEntry(TTEntry(hash, Move::NULL_MOVE, depth, bestScore, UPPERBOUND));
    } else {
        table.addEntry(TTEntry(hash, Move::NULL_MOVE, depth, bestScore, EXACT));
    }

    return bestScore;
}

int main() {
    Stopwatch stopwatch;
    stopwatch.start();

    Board board = Board(testFEN);
    int eval = negamax(board, 5);

    auto ms_elapsed = stopwatch.elapsed();
    std::cout << "Engine's eval: " << eval << ".\n";
    std::cout << "Milliseconds elapsed: " << ms_elapsed << "ms.\n";
    std::cout << "Table filled: " << table.getPercentageFilled() << "%";
}