#include "MainMenuScene.h"
#include "GameScene.h"
#include "GameConfig.h"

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

    return true;
}

void MainMenuScene::onStartGame(Ref* sender) {
    Director::getInstance()->replaceScene(GameScene::createScene());
}
