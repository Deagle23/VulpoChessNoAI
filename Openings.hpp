#pragma once

#include "Utils.hpp"
#include "chess.hpp"
#include "./PRNG.hpp"
#include <cstdint>
#include <fstream>
#include <unordered_map>
#include <sstream>
#include <_abort.h>
#include <filesystem>


const int MAX_OPENING_MOVES_POSITION = 16;
const int PLY = 8;
constexpr const char* TXT_PATH = "/Users/zhengxinliu/Documents/VulpoChessNoAI/openings.txt";

using namespace chess;
using U64 = uint64_t;
namespace fs=std::filesystem;

static PRNG rng;

class OpeningEntry {
    
    public:
        U64 hash;
        //Shouldn't be more than 35
        Move moves[MAX_OPENING_MOVES_POSITION];
        uint8_t size = 0;

        OpeningEntry(U64 h) : hash(h) {}

        void addEntry(const Move& move) {
            if (size == MAX_OPENING_MOVES_POSITION) {
                return;
            }
            //Get if it's in the moves
            for (int i=0;i<size;i++) {
                if (moves[i] == move) {
                    return;
                }
            }
            moves[size] = move;
            ++size;
        }

        Move getMove() {
            if (size == 0) {
                return Move::NULL_MOVE;
            }
            if (size == 1) {
                return moves[0];
            }
            return *(moves + rng.getRandomUnsignedChar(0, size-1));
        }
        
};


class OpeningBook {
    private:
        std::unordered_map<U64, OpeningEntry> book;
    public:
        void addEntry(const Board& board, const Move& move) {
            U64 hash = board.hash();
            book.try_emplace(hash, hash).first->second.addEntry(move);
        }

        Move getEntry(const Board& board) {
            U64 hash = board.hash();
            auto it = book.find(hash);
            if (it != book.end()) {
                return it->second.getMove();
            }
            return Move::NULL_MOVE;
        }
};



OpeningBook generateBook() {
    OpeningBook book;
    std::ifstream file(TXT_PATH);
    if (!file.is_open()) {
        std::cout << TXT_PATH << "\n";
        std::cerr << "Failed to open: " << std::strerror(errno) << '\n';
        return OpeningBook();
    }
    std::string line;
    int i = 1;
    Board defaultboard = Board();

    while (std::getline(file, line)) {
        Board board = defaultboard;
        std::istringstream iss(line);
        std::vector<std::string> moves;
        std::string move;
        Move uci;

        while (iss >> move) {
            uci = uci::uciToMove(board, move);
            book.addEntry(board, uci);
            board.makeMove(uci);
        }

        i++;
    }
    return book;
}

inline OpeningBook book = generateBook();

