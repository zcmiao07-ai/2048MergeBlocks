#pragma once

#include <string>
#include "GameData.h"

class SaveManager {
public:
    static bool saveGame(const GameData::Board& board, int score, int move_count);

    static bool loadGame(GameData::Board& board, int& score, int& move_count);

    static bool hasSave();

    static void clearSave();

    static std::string getSavePath();
};
