#include "SaveManager.h"

#include <fstream>
#include <cstdio>

#include "cocos2d.h"

// 存档路径：用引擎给的可写目录，Windows 下大概是
// C:\Users\你\AppData\Local\2048MergeBlocks\2048_save.txt
std::string SaveManager::getSavePath() {
    return cocos2d::FileUtils::getInstance()->getWritablePath() + "2048_save.txt";
}

bool SaveManager::saveGame(const GameState& state) {
    std::ofstream out(getSavePath().c_str());
    if (!out.is_open()) {
        return false;
    }

    int rows = state.board.getRows();
    int cols = state.board.getCols();

    // 第 1 行：尺寸 + 分数 + 步数 + 目标 + 模式
    out << rows << " " << cols << " "
        << state.score << " "
        << state.move_count << " "
        << state.target_value << " "
        << (int)state.mode << "\n";

    // 后面每行是一行棋盘
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            out << state.board.getCell(r, c);
            if (c + 1 < cols) {
                out << " ";
            }
        }
        out << "\n";
    }

    out.close();
    return true;
}

bool SaveManager::loadGame(GameState& state) {
    std::ifstream in(getSavePath().c_str());
    if (!in.is_open()) {
        return false;
    }

    int rows = 0;
    int cols = 0;
    int score = 0;
    int moves = 0;
    int target = 0;
    int mode = 0;

    if (!(in >> rows >> cols >> score >> moves >> target >> mode)) {
        return false;
    }
    if (rows <= 0 || rows > 8 || cols <= 0 || cols > 8) {
        return false;   // 文件被改坏了，别拿它初始化棋盘
    }

    Board loaded(rows, cols);
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            int value = 0;
            if (!(in >> value)) {
                return false;
            }
            loaded.setCell(r, c, value);
        }
    }

    // 全部读成功才写回 state，避免读一半把原状态弄坏
    state.board = loaded;
    state.score = score;
    state.move_count = moves;
    state.target_value = target;
    state.mode = (GameMode)mode;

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
