#pragma once

// ============================================================
//  HintManager.h
//  自动提示：把四个方向都试着走一遍（走的是副本，不动真实棋盘），
//  挑一个"走完空格最多"的方向推荐给玩家。
//  负责人：成员 B
// ============================================================

#include "Board.h"

class HintManager {
public:
    // 算出推荐方向。有可走的方向返回 true 并写进 out_direction；
    // 四个方向都走不动时返回 false。
    static bool getHint(const Board& board, Direction& out_direction);
};
