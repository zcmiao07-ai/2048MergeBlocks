#pragma once

// ============================================================
//  GameState.h
//  一局游戏的完整状态。
//  存档、撤销、提示都只认这个结构体，不要各自再存一份棋盘。
//  ★ 这个文件的字段就是 A 和 B 的合同：12/16 之前定死，之后改字段两边都要返工。
// ============================================================

#include "Board.h"
#include "GameConfig.h"

struct GameState {
    Board board;                          // 棋盘数据
    int score = 0;                        // 当前分数
    int move_count = 0;                   // 挑战模式用的已走步数
    int target_value = 2048;              // 目标数字
    GameMode mode = GameMode::Classic;    // 当前模式

    // 重开一局：棋盘清空、分数归零。
    void reset(int rows = 4, int cols = 4) {
        board = Board(rows, cols);
        score = 0;
        move_count = 0;
        target_value = 2048;
        mode = GameMode::Classic;
    }
};
