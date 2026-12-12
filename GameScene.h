#pragma once

#include "cocos2d.h"
#include "GameLogic.h"
#include "UndoManager.h"

class GameScene : public cocos2d::Scene {
public:
    static cocos2d::Scene* createScene();

    static void prepareNewGame();

    virtual bool init() override;

    CREATE_FUNC(GameScene);

private:
    void drawBoard();
    void updateScoreLabel();
    void onKeyPressed(cocos2d::EventKeyboard::KeyCode code, cocos2d::Event* event);
    void doMove(GameLogic::Direction direction);
    void restart(cocos2d::Ref* sender);
    void backToMenu(cocos2d::Ref* sender);
    void undoLastMove();
    void showHint();

    GameLogic _logic;
    UndoManager _undo_manager;
    cocos2d::Node* _board_node = nullptr;
    cocos2d::Label* _score_label = nullptr;
    cocos2d::Label* _hint_label = nullptr;
    int _move_count = 0;
    bool _game_over = false;

    static bool s_start_new_game;
};
