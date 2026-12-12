#pragma once

// ============================================================
//  Board.h
//  棋盘数据 + 2048 规则。这个类不碰任何 Cocos 节点，
//  纯 C++ 计算，所以可以脱离界面单独测试。
//  负责人：成员 A
// ============================================================

#include <vector>
#include "GameConfig.h"

class Board {
public:
    // 建一个 rows x cols 的空棋盘，默认 4x4。
    Board(int rows = 4, int cols = 4);

    // 清空所有格子，全部置 0。
    void reset();

    // ---- 查询 ----
    int getRows() const { return _rows; }
    int getCols() const { return _cols; }
    int getCell(int row, int col) const;
    void setCell(int row, int col, int value);

    bool hasEmptyCell() const;
    bool canMove() const;              // 四个方向里还有没有能走的

    // ---- 核心操作 ----

    // 朝 direction 方向移动一次。
    // 返回值写进 result：棋盘变没变、加了多少分、新方块在哪、是否结束。
    // 【A 要实现的部分】见 Board.cpp 里的 TODO。
    bool move(Direction direction, MoveResult& result);

    // 随机挑一个空格生成 2 或 4，返回生成位置。没有空格时返回 row = -1。
    SpawnEvent spawnRandom();

private:
    int _rows;
    int _cols;
    std::vector<std::vector<int>> _cells;
};
