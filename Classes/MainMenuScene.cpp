#include "MainMenuScene.h"
#include "GameScene.h"
#include "GameConfig.h"
#include "SaveManager.h"
#include "ScoreManager.h"

#include <cstdio>
#include <string>
#include <vector>

USING_NS_CC;

Scene* MainMenuScene::createScene() {
    return MainMenuScene::create();
}

bool MainMenuScene::init() {
    if (!Scene::init()) {
        return false;
    }

    Size visible_size = Director::getInstance()->getVisibleSize();
    Vec2 origin = Director::getInstance()->getVisibleOrigin();
    Vec2 center(origin.x + visible_size.width / 2.0f,
                origin.y + visible_size.height / 2.0f);

    auto background = LayerColor::create(Color4B(250, 248, 239, 255),
                                         visible_size.width, visible_size.height);
    background->setPosition(origin);
    this->addChild(background, 0);

    auto title = Label::createWithSystemFont("2048", "Arial", 48);
    title->setColor(Color3B(119, 110, 101));
    title->setPosition(Vec2(center.x, center.y + 50));
    this->addChild(title, 1);

    auto start_label = Label::createWithTTF("开始游戏", UI_FONT, 20);
    start_label->setColor(Color3B(249, 246, 242));
    auto start_item = MenuItemLabel::create(start_label, CC_CALLBACK_1(MainMenuScene::onStartGame, this));
    start_item->setPosition(Vec2(center.x, center.y - 20));

    // 给按钮加一块底色，让它看起来像个按钮
    auto button_bg = LayerColor::create(Color4B(143, 122, 102, 255), 120, 40);
    button_bg->setPosition(Vec2(center.x - 60, center.y - 40));
    this->addChild(button_bg, 1);

    auto menu = Menu::create(start_item, nullptr);
    menu->setPosition(Vec2::ZERO);
    this->addChild(menu, 2);

    // 有存档才显示"继续游戏"
    if (SaveManager::hasSave()) {
        auto continue_label = Label::createWithTTF("继续游戏", UI_FONT, 16);
        continue_label->setColor(Color3B(119, 110, 101));
        auto continue_item = MenuItemLabel::create(continue_label,
                                                   CC_CALLBACK_1(MainMenuScene::onContinueGame, this));
        continue_item->setPosition(Vec2(center.x, center.y - 72));
        auto continue_menu = Menu::create(continue_item, nullptr);
        continue_menu->setPosition(Vec2::ZERO);
        this->addChild(continue_menu, 2);
    }

    // 排行榜前三名（没有记录就不显示）
    std::vector<ScoreRecord> top_scores = ScoreManager::getTopScores(3);
    if (!top_scores.empty()) {
        std::string text = "排行榜: ";
        char buffer[64];
        for (int i = 0; i < (int)top_scores.size(); i++) {
            sprintf(buffer, "%d. %d   ", i + 1, top_scores[i].score);
            text += buffer;
        }
        auto score_label = Label::createWithTTF(text, UI_FONT, 12);
        score_label->setColor(Color3B(150, 140, 130));
        score_label->setPosition(Vec2(center.x, center.y - 110));
        this->addChild(score_label, 2);
    }

    return true;
}

void MainMenuScene::onStartGame(Ref* sender) {
    GameScene::prepareNewGame();     // 从零开始，别读旧存档
    Director::getInstance()->replaceScene(GameScene::createScene());
}

void MainMenuScene::onContinueGame(Ref* sender) {
    Director::getInstance()->replaceScene(GameScene::createScene());
}
