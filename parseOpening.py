import chess.pgn
import chess.engine

OPENING_PGN_PATH = "./openings.pgn"
OPENING_TXT_PATH = "./openings.txt"

games = []

with open(OPENING_PGN_PATH, "r", encoding="utf-8-sig") as pgn:
    while (game := chess.pgn.read_game(pgn)) is not None:
        games.append(game)
    pgn.close()


with open(OPENING_TXT_PATH, "w") as txt:
    i = 0
    for game in games:
        board: chess.Board = chess.Board()
        for move in game.mainline_moves():
            txt.write(board.uci(move) + " ")
        txt.write("\n")
        i += 1
        print(f"{i} games written! {len(games)} left to go! {100 * (i/len(games))}%")

        