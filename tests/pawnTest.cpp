#include "../Eval.hpp"

static const std::string FEN = "\
k7/3p4/2p1p3/2p1p3/2p1p1pP/2p1p3/3P2P1/K7 w - - 0 1               \
";

int main() {
    Board board = Board(FEN);
    std::cout << evalPassedPawns(board, board.pieces(PieceType::PAWN, Color::WHITE).getBits(), board.pieces(PieceType::PAWN, Color::BLACK).getBits());
}