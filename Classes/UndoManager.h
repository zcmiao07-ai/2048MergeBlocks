#pragma once

// ============================================================
//  UndoManager.h
//  撤销：每次有效移动前把整个 GameState 存一份，撤销时弹回来。
//  简单到只需要一个 vector，不需要什么设计模式。
//  负责人：成员 B
// ============================================================

#include <vector>
#include "GameState.h"

class UndoManager {
public:
    // 移动前调用，保存当前状态。
    void push(const GameState& state);

    // 撤销一次，把上一个状态写回 state。没有历史时返回 false。
    bool undo(GameState& state);

    bool canUndo() const;

    // 重新开始时清空历史。
    void clear();

private:
    std::vector<GameState> _history;
    static const int kMaxHistory = 20;   // 最多记 20 步，防止内存无限涨
};
