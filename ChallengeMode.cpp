#include "ChallengeMode.h"

#include <cstddef>
#include <cstdio>
#include <fstream>
#include <string>

#include "cocos2d.h"
#include "GameData.h"
ChallengeMode* ChallengeMode::getInstance() {
    static ChallengeMode inst;
    return &inst;
}
bool ChallengeMode::start(int challengeId) {
    const ChallengeDef* d = ChallengePresets::findById(challengeId);
    if (!d) return false;

    def_ = *d;
    active_ = true;
    finished_ = false;
    movesUsed_ = 0;
    spawnCursor_ = 0;
    rng_.reset(def_.seed);
    return true;
}

void ChallengeMode::stop() {
    active_ = false;
    finished_ = false;
}
bool ChallengeMode::requestSpawn(const int* board, int total,
    int& outIndex, int& outValue) {
    if (!active_ || finished_) return false;
    if (board == nullptr || total <= 0) return false;
    if (def_.spawnMode == SpawnMode::None) return false;

    int wantIndex = -1;
    int value = 2;
    if (spawnCursor_ < def_.spawnSeq.size()) {
        const SpawnEntry& e = def_.spawnSeq[spawnCursor_++];
        wantIndex = e.index;
        value = e.value;
    }
    else {
        wantIndex = rng_.range(total);
        value = (rng_.next() % 10u == 0u) ? 4 : 2;
    }
    int start = (wantIndex >= 0 && wantIndex < total) ? wantIndex : 0;
    for (int k = 0; k < total; ++k) {
        int idx = (start + k) % total;
        if (board[idx] == 0) {
            outIndex = idx;
            outValue = value;
            return true;
        }
    }
    return false;
}
std::string ChallengeMode::savePath() {
    return cocos2d::FileUtils::getInstance()->getWritablePath()
        + "2048_challenge.txt";
}

bool ChallengeMode::saveProgress(const GameData::Board& board, int score) const {
    if (!active_) return false;

    std::ofstream out(savePath().c_str());
    if (!out.is_open()) return false;

    out << "v1\n";
    out << def_.id << "\n";
    out << movesUsed_ << " "
        << static_cast<unsigned long long>(spawnCursor_) << " "
        << rng_.state() << " "
        << (finished_ ? 1 : 0) << "\n";
    out << score << "\n";

    for (int r = 0; r < kBoardSize; ++r) {
        for (int c = 0; c < kBoardSize; ++c) {
            out << board[r][c];
            if (c + 1 < kBoardSize) out << " ";
        }
        out << "\n";
    }

    out.close();
    return true;
}

bool ChallengeMode::loadProgress(GameData::Board& board, int& score) {
    std::ifstream in(savePath().c_str());
    if (!in.is_open()) return false;

    std::string ver;
    if (!(in >> ver) || ver != "v1") return false;

    int id = -1;
    if (!(in >> id)) return false;
    if (!start(id)) return false;

    unsigned long long cursor = 0;
    unsigned int       rngState = 0;
    int                done = 0;
    if (!(in >> movesUsed_ >> cursor >> rngState >> done)) {
        stop();
        return false;
    }

    spawnCursor_ = static_cast<std::size_t>(cursor);
    rng_.setState(rngState);
    finished_ = (done != 0);

    int loadedScore = 0;
    if (!(in >> loadedScore)) {
        stop();
        return false;
    }

    GameData::Board loaded;
    for (int r = 0; r < kBoardSize; ++r) {
        for (int c = 0; c < kBoardSize; ++c) {
            if (!(in >> loaded[r][c])) {
                stop();
                return false;
            }
        }
    }
    board = loaded;
    score = loadedScore;

    in.close();
    return true;
}
bool ChallengeMode::hasSave() const {
    std::ifstream in(savePath().c_str());
    return in.is_open();
}
void ChallengeMode::clearSave() const {
    std::remove(savePath().c_str());
}