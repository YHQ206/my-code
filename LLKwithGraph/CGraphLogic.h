#pragma once

#include <vector>
#include <queue>
#include <stack>
#include "global.h"

using namespace std;

// 图中的一个顶点
struct GraphNode
{
    Vertex pos;          // 顶点坐标
    int value;           // 图片编号，0表示空白
    vector<int> adj;     // 邻接顶点
};

// BFS搜索状态
struct GraphBFSState
{
    int index;           // 当前顶点下标
    int dir;             // 当前方向，-1表示起点
    int turn;            // 拐弯次数
    vector<int> path;    // 路径
};

class CGraphLogic
{
public:
    CGraphLogic();
    ~CGraphLogic();

public:
    void InitMap(int nRow, int nCol, int nPicNum);
    int GetElement(int nRow, int nCol);

    bool IsLink(Vertex v1, Vertex v2);
    void Clear(Vertex v1, Vertex v2);

    bool IsBlank();
    bool GetPrompt(Vertex& v1, Vertex& v2);

    void ResetMap();
    void ClearMap();

    stack<Vertex> GetVerList();
    void ClearVerList();

private:
    int m_nRow;
    int m_nCol;
    int m_nPicNum;

    vector<GraphNode> m_nodes;
    stack<Vertex> verList;

private:
    void BuildGraph();
    int GetIndex(int row, int col) const;
    bool IsValidPos(int row, int col) const;

    bool CanPass(int index, int endIndex) const;
    void SavePath(const vector<int>& path);
};