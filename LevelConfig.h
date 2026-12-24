#pragma once
#include <string>
#include <vector>

enum class SpawnMode { None = 0, Sequence = 1 };
struct SpawnEntry { int index; int value; SpawnEntry(int i = 0, int v = 2) : index(i), value(v) {} };

struct LevelConfig {
    int level_id = 0;
    std::string name;
    int rows = 4;
    int cols = 4;
    int target = 64;
    int max_moves = 30;
    int cells[5][5] = {};
    SpawnMode spawn_mode = SpawnMode::None;
    unsigned int seed = 2048u;
    std::vector<SpawnEntry> spawn_sequence;
};
