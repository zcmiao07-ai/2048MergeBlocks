#include "ScoreManager.h"

#include <algorithm>
#include <ctime>
#include <fstream>

#include "cocos2d.h"

static const int kMaxRecords = 10;

std::string ScoreManager::getScorePath() {
    return cocos2d::FileUtils::getInstance()->getWritablePath() + "2048_scores.txt";
}

// 分数高的排前面；分数一样时新的排前面（这里按最大方块再排一次）。
static bool compareRecord(const ScoreRecord& a, const ScoreRecord& b) {
    if (a.score != b.score) {
        return a.score > b.score;
    }
    return a.max_tile > b.max_tile;
}

static std::string todayString() {
    time_t now = time(nullptr);
    struct tm local_time;
#if defined(_WIN32)
    localtime_s(&local_time, &now);
#else
    localtime_r(&now, &local_time);
#endif
    char buffer[16];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d", &local_time);
    return std::string(buffer);
}

std::vector<ScoreRecord> ScoreManager::getTopScores(int count) {
    std::vector<ScoreRecord> records;

    std::ifstream in(getScorePath().c_str());
    if (in.is_open()) {
        ScoreRecord record;
        while (in >> record.score >> record.max_tile >> record.date) {
            records.push_back(record);
        }
        in.close();
    }

    std::sort(records.begin(), records.end(), compareRecord);

    if ((int)records.size() > count) {
        records.resize(count);
    }
    return records;
}

void ScoreManager::addScore(int score, int max_tile) {
    std::vector<ScoreRecord> records = getTopScores(kMaxRecords);

    ScoreRecord record;
    record.score = score;
    record.max_tile = max_tile;
    record.date = todayString();
    records.push_back(record);

    std::sort(records.begin(), records.end(), compareRecord);
    if ((int)records.size() > kMaxRecords) {
        records.resize(kMaxRecords);
    }

    std::ofstream out(getScorePath().c_str());
    if (!out.is_open()) {
        return;
    }
    for (int i = 0; i < (int)records.size(); i++) {
        out << records[i].score << " "
            << records[i].max_tile << " "
            << records[i].date << "\n";
    }
    out.close();
}

void ScoreManager::clearAll() {
    std::ofstream out(getScorePath().c_str());
    out.close();
}
