#pragma once
#include <iostream>
#include "chess.hpp"

const char files[8] = {'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h'};
const char ranks[8] = {'1', '2', '3', '4', '5', '6', '7', '8'};

inline void printBool(bool b) {
    std::cout << ((b) ? "true" : "false");
}

void printColour(chess::Color c) {
    std::cout << ((c == chess::Color::WHITE) ? "white" : "black");
}

void printSquare(chess::Square sq) {
    std::cout << files[sq.file()];
    std::cout << ranks[sq.rank()];
}

void printBB(const chess::Bitboard& bb) {
    for (int i = 7; i >= 0; --i) {
        for (int j = 0; j < 8; ++j) {
            int sq = i * 8 + j;
            uint64_t mask = 1ULL << sq;
            std::cout << ((bb & mask) ? "1" : "0") << " ";
        }
        std::cout << "\n";
    }
}