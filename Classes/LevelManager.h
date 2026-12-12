#pragma once

// ============================================================
//  LevelManager.h
//  管理两关固定挑战关卡。关卡数据直接写死在 .cpp 里，
//  不读 JSON、不读配置文件 —— 两个新手引入解析器纯属自找麻烦。
//  负责人：成员 B
// ============================================================

#include <vector>
#include "LevelConfig.h"

class LevelManager {
public:
    // 一共有几关
    static int getLevelCount();

    // 取第 index 关（从 0 开始）。越界时返回第 0 关。
    static const LevelConfig& getLevel(int index);

    // 检查一关的配置是否合法：数字都是 2 的幂、步数目标合理。
    static bool isValid(const LevelConfig& level);
};
