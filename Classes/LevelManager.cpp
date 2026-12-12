#include "LevelManager.h"

// ============================================================
//  两关固定关卡。改关卡就改这里，不用动别的地方。
//  cells 的写法：第 0 行在最上面，和你在屏幕上看到的一致。
// ============================================================

static const LevelConfig kLevels[] = {
    // ---------- 第 1 关：入门 ----------
    {
        1,                  // level_id
        "第 1 关 · 入门",    // name
        4, 4,               // rows, cols
        64,                 // target: 合出 64 就通关
        30,                 // max_moves
        {
            { 2,  0,  0,  0 },
            { 0,  4,  0,  0 },
            { 0,  0,  8,  0 },
            { 0,  0,  0, 16 }
        }
    },
    // ---------- 第 2 关：进阶 ----------
    {
        2,
        "第 2 关 · 进阶",
        4, 4,
        256,
        40,
        {
            { 2,  2,  4,  0 },
            { 0,  0,  0,  0 },
            { 4,  4,  8,  0 },
            { 0,  0,  0,  0 }
        }
    }
};

static const int kLevelCount = sizeof(kLevels) / sizeof(kLevels[0]);

int LevelManager::getLevelCount() {
    return kLevelCount;
}

const LevelConfig& LevelManager::getLevel(int index) {
    if (index < 0 || index >= kLevelCount) {
        index = 0;
    }
    return kLevels[index];
}

bool LevelManager::isValid(const LevelConfig& level) {
    if (level.rows < 2 || level.rows > 8) {
        return false;
    }
    if (level.cols < 2 || level.cols > 8) {
        return false;
    }
    if (level.target <= 0 || level.max_moves <= 0) {
        return false;
    }
    for (int r = 0; r < level.rows; r++) {
        for (int c = 0; c < level.cols; c++) {
            int v = level.cells[r][c];
            if (v == 0) {
                continue;
            }
            // 必须是 2 的整数次幂：2,4,8,16...
            if (v < 2 || (v & (v - 1)) != 0) {
                return false;
            }
        }
    }
    return true;
}
