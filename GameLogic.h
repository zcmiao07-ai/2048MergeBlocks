#pragma once
#ifndef CLASSES_GAME_LOGIC_H_
#define CLASSES_GAME_LOGIC_H_

#include <functional>
#include <random>
#include "GameData.h"

class GameLogic {
public:
    enum class Direction { kUp, kDown, kLeft, kRight };

    using SpawnCallback =
        std::function<bool(const GameData::Board&, int& outIndex, int& outValue)>;

    explicit GameLogic(unsigned int seed = std::random_device{}());

    void initGame();
    void restartGame();
    void initWithBoard(const GameData::Board& board, int score = 0);

    bool moveLeft();
    bool moveRight();
    bool moveUp();
    bool moveDown();
    bool move(Direction direction);
    bool move(Direction direction, const SpawnCallback& spawnCallback);

    int getCell(int row, int col) const;
    int getScore() const;
    bool isGameOver() const;
    bool isWin() const;
    bool consumeWinEvent();

    const GameData::Board& getBoard() const;
    void setBoard(const GameData::Board& board, int score);

private:
    bool addRandomTile();
    bool hasEmptyCell() const;
    bool canMerge() const;
    int rowIndexOf(Direction direction, int line, int index) const;
    int colIndexOf(Direction direction, int line, int index) const;
    GameData data_;
    std::mt19937 rng_;
    bool win_event_pending_;
};

#endif
