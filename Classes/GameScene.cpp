#include "GameScene.h"

#include "GameConfig.h"
#include "MainMenuScene.h"
#include "SaveManager.h"
#include "ScoreManager.h"
#include "HintManager.h"
#include "ChallengeMode.h"
#include "LevelConfig.h"

#include <cstdio>
#include <string>
#include <cmath>

USING_NS_CC;

bool GameScene::s_start_new_game = false;
bool GameScene::s_start_challenge = false;
bool GameScene::s_continue_challenge = false;
int GameScene::s_challenge_id = 0;
int GameScene::s_classic_board_size = 4;

void GameScene::prepareNewGame(int boardSize) {
    s_classic_board_size = boardSize;
    s_start_new_game = true;
    s_start_challenge = false;
    s_continue_challenge = false;
}

void GameScene::prepareChallenge(int challengeId) {
    s_start_new_game = false;
    s_start_challenge = true;
    s_continue_challenge = false;
    s_challenge_id = challengeId;
}

void GameScene::prepareContinueChallenge() {
    s_start_new_game = false;
    s_start_challenge = false;
    s_continue_challenge = true;
}

static Color3B tileColor(int value) {
    switch (value) {
        case 0: return Color3B(205, 193, 180);
        case 2: return Color3B(238, 228, 218);
        case 4: return Color3B(237, 224, 200);
        case 8: return Color3B(242, 177, 121);
        case 16: return Color3B(245, 149, 99);
        case 32: return Color3B(246, 124, 95);
        case 64: return Color3B(246, 94, 59);
        case 128: return Color3B(237, 207, 114);
        case 256: return Color3B(237, 204, 97);
        case 512: return Color3B(237, 200, 80);
        case 1024: return Color3B(237, 197, 63);
        case 2048: return Color3B(237, 194, 46);
        default: return Color3B(60, 58, 50);
    }
}

static Color3B textColor(int value) {
    return value <= 4 ? Color3B(119, 110, 101) : Color3B(249, 246, 242);
}

static int maxTileValue(const GameData::Board& board) {
    int best = 0;
    for (int r = 0; r < GameData::getBoardSize(); ++r)
        for (int c = 0; c < GameData::getBoardSize(); ++c)
            if (board[r][c] > best) best = board[r][c];
    return best;
}

Scene* GameScene::createScene() {
    return GameScene::create();
}

bool GameScene::init() {
    if (!Scene::init()) return false;

    ChallengeMode::setSavePath(
        FileUtils::getInstance()->getWritablePath() + "2048_challenge_save.txt");

    Size visibleSize = Director::getInstance()->getVisibleSize();
    Vec2 origin = Director::getInstance()->getVisibleOrigin();

    auto background = LayerColor::create(Color4B(250, 248, 239, 255),
                                         visibleSize.width, visibleSize.height);
    background->setPosition(origin);
    addChild(background, 0);

    const float boardSize = GameLayout::kBoardSize;
    const float boardX = origin.x + (visibleSize.width - boardSize) / 2.0f;
    const float boardY = origin.y + 20.0f;

    auto boardBg = LayerColor::create(Color4B(187, 173, 160, 255), boardSize, boardSize);
    boardBg->setPosition(Vec2(boardX, boardY));
    addChild(boardBg, 1);

    _board_node = Node::create();
    _board_node->setPosition(Vec2(boardX, boardY));
    addChild(_board_node, 2);

    _score_label = Label::createWithTTF("分数: 0", UI_FONT, 16);
    _score_label->setColor(Color3B(119, 110, 101));
    _score_label->setPosition(Vec2(origin.x + 70, origin.y + boardY + boardSize + 20));
    addChild(_score_label, 3);

    _mode_label = Label::createWithTTF("", UI_FONT, 13);
    _mode_label->setColor(Color3B(150, 110, 80));
    _mode_label->setPosition(Vec2(origin.x + visibleSize.width / 2.0f,
                                  origin.y + boardY + boardSize + 48));
    addChild(_mode_label, 3);

    auto restartLabel = Label::createWithTTF("重新开始", UI_FONT, 14);
    restartLabel->setColor(Color3B(119, 110, 101));
    auto restartItem = MenuItemLabel::create(
        restartLabel, CC_CALLBACK_1(GameScene::restart, this));
    restartItem->setPosition(Vec2(origin.x + visibleSize.width - 160,
                                  origin.y + boardY + boardSize + 20));

    auto backLabel = Label::createWithTTF("返回菜单", UI_FONT, 14);
    backLabel->setColor(Color3B(119, 110, 101));
    auto backItem = MenuItemLabel::create(
        backLabel, CC_CALLBACK_1(GameScene::backToMenu, this));
    backItem->setPosition(Vec2(origin.x + visibleSize.width - 65,
                               origin.y + boardY + boardSize + 20));

    auto menu = Menu::create(restartItem, backItem, nullptr);
    menu->setPosition(Vec2::ZERO);
    addChild(menu, 3);

    auto keyboard = EventListenerKeyboard::create();
    keyboard->onKeyPressed = CC_CALLBACK_2(GameScene::onKeyPressed, this);
    _eventDispatcher->addEventListenerWithSceneGraphPriority(keyboard, this);

    auto touch = EventListenerTouchOneByOne::create();
    touch->onTouchBegan = [this](Touch* t, Event*) { _touch_start = t->getLocation(); return true; };
    touch->onTouchEnded = [this](Touch* t, Event*) {
        if (_game_over) return;
        Vec2 delta = t->getLocation() - _touch_start;
        if (delta.length() < 25.0f) return;
        if (std::fabs(delta.x) > std::fabs(delta.y))
            doMove(delta.x > 0 ? GameLogic::Direction::kRight : GameLogic::Direction::kLeft);
        else
            doMove(delta.y > 0 ? GameLogic::Direction::kUp : GameLogic::Direction::kDown);
    };
    _eventDispatcher->addEventListenerWithSceneGraphPriority(touch, this);

    _hint_label = Label::createWithTTF("方向键 / 鼠标拖动   Z 撤销   H 提示", UI_FONT, 12);
    _hint_label->setColor(Color3B(150, 140, 130));
    _hint_label->setPosition(Vec2(origin.x + visibleSize.width / 2.0f, origin.y + 10));
    addChild(_hint_label, 3);

    ChallengeMode* challenge = ChallengeMode::getInstance();
    GameData::Board board{};
    int score = 0;
    bool initialized = false;

    _challenge_mode = s_start_challenge || s_continue_challenge;
    _challenge_id = s_challenge_id;

    if (s_continue_challenge) {
        GameData::setBoardSize(4);
        initialized = challenge->loadProgress(board, score);
        if (initialized) {
            _challenge_mode = true;
            _challenge_id = challenge->def()->level_id;
            _logic.setBoard(board, score);
            _move_count = challenge->movesUsed();
        }
    } else if (s_start_challenge) {
        GameData::setBoardSize(4);
        initialized = challenge->start(s_challenge_id);
        if (initialized) {
            const LevelConfig* def = challenge->def();
            for (int r = 0; r < GameData::getBoardSize(); ++r)
                for (int c = 0; c < GameData::getBoardSize(); ++c)
                    board[r][c] = def->cells[r][c];
            _logic.setBoard(board, 0);
            _move_count = 0;
        }
    } else {
        GameData::setBoardSize(s_classic_board_size);
        challenge->stop();
        bool loaded = false;
        GameData::Board savedBoard{};
        int savedScore = 0;
        int savedMoves = 0;
        if (!s_start_new_game) {
            loaded = SaveManager::loadGame(savedBoard, savedScore, savedMoves);
        }
        if (loaded) {
            _logic.setBoard(savedBoard, savedScore);
            _move_count = savedMoves;
        } else {
            _logic.initGame();
            _move_count = 0;
            SaveManager::clearSave();
        }
        initialized = true;
    }

    s_start_new_game = false;
    s_start_challenge = false;
    s_continue_challenge = false;

    if (!initialized) {
        challenge->stop();
        _challenge_mode = false;
        _logic.initGame();
        _move_count = 0;
    }

    _undo_manager.clear();
    _game_over = false;

    if (_challenge_mode && challenge->isActive()) {
        const LevelConfig* def = challenge->def();
        if (def && challenge->finished()) _game_over = true;
    }

    drawBoard();
    updateScoreLabel();
    updateModeLabel();
    return true;
}

void GameScene::drawBoard() {
    if (_board_node == nullptr) return;
    _board_node->removeAllChildren();

    const int boardN = GameData::getBoardSize();
    const float cellSize = GameLayout::kBoardSize / static_cast<float>(boardN);
    const float gap = GameLayout::kTileGap;
    const float tileSize = cellSize - gap;

    for (int row = 0; row < boardN; ++row) {
        for (int col = 0; col < boardN; ++col) {
            const int value = _logic.getCell(row, col);
            const float x = col * cellSize + gap / 2.0f;
            const float y = (boardN - 1 - row) * cellSize + gap / 2.0f;

            auto tile = LayerColor::create(Color4B(tileColor(value)), tileSize, tileSize);
            tile->setPosition(Vec2(x, y));
            _board_node->addChild(tile);

            if (value > 0) {
                char buffer[16];
                std::sprintf(buffer, "%d", value);
                int fontSize = static_cast<int>(tileSize * 0.38f);
                if (value >= 1024) fontSize = static_cast<int>(tileSize * 0.28f);
                auto number = Label::createWithSystemFont(buffer, "Arial", fontSize);
                number->setPosition(Vec2(tileSize / 2.0f, tileSize / 2.0f));
                number->setColor(textColor(value));
                tile->addChild(number);
            }
        }
    }
}

void GameScene::updateScoreLabel() {
    if (_score_label == nullptr) return;
    char buffer[64];
    std::sprintf(buffer, "分数: %d", _logic.getScore());
    _score_label->setString(buffer);
}

void GameScene::updateModeLabel() {
    if (_mode_label == nullptr) return;
    if (_challenge_mode) {
        ChallengeMode* challenge = ChallengeMode::getInstance();
        const LevelConfig* def = challenge->def();
        if (def) {
            char buffer[128];
            std::sprintf(buffer, "挑战：%s   剩余步数：%d",
                         def->name.c_str(), challenge->movesLeft());
            _mode_label->setString(buffer);
        }
    } else {
        _mode_label->setString("经典模式");
    }
}

void GameScene::onKeyPressed(EventKeyboard::KeyCode code, Event*) {
    if (_game_over) return;
    switch (code) {
        case EventKeyboard::KeyCode::KEY_LEFT_ARROW: doMove(GameLogic::Direction::kLeft); break;
        case EventKeyboard::KeyCode::KEY_RIGHT_ARROW: doMove(GameLogic::Direction::kRight); break;
        case EventKeyboard::KeyCode::KEY_UP_ARROW: doMove(GameLogic::Direction::kUp); break;
        case EventKeyboard::KeyCode::KEY_DOWN_ARROW: doMove(GameLogic::Direction::kDown); break;
        case EventKeyboard::KeyCode::KEY_Z: undoLastMove(); break;
        case EventKeyboard::KeyCode::KEY_H: showHint(); break;
        default: break;
    }
}

void GameScene::doMove(GameLogic::Direction direction) {
    UndoManager::Snapshot before;
    before.board = _logic.getBoard();
    before.score = _logic.getScore();
    before.move_count = _move_count;
    before.challenge_active = _challenge_mode;
    if (_challenge_mode) {
        before.challenge_state = ChallengeMode::getInstance()->getState();
    }

    bool moved = false;
    if (_challenge_mode) {
        ChallengeMode* challenge = ChallengeMode::getInstance();
        GameLogic::SpawnCallback callback =
            [challenge](const GameData::Board& board, int& index, int& value) {
                return challenge->requestSpawn(board, index, value);
            };
        moved = _logic.move(direction, callback);
    } else {
        moved = _logic.move(direction);
    }

    if (!moved) return;

    _undo_manager.push(before);
    ++_move_count;

    if (_challenge_mode) {
        ChallengeMode* challenge = ChallengeMode::getInstance();
        challenge->addMove();

        const LevelConfig* def = challenge->def();
        const int bestTile = maxTileValue(_logic.getBoard());
        if (def && challenge->reachedTarget(bestTile)) {
            challenge->finish();
            showResult("挑战成功！", true);
        } else if (challenge->outOfMoves() || _logic.isGameOver()) {
            challenge->finish();
            showResult("挑战失败！步数或移动机会已用完", false);
        } else {
            challenge->saveProgress(_logic.getBoard(), _logic.getScore());
        }
    } else {
        SaveManager::saveGame(_logic.getBoard(), _logic.getScore(), _move_count);
        if (_logic.consumeWinEvent()) {
            auto winTip = Label::createWithTTF("达成 2048！可继续挑战", UI_FONT, 18);
            winTip->setPosition(Vec2(Director::getInstance()->getVisibleSize().width / 2.0f,
                                     Director::getInstance()->getVisibleSize().height / 2.0f + 40));
            winTip->setColor(Color3B(237, 160, 20));
            winTip->setTag(998);
            addChild(winTip, 10);
            winTip->runAction(Sequence::create(DelayTime::create(2.5f),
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
            addChild(tip, 10);
        }
    }

    drawBoard();
    updateScoreLabel();
    updateModeLabel();
}

void GameScene::showResult(const std::string& message, bool won) {
    _game_over = true;
    if (_challenge_mode) {
        ChallengeMode* challenge = ChallengeMode::getInstance();
        challenge->finish();
        challenge->saveProgress(_logic.getBoard(), _logic.getScore());
    }

    auto tip = Label::createWithTTF(message, UI_FONT, 22);
    tip->setPosition(Vec2(Director::getInstance()->getVisibleSize().width / 2.0f,
                          Director::getInstance()->getVisibleSize().height / 2.0f));
    tip->setColor(won ? Color3B(237, 160, 20) : Color3B::RED);
    tip->setTag(999);
    addChild(tip, 10);
    updateModeLabel();
}

void GameScene::backToMenu(Ref*) {
    Director::getInstance()->replaceScene(MainMenuScene::createScene());
}

void GameScene::undoLastMove() {
    UndoManager::Snapshot snapshot;
    if (!_undo_manager.undo(snapshot)) return;

    _logic.setBoard(snapshot.board, snapshot.score);
    _move_count = snapshot.move_count;
    _game_over = false;

    if (_challenge_mode && snapshot.challenge_active) {
        ChallengeMode::getInstance()->setState(snapshot.challenge_state);
        ChallengeMode::getInstance()->saveProgress(_logic.getBoard(), _logic.getScore());
    }

    auto oldTip = getChildByTag(999);
    if (oldTip) oldTip->removeFromParent();

    drawBoard();
    updateScoreLabel();
    updateModeLabel();

    if (_challenge_mode) {
        ChallengeMode::getInstance()->saveProgress(_logic.getBoard(), _logic.getScore());
    } else {
        SaveManager::saveGame(_logic.getBoard(), _logic.getScore(), _move_count);
    }
}

void GameScene::showHint() {
    GameLogic::Direction direction;
    if (!HintManager::getHint(_logic.getBoard(), direction)) {
        _hint_label->setString("还没有能走的方向");
    } else {
        const char* names[4] = {"上", "下", "左", "右"};
        const int index = static_cast<int>(direction);
        _hint_label->setString(std::string("建议往") + names[index] + "走");
    }

    _hint_label->stopAllActions();
    _hint_label->runAction(Sequence::create(
        DelayTime::create(1.5f),
        CallFunc::create([this]() {
            if (_hint_label) _hint_label->setString("方向键 / 鼠标拖动   Z 撤销   H 提示");
        }),
        nullptr));
}

void GameScene::restart(Ref*) {
    auto oldTip = getChildByTag(999);
    if (oldTip) oldTip->removeFromParent();

    _game_over = false;
    _move_count = 0;
    _undo_manager.clear();

    if (_challenge_mode) {
        ChallengeMode* challenge = ChallengeMode::getInstance();
        const int id = _challenge_id;
        if (challenge->start(id)) {
            GameData::Board board{};
            const LevelConfig* def = challenge->def();
            for (int r = 0; r < GameData::getBoardSize(); ++r)
                for (int c = 0; c < GameData::getBoardSize(); ++c)
                    board[r][c] = def->cells[r][c];
            _logic.setBoard(board, 0);
            challenge->saveProgress(_logic.getBoard(), _logic.getScore());
        }
    } else {
        _logic.restartGame();
        SaveManager::clearSave();
    }

    drawBoard();
    updateScoreLabel();
    updateModeLabel();
}
