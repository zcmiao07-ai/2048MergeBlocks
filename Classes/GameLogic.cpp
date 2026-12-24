#include "GameLogic.h"

#include <cstddef>
#include <utility>
#include <vector>

namespace {
    constexpr int kWinValue = 2048;
    constexpr int kFourPercent = 10;
}

GameLogic::GameLogic(unsigned int seed)
    : data_(), rng_(seed), win_event_pending_(false) {
}

void GameLogic::initGame() {
    data_.reset();
    win_event_pending_ = false;
    addRandomTile();
    addRandomTile();
}

void GameLogic::restartGame() {
    initGame();
}

void GameLogic::initWithBoard(const GameData::Board& board, int score) {
    setBoard(board, score);
}

bool GameLogic::moveLeft() { return move(Direction::kLeft); }
bool GameLogic::moveRight() { return move(Direction::kRight); }
bool GameLogic::moveUp() { return move(Direction::kUp); }
bool GameLogic::moveDown() { return move(Direction::kDown); }

bool GameLogic::move(Direction direction) {
    return move(direction, SpawnCallback());
}

bool GameLogic::move(Direction direction, const SpawnCallback& spawnCallback) {
    bool changed = false;
    int gained_score = 0;

    for (int line = 0; line < GameData::getBoardSize(); ++line) {
        std::vector<int> values;
        values.reserve(GameData::getBoardSize());

        for (int index = 0; index < GameData::getBoardSize(); ++index) {
            const int value = data_.getCell(
                rowIndexOf(direction, line, index),
                colIndexOf(direction, line, index));
            if (value != 0) values.push_back(value);
        }

        std::vector<int> merged;
        merged.reserve(GameData::getBoardSize());

        for (std::size_t i = 0; i < values.size(); ++i) {
            if (i + 1 < values.size() && values[i] == values[i + 1]) {
                const int new_value = values[i] * 2;
                merged.push_back(new_value);
                gained_score += new_value;
                ++i;
            } else {
                merged.push_back(values[i]);
            }
        }

        while (merged.size() < static_cast<std::size_t>(GameData::getBoardSize())) {
            merged.push_back(0);
        }

        for (int index = 0; index < GameData::getBoardSize(); ++index) {
            const int row = rowIndexOf(direction, line, index);
            const int col = colIndexOf(direction, line, index);
            if (data_.getCell(row, col) != merged[index]) changed = true;
            data_.setCell(row, col, merged[index]);
        }
    }

    // 无效移动不加分、不生成方块，也不触发步数扣除。
    if (!changed) return false;

    data_.addScore(gained_score);

    if (!data_.isWon() && isWin()) {
        data_.setWon(true);
        win_event_pending_ = true;
    }

    if (spawnCallback) {
        int index = -1;
        int value = 0;
        if (spawnCallback(data_.board(), index, value) &&
            index >= 0 && index < GameData::getBoardSize() * GameData::getBoardSize() &&
            value > 0) {
            const int row = index / GameData::getBoardSize();
            const int col = index % GameData::getBoardSize();
            if (data_.getCell(row, col) == 0) {
                data_.setCell(row, col, value);
            }
        }
    } else {
        addRandomTile();
    }

    return true;
}

bool GameLogic::addRandomTile() {
    std::vector<std::pair<int, int>> empty_cells;
    empty_cells.reserve(GameData::getBoardSize() * GameData::getBoardSize());

    for (int row = 0; row < GameData::getBoardSize(); ++row) {
        for (int col = 0; col < GameData::getBoardSize(); ++col) {
            if (data_.getCell(row, col) == 0) {
                empty_cells.emplace_back(row, col);
            }
        }
    }

    if (empty_cells.empty()) return false;

    std::uniform_int_distribution<std::size_t> cell_dist(0, empty_cells.size() - 1);
    const std::size_t picked = cell_dist(rng_);

    std::uniform_int_distribution<int> percent_dist(1, 100);
    const int value = percent_dist(rng_) <= kFourPercent ? 4 : 2;

    data_.setCell(empty_cells[picked].first, empty_cells[picked].second, value);
    return true;
}

bool GameLogic::hasEmptyCell() const {
    for (int row = 0; row < GameData::getBoardSize(); ++row)
        for (int col = 0; col < GameData::getBoardSize(); ++col)
            if (data_.getCell(row, col) == 0) return true;
    return false;
}

bool GameLogic::canMerge() const {
    for (int row = 0; row < GameData::getBoardSize(); ++row) {
        for (int col = 0; col < GameData::getBoardSize(); ++col) {
            const int value = data_.getCell(row, col);
            if (col + 1 < GameData::getBoardSize() && value == data_.getCell(row, col + 1)) return true;
            if (row + 1 < GameData::getBoardSize() && value == data_.getCell(row + 1, col)) return true;
        }
    }
    return false;
}

bool GameLogic::isGameOver() const {
    return !hasEmptyCell() && !canMerge();
}

bool GameLogic::isWin() const {
    for (int row = 0; row < GameData::getBoardSize(); ++row)
        for (int col = 0; col < GameData::getBoardSize(); ++col)
            if (data_.getCell(row, col) >= kWinValue) return true;
    return false;
}

bool GameLogic::consumeWinEvent() {
    if (!win_event_pending_) return false;
    win_event_pending_ = false;
    return true;
}

int GameLogic::getCell(int row, int col) const { return data_.getCell(row, col); }
int GameLogic::getScore() const { return data_.getScore(); }
const GameData::Board& GameLogic::getBoard() const { return data_.board(); }

void GameLogic::setBoard(const GameData::Board& board, int score) {
    data_.setBoard(board);
    data_.setScore(score);
    data_.setWon(isWin());
    win_event_pending_ = false;
}

int GameLogic::rowIndexOf(Direction direction, int line, int index) const {
    switch (direction) {
        case Direction::kUp: return index;
        case Direction::kDown: return GameData::getBoardSize() - 1 - index;
        case Direction::kLeft:
        case Direction::kRight: return line;
    }
    return line;
}

int GameLogic::colIndexOf(Direction direction, int line, int index) const {
    switch (direction) {
        case Direction::kLeft: return index;
        case Direction::kRight: return GameData::getBoardSize() - 1 - index;
        case Direction::kUp:
        case Direction::kDown: return line;
    }
    return line;
}
