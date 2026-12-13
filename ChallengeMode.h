#pragma once

#include "ChallengeConfig.h"
#include "GameData.h"
#include <cstddef>
#include <string>

class DetRandom {
public:
    explicit DetRandom(unsigned int seed = 1u) : s_(seed ? seed : 1u) {}
    void reset(unsigned int seed) { s_ = seed ? seed : 1u; }
    unsigned int next() { s_ = s_ * 1664525u + 1013904223u; return s_; }
    int range(int n) { return n <= 0 ? 0 : (int)(next() % (unsigned int)n); }
    unsigned int state() const { return s_; }
    void setState(unsigned int s) { s_ = s ? s : 1u; }
private:
    unsigned int s_;
};

class ChallengeMode {
public:
    static ChallengeMode* getInstance();

    bool start(int challengeId);
    void stop();
    bool isActive() const { return active_; }
    const ChallengeDef* def() const { return active_ ? &def_ : nullptr; }

    bool requestSpawn(const int* board, int total, int& outIndex, int& outValue);

    void addMove() { ++movesUsed_; }
    int  movesUsed() const { return movesUsed_; }
    int  movesLeft() const { return def_.maxMoves - movesUsed_; }

    bool reachedTarget(int maxTile) const { return maxTile >= def_.target; }
    bool outOfMoves()   const { return movesUsed_ >= def_.maxMoves; }

    bool finished() const { return finished_; }
    void finish() { finished_ = true; }

    // ---- 挑战模式独立存档（不依赖 SaveManager）----
    static std::string savePath();
    bool saveProgress(const GameData::Board& board, int score) const;
    bool loadProgress(GameData::Board& board, int& score);
    bool hasSave() const;
    void clearSave() const;

private:
    ChallengeMode() = default;

    bool        active_ = false;
    bool        finished_ = false;
    ChallengeDef def_;
    int         movesUsed_ = 0;
    std::size_t spawnCursor_ = 0;
    DetRandom   rng_{ 1u };
};