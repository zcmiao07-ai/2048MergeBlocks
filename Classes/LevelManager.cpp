#include "LevelManager.h"

static const LevelConfig kLevels[] = {
    {
        1,
        "第 1 关 · 入门",
        4, 4,
        64,
        30,
        {
            { 2,  0,  0,  0 },
            { 0,  4,  0,  0 },
            { 0,  0,  8,  0 },
            { 0,  0,  0, 16 }
        }
    },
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
            if (v < 2 || (v & (v - 1)) != 0) {
                return false;
            }
        }
    }
    return true;
}
