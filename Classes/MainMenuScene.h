#pragma once

#include "cocos2d.h"

class MainMenuScene : public cocos2d::Scene {
public:
    static cocos2d::Scene* createScene();
    virtual bool init() override;
    CREATE_FUNC(MainMenuScene);

private:
    void onStartGame(cocos2d::Ref* sender);
    void onContinueGame(cocos2d::Ref* sender);
    void onStartChallenge1(cocos2d::Ref* sender);
    void onStartChallenge2(cocos2d::Ref* sender);
    void onContinueChallenge(cocos2d::Ref* sender);
};
