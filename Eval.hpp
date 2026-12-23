#pragma once
#include <cstdint>
#include <sys/types.h>
#include <unordered_map>
#define CHESS_NO_EXCEPTIONS
#include "chess.hpp"
#include <iostream>
#include "TT.hpp"
#include "Utils.hpp"

//install ./bin/UCIWrapper ../cutechess/bots/Newbot2


using namespace chess;

const int PAWN_VALUE = 100;
const int KNIGHT_VALUE = 300;
const int BISHOP_VALUE = 350;
const int ROOK_VALUE = 500;
const int QUEEN_VALUE = 900;

const int PAWN_MB[2] {-1, 3};
const int KNIGHT_MB[2] {5, 3};
const int BISHOP_MB[2] {2, 1};
const int ROOK_MB[2] {4, 2};
const int QUEEN_MB[2] {1, 3};
const int KING_MB[2] {-3, 3};

const int KING_SLIDING_MB = -10;
const float OTHER_SIDE_MOBILITY_BONUS = 1.5;

constexpr int TEMPO_BONUS = 50;
constexpr int CONTEMPT = 50;
constexpr int CENTRE_BONUS = 5;

constexpr int MATE_SCORE = 100000;

const int PAWN_TABLE[64] = {
  0,   0,   0,   0,   0,   0,   0,   0,
  5,  10,  10, -20, -20,  10,  10,   5,
  5,  -5, -10,   0,   0, -10,  -5,   5,
  0,   0,   0,  20,  20,   0,   0,   0,
  5,   5,  10,  25,  25,  10,   5,   5,
 10,  10,  20,  30,  30,  20,  10,  10,
 50,  50,  50,  50,  50,  50,  50,  50,
  0,   0,   0,   0,   0,   0,   0,   0
};

const int PAWN_ENDGAME_TABLE[64] = {
  0,   0,   0,   0,   0,   0,   0,   0,
-10, -10, -10, -10, -10, -10, -10, -10,
  0,   0,   0,   0,   0,   0,   0,   0,
 10,  10,  10,  10,  10,  10,  10,  10, 
 20,  20,  20,  20,  20,  20,  20,  20, 
 30,  30,  30,  30,  30,  30,  30,  30, 
 50,  50,  50,  50,  50,  50,  50,  50, 
  0,   0,   0,   0,   0,   0,   0,   0
};

const int KNIGHT_TABLE[64] = {
 -50,-40,-30,-30,-30,-30,-40,-50,
 -40,-20,  0,  0,  0,  0,-20,-40,
 -30,  0, 10, 15, 15, 10,  0,-30,
 -30,  5, 15, 20, 20, 15,  5,-30,
 -30,  0, 15, 20, 20, 15,  0,-30,
 -30,  5, 10, 15, 15, 10,  5,-30,
 -40,-20,  0,  5,  5,  0,-20,-40,
 -50,-40,-30,-30,-30,-30,-40,-50
};

const int BISHOP_TABLE[64] = {
 -20,-10,-10,-10,-10,-10,-10,-20,
 -10,  5,  0,  0,  0,  0,  5,-10,
 -10, 10, 10, 10, 10, 10, 10,-10,
 -10,  0, 10, 10, 10, 10,  0,-10,
 -10,  5,  5, 10, 10,  5,  5,-10,
 -10,  0,  5, 10, 10,  5,  0,-10,
 -10,  0,  0,  0,  0,  0,  0,-10,
 -20,-10,-10,-10,-10,-10,-10,-20
};

const int ROOK_TABLE[64] = {
   0,  0,  0,  5,  5,  0,  0,  0,
 -5,  0,  0,  0,  0,  0,  0, -5,
 -5,  0,  0,  0,  0,  0,  0, -5,
 -5,  0,  0,  0,  0,  0,  0, -5,
 -5,  0,  0,  0,  0,  0,  0, -5,
 -5,  0,  0,  0,  0,  0,  0, -5,
  5, 10, 10, 10, 10, 10, 10,  5,
  0,  0,  0,  0,  0,  0,  0,  0
};

const int QUEEN_TABLE[64] = {
 -20,-10,-10, -5, -5,-10,-10,-20,
 -10,  0,  0,  0,  0,  0,  0,-10,
 -10,  0,  5,  5,  5,  5,  0,-10,
  -5,  0,  5,  5,  5,  5,  0, -5,
   0,  0,  5,  5,  5,  5,  0, -5,
 -10,  5,  5,  5,  5,  5,  0,-10,
 -10,  0,  5,  0,  0,  0,  0,-10,
 -20,-10,-10, -5, -5,-10,-10,-20
};

const int KING_TABLE[64] = {
 -30,-40,-40,-50,-50,-40,-40,-30,
 -30,-40,-40,-50,-50,-40,-40,-30,
 -30,-40,-40,-50,-50,-40,-40,-30,
 -30,-40,-40,-50,-50,-40,-40,-30,
 -20,-30,-30,-40,-40,-30,-30,-20,
 -10,-20,-20,-20,-20,-20,-20,-10,
  20, 20,  0,  0,  0,  0, 20, 20,
  20, 30, 10,  0,  0, 10, 30, 20
};

const int KING_ENDGAME_TABLE[64] = {
 -50,-40,-30,-20,-20,-30,-40,-50,
 -30,-20,-10,  0,  0,-10,-20,-30,
 -30,-10, 20, 30, 30, 20,-10,-30,
 -30,-10, 30, 40, 40, 30,-10,-30,
 -30,-10, 30, 40, 40, 30,-10,-30,
 -30,-10, 20, 30, 30, 20,-10,-30,
 -30,-30,  0,  0,  0,  0,-30,-30,
 -50,-30,-30,-30,-30,-30,-30,-50
};




//Pawn stuff
const int PAWN_CACHE_SIZE = 8;
TT pawnCache = TT(PAWN_CACHE_SIZE);

//Attack caches
Bitboard sqToAttacks[64];


const uint64_t fileBitmask = 0x0101010101010101;
const int PASSED_PAWN_BONUS = 50;
const int STACKED_PENALTY = 40;

uint8_t getFile(uint64_t bb, int f) {
    //The file is returned in the order of 8, 7, 6, 5, 4, 3, 2, 1
    uint8_t file = 0;
    for (int i=0;i<8;i++) {
        file += ((bb >> (f + 8 * i)) & 1) * (1 << i);
    }
    return file;
}

template<typename T>
void print(T p, int missLines=1) {
    std::cout << p;
    for (int i=0;i<missLines;i++) {
        std::cout << '\n';
    }
}

void printBitboard(const uint64_t& a, const Color& c = Color::WHITE) {
    if (c == Color::BLACK) {
        //A8-H1
        for (int i=0;i<8;++i) {
            for (int j=7;j>=0;--j)
                std::cout << ((a >> (8 * i + j)) & 1) << " ";
            std::cout << '\n';
        }
    } else {
        //H1-A8
        for (int i=7;i>=0;--i) {
            for (int j=0;j<8;++j)
                std::cout << ((a >> (8 * i + j)) & 1) << " ";
            std::cout << '\n';
        }
    }

    std::cout << "\n\n";
}

void printBitfile(uint8_t a) {
    for (int j=0;j<8;j++) {
        bool x = (a >> (7 - j)) & 1;
        std::cout << x << "\n";
    }

    std::cout << "\n\n";
}

int countBits(uint8_t& file) {
    int count = 0;
    for (int i=0;i<8;i++) {
        if ((file >> i) & 1) {count++;}
    }
    return count;
}

int evalStackedPawns(const Board& board, uint64_t& whitePawns, uint64_t& blackPawns) {
    int score = 0;
    //Loop through every file
    for (int i=0;i<8;i++) {
        for (int c=0;c<2;c++) {
            int count = 0;
            uint8_t pawns = getFile((c == 0) ? whitePawns : blackPawns, i);
            //No pawns here guys...again...
            if (pawns == 0) {continue;}
            //Note: we don't need to flip the board for black, as we're just counting the amount of pawns in a file
            count = countBits(pawns);
            score += (c == 0) ? count : -count;
        }
    }
    return score * -STACKED_PENALTY;
}

int evalPassedPawns(const Board& board, const uint64_t& whitePawns, const uint64_t& blackPawns) {
    //I have been on this for an hour and still it isn't fixed
    //Loop through every file
    int score = 0;
    // printBitboard(whitePawns);
    // printBitboard(blackPawns);
    // printBitfile(getFile(whitePawns, 3));
    for (int i=0;i<8;i++) {
        //Goes from A to H
        uint64_t currentBitmask = (fileBitmask << (i));
        uint64_t neighbouringBitmask = 0;
        if (i > 0) {
            neighbouringBitmask = neighbouringBitmask | (fileBitmask << (i-1));
        }
        if (i < 7) {
            neighbouringBitmask = neighbouringBitmask | (fileBitmask << (i+1));
        }
        //Get if the pawns in this file are passed (i got sidetracked and watched an entire movie lol)
        for (int a=0;a<2;a++) {
            uint8_t pawns = (a == 0) ? getFile(whitePawns, i) : getFile(blackPawns, i);
            //Find highest pawn
            int rank = 0;
            //No pawns in this rank to see guys, must've been the wind
            if (pawns == 0) {continue;}
            //printBitfile(pawns);
            //Get the one that's highest up
            while ((pawns != 0)) {
                if (a == 0) {
                    pawns = pawns >> 1;
                }

                else {
                    if ((pawns & 1) != 0) {
                        break;
                    }
                    pawns = pawns >> 1;
                }
                ++rank;
            }
            uint64_t frontMask = 0xFFFFFFFFFFFFFFFF;
            if (a == 0) {
                frontMask = frontMask << (rank * 8);
            } else {
                frontMask = frontMask >> ((8-rank) * 8);
            }
            frontMask = frontMask & (neighbouringBitmask | currentBitmask);
            //std::cout << ((a == 0) ? "White: \n" : "Black: \n") << i << "\n";
            //printBitboard(frontMask);
            //If black then flip
            switch (a) {
                case 0:
                    score += ((frontMask & blackPawns) == 0) * PASSED_PAWN_BONUS;
                    //std::cout << "White: \n";
                    //printBitboard(frontMask & blackPawns);
                    break;
                case 1:
                    score -= ((frontMask & whitePawns) == 0) * PASSED_PAWN_BONUS;
                    //std::cout << "Black: \n";
                    //printBitboard(frontMask & whitePawns);
                    break;
            }
        }

    }
    return score;
}

int evalPawns(Board &board) {
    int score = 0;
    uint64_t whitePawns = board.pieces(PieceType::PAWN, Color::WHITE).getBits();
    uint64_t blackPawns = board.pieces(PieceType::PAWN, Color::BLACK).getBits();
    //Passed pawn stuff
    score = evalPassedPawns(board, whitePawns, blackPawns);
    //Stacked pawn stuff
    score += evalStackedPawns(board, whitePawns, blackPawns);

    return score;

}

int evalSquarePSQT(int sq, PieceType type, double egweight) {

    switch (type) {
        case PAWN:   return (int)((1.0 - egweight) * PAWN_TABLE[sq] + egweight * PAWN_ENDGAME_TABLE[sq]);
        case KNIGHT: return KNIGHT_TABLE[sq];
        case BISHOP: return BISHOP_TABLE[sq];
        case ROOK:   return ROOK_TABLE[sq];
        case QUEEN:  return QUEEN_TABLE[sq];
        case KING:   return (int)((1.0 - egweight) * KING_TABLE[sq] + egweight * KING_ENDGAME_TABLE[sq]);
        default:     return 0;
    }
}

inline int mirror(int sq) {
    return sq ^ 56;
}

int returnPSQT(const Board& board, PieceType type, double egweight) {
    int score = 0;
    Bitboard bb;
    bb = board.pieces(type, Color::WHITE);
    for (int i=0;i<2;i++) {
        while (bb) {
            int index = bb.pop();
            score += (i == 0) ? evalSquarePSQT(index, type, egweight) : -evalSquarePSQT(mirror(index), type, egweight);
        }
        bb = board.pieces(type, Color::BLACK);
    }

    return score;
}

int calculatePieceColourMobility(const Board& board, const PieceType& piece, const Color& colour, const double& eg) {
    Bitboard pieceBoard = board.pieces(piece, colour);
    Bitboard occ = board.occ();
    Bitboard valids = ~board.us(colour);
    int score = 0;
    U64 otherSideMask = 0xFFFFFFFF00000000;

    while (pieceBoard) {
        Square sq = pieceBoard.pop();
        Bitboard moves = 0;
        switch (piece.internal()) {
            case PieceType::KNIGHT:
                moves = attacks::knight(sq);
                sqToAttacks[sq.index()] = moves;
                break;
            case PieceType::BISHOP:
                moves = attacks::bishop(sq, occ);
                sqToAttacks[sq.index()] = moves;
                break;
            case PieceType::ROOK:
                moves = attacks::rook(sq, occ);
                sqToAttacks[sq.index()] = moves;
                break;
            case PieceType::QUEEN:
                moves = attacks::queen(sq, occ);
                sqToAttacks[sq.index()] = moves;
                break;
            case PieceType::KING:
                moves = attacks::king(sq);
                sqToAttacks[sq.index()] = moves;
                break;
            default:
                break;
        }
        moves = moves & valids;
        if (colour == Color::WHITE) {
            score += (moves & ~otherSideMask).count();
            score += ((moves & otherSideMask).count() * OTHER_SIDE_MOBILITY_BONUS) * (1-eg);
        } else {
            score += (moves & otherSideMask).count();
            score += ((moves & ~otherSideMask).count() * OTHER_SIDE_MOBILITY_BONUS) * (1-eg);
        }
    }
    return score;
}

int calculatePieceMobility(const Board& board, double& eg, const PieceType& piece) {
    double score = 0;

    double white = calculatePieceColourMobility(board, piece, Color::WHITE, eg);
    //std::cout << "White: " << white << " ";
    switch (piece.internal()) {
        case PieceType::KNIGHT: score += white * (KNIGHT_MB[0] * (1-eg) + KNIGHT_MB[1] * eg); break;
        case PieceType::BISHOP: score += white * (BISHOP_MB[0] * (1-eg) + BISHOP_MB[1] * eg); break;
        case PieceType::ROOK: score += white * (ROOK_MB[0] * (1-eg) + ROOK_MB[1] * eg); break;
        case PieceType::QUEEN: score += white * (QUEEN_MB[0] * (1-eg) + QUEEN_MB[1] * eg); break;
        case PieceType::KING: score += white * (KING_MB[0] * (1-eg) + KING_MB[1] * eg); break;
        default: break;
    }
    
    double black = calculatePieceColourMobility(board, piece, Color::BLACK, eg);
    //std::cout << black << std::endl;
    switch (piece.internal()) {
        case PieceType::KNIGHT: score -= black * (KNIGHT_MB[0] * (1-eg) + KNIGHT_MB[1] * eg); break;
        case PieceType::BISHOP: score -= black * (BISHOP_MB[0] * (1-eg) + BISHOP_MB[1] * eg); break;
        case PieceType::ROOK: score -= black * (ROOK_MB[0] * (1-eg) + ROOK_MB[1] * eg); break;
        case PieceType::QUEEN: score -= black * (QUEEN_MB[0] * (1-eg) + QUEEN_MB[1] * eg); break;
        case PieceType::KING: score -= black * (KING_MB[0] * (1-eg) + KING_MB[1] * eg); break;
        default: break;
    }

    return score;
}

int calculateMobility(const Board& board, double& eg) {
    double score = 0;

    score += calculatePieceMobility(board, eg, PieceType::KNIGHT);
    score += calculatePieceMobility(board, eg, PieceType::BISHOP);
    score += calculatePieceMobility(board, eg, PieceType::ROOK);
    score += calculatePieceMobility(board, eg, PieceType::QUEEN);
    score += calculatePieceMobility(board, eg, PieceType::KING);

    return score;
}

int calculateKingSafety(const Board& board, const Color& colour) {
    Bitboard occ = board.occ();
    Bitboard friends = board.us(colour);
    Square sq = board.pieces(PieceType::KING, colour).msb();
    Bitboard attacks = attacks::queen(sq, occ) & ~friends;
    return attacks.count() * KING_SLIDING_MB;
}

int countControlledSquares(const Board& board, Color color) {
    return board.us(color).count();
}


int countMaterial(const chess::Board& board) {
    int pMaterial = 0;
    pMaterial += (board.pieces(PieceType::PAWN, Color::WHITE).count() + board.pieces(PieceType::PAWN, Color::BLACK).count()) * PAWN_VALUE;
    pMaterial += (board.pieces(PieceType::KNIGHT, Color::WHITE).count() + board.pieces(PieceType::KNIGHT, Color::BLACK).count()) * KNIGHT_VALUE;
    pMaterial += (board.pieces(PieceType::BISHOP, Color::WHITE).count() + board.pieces(PieceType::BISHOP, Color::BLACK).count()) * BISHOP_VALUE;
    pMaterial += (board.pieces(PieceType::ROOK, Color::WHITE).count() + board.pieces(PieceType::ROOK, Color::BLACK).count()) * ROOK_VALUE;
    pMaterial += (board.pieces(PieceType::QUEEN, Color::WHITE).count() + board.pieces(PieceType::QUEEN, Color::BLACK).count()) * QUEEN_VALUE;
    return pMaterial;
}

int getPieceValue(PieceType piece) {
    switch (piece.internal()) {
        case PieceType::PAWN:   return PAWN_VALUE;
        case PieceType::KNIGHT: return KNIGHT_VALUE;
        case PieceType::BISHOP: return BISHOP_VALUE;
        case PieceType::ROOK:   return ROOK_VALUE;
        case PieceType::QUEEN:  return QUEEN_VALUE;
        default: return 0;
    }
}

Bitboard getAttacks(const Board& board, const Square& sq, const PieceType& piece, const Color& colour) {
    switch(piece.internal()) {
        case PieceType::PAWN:
            return attacks::pawn(colour, sq);
        case PieceType::KNIGHT:
            return sqToAttacks[sq.index()];
        case PieceType::BISHOP:
            return sqToAttacks[sq.index()];
        case PieceType::ROOK:
            return sqToAttacks[sq.index()];
        case PieceType::QUEEN:
            return sqToAttacks[sq.index()];
        default: return 0;
    }
}

int getCenterEval(const Board& board) {
    int score = 0;
    U64 centerMask = 0x0000001818000000;
    // score += attacks::attackers(board, Color::WHITE, Square::SQ_E4).count() - attacks::attackers(board, Color::BLACK, Square::SQ_E4).count();
    // score += attacks::attackers(board, Color::WHITE, Square::SQ_E5).count() - attacks::attackers(board, Color::BLACK, Square::SQ_E5).count();
    // score += attacks::attackers(board, Color::WHITE, Square::SQ_D4).count() - attacks::attackers(board, Color::BLACK, Square::SQ_D4).count();
    // score += attacks::attackers(board, Color::WHITE, Square::SQ_D5).count() - attacks::attackers(board, Color::BLACK, Square::SQ_D5).count();

    Bitboard bb;
    //PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING, NONE
    Color c = Color::WHITE;
    for (int i=0;i<6;++i) {
        auto type = static_cast<PieceType::underlying>(i);
        bb = board.pieces(PieceType(type), c);
        Bitboard atk;
        while (bb) {
            Square sq = bb.pop();
            atk = centerMask & getAttacks(board, sq, type, c);
            score += atk.count();
        }
    }
    c = Color::BLACK;
    for (int i=0;i<6;++i) {
        auto type = static_cast<PieceType::underlying>(i);
        bb = board.pieces(PieceType(type), c);
        Bitboard atk;
        while (bb) {
            Square sq = bb.pop();
            atk = centerMask & getAttacks(board, sq, type, c);
            score -= atk.count();
        }
    }

    return score;
}

int evalMaterial(Board& board) {
    int pMaterial = 0;
    pMaterial += (board.pieces(PieceType::PAWN, Color::WHITE).count() - board.pieces(PieceType::PAWN, Color::BLACK).count()) * PAWN_VALUE;
    pMaterial += (board.pieces(PieceType::KNIGHT, Color::WHITE).count() - board.pieces(PieceType::KNIGHT, Color::BLACK).count()) * KNIGHT_VALUE;
    pMaterial += (board.pieces(PieceType::BISHOP, Color::WHITE).count() - board.pieces(PieceType::BISHOP, Color::BLACK).count()) * BISHOP_VALUE;
    pMaterial += (board.pieces(PieceType::ROOK, Color::WHITE).count() - board.pieces(PieceType::ROOK, Color::BLACK).count()) * ROOK_VALUE;
    pMaterial += (board.pieces(PieceType::QUEEN, Color::WHITE).count() - board.pieces(PieceType::QUEEN, Color::BLACK).count()) * QUEEN_VALUE;
    return pMaterial;
}

int gameOverScore(const Board& board, const Movelist& moves) {
    if (moves.empty()) {
        if (board.inCheck()) {
            return -MATE_SCORE;
        } else {
            return -CONTEMPT;
        }
    }
    if (board.isInsufficientMaterial() || board.isRepetition()) {
        return -CONTEMPT;
    }
    return 0;
}

double getEgweight(const Board& board) {
    double phase = (8500.0 - countMaterial(board)) / 8500.0;
    phase = std::clamp(phase, 0.0, 1.0);

    double endgameWeight = phase * phase;
    return endgameWeight;
}

int evalBoard(chess::Board& board) {

    //GameResult result = board.isGameOver().second;

    Movelist moves;
    movegen::legalmoves(moves, board);

    int score = gameOverScore(board, moves);
    if (score != 0) {
        return score;
    }
    //Pure material
    int pMaterial = evalMaterial(board);

    double endgameWeight = getEgweight(board);
    
    //Material imbalance is worse further into the endgame
    score += pMaterial * (1.0 + endgameWeight * 0.5);
    score += (1 - endgameWeight) * (calculateKingSafety(board, Color::WHITE) - calculateKingSafety(board, Color::BLACK));

    //PSQT stuff

    score += returnPSQT(board, PieceType::PAWN, endgameWeight);
    score += returnPSQT(board, PieceType::KNIGHT, endgameWeight);
    score += returnPSQT(board, PieceType::BISHOP, endgameWeight);
    score += returnPSQT(board, PieceType::ROOK, endgameWeight);
    score += returnPSQT(board, PieceType::QUEEN, endgameWeight);
    score += returnPSQT(board, PieceType::KING, endgameWeight);

    int mobility = calculateMobility(board, endgameWeight);

    score += mobility;
    score += getCenterEval(board) * CENTRE_BONUS;

    //Calculate pawn thingies
    U64 pawnHash = board.getPawnHashes();
    // std::cout << pawnHash;
    // std::cout << board.getPawnHashes();
    TTEntry* entry = pawnCache.probeEntry(pawnHash);
    int pawnScore;
    
    if (entry == nullptr) {
        pawnScore = evalPawns(board);
        pawnCache.addEntry(TTEntry(pawnHash, Move::NULL_MOVE, 0, pawnScore, NodeType::EXACT));
    } else {
        pawnScore = entry->score;
        //std::cout << "Cache hit";
    }
        


    score += pawnScore;

    //Tempo stuff idk why this is like this in the CP wiki


    return (board.sideToMove() == Color::WHITE ? score : -score) + TEMPO_BONUS;
}