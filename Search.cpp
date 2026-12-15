#include "Eval.hpp"
#include "Stopwatch.hpp"
#include "chess.hpp"
#include <climits>
#include <string>

using namespace stopwatch;

const int INF = INT_MAX;

const std::string testFEN = "rnb1kbnr/pp2pppp/2pq4/3pP3/3P4/8/PPP2PPP/RNBQKBNR w KQkq - 1 4";

float qSearch(Board board, float alpha=-INF, float beta=INF) {
    //Stand pat bc f it why not
    float staticEval = evalBoard(board);
    float bestScore = staticEval;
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
        float score = -qSearch(board, -beta, -alpha);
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

float negamax(Board board, int depth, float alpha=-INF, float beta=INF) {
    //I have no idea how ts works, just copied it off CPW.
    if (depth == 0) {
        return qSearch(board);
    }
    Movelist moves;
    chess::movegen::legalmoves(moves, board);
    float bestScore = -INF;
    for (const Move& move : moves) {
        board.makeMove(move);
        float score = -negamax(board, depth-1, -beta, -alpha);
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

int main() {
    Stopwatch stopwatch;
    stopwatch.start();

    Board board = Board(testFEN);
    int eval = negamax(board, 5);

    auto ms_elapsed = stopwatch.elapsed();
    std::cout << "Engine's eval: " << eval << ".\n";
    std::cout << "Milliseconds elapsed: " << ms_elapsed << "ms.\n";
}