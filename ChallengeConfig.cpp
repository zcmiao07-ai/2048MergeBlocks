#include "ChallengeConfig.h"
#include <cstring>

namespace ChallengePresets {

    static ChallengeDef makeChallenge1() {
        ChallengeDef c;
        c.id = 1;
        c.name = "挑战一 · 合成 64";
        c.target = 64;
        c.maxMoves = 12;
        c.spawnMode = SpawnMode::None;

        int init[4][4] = {
            { 2,  2,  4,  4 },
            { 8,  8, 16, 32 },
            { 0,  0,  0,  0 },
            { 0,  0,  0,  0 }
        };
        std::memcpy(c.initBoard, init, sizeof(init));
        return c;
    }

    static ChallengeDef makeChallenge2() {
        ChallengeDef c;
        c.id = 2;
        c.name = "挑战二 · 合成 256";
        c.target = 256;
        c.maxMoves = 40;
        c.spawnMode = SpawnMode::Sequence;
        c.seed = 0xC0FFEEu;

        int init[4][4] = {
            { 2, 0, 0, 0 },
            { 0, 0, 0, 0 },
            { 0, 0, 0, 0 },
            { 0, 0, 0, 0 }
        };
        std::memcpy(c.initBoard, init, sizeof(init));

        c.spawnSeq = {
            { 5, 2 },{ 10, 4 },{ 0, 2 },{ 15, 2 },
            { 3, 4 },{ 12, 2 },{ 7, 2 },{ 9, 4 },
            { 1, 2 },{ 14, 2 },{ 6, 4 },{ 11, 2 }
        };
        return c;
    }

    std::vector<ChallengeDef> all() {
        return { makeChallenge1(), makeChallenge2() };
    }

    const ChallengeDef* findById(int id) {
        static std::vector<ChallengeDef> cache = all();
        for (auto& c : cache) if (c.id == id) return &c;
        return nullptr;
    }
}