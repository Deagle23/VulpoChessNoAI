#include "../Openings.hpp"
#include "../Utils.hpp"

//clang++ -std=c++20 -O3 -o ./bin/openingTest ./tests/openingTest.cpp

const std::string FEN = "rnbqkbnr/pp2pppp/2p5/3p4/3PP3/8/PPP2PPP/RNBQKBNR w KQkq - 0 3";

int main() {
    Board board = Board(FEN);
    std::cout << uci::moveToUci(book.getEntry(board));
}