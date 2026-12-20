#include "../Eval.hpp"
#include "../Stopwatch.hpp"


const std::string FEN = "rnbqkbnr/pppppppp/8/8/4N3/8/PPPPPPPP/RNBQKB1R w KQkq - 0 1";

void printTime(std::string processName, int timeTaken) {
    std::cout << processName << " time taken: " << timeTaken << "ns\n";
}

void printValue(std::string valueName, int value) {
    std::cout << valueName << " value: " << value << "\n";
}

int getCenterEvalLegacy(const Board& board) {
    int score = 0;
    score += attacks::attackers(board, Color::WHITE, Square::SQ_E4).count() - attacks::attackers(board, Color::BLACK, Square::SQ_E4).count();
    score += attacks::attackers(board, Color::WHITE, Square::SQ_E5).count() - attacks::attackers(board, Color::BLACK, Square::SQ_E5).count();
    score += attacks::attackers(board, Color::WHITE, Square::SQ_D4).count() - attacks::attackers(board, Color::BLACK, Square::SQ_D4).count();
    score += attacks::attackers(board, Color::WHITE, Square::SQ_D5).count() - attacks::attackers(board, Color::BLACK, Square::SQ_D5).count();
    return score;
}

int calculateMobilityLegacy(Board& board, double& eg) {
    double score = 0;

    Movelist moves;
    movegen::legalmoves(moves, board);

    //Assume White first (no racism)
    for (const Move& move : moves) {
        PieceType type = board.at<chess::PieceType>(move.from());
        switch (type.internal()) {
            case (PieceType::PAWN):
                score += PAWN_MB[0] * (1 - eg) + PAWN_MB[1] *eg; break;
            case (PieceType::KNIGHT):
                score += KNIGHT_MB[0] * (1 - eg) + KNIGHT_MB[1] *eg; break;
            case (PieceType::BISHOP):
                score += BISHOP_MB[0] * (1 - eg) + BISHOP_MB[1] *eg; break;
            case (PieceType::ROOK):
                score += ROOK_MB[0] * (1 - eg) + ROOK_MB[1] *eg; break;
            case (PieceType::QUEEN):
                score += QUEEN_MB[0] * (1 - eg) + QUEEN_MB[1] *eg; break;
            case (PieceType::KING):
                score += KING_MB[0] * (1 - eg) + KING_MB[1] *eg; break;
            default:
                score += 0;
        };

        //The good old switcheroo
        movegen::legalmoves(moves, board);
        board.makeNullMove();
        for (const Move& move : moves) {
            PieceType type = board.at<chess::PieceType>(move.from());
            switch (type.internal()) {
                case (PieceType::PAWN):
                    score -= PAWN_MB[0] * (1 - eg) + PAWN_MB[1] *eg; break;
                case (PieceType::KNIGHT):
                    score -= KNIGHT_MB[0] * (1 - eg) + KNIGHT_MB[1] *eg; break;
                case (PieceType::BISHOP):
                    score -= BISHOP_MB[0] * (1 - eg) + BISHOP_MB[1] *eg; break;
                case (PieceType::ROOK):
                    score -= ROOK_MB[0] * (1 - eg) + ROOK_MB[1] *eg; break;
                case (PieceType::QUEEN):
                    score -= QUEEN_MB[0] * (1 - eg) + QUEEN_MB[1] *eg; break;
                case (PieceType::KING):
                    score -= KING_MB[0] * (1 - eg) + KING_MB[1] *eg; break;
                default:
                    score -= 0;
            };
        }

        //The bad old unswitcheroo
        board.unmakeNullMove();

        //Dependent on which one is first: if black was first then flip and stuff like that
        return (board.sideToMove()) ? score : -score;
    }

    return score;
}

using namespace stopwatch;

int main() {
    Stopwatch s;
    Board board = Board(FEN);
    double eg = getEgweight(board);

    //Legacy
    s.start();
    int ogMobility = calculateMobilityLegacy(board, eg);
    printValue("OG mobility", ogMobility);
    printTime("OG mobility", s.elapsed<Stopwatch::NANOSECONDS>());

    s.start();
    int ogCenter = getCenterEvalLegacy(board);
    printValue("OG center", ogCenter);
    printTime("OG center", s.elapsed<Stopwatch::NANOSECONDS>());

    //Now (work or ur gay)
    s.start();
    int newMobility = calculateMobility(board, eg);
    printValue("New mobility", newMobility);
    printTime("New mobility", s.elapsed<Stopwatch::NANOSECONDS>());

    s.start();
    int newCenter = getCenterEval(board);
    printValue("New center", newCenter);
    printTime("New center", s.elapsed<Stopwatch::NANOSECONDS>());
}