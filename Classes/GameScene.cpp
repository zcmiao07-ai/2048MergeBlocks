#include "GameScene.h"
#include "GameConfig.h"

#include <cstdio>
#include <string>

USING_NS_CC;

// 不同数字给不同底色，纯视觉，不影响规则。
static Color3B tileColor(int value) {
    switch (value) {
        case 0:    return Color3B(205, 193, 180);
        case 2:    return Color3B(238, 228, 218);
        case 4:    return Color3B(237, 224, 200);
        case 8:    return Color3B(242, 177, 121);
        case 16:   return Color3B(245, 149, 99);
        case 32:   return Color3B(246, 124, 95);
        case 64:   return Color3B(246, 94, 59);
        case 128:  return Color3B(237, 207, 114);
        case 256:  return Color3B(237, 204, 97);
        case 512:  return Color3B(237, 200, 80);
        case 1024: return Color3B(237, 197, 63);
        case 2048: return Color3B(237, 194, 46);
        default:   return Color3B(60, 58, 50);
    }
}

// 数字越大颜色越浅（深色底上用白字，浅色底上用黑字）。
static Color3B textColor(int value) {
    if (value <= 4) {
        return Color3B(119, 110, 101);
    }
    return Color3B(249, 246, 242);
}

Scene* GameScene::createScene() {
    return GameScene::create();
}

bool GameScene::init() {
    if (!Scene::init()) {
        return false;
    }

    Size visible_size = Director::getInstance()->getVisibleSize();
    Vec2 origin = Director::getInstance()->getVisibleOrigin();

    // 背景
    auto background = LayerColor::create(Color4B(250, 248, 239, 255),
                                         visible_size.width, visible_size.height);
    background->setPosition(origin);
    this->addChild(background, 0);

    // 棋盘底板（比格子范围大一圈，看起来像一块板子）
    float board_size = GameLayout::kBoardSize;
    float board_x = origin.x + (visible_size.width - board_size) / 2.0f;
    float board_y = origin.y + 20.0f;

    auto board_bg = LayerColor::create(Color4B(187, 173, 160, 255), board_size, board_size);
    board_bg->setPosition(Vec2(board_x, board_y));
    this->addChild(board_bg, 1);

    _board_node = Node::create();
    _board_node->setPosition(Vec2(board_x, board_y));
    this->addChild(_board_node, 2);

    // 顶部分数
    _score_label = Label::createWithTTF("分数: 0", UI_FONT, 16);
    _score_label->setColor(Color3B(119, 110, 101));   // 深棕灰，浅底上才看得见
    _score_label->setPosition(Vec2(origin.x + 70, origin.y + board_y + board_size + 20));
    this->addChild(_score_label, 3);

    // 重新开始按钮
    auto restart_label = Label::createWithTTF("重新开始", UI_FONT, 14);
    restart_label->setColor(Color3B(119, 110, 101));
    auto restart_item = MenuItemLabel::create(restart_label, CC_CALLBACK_1(GameScene::restart, this));
    restart_item->setPosition(Vec2(origin.x + 380, origin.y + board_y + board_size + 20));
    auto menu = Menu::create(restart_item, nullptr);
    menu->setPosition(Vec2::ZERO);
    this->addChild(menu, 3);

    // 键盘监听
    auto keyboard = EventListenerKeyboard::create();
    keyboard->onKeyPressed = CC_CALLBACK_2(GameScene::onKeyPressed, this);
    _eventDispatcher->addEventListenerWithSceneGraphPriority(keyboard, this);

    // 开局：清空棋盘，随机放两个方块
    _state.reset(4, 4);
    _state.board.spawnRandom();
    _state.board.spawnRandom();
    _game_over = false;

    drawBoard();
    updateScoreLabel();
    return true;
}

void GameScene::drawBoard() {
    if (_board_node == nullptr) {
        return;
    }
    _board_node->removeAllChildren();

    int rows = _state.board.getRows();
    int cols = _state.board.getCols();

    float cell_size = GameLayout::kBoardSize / (float)cols;
    float gap = GameLayout::kTileGap;
    float tile_size = cell_size - gap;

    for (int row = 0; row < rows; row++) {
        for (int col = 0; col < cols; col++) {
            int value = _state.board.getCell(row, col);

            // cocos 的 y 轴朝上，第 0 行要画在最上面，所以这里用 (rows - 1 - row)
            float x = col * cell_size + gap / 2.0f;
            float y = (rows - 1 - row) * cell_size + gap / 2.0f;

            auto tile = LayerColor::create(Color4B(tileColor(value)), tile_size, tile_size);
            tile->setPosition(Vec2(x, y));
            _board_node->addChild(tile);

            if (value > 0) {
                char buffer[16];
                sprintf(buffer, "%d", value);
                int font_size = (int)(tile_size * 0.38f);
                if (value >= 1024) {
                    font_size = (int)(tile_size * 0.28f);
                }
                auto number = Label::createWithSystemFont(buffer, "Arial", font_size);
                number->setPosition(Vec2(tile_size / 2.0f, tile_size / 2.0f));
                number->setColor(textColor(value));
                tile->addChild(number);
            }
        }
    }
}

void GameScene::updateScoreLabel() {
    if (_score_label == nullptr) {
        return;
    }
    char buffer[64];
    sprintf(buffer, "分数: %d", _state.score);
    _score_label->setString(buffer);
}

void GameScene::onKeyPressed(EventKeyboard::KeyCode code, Event* event) {
    if (_game_over) {
        return;
    }
    switch (code) {
        case EventKeyboard::KeyCode::KEY_LEFT_ARROW:
            doMove(Direction::Left);
            break;
        case EventKeyboard::KeyCode::KEY_RIGHT_ARROW:
            doMove(Direction::Right);
            break;
        case EventKeyboard::KeyCode::KEY_UP_ARROW:
            doMove(Direction::Up);
            break;
        case EventKeyboard::KeyCode::KEY_DOWN_ARROW:
            doMove(Direction::Down);
            break;
        default:
            break;
    }
}

void GameScene::doMove(Direction direction) {
    MoveResult result;
    _state.board.move(direction, result);

    // 无效移动：什么都不发生，也不生成新方块。
    if (!result.changed) {
        return;
    }

    _state.score += result.score_gained;
    _state.move_count += 1;

    drawBoard();
    updateScoreLabel();

    if (result.game_over) {
        _game_over = true;
        auto tip = Label::createWithTTF("游戏结束，点右上角重新开始", UI_FONT, 18);
        tip->setPosition(Vec2(Director::getInstance()->getVisibleSize().width / 2.0f,
                              Director::getInstance()->getVisibleSize().height / 2.0f));
        tip->setColor(Color3B::RED);
        tip->setTag(999);
        this->addChild(tip, 10);
    }
}

void GameScene::restart(Ref* sender) {
    auto old_tip = this->getChildByTag(999);
    if (old_tip != nullptr) {
        old_tip->removeFromParent();
    }

    _state.reset(4, 4);
    _state.board.spawnRandom();
    _state.board.spawnRandom();
    _game_over = false;

    drawBoard();
    updateScoreLabel();
}
