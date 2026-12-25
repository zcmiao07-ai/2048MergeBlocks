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

    auto title = Label::createWithSystemFont("2048", "Arial", 44);
    title->setColor(Color3B(119, 110, 101));
    title->setPosition(Vec2(center.x, origin.y + 290));
    addChild(title, 1);

    Vector<MenuItem*> items;

    auto makeItem = [](const std::string& text,
                       const ccMenuCallback& callback) -> MenuItemLabel* {
        auto label = Label::createWithTTF(text, UI_FONT, 17);
        label->setColor(Color3B(119, 110, 101));
        return MenuItemLabel::create(label, callback);
    };

    items.pushBack(makeItem("经典模式：3 × 3",
        [](Ref*) { GameScene::prepareNewGame(3); Director::getInstance()->replaceScene(GameScene::createScene()); }));
    items.pushBack(makeItem("经典模式：4 × 4",
        [](Ref*) { GameScene::prepareNewGame(4); Director::getInstance()->replaceScene(GameScene::createScene()); }));
    items.pushBack(makeItem("经典模式：5 × 5",
        [](Ref*) { GameScene::prepareNewGame(5); Director::getInstance()->replaceScene(GameScene::createScene()); }));

    items.pushBack(makeItem("挑战一：合成 64（12 步）",
        CC_CALLBACK_1(MainMenuScene::onStartChallenge1, this)));

    items.pushBack(makeItem("挑战二：合成 256（150 步）",
        CC_CALLBACK_1(MainMenuScene::onStartChallenge2, this)));

    if (SaveManager::hasSave()) {
        items.pushBack(makeItem("继续经典游戏",
            CC_CALLBACK_1(MainMenuScene::onContinueGame, this)));
    }

    if (ChallengeMode::getInstance()->hasSave()) {
        items.pushBack(makeItem("继续挑战",
            CC_CALLBACK_1(MainMenuScene::onContinueChallenge, this)));
    }

    // 按实际按钮数量垂直居中排布，保证有存档时也不贴边、不与排行榜重叠
    const int itemCount = static_cast<int>(items.size());
    const float lineGap = 28.0f;
    const float groupCenterY = origin.y + 160.0f;
    for (int i = 0; i < itemCount; ++i) {
        const float y = groupCenterY + (itemCount - 1) * 0.5f * lineGap - i * lineGap;
        items.at(i)->setPosition(Vec2(center.x, y));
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
