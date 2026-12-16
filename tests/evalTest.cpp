#include "../Eval.hpp"
#include "../Stopwatch.hpp"
#include <cstddef>
#include <ostream>
#include <string>

using namespace stopwatch;

const int REPEATS = 1;

const std::string FENS[] = {
    "r6r/1b2k1bq/8/8/7B/8/8/R3K2R b KQ - 3 2",
    "8/8/8/2k5/2pP4/8/B7/4K3 b - d3 0 3",
    "r1bqkbnr/pppppppp/n7/8/8/P7/1PPPPPPP/RNBQKBNR w KQkq - 2 2",
    "r3k2r/p1pp1pb1/bn2Qnp1/2qPN3/1p2P3/2N5/PPPBBPPP/R3K2R b KQkq - 3 2",
    "2kr3r/p1ppqpb1/bn2Qnp1/3PN3/1p2P3/2N5/PPPBBPPP/R3K2R b KQ - 3 2",
    "rnb2k1r/pp1Pbppp/2p5/q7/2B5/8/PPPQNnPP/RNB1K2R w KQ - 3 9",
    "2r5/3pk3/8/2P5/8/2K5/8/8 w - - 5 4",
    "rnbq1k1r/pp1Pbppp/2p5/8/2B5/8/PPP1NnPP/RNBQK2R w KQ - 1 8",
    "r4rk1/1pp1qppp/p1np1n2/2b1p1B1/2B1P1b1/P1NP1N2/1PP1QPPP/R4RK1 w - - 0 10",
    "3k4/3p4/8/K1P4r/8/8/8/8 b - - 0 1",
    "8/8/4k3/8/2p5/8/B2P2K1/8 w - - 0 1",
    "8/8/1k6/2b5/2pP4/8/5K2/8 b - d3 0 1",
    "5k2/8/8/8/8/8/8/4K2R w K - 0 1",
    "3k4/8/8/8/8/8/8/R3K3 w Q - 0 1",
    "r3k2r/1b4bq/8/8/8/8/7B/R3K2R w KQkq - 0 1",
    "r3k2r/8/3Q4/8/8/5q2/8/R3K2R b KQkq - 0 1",
    "2K2r2/4P3/8/8/8/8/8/3k4 w - - 0 1",
    "8/8/1P2K3/8/2n5/1q6/8/5k2 b - - 0 1",
    "4k3/1P6/8/8/8/8/K7/8 w - - 0 1",
    "8/P1k5/K7/8/8/8/8/8 w - - 0 1",
    "K1k5/8/P7/8/8/8/8/8 w - - 0 1",
    "8/k1P5/8/1K6/8/8/8/8 w - - 0 1",
    "8/8/2k5/5q2/5n2/8/5K2/8 b - - 0 1"
};

void printTime(std::string processName, int timeTaken) {
    std::cout << processName << " time taken: " << timeTaken << "ns\n";
}

int evalBoardTest(chess::Board& board) {
    Stopwatch stopwatch;
    GameResult result = board.isGameOver().second;

    if (result != GameResult::NONE) {
        if (result == GameResult::DRAW) {return -CONTEMPT;}
        //Lost
        else return -MATE_SCORE;
    }   

    int score = 0;


    stopwatch.start();
    //Pure material test
    int pMaterial = 0;
    pMaterial += (board.pieces(PieceType::PAWN, Color::WHITE).count() - board.pieces(PieceType::PAWN, Color::BLACK).count()) * PAWN_VALUE;
    pMaterial += (board.pieces(PieceType::KNIGHT, Color::WHITE).count() - board.pieces(PieceType::KNIGHT, Color::BLACK).count()) * KNIGHT_VALUE;
    pMaterial += (board.pieces(PieceType::BISHOP, Color::WHITE).count() - board.pieces(PieceType::BISHOP, Color::BLACK).count()) * BISHOP_VALUE;
    pMaterial += (board.pieces(PieceType::ROOK, Color::WHITE).count() - board.pieces(PieceType::ROOK, Color::BLACK).count()) * ROOK_VALUE;
    pMaterial += (board.pieces(PieceType::QUEEN, Color::WHITE).count() - board.pieces(PieceType::QUEEN, Color::BLACK).count()) * QUEEN_VALUE;
    printTime("Pure Material", stopwatch.elapsed<Stopwatch::NANOSECONDS>());

    double phase = (8000.0 - countMaterial(board)) / 8500.0;
    phase = std::clamp(phase, 0.0, 1.0);

    double endgameWeight = phase * phase;
    
    //Material imbalance is worse further into the endgame
    score += pMaterial * (1.0 + endgameWeight * 0.5);

    //PSQT stuff
    stopwatch.start();
    score += returnPSQT(board, PieceType::PAWN, endgameWeight);
    score += returnPSQT(board, PieceType::KNIGHT, endgameWeight);
    score += returnPSQT(board, PieceType::BISHOP, endgameWeight);
    score += returnPSQT(board, PieceType::ROOK, endgameWeight);
    score += returnPSQT(board, PieceType::QUEEN, endgameWeight);
    score += returnPSQT(board, PieceType::KING, endgameWeight);
    printTime("PSQT", stopwatch.elapsed<Stopwatch::NANOSECONDS>());

    stopwatch.start();
    int mobility = calculateMobility(board, endgameWeight);
    printTime("Mobility", stopwatch.elapsed<Stopwatch::NANOSECONDS>());
    
    score += mobility;
    stopwatch.start();
    score += getCenterEval(board);
    printTime("Center Eval", stopwatch.elapsed<Stopwatch::NANOSECONDS>());

    //Calculate pawn thingies
    U64 pawnHash = board.getPawnHashes();
    std::cout << pawnHash << std::endl;
    std::cout << board.getPawnHashes();
    stopwatch.start();
    TTEntry* entry = pawnCache.probeEntry(pawnHash);
    int pawnScore;
    
    if (entry == nullptr) {
        pawnScore = evalPawns(board);
        pawnCache.addEntry(TTEntry(pawnHash, Move::NULL_MOVE, 0, pawnScore, NodeType::NONE));
    } else {
        pawnScore = entry->score;
        std::cout << "Cache hit";
    }
        


    score += pawnScore;
    printTime("Pawn Eval", stopwatch.elapsed<Stopwatch::NANOSECONDS>());


    //Tempo stuff idk why this is like this in the CP wiki
    score += TEMPO_BONUS;


    return board.sideToMove() == Color::WHITE ? score : -score;
}

int main() {
    Board board;
    board.setFen(FENS[2]);
    std::cout << "Eval: " << evalBoardTest(board);
}