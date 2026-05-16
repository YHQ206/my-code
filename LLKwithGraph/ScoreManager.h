#pragma once
#include <vector>

struct ScoreRecord
{
    CString name;
    int elapsedSec;
    CString date;
};

class ScoreManager
{
public:
    static void SaveScore(const ScoreRecord& record);
    static std::vector<ScoreRecord> LoadScores();
    static void ClearScores();

private:
    static CString GetScoreFilePath();
};
