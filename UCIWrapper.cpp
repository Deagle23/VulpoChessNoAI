#include "Eval.hpp"
#include "Search.hpp"
#include "chess.hpp"
#include <string>
#include "./Openings.hpp"

Board board;

//install ./bin/UCIWrapper ../cutechess/bots/Newbot2

bool inBook = true;

void handlePos(std::istringstream& iss) {
    std::string token;
    iss >> token;

    if (token == "startpos") {
        board = Board();
        iss >> token;
    } else if (token == "fen") {
        std::string fen;
        //Munch munch munch
        while (iss >> token && token != "moves") {
            fen += (fen.empty() ? "" : " ") + token;
        }
        board.setFen(fen);
    }

    // Apply any subsequent moves
    if (token == "moves") {
        while (iss >> token) {
            board.makeMove(uci::uciToMove(board, token));
        }
    }
}

void handleGo(std::istringstream& iss) {
    //First, bookmove search
    std::cout << "info string inbook "; printBool(inBook); std::cout << "\n";
    if (inBook) {
        Move bookMove = book.getEntry(board);
        if (bookMove != Move::NULL_MOVE) {
            std::cout << "info string book move " << uci::moveToUci(bookMove) << "\n";
            std::cout << "bestmove " << uci::moveToUci(bookMove) << "\n";
            return;
        } else {
            inBook = false;
        }
    }

    std::string token;
    int wTime, wInc;
    int bTime, bInc;
    wTime = 0;
    bTime = 0;
    wInc = 0;
    bInc = 0;
    int moveTime = -1;

    
    while (iss >> token) {
        if (token == "wtime") {
            iss >> token;
            wTime = std::stoi(token);
        } else if (token == "btime") {
            iss >> token;
            bTime = std::stoi(token);
        } else if (token == "winc") {
            iss >> token;
            wInc = std::stoi(token);
        } else if (token == "binc") {
            iss >> token;
            bInc = std::stoi(token);
        } else if (token == "movetime") {
            iss >> token;
            moveTime = std::stoi(token);
        }
    }

    int myTime, myInc;
    if (board.sideToMove() == Color::WHITE) {
        myTime = wTime;
        myInc = wInc;
    } else {
        myTime = bTime;
        myInc = bInc;
    }

    if (moveTime == -1) {
        moveTime = myTime / 20 + myInc / 2;
    }

    MoveScorePair move = findBestMove(board, moveTime);
    std::string bestMove = uci::moveToUci(move.move);

    //For !eval shiii
    if (MATE_SCORE - abs(move.score) < 100) {
        if (move.score > 0) {
            std::cout << "info score mate " << MATE_SCORE - move.score;
        } else {
            std::cout << "info score mate " << -MATE_SCORE - move.score;
        }
        std::cout << " ";
    } else {
        std::cout << "info score cp " << move.score << " ";
    }
    std::cout << "time " << diagnostics.timeTaken << " ";
    std::cout << "depth " << static_cast<int>(diagnostics.depthSearched) << " ";
    std::cout << "nodes " << diagnostics.positionsSearched << " ";
    std::cout << "nps " << diagnostics.nps << " ";
    std::cout << "hashfull " << diagnostics.hashFull << " ";
    printPV(board, move.move);


    std::cout << "bestmove " << bestMove << "\n";


}

int main() {
    // Disable I/O buffering so the GUI receives responses immediately
    std::cout.setf(std::ios::unitbuf);

    DISPLAY_STATS = false;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::istringstream iss(line);
        std::string command;
        iss >> command;

        if (command == "uci") {
            std::cout << "id name VulpoBot\n";
            std::cout << "id author Juicetinium II\n";
            // Declare custom options here (e.g., "option name Hash type spin default 16 min 1 max 1024")
            std::cout << "uciok\n";
        } else if (command == "isready") {
            std::cout << "readyok\n";
        } else if (command == "ucinewgame") {
            inBook = true;
            board = Board();
            table.clear();
        } else if (command == "position") {
            handlePos(iss);
        } else if (command == "go") {
            handleGo(iss);
        } else if (command == "quit") {
            break;
        }
    }

    return 0;
}