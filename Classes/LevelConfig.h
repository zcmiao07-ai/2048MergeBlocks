#pragma once

#include <string>

struct LevelConfig {
    int level_id = 0;
    std::string name = "";
    int rows = 4;
    int cols = 4;
    int target = 64;
    int max_moves = 30;
    int cells[4][4] = {};
};
