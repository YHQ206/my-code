#pragma once
#include "global.h"

class CGameLogic
{
public:
    CGameLogic();
    ~CGameLogic();

public:
    int** m_pGameMap;
    int m_row;
    int m_col;
    int m_picNum;
    stack<Vertex> m_verList;

public:
    void InitMap(int row, int col, int picNum);
    int GetElement(int row, int col) const;

    bool IsLink(Vertex v1, Vertex v2);
    bool LinkInRow(Vertex v1, Vertex v2);
    bool LinkInCol(Vertex v1, Vertex v2);
    bool LinkOneCorner(Vertex v1, Vertex v2);
    bool LinkTwoCorner(Vertex v1, Vertex v2);
    bool LinkX(int row, int col1, int col2);
    bool LinkY(int col, int row1, int row2);

    void Clear(Vertex v1, Vertex v2);
    void ClearMap();
    bool IsBlank() const;

    void GetPath(stack<Vertex>& path) const;
    void ClearPath();

    bool GetPrompt(Vertex& v1, Vertex& v2, stack<Vertex>& path);
    void ResetMap();

private:
    void ReleaseMap();
};