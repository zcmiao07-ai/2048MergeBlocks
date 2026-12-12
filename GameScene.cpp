#include "GameScene.h"
#include "GameConfig.h"
#include "MainMenuScene.h"
#include "SaveManager.h"
#include "ScoreManager.h"
#include "HintManager.h"

#include <cstdio>
#include <string>

USING_NS_CC;

bool GameScene::s_start_new_game = false;

void GameScene::prepareNewGame() {
    s_start_new_game = true;
}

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

static Color3B textColor(int value) {
    if (value <= 4) {
        return Color3B(119, 110, 101);
    }
    return Color3B(249, 246, 242);
}

static int maxTileValue(const GameData::Board& board) {
    int best = 0;
    for (int row = 0; row < kBoardSize; row++) {
        for (int col = 0; col < kBoardSize; col++) {
            if (board[row][col] > best) {
                best = board[row][col];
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

    auto background = LayerColor::create(Color4B(250, 248, 239, 255),
                                         visible_size.width, visible_size.height);
    background->setPosition(origin);
    this->addChild(background, 0);

    float board_size = GameLayout::kBoardSize;
    float board_x = origin.x + (visible_size.width - board_size) / 2.0f;
    float board_y = origin.y + 20.0f;

    auto board_bg = LayerColor::create(Color4B(187, 173, 160, 255), board_size, board_size);
    board_bg->setPosition(Vec2(board_x, board_y));
    this->addChild(board_bg, 1);

    _board_node = Node::create();
    _board_node->setPosition(Vec2(board_x, board_y));
    this->addChild(_board_node, 2);

    _score_label = Label::createWithTTF("分数: 0", UI_FONT, 16);
    _score_label->setColor(Color3B(119, 110, 101));
    _score_label->setPosition(Vec2(origin.x + 70, origin.y + board_y + board_size + 20));
    this->addChild(_score_label, 3);

    auto restart_label = Label::createWithTTF("重新开始", UI_FONT, 14);
    restart_label->setColor(Color3B(119, 110, 101));
    auto restart_item = MenuItemLabel::create(restart_label, CC_CALLBACK_1(GameScene::restart, this));
    restart_item->setPosition(Vec2(origin.x + 355, origin.y + board_y + board_size + 20));

    auto back_label = Label::createWithTTF("返回菜单", UI_FONT, 14);
    back_label->setColor(Color3B(119, 110, 101));
    auto back_item = MenuItemLabel::create(back_label, CC_CALLBACK_1(GameScene::backToMenu, this));
    back_item->setPosition(Vec2(origin.x + 440, origin.y + board_y + board_size + 20));

    auto menu = Menu::create(restart_item, back_item, nullptr);
    menu->setPosition(Vec2::ZERO);
    this->addChild(menu, 3);

    auto keyboard = EventListenerKeyboard::create();
    keyboard->onKeyPressed = CC_CALLBACK_2(GameScene::onKeyPressed, this);
    _eventDispatcher->addEventListenerWithSceneGraphPriority(keyboard, this);

    _hint_label = Label::createWithTTF("Z 撤销   H 提示", UI_FONT, 12);
    _hint_label->setColor(Color3B(150, 140, 130));
    _hint_label->setPosition(Vec2(origin.x + visible_size.width - 90, origin.y + 10));
    this->addChild(_hint_label, 3);

    bool loaded = false;
    GameData::Board saved_board;
    int saved_score = 0;
    int saved_moves = 0;
    if (!s_start_new_game) {
        loaded = SaveManager::loadGame(saved_board, saved_score, saved_moves);
    }
    s_start_new_game = false;

    if (loaded) {
        _logic.setBoard(saved_board, saved_score);
        _move_count = saved_moves;
    } else {
        _logic.initGame();
        _move_count = 0;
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

    float cell_size = GameLayout::kBoardSize / (float)kBoardSize;
    float gap = GameLayout::kTileGap;
    float tile_size = cell_size - gap;

    for (int row = 0; row < kBoardSize; row++) {
        for (int col = 0; col < kBoardSize; col++) {
            int value = _logic.getCell(row, col);

            float x = col * cell_size + gap / 2.0f;
            float y = (kBoardSize - 1 - row) * cell_size + gap / 2.0f;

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
    sprintf(buffer, "分数: %d", _logic.getScore());
    _score_label->setString(buffer);
}

void GameScene::onKeyPressed(EventKeyboard::KeyCode code, Event* event) {
    if (_game_over) {
        return;
    }
    switch (code) {
        case EventKeyboard::KeyCode::KEY_LEFT_ARROW:
            doMove(GameLogic::Direction::kLeft);
            break;
        case EventKeyboard::KeyCode::KEY_RIGHT_ARROW:
            doMove(GameLogic::Direction::kRight);
            break;
        case EventKeyboard::KeyCode::KEY_UP_ARROW:
            doMove(GameLogic::Direction::kUp);
            break;
        case EventKeyboard::KeyCode::KEY_DOWN_ARROW:
            doMove(GameLogic::Direction::kDown);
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

void GameScene::doMove(GameLogic::Direction direction) {
    UndoManager::Snapshot before;
    before.board = _logic.getBoard();
    before.score = _logic.getScore();
    before.move_count = _move_count;

    if (!_logic.move(direction)) {
        return;
    }

    _undo_manager.push(before);
    _move_count += 1;

    drawBoard();
    updateScoreLabel();
    SaveManager::saveGame(_logic.getBoard(), _logic.getScore(), _move_count);

    if (_logic.consumeWinEvent()) {
        auto win_tip = Label::createWithTTF("达成 2048！可继续挑战", UI_FONT, 18);
        win_tip->setPosition(Vec2(Director::getInstance()->getVisibleSize().width / 2.0f,
                                  Director::getInstance()->getVisibleSize().height / 2.0f + 40));
        win_tip->setColor(Color3B(237, 160, 20));
        win_tip->setTag(998);
        this->addChild(win_tip, 10);
        win_tip->runAction(Sequence::create(DelayTime::create(2.5f),
                                            RemoveSelf::create(), nullptr));
    }

    if (_logic.isGameOver()) {
        _game_over = true;
        ScoreManager::addScore(_logic.getScore(), maxTileValue(_logic.getBoard()));
        SaveManager::clearSave();
        auto tip = Label::createWithTTF("游戏结束，点右上角重新开始", UI_FONT, 18);
        tip->setPosition(Vec2(Director::getInstance()->getVisibleSize().width / 2.0f,
                              Director::getInstance()->getVisibleSize().height / 2.0f));
        tip->setColor(Color3B::RED);
        tip->setTag(999);
        this->addChild(tip, 10);
    }
}

void GameScene::backToMenu(Ref* sender) {
    Director::getInstance()->replaceScene(MainMenuScene::createScene());
}

void GameScene::undoLastMove() {
    UndoManager::Snapshot snapshot;
    if (!_undo_manager.undo(snapshot)) {
        return;
    }

    _logic.setBoard(snapshot.board, snapshot.score);
    _move_count = snapshot.move_count;
    _game_over = false;

    auto old_tip = this->getChildByTag(999);
    if (old_tip != nullptr) {
        old_tip->removeFromParent();
    }

    drawBoard();
    updateScoreLabel();
    SaveManager::saveGame(_logic.getBoard(), _logic.getScore(), _move_count);
}

void GameScene::showHint() {
    GameLogic::Direction direction;
    if (!HintManager::getHint(_logic.getBoard(), direction)) {
        _hint_label->setString("还没有能走的方向");
    } else {
        const char* names[4] = { "上", "下", "左", "右" };
        int index = (int)direction;
        _hint_label->setString(std::string("建议往") + names[index] + "走");
    }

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

    _logic.restartGame();
    _move_count = 0;
    _game_over = false;
    _undo_manager.clear();
    SaveManager::clearSave();

    drawBoard();
    updateScoreLabel();
}
