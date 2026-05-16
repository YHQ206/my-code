#pragma once
#include "GameLogic.h"
#include "CGraphLogic.h"
class CGameControl
{
public:
    CGameControl();

public:
    CGameLogic m_gameLogic;       // 原二维数组算法，保留不用
    CGraphLogic m_graphLogic;     // 新图算法，实际调用
    Vertex m_first;
    Vertex m_second;
    Vertex m_helpFirst;
    Vertex m_helpSecond;

public:
    void StartGame(int row, int col, int picNum);
    int GetElement(int row, int col) ;

    void SetFirstPoint(Vertex v);
    void SetSecondPoint(Vertex v);

    bool Link(stack<Vertex>& path);
    bool IsWin() ;

    bool GetPrompt(Vertex& v1, Vertex& v2, stack<Vertex>& path);
    void ResetMap();
    void ClearMap();
};