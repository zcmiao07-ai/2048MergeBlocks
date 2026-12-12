#pragma once

// ============================================================
//  ScoreManager.h
//  排行榜：只记录"正常结束"的经典模式成绩。
//  文件里每行一条：分数 最大方块 日期
//  负责人：成员 B
// ============================================================

#include <string>
#include <vector>

struct ScoreRecord {
    int score = 0;
    int max_tile = 0;
    std::string date;   // 格式 2026-12-12，不带空格，方便按行读
};

class ScoreManager {
public:
    // 新增一条成绩，内部会自动排序并只保留前 10 条。
    static void addScore(int score, int max_tile);

    // 取前 count 名，已经按分数从高到低排好。
    static std::vector<ScoreRecord> getTopScores(int count = 10);

    // 清空排行榜（调试用）。
    static void clearAll();

    static std::string getScorePath();
};
