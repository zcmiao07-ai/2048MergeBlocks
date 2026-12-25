#pragma once

#include "cocos2d.h"
#include "GameLogic.h"
#include "UndoManager.h"
#include <string>

class GameScene : public cocos2d::Scene {
public:
    static cocos2d::Scene* createScene();
    static void prepareNewGame(int boardSize = 4);
    static void prepareChallenge(int challengeId);
    static void prepareContinueChallenge();

    virtual bool init() override;
    CREATE_FUNC(GameScene);

private:
    void drawBoard();
    void updateScoreLabel();
    void updateModeLabel();
    void showResult(const std::string& message, bool won);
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
    cocos2d::Label* _mode_label = nullptr;

    int _move_count = 0;
    int _challenge_id = 0;
    bool _challenge_mode = false;
    bool _game_over = false;

    static bool s_start_new_game;
    static bool s_start_challenge;
    static bool s_continue_challenge;
    static int s_challenge_id;
    static int s_classic_board_size;
    cocos2d::Vec2 _touch_start;
};
