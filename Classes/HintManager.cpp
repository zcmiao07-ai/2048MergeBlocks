#include "HintManager.h"

static int countEmptyCells(const GameData::Board& board) {
    int count = 0;
    for (int r = 0; r < GameData::getBoardSize(); r++) {
        for (int c = 0; c < GameData::getBoardSize(); c++) {
            if (board[r][c] == 0) {
                count++;
            }
        }
    }
    return count;
}

bool HintManager::getHint(const GameData::Board& board, GameLogic::Direction& out_direction) {
    GameLogic::Direction directions[4] = {
        GameLogic::Direction::kUp,
        GameLogic::Direction::kDown,
        GameLogic::Direction::kLeft,
        GameLogic::Direction::kRight
    };

    GameLogic probe(2024u);
    bool found = false;
    int best_empty = -1;

    for (int i = 0; i < 4; i++) {
        probe.setBoard(board, 0);
        if (!probe.move(directions[i])) {
            continue;
        }

        int empty_count = countEmptyCells(probe.getBoard());
        if (empty_count > best_empty) {
            best_empty = empty_count;
            out_direction = directions[i];
            found = true;
        }
    }
    return found;
}
