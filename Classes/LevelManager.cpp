#include "LevelManager.h"

#include <cstring>

namespace {
LevelConfig makeLevel1() {
    LevelConfig l;
    l.level_id = 1;
    l.name = "第 1 关 · 合成 64";
    l.target = 64;
    l.max_moves = 12;
    l.spawn_mode = SpawnMode::None;
    const int cells[5][5] = {{2,2,4,4,0},{8,8,16,32,0},{0,0,0,0,0},{0,0,0,0,0},{0,0,0,0,0}};
    std::memcpy(l.cells, cells, sizeof(cells));
    return l;
}
LevelConfig makeLevel2() {
    LevelConfig l;
    l.level_id = 2;
    l.name = "第 2 关 · 合成 256";
    l.target = 256;
    l.max_moves = 150;
    l.spawn_mode = SpawnMode::Sequence;
    l.seed = 0xC0FFEEu;
    const int cells[5][5] = {{2,0,0,0,0},{0,0,0,0,0},{0,0,0,0,0},{0,0,0,0,0},{0,0,0,0,0}};
    std::memcpy(l.cells, cells, sizeof(cells));
    l.spawn_sequence = {{5,2},{10,4},{0,2},{15,2},{3,4},{12,2},
                        {7,2},{9,4},{1,2},{14,2},{6,4},{11,2}};
    return l;
}
const LevelConfig kLevels[] = {makeLevel1(), makeLevel2()};
const int kLevelCount = sizeof(kLevels) / sizeof(kLevels[0]);
}

int LevelManager::getLevelCount() { return kLevelCount; }
const LevelConfig& LevelManager::getLevel(int index) {
    if (index < 0 || index >= kLevelCount) index = 0;
    return kLevels[index];
}
const LevelConfig* LevelManager::getLevelById(int id) {
    for (int i = 0; i < kLevelCount; ++i)
        if (kLevels[i].level_id == id) return &kLevels[i];
    return nullptr;
}
bool LevelManager::isValid(const LevelConfig& level) {
    if (level.rows < 3 || level.rows > 5 || level.cols < 3 || level.cols > 5 || level.target <= 0 || level.max_moves <= 0)
        return false;
    for (int r = 0; r < 5; ++r) for (int c = 0; c < 5; ++c) {
        const int v = level.cells[r][c];
        if (v != 0 && (v < 2 || (v & (v - 1)) != 0)) return false;
    }
    for (const auto& e : level.spawn_sequence) {
        if (e.index < 0 || e.index >= level.rows * level.cols || e.value < 2 || (e.value & (e.value - 1)) != 0)
            return false;
    }
    return true;
}
