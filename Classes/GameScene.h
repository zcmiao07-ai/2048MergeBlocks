#pragma once

// ============================================================
//  GameScene.h
//  游戏主界面：画棋盘、画数字、接方向键。
//  它只负责"显示"，合并规则全在 Board 里。
//  负责人：成员 A
// ============================================================

#include "cocos2d.h"
#include "GameState.h"
#include "UndoManager.h"

class GameScene : public cocos2d::Scene {
public:
    static cocos2d::Scene* createScene();

    // 主菜单点"开始游戏"之前调用一次，表示这局从零开始、不要读存档。
    static void prepareNewGame();

    virtual bool init() override;

    CREATE_FUNC(GameScene);

private:
    void drawBoard();          // 清空重画整块棋盘
    void updateScoreLabel();   // 刷新顶部分数
    void onKeyPressed(cocos2d::EventKeyboard::KeyCode code, cocos2d::Event* event);
    void doMove(Direction direction);
    void restart(cocos2d::Ref* sender);
    void undoLastMove();       // 按 Z 撤销一步
    void showHint();           // 按 H 提示一个能走的方向

    GameState _state;                             // 这一局的全部数据
    UndoManager _undo_manager;                    // 撤销用的历史栈
    cocos2d::Node* _board_node = nullptr;         // 棋盘节点（重画时清它的子节点）
    cocos2d::Label* _score_label = nullptr;       // 顶部分数
    cocos2d::Label* _hint_label = nullptr;        // 提示那一行字
    bool _game_over = false;

    static bool s_start_new_game;                 // 见 prepareNewGame()
};
