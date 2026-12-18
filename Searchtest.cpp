//clang++ -std=c++20 -O3 -o ./bin/Searchtest Searchtest.cpp
#include "Search.hpp"
#include <string>

std::string fen = "5Q2/R7/2PR4/6k1/4B2p/4PP1P/8/7K w - - 5 75";

int main() {
    Board board = Board(fen);
    findBestMove(board, 500);
}
