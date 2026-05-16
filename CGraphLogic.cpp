#include "pch.h"
#include "CGraphLogic.h"
#include <algorithm>
#include <ctime>
#include <cstdlib>

CGraphLogic::CGraphLogic()
{
    m_nRow = 0;
    m_nCol = 0;
    m_nPicNum = 0;

    srand((unsigned int)time(nullptr));
}

CGraphLogic::~CGraphLogic()
{
    m_nodes.clear();
    ClearVerList();
}

//把二维数组转换成一维数组的索引
int CGraphLogic::GetIndex(int row, int col) const
{
    return row * m_nCol + col;// 行优先存储：第row行的第col个元素
}
// 判断坐标是否在地图范围内
bool CGraphLogic::IsValidPos(int row, int col) const
{
    return row >= 0 && row < m_nRow && col >= 0 && col < m_nCol;
}


// 构建图：初始化顶点信息和邻接关系
void CGraphLogic::BuildGraph()
{
    m_nodes.clear();
    m_nodes.resize(m_nRow * m_nCol);// 一维数组大小=行数×列数

    for (int i = 0; i < m_nRow; ++i)
    {
        for (int j = 0; j < m_nCol; ++j)
        {
            int index = GetIndex(i, j);

            m_nodes[index].pos = Vertex(i, j);
            m_nodes[index].value = 0;
            m_nodes[index].adj.clear();
        }
    }
    //建立邻接关系（每个顶点和上下左右四个顶点相连）
    int dr[4] = { -1, 0, 1, 0 };
    int dc[4] = { 0, 1, 0, -1 };

    for (int i = 0; i < m_nRow; ++i)
    {
        for (int j = 0; j < m_nCol; ++j)
        {
            int index = GetIndex(i, j);
            // 遍历四个方向
            for (int k = 0; k < 4; ++k)
            {
                int nr = i + dr[k];
                int nc = j + dc[k];

                if (IsValidPos(nr, nc))
                {
                    m_nodes[index].adj.push_back(GetIndex(nr, nc));
                }
            }
        }
    }
}

void CGraphLogic::InitMap(int nRow, int nCol, int nPicNum)
{
    // 和原二维数组版本保持一致：真实地图外面加一圈空白
    m_nRow = nRow + 2;
    m_nCol = nCol + 2;
    m_nPicNum = nPicNum;
    // 先构建空图
    BuildGraph();

    vector<int> vals;

    int count = nRow * nCol;// 真实游戏区域的格子总数

    // 成对生成图片，避免出现单个图片
    for (int i = 0; i < count / 2; ++i)
    {
        int id = rand() % nPicNum + 1;//确保id生成在合理范围内，+1是为了避免生成0
        vals.push_back(id);
        vals.push_back(id);
    }

    random_shuffle(vals.begin(), vals.end());// 随机打乱

    int k = 0;

    // 只填充真实游戏区域
    // 第 0 行、第 0 列、最后一行、最后一列全部保持 0，作为地图外通道
    for (int i = 1; i <= nRow; ++i)
    {
        for (int j = 1; j <= nCol; ++j)
        {
            int index = GetIndex(i, j);

            if (k < vals.size())
            {
                m_nodes[index].value = vals[k++];
            }
            else
            {
                m_nodes[index].value = 0;
            }
        }
    }
}

// 获取指定坐标的图片编号，坐标越界时返回 0
int CGraphLogic::GetElement(int nRow, int nCol)
{
	//如果坐标越界，返回0，表示空白
    if (!IsValidPos(nRow, nCol))
    {
        return 0;
    }
	// 否则返回对应位置的图片编号
    return m_nodes[GetIndex(nRow, nCol)].value;
}

// 判断 index 这个顶点能不能经过。中间路径只能经过空白点，但是终点本身是图片，所以终点允许进入。
bool CGraphLogic::CanPass(int index, int endIndex) const
{
    // 终点可以走进去，因为终点本身是图片
    if (index == endIndex)
    {
        return true;
    }

    // 中间路径只能经过空白点
    return m_nodes[index].value == 0;
}

// 判断两个点能不能连接。核心算法是 BFS 搜索，搜索过程中记录当前点、移动方向、拐弯次数和路径。
bool CGraphLogic::IsLink(Vertex v1, Vertex v2)
{
    // 每次判断两个点是否相连之前，先清空上一次保存的路径
    ClearVerList();

    // 如果两个点是同一个点，不能消除
    if (v1 == v2)
    {
        return false;
    }

    // 判断两个点是否都在地图范围内
    if (!IsValidPos(v1.row, v1.col) || !IsValidPos(v2.row, v2.col))
    {
        return false;
    }

	// 将二维坐标转换成图中顶点的一维下标，方便后续访问顶点信息和邻接关系
    int startIndex = GetIndex(v1.row, v1.col);
    int endIndex = GetIndex(v2.row, v2.col);

    // 起点或终点为空白，不能连接
    if (m_nodes[startIndex].value == 0 || m_nodes[endIndex].value == 0)
    {
        return false;
    }

    // 两个点的图片编号不同，不能消除
    if (m_nodes[startIndex].value != m_nodes[endIndex].value)
    {
        return false;
    }

    // INF 表示一个很大的数，用来初始化“未访问”状态
    const int INF = 9999;

    /*
        visited[index][dir] 表示：
        以 dir 方向到达 index 这个顶点时，已经使用的最少拐弯次数。

        dir 的含义：
        0：上
        1：右
        2：下
        3：左
    */
    vector<vector<int>> visited(m_nodes.size(), vector<int>(4, INF));

    // BFS 队列，用来保存待搜索的状态
    queue<GraphBFSState> q;

    // 构造起始状态
    GraphBFSState first;
    first.index = startIndex;          // 当前点是起点
    first.dir = -1;                    // 起点还没有移动方向
    first.turn = 0;                    // 起点没有拐弯
    first.path.push_back(startIndex);  // 路径中先加入起点

    // 将起点状态加入队列，开始 BFS
    q.push(first);

    // 只要队列不为空，就继续搜索
    while (!q.empty())
    {
        // 取出队首状态
        GraphBFSState cur = q.front();
        q.pop();

        // 如果当前点已经到达终点，并且拐弯次数不超过 2 次
        // 说明两个图片可以连接
        if (cur.index == endIndex && cur.turn <= 2)
        {
            // 保存这条成功路径，后续界面层可以用它画线
            SavePath(cur.path);
            return true;
        }

        // 获取当前顶点的坐标
        Vertex curPos = m_nodes[cur.index].pos;

        // 遍历当前顶点的所有邻接点，也就是上下左右四个方向
        for (int i = 0; i < (int)m_nodes[cur.index].adj.size(); ++i)
        {
            // 邻接顶点下标
            int nextIndex = m_nodes[cur.index].adj[i];

            // 邻接顶点坐标
            Vertex nextPos = m_nodes[nextIndex].pos;

            // newDir 表示从当前点走到下一个点的方向
            int newDir = -1;

            // 判断移动方向：向上
            if (nextPos.row == curPos.row - 1 && nextPos.col == curPos.col)
            {
                newDir = 0;
            }
            // 判断移动方向：向右
            else if (nextPos.row == curPos.row && nextPos.col == curPos.col + 1)
            {
                newDir = 1;
            }
            // 判断移动方向：向下
            else if (nextPos.row == curPos.row + 1 && nextPos.col == curPos.col)
            {
                newDir = 2;
            }
            // 判断移动方向：向左
            else if (nextPos.row == curPos.row && nextPos.col == curPos.col - 1)
            {
                newDir = 3;
            }

            // 默认新的拐弯次数等于当前状态的拐弯次数
            int newTurn = cur.turn;

            /*
                如果当前不是起点，并且下一步方向和当前方向不同，
                说明发生了拐弯，拐弯次数加 1。

                cur.dir == -1 表示刚从起点出发，
                第一次移动不算拐弯。
            */
            if (cur.dir != -1 && cur.dir != newDir)
            {
                newTurn++;
            }

            // 连连看最多允许两个拐弯，超过两个拐弯就不继续搜索这条路
            if (newTurn > 2)
            {
                continue;
            }

            /*
                判断下一个点能不能经过。

                中间路径只能经过空白点；
                但是终点本身是图片，所以终点允许进入。
            */
            if (!CanPass(nextIndex, endIndex))
            {
                continue;
            }

            /*
                如果之前已经以相同方向到达过这个点，
                并且当时使用的拐弯次数更少或相同，
                那么当前这条路没有必要继续搜索。
            */
            if (visited[nextIndex][newDir] <= newTurn)
            {
                continue;
            }

            // 更新访问记录
            visited[nextIndex][newDir] = newTurn;

            // 构造新的 BFS 状态
            GraphBFSState nextState;
            nextState.index = nextIndex;      // 更新当前位置
            nextState.dir = newDir;           // 更新当前移动方向
            nextState.turn = newTurn;         // 更新拐弯次数

            // 复制当前路径
            nextState.path = cur.path;

            // 把下一个点加入路径
            nextState.path.push_back(nextIndex);

            // 将新状态加入队列，等待后续继续搜索
            q.push(nextState);
        }
    }

    // BFS 搜索结束仍然没有找到合法路径，说明两个点不能连接
    return false;
}

//保存路径
void CGraphLogic::SavePath(const vector<int>& path)
{
    ClearVerList();

    // stack 后进先出，所以倒着压入
    // 这样 CGameDlg 画线时弹出的顺序就是起点 -> 终点
    for (int i = (int)path.size() - 1; i >= 0; --i)
    {
        Vertex p = m_nodes[path[i]].pos;
        verList.push(p);
    }
}
//实现消除两个点
void CGraphLogic::Clear(Vertex v1, Vertex v2)
{
    if (!IsValidPos(v1.row, v1.col) || !IsValidPos(v2.row, v2.col))
    {
        return;
    }

    m_nodes[GetIndex(v1.row, v1.col)].value = 0;
    m_nodes[GetIndex(v2.row, v2.col)].value = 0;
}

//全图检查是否已经消除完毕，如果还有图片就返回 false
bool CGraphLogic::IsBlank()
{
    // 只检查真实游戏区域，不检查外圈
    for (int i = 1; i < m_nRow - 1; ++i)
    {
        for (int j = 1; j < m_nCol - 1; ++j)
        {
            if (m_nodes[GetIndex(i, j)].value != 0)
            {
                return false;
            }
        }
    }

    return true;
}

// 提示功能：暴力遍历地图中的两两图片，找到第一对图片编号相同，并且可以连接的点，就返回 true。
bool CGraphLogic::GetPrompt(Vertex& v1, Vertex& v2)
{
    // 只遍历真实游戏区域
    for (int i = 1; i < m_nRow - 1; ++i)
    {
        for (int j = 1; j < m_nCol - 1; ++j)
        {
            if (m_nodes[GetIndex(i, j)].value == 0)
            {
                continue;
            }

            for (int m = 1; m < m_nRow - 1; ++m)
            {
                for (int n = 1; n < m_nCol - 1; ++n)
                {
                    if (i == m && j == n)
                    {
                        continue;
                    }

                    if (m_nodes[GetIndex(m, n)].value == 0)
                    {
                        continue;
                    }

                    if (m_nodes[GetIndex(i, j)].value != m_nodes[GetIndex(m, n)].value)
                    {
                        continue;
                    }

                    Vertex a(i, j);
                    Vertex b(m, n);

                    if (IsLink(a, b))
                    {
                        v1 = a;
                        v2 = b;
                        return true;
                    }
                }
            }
        }
    }

    return false;
}

//重排功能
void CGraphLogic::ResetMap()
{
    vector<int> vals;

    // 只收集真实游戏区域中还没消掉的图片
    for (int i = 1; i < m_nRow - 1; ++i)
    {
        for (int j = 1; j < m_nCol - 1; ++j)
        {
            int value = m_nodes[GetIndex(i, j)].value;

            if (value != 0)
            {
                vals.push_back(value);
            }
        }
    }

    // 注意：这里只打乱现有图片，不重新生成图片
    // 所以不会破坏原来的成对关系
    random_shuffle(vals.begin(), vals.end());

    int k = 0;

    // 只填回原来的非空位置，空白位置继续为空
    for (int i = 1; i < m_nRow - 1; ++i)
    {
        for (int j = 1; j < m_nCol - 1; ++j)
        {
            int index = GetIndex(i, j);

            if (m_nodes[index].value != 0)
            {
                m_nodes[index].value = vals[k++];
            }
        }
    }
}

// 清空地图，把所有位置的图片编号都置为 0，表示空白
void CGraphLogic::ClearMap()
{
    for (int i = 0; i < m_nRow; ++i)
    {
        for (int j = 0; j < m_nCol; ++j)
        {
            m_nodes[GetIndex(i, j)].value = 0;
        }
    }
}
// 获取当前保存的路径列表，供界面层画线时使用
stack<Vertex> CGraphLogic::GetVerList()
{
    return verList;
}

void CGraphLogic::ClearVerList()
{
    stack<Vertex> empty;
    verList.swap(empty);
}