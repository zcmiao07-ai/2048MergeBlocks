#include "HintManager.h"

static int countEmptyCells(const Board& board) {
    int count = 0;
    for (int r = 0; r < board.getRows(); r++) {
        for (int c = 0; c < board.getCols(); c++) {
            if (board.getCell(r, c) == 0) {
                count++;
            }
        }
    }
    return count;
}

bool HintManager::getHint(const Board& board, Direction& out_direction) {
    Direction directions[4] = {
        Direction::Up,
        Direction::Down,
        Direction::Left,
        Direction::Right
    };

    bool found = false;
    int best_empty = -1;

    for (int i = 0; i < 4; i++) {
        // 关键：拷一份再试，真实棋盘不能被提示功能改动
        Board copy = board;
        MoveResult result;
        copy.move(directions[i], result);

        if (!result.changed) {
            continue;
        }

        int empty_count = countEmptyCells(copy);
        if (empty_count > best_empty) {
            best_empty = empty_count;
            out_direction = directions[i];
            found = true;
        }
    }
    return found;
}
