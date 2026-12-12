#pragma once

// ============================================================
//  LevelConfig.h
//  一关挑战的配置：多大棋盘、目标数字、步数上限、初始摆法。
//  负责人：成员 B
// ============================================================

#include <string>

struct LevelConfig {
    int level_id = 0;
    std::string name = "";
    int rows = 4;
    int cols = 4;
    int target = 64;        // 合出这个数字算通关
    int max_moves = 30;     // 步数上限
    int cells[4][4] = {};   // 初始棋盘，0 表示空格
};
