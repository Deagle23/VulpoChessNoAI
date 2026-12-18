//clang++ -std=c++20 -O3 -o ./bin/Searchtest Searchtest.cpp
#include "Search.hpp"
#include <string>

std::string fen = "6n1/3p3p/5p2/P1k4N/8/3K4/5P2/8 w - - 3 41";

int main() {
    Board board = Board(fen);
    findBestMove(board, 500);
}
