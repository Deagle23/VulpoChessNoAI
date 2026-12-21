#pragma once

#include "chess.hpp"
#include <cstdint>
#include <bit>
#include <sys/types.h>

using namespace chess;

using U64 = uint64_t;

enum NodeType {
    NONE, EXACT, LOWERBOUND, UPPERBOUND
};

//NOTE: DEFATENISE THE ALIGNAS LATER (I WILL FORGET THIS LOL)
class alignas(32) TTEntry {
    
    public:
        U64 hash;
        Move bestMove;
        uint8_t depth;
        int32_t score;
        NodeType type;


        TTEntry(U64 h, Move b, int d, int s, NodeType t) : hash(h), bestMove(b), depth(d), score(s), type(t) {}

        TTEntry() {
            hash = 0;
            bestMove = Move::NULL_MOVE;
            depth = 0;
            score = 0;
            type = NodeType::NONE;
        }
};

class TT {

    private:
        std::vector<TTEntry> table;
        size_t mask;
        uint32_t capacity;
        uint32_t filled = 0;

    public:

        float getPercentageFilled() {
            return (static_cast<float>(filled) / static_cast<float>(capacity)) * 100;
        }

        //s is in megabytes
        explicit TT(uint16_t s) {
            //NOTE: THE SIZE MUST BE A POWER OF TWO, LIKE 8.
            assert(std::has_single_bit(s) && "The size of the table must be a power of two, like 8.");
            table.resize((static_cast<size_t>(s) * 1024 * 1024) / sizeof(TTEntry));
            capacity = table.size();
            mask = capacity - 1;
        }

        inline void addEntry(TTEntry entry) {
            size_t index = entry.hash & mask; //Mask is 1111.........
            
            if (table[index].type == NodeType::NONE) {
                filled += 1;
            }

            //Maybe change the replacement condition sometime
            if (table[index].type == NodeType::NONE || table[index].hash != entry.hash || entry.depth >= table[index].depth) {
                table[index] = entry;
            }
        }

        inline TTEntry* probeEntry(const U64& otherHash) {
            size_t index = otherHash & mask;
            TTEntry& entry = table[index];

            if (entry.hash == otherHash && entry.type != NodeType::NONE) {
                return &entry;
            }

            return nullptr;

        }

        void clear() {
            filled = 0;
            table.clear();
        }

};