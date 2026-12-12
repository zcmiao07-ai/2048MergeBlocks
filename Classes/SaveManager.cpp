#include "SaveManager.h"

#include <fstream>
#include <cstdio>

#include "cocos2d.h"

std::string SaveManager::getSavePath() {
    return cocos2d::FileUtils::getInstance()->getWritablePath() + "2048_save.txt";
}

bool SaveManager::saveGame(const GameData::Board& board, int score, int move_count) {
    std::ofstream out(getSavePath().c_str());
    if (!out.is_open()) {
        return false;
    }

    out << score << " " << move_count << "\n";

    for (int r = 0; r < kBoardSize; r++) {
        for (int c = 0; c < kBoardSize; c++) {
            out << board[r][c];
            if (c + 1 < kBoardSize) {
                out << " ";
            }
        }
        out << "\n";
    }

    out.close();
    return true;
}

bool SaveManager::loadGame(GameData::Board& board, int& score, int& move_count) {
    std::ifstream in(getSavePath().c_str());
    if (!in.is_open()) {
        return false;
    }

    int loaded_score = 0;
    int loaded_moves = 0;
    if (!(in >> loaded_score >> loaded_moves)) {
        return false;
    }

    GameData::Board loaded;
    for (int r = 0; r < kBoardSize; r++) {
        for (int c = 0; c < kBoardSize; c++) {
            if (!(in >> loaded[r][c])) {
                return false;
            }
        }
    }

    board = loaded;
    score = loaded_score;
    move_count = loaded_moves;

    in.close();
    return true;
}

bool SaveManager::hasSave() {
    std::ifstream in(getSavePath().c_str());
    return in.is_open();
}

void SaveManager::clearSave() {
    std::remove(getSavePath().c_str());
}
