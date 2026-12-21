#pragma once
#include <cstdint>
#include <sys/types.h>
#include <unordered_map>
#define CHESS_NO_EXCEPTIONS
#include "chess.hpp"
#include <iostream>
#include "TT.hpp"
#include "Utils.hpp"
#include <array>
#include <bit>

//install ./bin/UCIWrapper ../cutechess/bots/Newbot2


using namespace chess;

const std::array<int, 2> PAWN_VALUE = {174, 221};
const std::array<int, 2> KNIGHT_VALUE = {565, 385};
const std::array<int, 2> BISHOP_VALUE = {624, 341};
const std::array<int, 2> ROOK_VALUE = {880, 635};
const std::array<int, 2> QUEEN_VALUE = {1686, 1135};

const int STARTING_MATERIAL = (PAWN_VALUE[0] * 8 + KNIGHT_VALUE[0] * 2 + BISHOP_VALUE[0] * 2 + ROOK_VALUE[0] * 2 + QUEEN_VALUE[0] * 1) * 2;

const int PAWN_MB[2] {-1, 3};
const int KNIGHT_MB[2] {5, 3};
const int BISHOP_MB[2] {2, 1};
const int ROOK_MB[2] {4, 2};
const int QUEEN_MB[2] {1, 3};
const int KING_MB[2] {-3, 3};

const int KING_SLIDING_MB = -3;
const float OTHER_SIDE_MOBILITY_BONUS = 1.5;

constexpr int TEMPO_BONUS = 50;
constexpr int CONTEMPT = 50;
constexpr int CENTRE_BONUS = 5;

constexpr int MATE_SCORE = 100000;

const std::array<std::array<int, 2>, 64> PAWN_TABLE = {{
{0,0}, {0,0}, {0,0}, {0,0}, {0,0}, {0,0}, {0,0}, {0,0},
{-39,-12}, {6,-13}, {-11,-24}, {-17,-24}, {-7,-27}, {31,-46}, {56,-53}, {-30,-58},
{-40,-35}, {-11,-31}, {-4,-54}, {-4,-45}, {7,-59}, {12,-63}, {34,-58}, {-19,-68},
{-42,-18}, {-2,-15}, {0,-49}, {20,-62}, {18,-62}, {14,-60}, {17,-38}, {-40,-55},
{-12,22}, {26,12}, {5,-2}, {28,-24}, {40,-43}, {30,-30}, {25,-11}, {-27,-23},
{3,137}, {46,143}, {65,121}, {44,94}, {78,67}, {119,48}, {65,99}, {-8,105},
{145,230}, {130,256}, {124,219}, {138,163}, {178,149}, {101,195}, {87,258}, {-46,241},
{0,0}, {0,0}, {0,0}, {0,0}, {0,0}, {0,0}, {0,0}, {0,0}
}};

const std::array<std::array<int, 2>, 64> KNIGHT_TABLE = {{
{12,-83}, {64,-71}, {53,-17}, {74,-1}, {73,-32}, {78,-19}, {57,-59}, {0,-47},
{70,-35}, {59,-6}, {89,1}, {102,3}, {100,-1}, {97,2}, {91,-24}, {75,-39},
{55,-30}, {78,30}, {91,29}, {118,53}, {118,44}, {100,5}, {100,0}, {58,-44},
{76,-11}, {90,38}, {118,70}, {109,83}, {128,78}, {117,40}, {101,7}, {56,3},
{110,-5}, {111,29}, {108,63}, {154,74}, {110,87}, {148,50}, {95,24}, {124,-19},
{80,-12}, {113,3}, {135,56}, {164,54}, {219,10}, {188,27}, {160,-14}, {73,-7},
{3,-19}, {59,8}, {111,13}, {126,15}, {98,3}, {172,-19}, {107,-27}, {75,-49},
{-217,6}, {-21,-46}, {10,7}, {-9,8}, {79,-8}, {-107,5}, {-70,-4}, {-138,-107}
}};

const std::array<std::array<int, 2>, 64> BISHOP_TABLE = {{
{78,-28}, {54,4}, {67,-16}, {66,1}, {58,5}, {38,17}, {71,-28}, {65,-22},
{55,3}, {96,-31}, {73,-25}, {66,7}, {74,0}, {83,-16}, {111,-44}, {65,-13},
{85,-16}, {81,-7}, {82,-13}, {59,7}, {61,11}, {81,-23}, {58,-20}, {71,-11},
{63,6}, {64,1}, {62,9}, {91,-9}, {91,-15}, {51,13}, {58,-7}, {44,3},
{35,30}, {57,12}, {69,0}, {78,-9}, {84,-6}, {46,-8}, {66,-4}, {57,0},
{42,27}, {59,10}, {66,3}, {76,12}, {97,-18}, {118,-12}, {97,4}, {100,-7},
{20,0}, {66,4}, {38,22}, {43,3}, {72,8}, {63,-4}, {61,0}, {-5,-11},
{-5,8}, {2,-8}, {19,13}, {-22,40}, {-45,36}, {8,25}, {16,1}, {3,7},
}};

const std::array<std::array<int, 2>, 64> ROOK_TABLE = {
{{55,85}, {63,69}, {85,54}, {85,47}, {84,25}, {69,31}, {36,71}, {52,52},
{37,70}, {47,68}, {62,76}, {69,52}, {68,46}, {58,59}, {74,53}, {-2,73},
{24,71}, {39,71}, {50,62}, {74,38}, {55,49}, {50,47}, {59,36}, {46,51},
{33,71}, {26,70}, {29,77}, {51,67}, {47,66}, {50,47}, {52,41}, {42,45},
{37,90}, {48,83}, {70,80}, {94,68}, {54,77}, {81,69}, {74,59}, {84,60},
{75,98}, {80,90}, {75,88}, {101,66}, {120,52}, {127,67}, {139,68}, {105,72},
{78,93}, {62,116}, {108,90}, {144,64}, {97,68}, {152,77}, {115,80}, {109,75},
{99,97}, {133,75}, {128,76}, {102,66}, {134,57}, {117,74}, {128,82}, {61,100}
}};

const std::array<std::array<int, 2>, 64> QUEEN_TABLE = {
{{318,-3}, {309,-17}, {317,0}, {321,-100}, {311,-22}, {281,10}, {259,50}, {288,10},
{291,89}, {308,35}, {311,0}, {313,53}, {316,19}, {315,-50}, {312,-21}, {295,53},
{275,55}, {288,45}, {290,99}, {292,57}, {286,71}, {300,60}, {304,87}, {294,77},
{279,86}, {282,99}, {283,86}, {278,113}, {295,113}, {292,75}, {303,76}, {290,87},
{262,111}, {273,123}, {274,95}, {270,136}, {276,186}, {296,178}, {279,120}, {323,87},
{266,87}, {270,134}, {258,213}, {311,114}, {334,151}, {383,57}, {394,8}, {363,38},
{264,144}, {237,169}, {256,180}, {230,279}, {249,241}, {306,222}, {284,124}, {329,34},
{213,161}, {230,195}, {229,219}, {310,152}, {293,165}, {308,157}, {272,114}, {299,129}
}};

const std::array<std::array<int, 2>, 64> KING_TABLE = {
{{-117,-38}, {-25,-53}, {-38,-26}, {-108,-7}, {-59,-18}, {-93,-5}, {-19,-75}, {-47,-96},
{-29,-55}, {-53,-27}, {-61,-4}, {-118,22}, {-102,23}, {-73,11}, {-21,-25}, {-47,-46},
{-68,-52}, {-19,-33}, {-83,14}, {-89,30}, {-85,33}, {-66,27}, {-46,-8}, {-86,-18},
{-37,-61}, {3,-29}, {17,5}, {-48,39}, {-40,46}, {-69,40}, {-53,9}, {-116,0},
{-39,-48}, {11,-18}, {58,3}, {11,28}, {9,28}, {15,34}, {27,11}, {-81,10},
{30,-39}, {152,-17}, {51,13}, {87,2}, {15,28}, {112,33}, {125,25}, {-26,14},
{-29,-37}, {114,-23}, {71,-19}, {7,0}, {52,-7}, {122,10}, {32,20}, {-41,14},
{37,-99}, {25,-44}, {77,-47}, {77,-31}, {85,-36}, {109,-20}, {26,-23}, {-3,-54}
}};




//Pawn stuff
const int PAWN_CACHE_SIZE = 8;
TT pawnCache = TT(PAWN_CACHE_SIZE);

//Attack caches
Bitboard sqToAttacks[64];


const uint64_t fileBitmask = 0x0101010101010101;
const int PASSED_PAWN_BONUS = 50;
const int STACKED_PENALTY = 30;


inline int taperEval(std::array<int, 2> arr, const double& weight) {
    return arr[0] * (1-weight) + arr[1] * (weight);
}

uint8_t getFile(uint64_t bb, int f) {
    uint8_t file = 0;
    for (int i=0;i<8;i++) {
        file += ((bb >> (f + 8 * i)) & 1) * (1 << i);
    }
    return file;
}

constexpr uint8_t flipFile(File b) noexcept {
    b = (b & 0xF0) >> 4 | (b & 0x0F) << 4; // Swap nibbles
    b = (b & 0xCC) >> 2 | (b & 0x33) << 2; // Swap pairs
    b = (b & 0xAA) >> 1 | (b & 0x55) << 1; // Swap bits
    return b;
}

template<typename T>
void print(T p, int missLines=1) {
    std::cout << p;
    for (int i=0;i<missLines;i++) {
        std::cout << '\n';
    }
}

void printBitboard(uint64_t a) {
    for (int i=0;i<8;i++) {
        for (int j=0;j<8;j++)
            std::cout << ((a >> (8 * i + j)) & 1);
        std::cout << '\n';
    }
    std::cout << "\n\n";
}

void printBitfile(uint8_t a) {
    for (int j=0;j<8;j++)
        std::cout << ((a >> j) & 1);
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
            count = countBits(pawns) - 1;
            if (count <= 0) {continue;}
            score += (c == 0) ? count : -count;
        }
    }
    return score * -STACKED_PENALTY;
}

int evalPassedPawns(const Board& board, uint64_t whitePawns, uint64_t blackPawns) {
    //Loop through every file
    int score = 0;
    for (int i=0;i<8;i++) {
        uint64_t currentBitmask = (fileBitmask << (7 - i));
        uint64_t neighbouringBitmask = 0;
        if (i > 0) {
            neighbouringBitmask = neighbouringBitmask | (fileBitmask << (8 - i));
        }
        if (i < 7) {
            neighbouringBitmask = neighbouringBitmask | (fileBitmask << (6 - i));
        }
        //Get if the pawns in this file are passed (i got sidetracked and watched an entire movie lol)
        for (int a=0;a<2;a++) {
            uint8_t pawns = (a == 0) ? getFile(whitePawns, i) : getFile(blackPawns, i);
            //Find highest pawn (bitshift right means to get closer to a8, idk why, it just does)
            int rank = 0;
            //No pawns in this rank to see guys, must've been the wind
            if (pawns == 0) {continue;}
            while (((pawns & 1) != 1) && (pawns != 0)) {
                pawns = pawns >> 1;
                rank += 1;
            }
            uint64_t frontMask = (a == 0) 
            ? (0xFFFFFFFFFFFFFFFF << (rank * 8)) & (neighbouringBitmask | currentBitmask)
            : (0xFFFFFFFFFFFFFFFF >> ((7 - rank) * 8)) & (neighbouringBitmask | currentBitmask);
            //If black then flip
            switch (a) {
                case 0:
                    score += ((frontMask & blackPawns) == 0) * PASSED_PAWN_BONUS;
                    break;
                case 1:
                    score -= (((frontMask & whitePawns)) == 0) * PASSED_PAWN_BONUS;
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
    //score = evalPassedPawns(board, whitePawns, blackPawns);
    //Stacked pawn stuff
    score += evalStackedPawns(board, whitePawns, blackPawns);

    return score;

}

int evalSquarePSQT(int sq, PieceType type, const double& egweight) {

    switch (type) {
        case PAWN:   return taperEval(PAWN_TABLE[sq], egweight);
        case KNIGHT: return taperEval(KNIGHT_TABLE[sq], egweight);
        case BISHOP: return taperEval(BISHOP_TABLE[sq], egweight);
        case ROOK:   return taperEval(ROOK_TABLE[sq], egweight);
        case QUEEN:  return taperEval(QUEEN_TABLE[sq], egweight);
        case KING:   return taperEval(KING_TABLE[sq], egweight);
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


int countMaterial(const chess::Board& board, bool excludePawns=false) {
    int pMaterial = 0;
    //Exclude pawns bc they're not relevant to endgame calcs
    if (!excludePawns)
        pMaterial += (board.pieces(PieceType::PAWN, Color::WHITE).count() + board.pieces(PieceType::PAWN, Color::BLACK).count()) * PAWN_VALUE[0];
    pMaterial += (board.pieces(PieceType::KNIGHT, Color::WHITE).count() + board.pieces(PieceType::KNIGHT, Color::BLACK).count()) * KNIGHT_VALUE[0];
    pMaterial += (board.pieces(PieceType::BISHOP, Color::WHITE).count() + board.pieces(PieceType::BISHOP, Color::BLACK).count()) * BISHOP_VALUE[0];
    pMaterial += (board.pieces(PieceType::ROOK, Color::WHITE).count() + board.pieces(PieceType::ROOK, Color::BLACK).count()) * ROOK_VALUE[0];
    pMaterial += (board.pieces(PieceType::QUEEN, Color::WHITE).count() + board.pieces(PieceType::QUEEN, Color::BLACK).count()) * QUEEN_VALUE[0];
    return pMaterial;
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

int evalMaterial(Board& board, const double& weight) {
    int pMaterial = 0;
    pMaterial += (board.pieces(PieceType::PAWN, Color::WHITE).count() - board.pieces(PieceType::PAWN, Color::BLACK).count()) * taperEval(PAWN_VALUE, weight);
    pMaterial += (board.pieces(PieceType::KNIGHT, Color::WHITE).count() - board.pieces(PieceType::KNIGHT, Color::BLACK).count()) * taperEval(KNIGHT_VALUE, weight);
    pMaterial += (board.pieces(PieceType::BISHOP, Color::WHITE).count() - board.pieces(PieceType::BISHOP, Color::BLACK).count()) * taperEval(BISHOP_VALUE, weight);
    pMaterial += (board.pieces(PieceType::ROOK, Color::WHITE).count() - board.pieces(PieceType::ROOK, Color::BLACK).count()) * taperEval(ROOK_VALUE, weight);
    pMaterial += (board.pieces(PieceType::QUEEN, Color::WHITE).count() - board.pieces(PieceType::QUEEN, Color::BLACK).count()) * taperEval(QUEEN_VALUE, weight);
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
    double phase = (static_cast<int>(STARTING_MATERIAL) - countMaterial(board, true)) / static_cast<int>(STARTING_MATERIAL);
    phase = std::clamp(phase, 0.0, 1.0);

    double endgameWeight = phase * phase;
    return endgameWeight;
}

int getPieceValue(const PieceType& piece, const double& weight) {
    switch (piece.internal()) {
        case (PieceType::PAWN):
            return taperEval(PAWN_VALUE, weight);
        case (PieceType::KNIGHT):
            return taperEval(KNIGHT_VALUE, weight);
        case (PieceType::BISHOP):
            return taperEval(BISHOP_VALUE, weight);
        case (PieceType::ROOK):
            return taperEval(ROOK_VALUE, weight);
        case (PieceType::QUEEN):
            return taperEval(QUEEN_VALUE, weight);
        default:
            return 0;
    }
}

int evalBoard(chess::Board& board) {

    //GameResult result = board.isGameOver().second;

    Movelist moves;
    movegen::legalmoves(moves, board);

    int score = gameOverScore(board, moves);
    if (score != 0) {
        return score;
    }


    double endgameWeight = getEgweight(board);
    //Pure material
    int pMaterial = evalMaterial(board, endgameWeight);
    
    //Material imbalance is worse further into the endgame
    score += pMaterial; //* (1.0 + endgameWeight * 0.5);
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