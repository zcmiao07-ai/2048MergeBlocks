#pragma once

// ============================================================
//  GameScene.h
//  游戏主界面：画棋盘、画数字、接方向键。
//  它只负责"显示"，合并规则全在 Board 里。
//  负责人：成员 A
// ============================================================

#include "cocos2d.h"
#include "GameState.h"

class GameScene : public cocos2d::Scene {
public:
    static cocos2d::Scene* createScene();

    virtual bool init() override;

    CREATE_FUNC(GameScene);

private:
    void drawBoard();          // 清空重画整块棋盘
    void updateScoreLabel();   // 刷新顶部分数
    void onKeyPressed(cocos2d::EventKeyboard::KeyCode code, cocos2d::Event* event);
    void doMove(Direction direction);
    void restart(cocos2d::Ref* sender);

    GameState _state;                             // 这一局的全部数据
    cocos2d::Node* _board_node = nullptr;         // 棋盘节点（重画时清它的子节点）
    cocos2d::Label* _score_label = nullptr;       // 顶部分数
    bool _game_over = false;
};
