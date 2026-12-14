#pragma once

#include "LevelConfig.h"
#include "GameData.h"

#include <cstddef>
#include <string>

class DetRandom {
public:
    explicit DetRandom(unsigned int seed = 1u) : s_(seed ? seed : 1u) {}
    void reset(unsigned int seed) { s_ = seed ? seed : 1u; }
    unsigned int next() { s_ = s_ * 1664525u + 1013904223u; return s_; }
    int range(int n) { return n <= 0 ? 0 : static_cast<int>(next() % static_cast<unsigned int>(n)); }
    unsigned int state() const { return s_; }
    void setState(unsigned int s) { s_ = s ? s : 1u; }

private:
    unsigned int s_;
};

class ChallengeMode {
public:
    struct State {
        int movesUsed = 0;
        std::size_t spawnCursor = 0;
        unsigned int randomState = 1u;
        bool finished = false;
    };

    static ChallengeMode* getInstance();

    bool start(int challengeId);
    void stop();
    bool isActive() const { return active_; }
    const LevelConfig* def() const { return active_ ? &def_ : nullptr; }

    bool requestSpawn(const GameData::Board& board, int& outIndex, int& outValue);

    void addMove() { ++movesUsed_; }
    int movesUsed() const { return movesUsed_; }
    int movesLeft() const { return active_ ? def_.max_moves - movesUsed_ : 0; }
    bool reachedTarget(int maxTile) const { return active_ && maxTile >= def_.target; }
    bool outOfMoves() const { return active_ && movesUsed_ >= def_.max_moves; }
    bool finished() const { return finished_; }
    void finish() { finished_ = true; }

    State getState() const;
    void setState(const State& state);

    static void setSavePath(const std::string& path);
    static std::string savePath();
    bool saveProgress(const GameData::Board& board, int score) const;
    bool loadProgress(GameData::Board& board, int& score);
    bool hasSave() const;
    void clearSave() const;

private:
    ChallengeMode() = default;
    static std::string save_path_;

    bool active_ = false;
    bool finished_ = false;
    LevelConfig def_;
    int movesUsed_ = 0;
    std::size_t spawnCursor_ = 0;
    DetRandom rng_{1u};
};
