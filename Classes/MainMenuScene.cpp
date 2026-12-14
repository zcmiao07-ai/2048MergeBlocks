#include "MainMenuScene.h"

#include "GameScene.h"
#include "GameConfig.h"
#include "SaveManager.h"
#include "ScoreManager.h"
#include "ChallengeMode.h"

#include <cstdio>
#include <string>
#include <vector>

USING_NS_CC;

Scene* MainMenuScene::createScene() {
    return MainMenuScene::create();
}

bool MainMenuScene::init() {
    if (!Scene::init()) return false;

    ChallengeMode::setSavePath(
        FileUtils::getInstance()->getWritablePath() + "2048_challenge_save.txt");

    const Size visibleSize = Director::getInstance()->getVisibleSize();
    const Vec2 origin = Director::getInstance()->getVisibleOrigin();
    const Vec2 center(origin.x + visibleSize.width / 2.0f,
                      origin.y + visibleSize.height / 2.0f);

    auto background = LayerColor::create(Color4B(250, 248, 239, 255),
                                         visibleSize.width, visibleSize.height);
    background->setPosition(origin);
    addChild(background, 0);

    auto title = Label::createWithSystemFont("2048", "Arial", 48);
    title->setColor(Color3B(119, 110, 101));
    title->setPosition(Vec2(center.x, center.y + 125));
    addChild(title, 1);

    std::vector<MenuItem*> items;

    auto makeItem = [](const std::string& text,
                       const ccMenuCallback& callback,
                       const Vec2& position) -> MenuItemLabel* {
        auto label = Label::createWithTTF(text, UI_FONT, 18);
        label->setColor(Color3B(249, 246, 242));
        auto item = MenuItemLabel::create(label, callback);
        item->setPosition(position);
        return item;
    };

    items.push_back(makeItem("开始经典游戏",
        CC_CALLBACK_1(MainMenuScene::onStartGame, this),
        Vec2(center.x, center.y + 65)));

    items.push_back(makeItem("挑战一：合成 64（12 步）",
        CC_CALLBACK_1(MainMenuScene::onStartChallenge1, this),
        Vec2(center.x, center.y + 20)));

    items.push_back(makeItem("挑战二：合成 256（40 步）",
        CC_CALLBACK_1(MainMenuScene::onStartChallenge2, this),
        Vec2(center.x, center.y - 25)));

    if (SaveManager::hasSave()) {
        items.push_back(makeItem("继续经典游戏",
            CC_CALLBACK_1(MainMenuScene::onContinueGame, this),
            Vec2(center.x, center.y - 70)));
    }

    if (ChallengeMode::getInstance()->hasSave()) {
        items.push_back(makeItem("继续挑战",
            CC_CALLBACK_1(MainMenuScene::onContinueChallenge, this),
            Vec2(center.x, center.y - (SaveManager::hasSave() ? 115 : 70))));
    }

    auto menu = Menu::createWithArray(items);
    menu->setPosition(Vec2::ZERO);
    addChild(menu, 2);

    const std::vector<ScoreRecord> topScores = ScoreManager::getTopScores(3);
    if (!topScores.empty()) {
        std::string text = "排行榜: ";
        char buffer[64];
        for (int i = 0; i < static_cast<int>(topScores.size()); ++i) {
            std::sprintf(buffer, "%d. %d   ", i + 1, topScores[i].score);
            text += buffer;
        }
        auto scoreLabel = Label::createWithTTF(text, UI_FONT, 12);
        scoreLabel->setColor(Color3B(150, 140, 130));
        scoreLabel->setPosition(Vec2(center.x, origin.y + 25));
        addChild(scoreLabel, 2);
    }

    return true;
}

void MainMenuScene::onStartGame(Ref*) {
    GameScene::prepareNewGame();
    Director::getInstance()->replaceScene(GameScene::createScene());
}

void MainMenuScene::onContinueGame(Ref*) {
    // 不设置“新游戏”标记，让 GameScene::init() 正常读取经典模式存档。
    Director::getInstance()->replaceScene(GameScene::createScene());
}

void MainMenuScene::onStartChallenge1(Ref*) {
    GameScene::prepareChallenge(1);
    Director::getInstance()->replaceScene(GameScene::createScene());
}

void MainMenuScene::onStartChallenge2(Ref*) {
    GameScene::prepareChallenge(2);
    Director::getInstance()->replaceScene(GameScene::createScene());
}

void MainMenuScene::onContinueChallenge(Ref*) {
    GameScene::prepareContinueChallenge();
    Director::getInstance()->replaceScene(GameScene::createScene());
}
