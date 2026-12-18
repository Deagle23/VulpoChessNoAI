#include "Search.hpp"
#include "chess.hpp"
#include <fstream>

//Token:

const std::string OPENING_FENS[] {
    "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1",          // Bland start boooooo
    "r1bqkbnr/pppp1ppp/2n5/4p3/2B1P3/5N2/PPPP1PPP/RNBQK2R b KQkq - 0 3", // Vento Aureo
    "r1bqkbnr/pppp1ppp/2n5/1B2p3/4P3/5N2/PPPP1PPP/RNBQK2R b KQkq - 0 3", // A pope guy
    "rnbqkbnr/pp1ppppp/8/2p5/4P3/8/PPPP1PPP/RNBQKBNR w KQkq - 0 2",      // Vento Aureo but island
    "rnbqkbnr/pp2pppp/2p5/3p4/3PP3/8/PPP2PPP/RNBQKBNR w KQkq - 0 3",     // Gotham!!!
    "rnbqkbnr/ppp2ppp/4p3/3p4/3PP3/8/PPP2PPP/RNBQKBNR w KQkq - 0 3",     // Hon hon hon (baguette)
    "rnbqkbnr/ppp1pppp/8/3p4/2PP4/8/PP2PPPP/RNBQKBNR b KQkq - 0 2",      // wOmAnS gAmBlE
    "rnbqkbnr/ppp1pppp/8/3p4/3P1B2/8/PPP1PPPP/RN1QKBNR b KQkq - 0 2",    // SHIV SYSTEM
    "5Q2/R7/2PR4/6k1/4B2p/4PP1P/8/7K w - - 5 75" //Insta mate
};

const std::string names[] {
    "Bland start boooooo",
    "Vento Aureo",
    "A pope guy",
    "Vento Aureo but island",
    "Gotham!!!",
    "Hon hon hon (baguette)",
    "wOmAnS gAmBlE",
    "SHIV SYSTEM",
    "Rook mate"
};

int OPENING = 0;
//Milliseconds
const int THINKING_TIME = 100;

void doGame(int i) {
    OPENING = i;      
    DISPLAY_STATS = true;
    Board board = Board(OPENING_FENS[OPENING]);
    std::ofstream gameFile("./games/" + names[OPENING] + ".txt");
    //This works, don't get a headache abt it
    gameFile << "[Variant \"From Position\"]\n";
    gameFile << "[FEN \"" << OPENING_FENS[OPENING] << "\"]\n";

    // We'll be doing it in standard notation, 
    // 1. e4 e5 
    // 2. d4 d5
    // etc
    Move move;
    int fullMoves = 1;
    while (board.isGameOver().second == GameResult::NONE) {
        gameFile << fullMoves << ". ";
        move = findBestMove(board, THINKING_TIME).move;
        gameFile << uci::moveToSan(board, move) << " ";
        board.makeMove(move);
        gameFile.flush();

        if (board.isGameOver().second != GameResult::NONE) {
            break;
        }

        move = findBestMove(board, THINKING_TIME).move;
        gameFile << uci::moveToSan(board, move) << "\n";
        board.makeMove(move);
        gameFile.flush();
        ++fullMoves;
    }
    gameFile.close();
    std::cout << "Finished game " << names[OPENING] << "\n.";
}

int main() {
    // for (int i=0;i<8;++i) 
    //     doGame(i);
    doGame(8);
}