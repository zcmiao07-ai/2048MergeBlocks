#include "ChallengeMode.h"

#include <cstdio>
#include <fstream>
#include <limits>

#include "LevelManager.h"

std::string ChallengeMode::save_path_;

void ChallengeMode::setSavePath(const std::string& path) {
    save_path_ = path;
}

ChallengeMode* ChallengeMode::getInstance() {
    static ChallengeMode instance;
    return &instance;
}

bool ChallengeMode::start(int challengeId) {
    const LevelConfig* challenge = LevelManager::getLevelById(challengeId);
    if (challenge == nullptr) return false;

    def_ = *challenge;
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
    movesUsed_ = 0;
    spawnCursor_ = 0;
}

bool ChallengeMode::requestSpawn(
    const GameData::Board& board, int& outIndex, int& outValue) {
    if (!active_ || finished_ || def_.spawn_mode == SpawnMode::None) return false;

    int emptyCount = 0;
    for (int r = 0; r < kBoardSize; ++r)
        for (int c = 0; c < kBoardSize; ++c)
            if (board[r][c] == 0) ++emptyCount;

    if (emptyCount == 0) return false;

    int wantedIndex = 0;
    int value = 2;
    bool consumeSequence = false;

    if (spawnCursor_ < def_.spawn_sequence.size()) {
        const SpawnEntry& entry = def_.spawn_sequence[spawnCursor_];
        wantedIndex = entry.index;
        value = entry.value;
        consumeSequence = true;
    } else {
        wantedIndex = rng_.range(kBoardSize * kBoardSize);
        value = (rng_.next() % 10u == 0u) ? 4 : 2;
    }

    const int total = kBoardSize * kBoardSize;
    if (wantedIndex < 0 || wantedIndex >= total) wantedIndex = 0;

    // 指定位置被占用时，从该位置开始循环寻找空格；绝不覆盖已有方块。
    for (int offset = 0; offset < total; ++offset) {
        const int index = (wantedIndex + offset) % total;
        const int row = index / kBoardSize;
        const int col = index % kBoardSize;
        if (board[row][col] == 0) {
            outIndex = index;
            outValue = value;
            if (consumeSequence) ++spawnCursor_;
            return true;
        }
    }
    return false;
}

ChallengeMode::State ChallengeMode::getState() const {
    State state;
    state.movesUsed = movesUsed_;
    state.spawnCursor = spawnCursor_;
    state.randomState = rng_.state();
    state.finished = finished_;
    return state;
}

void ChallengeMode::setState(const State& state) {
    if (!active_) return;
    movesUsed_ = state.movesUsed;
    spawnCursor_ = state.spawnCursor;
    rng_.setState(state.randomState);
    finished_ = state.finished;
}

std::string ChallengeMode::savePath() {
    return save_path_;
}

bool ChallengeMode::saveProgress(const GameData::Board& board, int score) const {
    if (!active_) return false;

    std::ofstream out(savePath().c_str());
    if (!out.is_open()) return false;

    const State state = getState();
    out << "CHALLENGE_V2\n";
    out << def_.id << '\n';
    out << state.movesUsed << ' ' << state.spawnCursor << ' '
        << state.randomState << ' ' << (state.finished ? 1 : 0) << '\n';
    out << score << '\n';

    for (int r = 0; r < kBoardSize; ++r) {
        for (int c = 0; c < kBoardSize; ++c) {
            out << board[r][c];
            if (c + 1 < kBoardSize) out << ' ';
        }
        out << '\n';
    }
    return out.good();
}

bool ChallengeMode::loadProgress(GameData::Board& board, int& score) {
    std::ifstream in(savePath().c_str());
    if (!in.is_open()) return false;

    std::string version;
    int challengeId = -1;
    if (!(in >> version) || version != "CHALLENGE_V2") return false;
    if (!(in >> challengeId) || !start(challengeId)) return false;

    unsigned long long cursor = 0;
    unsigned int randomState = 1u;
    int done = 0;
    int loadedScore = 0;
    int loadedMoves = 0;

    if (!(in >> loadedMoves >> cursor >> randomState >> done >> loadedScore)) {
        stop();
        return false;
    }

    if (loadedMoves < 0 || loadedMoves > def_.max_moves ||
        cursor > static_cast<unsigned long long>(std::numeric_limits<std::size_t>::max())) {
        stop();
        return false;
    }

    GameData::Board loadedBoard{};
    for (int r = 0; r < kBoardSize; ++r) {
        for (int c = 0; c < kBoardSize; ++c) {
            if (!(in >> loadedBoard[r][c]) || loadedBoard[r][c] < 0) {
                stop();
                return false;
            }
        }
    }

    State state;
    state.movesUsed = loadedMoves;
    state.spawnCursor = static_cast<std::size_t>(cursor);
    state.randomState = randomState;
    state.finished = (done != 0);
    setState(state);

    board = loadedBoard;
    score = loadedScore;
    return true;
}

bool ChallengeMode::hasSave() const {
    std::ifstream in(savePath().c_str());
    return in.good();
}

void ChallengeMode::clearSave() const {
    std::remove(savePath().c_str());
}
