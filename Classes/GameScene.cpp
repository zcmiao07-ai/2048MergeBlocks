#include "GameScene.h"
#include "GameConfig.h"
#include "SaveManager.h"
#include "ScoreManager.h"
#include "HintManager.h"

#include <cstdio>
#include <string>

USING_NS_CC;

// 主菜单点"开始游戏"时置 true，init 里看到它就不读存档了。
bool GameScene::s_start_new_game = false;

void GameScene::prepareNewGame() {
    s_start_new_game = true;
}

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

// 棋盘上最大的那个数，排行榜要记它。
static int maxTileValue(const Board& board) {
    int best = 0;
    for (int row = 0; row < board.getRows(); row++) {
        for (int col = 0; col < board.getCols(); col++) {
            if (board.getCell(row, col) > best) {
                best = board.getCell(row, col);
            }
        }
    }
    return best;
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

    // 底部那行提示（按 H 时显示推荐方向）。放在右下角，避开左下角的调试信息
    _hint_label = Label::createWithTTF("Z 撤销   H 提示", UI_FONT, 12);
    _hint_label->setColor(Color3B(150, 140, 130));
    _hint_label->setPosition(Vec2(origin.x + visible_size.width - 90, origin.y + 10));
    this->addChild(_hint_label, 3);

    // 开局：主菜单点"开始游戏"就从零开，否则先试着读存档
    bool loaded = false;
    if (!s_start_new_game) {
        loaded = SaveManager::loadGame(_state);
    }
    s_start_new_game = false;

    if (!loaded) {
        _state.reset(4, 4);
        _state.board.spawnRandom();
        _state.board.spawnRandom();
        SaveManager::clearSave();
    }
    _undo_manager.clear();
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
        case EventKeyboard::KeyCode::KEY_Z:
            undoLastMove();
            break;
        case EventKeyboard::KeyCode::KEY_H:
            showHint();
            break;
        default:
            break;
    }
}

void GameScene::doMove(Direction direction) {
    MoveResult result;
    GameState before = _state;          // 撤销用：先留一份移动前的状态
    _state.board.move(direction, result);

    // 无效移动：什么都不发生，也不生成新方块。
    if (!result.changed) {
        return;
    }

    _undo_manager.push(before);         // 真动了才记一步
    _state.score += result.score_gained;
    _state.move_count += 1;

    drawBoard();
    updateScoreLabel();
    SaveManager::saveGame(_state);      // 每走一步都存一次，关掉程序也不丢

    if (result.game_over) {
        _game_over = true;
        ScoreManager::addScore(_state.score, maxTileValue(_state.board));
        SaveManager::clearSave();       // 这局结束了，别再"继续"它
        auto tip = Label::createWithTTF("游戏结束，点右上角重新开始", UI_FONT, 18);
        tip->setPosition(Vec2(Director::getInstance()->getVisibleSize().width / 2.0f,
                              Director::getInstance()->getVisibleSize().height / 2.0f));
        tip->setColor(Color3B::RED);
        tip->setTag(999);
        this->addChild(tip, 10);
    }
}

void GameScene::undoLastMove() {
    if (!_undo_manager.undo(_state)) {
        return;                          // 没有历史，什么也不做
    }

    _game_over = false;
    auto old_tip = this->getChildByTag(999);
    if (old_tip != nullptr) {
        old_tip->removeFromParent();
    }

    drawBoard();
    updateScoreLabel();
    SaveManager::saveGame(_state);
}

void GameScene::showHint() {
    Direction direction;
    if (!HintManager::getHint(_state.board, direction)) {
        _hint_label->setString("还没有能走的方向");
    } else {
        const char* names[4] = { "上", "下", "左", "右" };
        int index = (int)direction;
        _hint_label->setString(std::string("建议往") + names[index] + "走");
    }

    // 1.5 秒后把提示恢复成操作说明
    _hint_label->stopAllActions();
    _hint_label->runAction(Sequence::create(
        DelayTime::create(1.5f),
        CallFunc::create([this]() {
            if (_hint_label != nullptr) {
                _hint_label->setString("Z 撤销   H 提示");
            }
        }),
        nullptr));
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
    _undo_manager.clear();          // 新一局，旧的撤销记录作废
    SaveManager::clearSave();

    drawBoard();
    updateScoreLabel();
}
