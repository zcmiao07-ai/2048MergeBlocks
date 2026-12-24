#include "GameData.h"

namespace { int g_board_size = 4; }

void GameData::setBoardSize(int size) { if (size >= 3 && size <= 5) g_board_size = size; }
int GameData::getBoardSize() { return g_board_size; }

GameData::GameData() {
    reset();
}

void GameData::reset() {
    for (auto& row : board_) {
        row.fill(0);
    }
    score_ = 0;
    won_ = false;
}

bool GameData::isValidPosition(int row, int col) {
    return row >= 0 && row < getBoardSize() && col >= 0 && col < getBoardSize();
}

int GameData::getCell(int row, int col) const {
    if (!isValidPosition(row, col)) {
        return kInvalidCell;
    }
    return board_[row][col];
}

bool GameData::setCell(int row, int col, int value) {
    if (!isValidPosition(row, col)) {
        return false;
    }
    board_[row][col] = value;
    return true;
}

int GameData::getScore() const {
    return score_;
}

void GameData::setScore(int value) {
    score_ = value < 0 ? 0 : value;
}

void GameData::addScore(int value) {
    score_ += value;
    if (score_ < 0) {
        score_ = 0;
    }
}

bool GameData::isWon() const {
    return won_;
}

void GameData::setWon(bool won) {
    won_ = won;
}

const GameData::Board& GameData::board() const {
    return board_;
}

void GameData::setBoard(const Board& board) {
    board_ = board;
}
