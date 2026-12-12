#pragma once

// ============================================================
//  MainMenuScene.h
//  主菜单：标题 + 开始游戏按钮。
//  今晚只做这一个入口，挑战/编辑器等明天再往里加。
// ============================================================

#include "cocos2d.h"

class MainMenuScene : public cocos2d::Scene {
public:
    static cocos2d::Scene* createScene();

    virtual bool init() override;

    CREATE_FUNC(MainMenuScene);

private:
    void onStartGame(cocos2d::Ref* sender);
    void onContinueGame(cocos2d::Ref* sender);
};
