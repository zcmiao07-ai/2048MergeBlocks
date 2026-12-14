#pragma once

#include <vector>
#include "GameData.h"
#include "ChallengeMode.h"

class UndoManager {
public:
    struct Snapshot {
        GameData::Board board;
        int score = 0;
        int move_count = 0;
        bool challenge_active = false;
        ChallengeMode::State challenge_state;
    };

    void push(const Snapshot& snapshot);
    bool undo(Snapshot& snapshot);
    bool canUndo() const;
    void clear();

private:
    std::vector<Snapshot> _history;
    static const int kMaxHistory = 20;
};
