#pragma once
#include "LevelConfig.h"

class LevelManager {
public:
    static int getLevelCount();
    static const LevelConfig& getLevel(int index);
    static const LevelConfig* getLevelById(int id);
    static bool isValid(const LevelConfig& level);
};
