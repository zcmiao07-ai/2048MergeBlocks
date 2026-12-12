#pragma once

#include <vector>
#include "LevelConfig.h"

class LevelManager {
public:
    static int getLevelCount();

    static const LevelConfig& getLevel(int index);

    static bool isValid(const LevelConfig& level);
};
