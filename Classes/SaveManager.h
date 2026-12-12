#pragma once

// ============================================================
//  SaveManager.h
//  未完成对局的存档：写到本地文件，下次启动能读回来。
//  存档只认 GameState，不要另存一份棋盘。
//  负责人：成员 B
// ============================================================

#include <string>
#include "GameState.h"

class SaveManager {
public:
    // 把当前这局存到文件，成功返回 true。
    static bool saveGame(const GameState& state);

    // 从文件读回一局。文件不存在或格式坏了返回 false，state 保持原样。
    static bool loadGame(GameState& state);

    // 有没有可用的存档。
    static bool hasSave();

    // 删除存档（新开一局时调用）。
    static void clearSave();

    // 存档文件的完整路径，出问题时方便打印出来看。
    static std::string getSavePath();
};
