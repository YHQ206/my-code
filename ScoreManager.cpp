#include "pch.h"
#include "framework.h"
#include "ScoreManager.h"
#include <algorithm>

CString ScoreManager::GetScoreFilePath()
{
    TCHAR path[MAX_PATH];
    GetModuleFileName(NULL, path, MAX_PATH);
    CString fullPath(path);
    int pos = fullPath.ReverseFind('\\');
    if (pos >= 0)
        fullPath = fullPath.Left(pos + 1);
    fullPath += "scores.txt";
    return fullPath;
}

static CStringA WideToUtf8(const CStringW& wstr)
{
    int len = WideCharToMultiByte(CP_UTF8, 0, wstr, wstr.GetLength(), NULL, 0, NULL, NULL);
    CStringA result;
    WideCharToMultiByte(CP_UTF8, 0, wstr, wstr.GetLength(), result.GetBuffer(len), len, NULL, NULL);
    result.ReleaseBuffer(len);
    return result;
}

static CStringW Utf8ToWide(const char* utf8, int byteLen)
{
    int len = MultiByteToWideChar(CP_UTF8, 0, utf8, byteLen, NULL, 0);
    CStringW result;
    MultiByteToWideChar(CP_UTF8, 0, utf8, byteLen, result.GetBuffer(len), len);
    result.ReleaseBuffer(len);
    return result;
}

void ScoreManager::SaveScore(const ScoreRecord& record)
{
    std::vector<ScoreRecord> scores = LoadScores();

    for (auto& s : scores)
    {
        if (s.name == record.name)
        {
            if (record.elapsedSec < s.elapsedSec)
            {
                s.elapsedSec = record.elapsedSec;
                s.date = record.date;
            }
            goto write;
        }
    }

    scores.push_back(record);
    std::sort(scores.begin(), scores.end(), [](const ScoreRecord& a, const ScoreRecord& b) {
        return a.elapsedSec < b.elapsedSec;
    });

write:
    {
        CString path = GetScoreFilePath();
        CFile file;
        if (file.Open(path, CFile::modeCreate | CFile::modeWrite))
        {
            BYTE bom[] = { 0xEF, 0xBB, 0xBF };
            file.Write(bom, 3);

            for (const auto& s : scores)
            {
                CStringA name = WideToUtf8(s.name);
                CStringA date = WideToUtf8(s.date);
                CStringA line;
                line.Format("%s\t%d\t%s\r\n", (LPCSTR)name, s.elapsedSec, (LPCSTR)date);
                file.Write((LPCSTR)line, line.GetLength());
            }
            file.Close();
        }
    }
}

std::vector<ScoreRecord> ScoreManager::LoadScores()
{
    std::vector<ScoreRecord> scores;
    CString path = GetScoreFilePath();
    CFile file;

    if (!file.Open(path, CFile::modeRead))
        return scores;

    UINT len = (UINT)file.GetLength();
    if (len == 0)
    {
        file.Close();
        return scores;
    }

    char* buf = new char[len + 1];
    file.Read(buf, len);
    buf[len] = 0;
    file.Close();

    const char* p = buf;
    int dataLen = (int)len;
    if (len >= 3 && (BYTE)buf[0] == 0xEF && (BYTE)buf[1] == 0xBB && (BYTE)buf[2] == 0xBF)
    {
        p = buf + 3;
        dataLen = (int)len - 3;
    }

    CStringW wide = Utf8ToWide(p, dataLen);
    delete[] buf;

    int start = 0;
    while (start < wide.GetLength())
    {
        int end = wide.Find(L"\r\n", start);
        if (end < 0)
            end = wide.GetLength();

        CStringW line = wide.Mid(start, end - start);
        start = end + 2;

        line.Trim();
        if (line.IsEmpty())
            continue;

        int tab1 = line.Find(L'\t');
        int tab2 = line.Find(L'\t', tab1 + 1);
        if (tab1 >= 0 && tab2 >= 0)
        {
            ScoreRecord rec;
            rec.name = line.Left(tab1);
            rec.elapsedSec = _ttoi(line.Mid(tab1 + 1, tab2 - tab1 - 1));
            rec.date = line.Mid(tab2 + 1);
            scores.push_back(rec);
        }
    }

    std::sort(scores.begin(), scores.end(), [](const ScoreRecord& a, const ScoreRecord& b) {
        return a.elapsedSec < b.elapsedSec;
    });

    return scores;
}

void ScoreManager::ClearScores()
{
    CString path = GetScoreFilePath();
    CFile file;
    if (file.Open(path, CFile::modeCreate | CFile::modeWrite))
    {
        BYTE bom[] = { 0xEF, 0xBB, 0xBF };
        file.Write(bom, 3);
        file.Close();
    }
}
