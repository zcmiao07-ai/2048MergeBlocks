#pragma once
#include <string>
#include <vector>

enum class SpawnMode {
    None = 0,
    Sequence = 1
};
struct SpawnEntry {
    int index;
    int value;
};

struct ChallengeDef {
    int         id = 0;
    std::string name;
    int         size = 4;
    int         target = 128;
    int         maxMoves = 30;
    SpawnMode   spawnMode = SpawnMode::None;
    unsigned int seed = 2048;
    int         initBoard[4][4] = {};
    std::vector<SpawnEntry> spawnSeq;
};

namespace ChallengePresets {
    std::vector<ChallengeDef> all();
    const ChallengeDef* findById(int id);
}