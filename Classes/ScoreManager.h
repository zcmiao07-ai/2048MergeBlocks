#pragma once

#include <string>
#include <vector>

struct ScoreRecord {
    int score = 0;
    int max_tile = 0;
    std::string date;
};

class ScoreManager {
public:
    static void addScore(int score, int max_tile);

    static std::vector<ScoreRecord> getTopScores(int count = 10);

    static void clearAll();

    static std::string getScorePath();
};
