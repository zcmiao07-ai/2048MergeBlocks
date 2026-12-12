#pragma once

#include "GameData.h"
#include "GameLogic.h"

class HintManager {
public:
    static bool getHint(const GameData::Board& board, GameLogic::Direction& out_direction);
};
