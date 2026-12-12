#pragma once

// ============================================================
//  GameConfig.h
//  全局共用的枚举与结果结构体。
//  这个文件是两个人（A/B）的接口基准，改动前必须先商量。
// ============================================================

#include <string>

// 移动方向。四个值分别对应键盘的 上/下/左/右。
enum class Direction {
    Up,
    Down,
    Left,
    Right
};

// 一次移动之后，新方块生成在哪里、是什么数字。
struct SpawnEvent {
    int row = -1;     // -1 表示没有生成
    int col = -1;
    int value = 0;
};

// 一次移动的完整结果。界面层只需要看这个结构体，不用自己算规则。
struct MoveResult {
    bool changed = false;         // 棋盘是否真的变了（没变 = 无效移动）
    int score_gained = 0;         // 本次移动新增加的分数
    bool reached_target = false;  // 本次移动是否刚好合出了目标数字（如 2048）
    bool game_over = false;       // 本次移动后是否已经无路可走
    SpawnEvent spawned;           // 新生成的方块
};

// 游戏模式。今晚只实现 Classic，Challenge 留到明天接。
enum class GameMode {
    Classic,
    Challenge
};

// 单个方块的像素尺寸与间距，界面层和测试代码都从这里取，避免各处写死不同的数字。
namespace GameLayout {
    constexpr float kDesignWidth   = 480.0f;   // AppDelegate 里写死的设计分辨率
    constexpr float kDesignHeight  = 320.0f;
    constexpr float kBoardSize     = 240.0f;   // 棋盘整体边长
    constexpr float kTileGap       = 6.0f;     // 格子之间空隙
    constexpr float kScoreBarHeight = 40.0f;   // 顶部分数条高度
}

// 界面用的中文字体文件（随工程放在 proj.win32/res/fonts/ 下）。
// 必须用文件字体：系统字体接口在本机渲染不出汉字，会显示成一堆方块。
#define UI_FONT "fonts/simhei.ttf"
