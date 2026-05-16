#include "pch.h"
#include "GameLogic.h"

CGameLogic::CGameLogic()
{
    // 地图指针先置空，避免析构或重新初始化时误删野指针。
    m_pGameMap = nullptr;

    // 行、列、图片数量先初始化为 0。
    m_row = 0;
    m_col = 0;
    m_picNum = 0;

    // 用当前时间作为随机种子，使每次生成的地图尽量不同。
    srand((unsigned int)time(nullptr));
}

CGameLogic::~CGameLogic()
{
    // 对象销毁时释放动态申请的二维数组。
    ReleaseMap();
}

void CGameLogic::ReleaseMap()
{
    // 如果地图已经分配过内存，就逐行释放。
    if (m_pGameMap != nullptr)
    {
        for (int i = 0; i < m_row; ++i)
        {
            delete[] m_pGameMap[i];
        }

        delete[] m_pGameMap;
        m_pGameMap = nullptr;
    }
}

void CGameLogic::InitMap(int row, int col, int picNum)
{
    // 重新开始游戏前，先释放旧地图。
    ReleaseMap();

    // 四周额外补一圈空白。
    // 例如界面上是 6 行 6 列，实际数组是 8 行 8 列。
    // 这样图片可以通过地图外圈进行“两拐角连接”。
    m_row = row + 2;
    m_col = col + 2;
    m_picNum = picNum;

    // 创建二维数组，并全部初始化为 0。
    // 0 表示空白位置。
    m_pGameMap = new int* [m_row];
    for (int i = 0; i < m_row; ++i)
    {
        m_pGameMap[i] = new int[m_col];
        for (int j = 0; j < m_col; ++j)
        {
            m_pGameMap[i][j] = 0;
        }
    }

    // vals 用来临时保存所有要放入地图的图片编号。
    // 连连看要求图片成对出现，所以每次 push 两个相同 id。
    vector<int> vals;
    int count = row * col;
    for (int i = 0; i < count / 2; ++i)
    {
        int id = rand() % picNum + 1;   // 随机生成 1 到 picNum 之间的图片编号。
        vals.push_back(id);
        vals.push_back(id);
    }

    // 打乱图片顺序，使地图随机分布。
    random_shuffle(vals.begin(), vals.end());

    // 把打乱后的图片编号填入真正的游戏区域。
    // 注意 i 和 j 从 1 开始，因为第 0 行、第 0 列是外圈空白边界。
    int k = 0;
    for (int i = 1; i <= row; ++i)
    {
        for (int j = 1; j <= col; ++j)
        {
            m_pGameMap[i][j] = vals[k++];
        }
    }
}

int CGameLogic::GetElement(int row, int col) const
{
    // 地图没初始化时，直接返回空白。
    if (m_pGameMap == nullptr) return 0;

    // 坐标越界时，也返回空白，防止数组访问越界。
    if (row < 0 || row >= m_row || col < 0 || col >= m_col) return 0;

    return m_pGameMap[row][col];
}

bool CGameLogic::LinkX(int row, int col1, int col2)
{
    // 保证 col1 在左，col2 在右，方便统一遍历。
    if (col1 > col2) swap(col1, col2);

    // 只检查两个端点之间的格子，不检查端点本身。
    // 因为端点可能是两张要消除的图片。
    for (int col = col1 + 1; col < col2; ++col)
    {
        if (m_pGameMap[row][col] != 0)
            return false;
    }

    return true;
}

bool CGameLogic::LinkY(int col, int row1, int row2)
{
    // 保证 row1 在上，row2 在下，方便统一遍历。
    if (row1 > row2) swap(row1, row2);

    // 只检查两个端点之间的格子，不检查端点本身。
    for (int row = row1 + 1; row < row2; ++row)
    {
        if (m_pGameMap[row][col] != 0)
            return false;
    }

    return true;
}

bool CGameLogic::LinkInRow(Vertex v1, Vertex v2)
{
    // 不在同一行，不能用同行直线连接。
    if (v1.row != v2.row) return false;

    // 同一行中间如果有障碍，也不能直线连接。
    if (!LinkX(v1.row, v1.col, v2.col)) return false;

    // 连接成功后保存路径：v1 -> v2。
    // 因为 stack 后进先出，所以这里先压 v2，再压 v1。
    ClearPath();
    m_verList.push(v2);
    m_verList.push(v1);

    return true;
}

bool CGameLogic::LinkInCol(Vertex v1, Vertex v2)
{
    // 不在同一列，不能用同列直线连接。
    if (v1.col != v2.col) return false;

    // 同一列中间如果有障碍，也不能直线连接。
    if (!LinkY(v1.col, v1.row, v2.row)) return false;

    // 连接成功后保存路径：v1 -> v2。
    ClearPath();
    m_verList.push(v2);
    m_verList.push(v1);

    return true;
}

bool CGameLogic::LinkOneCorner(Vertex v1, Vertex v2)
{
    // 一个拐角有两种可能：
    // c1：从 v1 横着走到 v2 所在列，再竖着到 v2。
    // c2：从 v1 竖着走到 v2 所在行，再横着到 v2。
    Vertex c1(v1.row, v2.col);
    Vertex c2(v2.row, v1.col);

    // 判断拐点 c1 是否为空，并且两段路径是否都畅通。
    if (m_pGameMap[c1.row][c1.col] == 0 &&
        LinkX(v1.row, v1.col, c1.col) &&
        LinkY(v2.col, v1.row, v2.row))
    {
        // 保存路径：v1 -> c1 -> v2。
        ClearPath();
        m_verList.push(v2);
        m_verList.push(c1);
        m_verList.push(v1);
        return true;
    }

    // 判断拐点 c2 是否为空，并且两段路径是否都畅通。
    if (m_pGameMap[c2.row][c2.col] == 0 &&
        LinkY(v1.col, v1.row, c2.row) &&
        LinkX(v2.row, v1.col, v2.col))
    {
        // 保存路径：v1 -> c2 -> v2。
        ClearPath();
        m_verList.push(v2);
        m_verList.push(c2);
        m_verList.push(v1);
        return true;
    }

    return false;
}

bool CGameLogic::LinkTwoCorner(Vertex v1, Vertex v2)
{
    // 两个拐角的思路：找两个空白拐点 c1、c2。
    // 只要能让路径变成 v1 -> c1 -> c2 -> v2，就说明可以连接。

    // 第一种：沿列方向尝试。
    // 固定一列 col，构造两个拐点：
    // c1 在 v1 所在行，c2 在 v2 所在行。
    for (int col = 0; col < m_col; ++col)
    {
        Vertex c1(v1.row, col);
        Vertex c2(v2.row, col);

        if (m_pGameMap[c1.row][c1.col] == 0 &&
            m_pGameMap[c2.row][c2.col] == 0 &&
            LinkX(v1.row, v1.col, col) &&
            LinkY(col, v1.row, v2.row) &&
            LinkX(v2.row, col, v2.col))
        {
            // 保存路径：v1 -> c1 -> c2 -> v2。
            ClearPath();
            m_verList.push(v2);
            m_verList.push(c2);
            m_verList.push(c1);
            m_verList.push(v1);
            return true;
        }
    }

    // 第二种：沿行方向尝试。
    // 固定一行 row，构造两个拐点：
    // c1 在 v1 所在列，c2 在 v2 所在列。
    for (int row = 0; row < m_row; ++row)
    {
        Vertex c1(row, v1.col);
        Vertex c2(row, v2.col);

        if (m_pGameMap[c1.row][c1.col] == 0 &&
            m_pGameMap[c2.row][c2.col] == 0 &&
            LinkY(v1.col, v1.row, row) &&
            LinkX(row, v1.col, v2.col) &&
            LinkY(v2.col, row, v2.row))
        {
            // 保存路径：v1 -> c1 -> c2 -> v2。
            ClearPath();
            m_verList.push(v2);
            m_verList.push(c2);
            m_verList.push(c1);
            m_verList.push(v1);
            return true;
        }
    }

    return false;
}

bool CGameLogic::IsLink(Vertex v1, Vertex v2)
{
    // 同一个点不能和自己连接。
    if (v1 == v2) return false;

    // 坐标不合法，不能连接。
    if (!v1.IsValid() || !v2.IsValid()) return false;

    // 空白格子不能连接。
    if (m_pGameMap[v1.row][v1.col] == 0 || m_pGameMap[v2.row][v2.col] == 0) return false;

    // 两张图片编号不同，不能消除。
    if (m_pGameMap[v1.row][v1.col] != m_pGameMap[v2.row][v2.col]) return false;

    // 按照连连看规则依次判断：
    // 1. 直线连接；
    // 2. 一个拐角连接；
    // 3. 两个拐角连接。
    if (LinkInRow(v1, v2)) return true;
    if (LinkInCol(v1, v2)) return true;
    if (LinkOneCorner(v1, v2)) return true;
    if (LinkTwoCorner(v1, v2)) return true;

    return false;
}

void CGameLogic::Clear(Vertex v1, Vertex v2)
{
    // 把两个图片位置置为 0，表示已经被消除。
    m_pGameMap[v1.row][v1.col] = 0;
    m_pGameMap[v2.row][v2.col] = 0;
}

void CGameLogic::ClearMap()
{
    if (m_pGameMap == nullptr) return;

    // 把整张地图，包括外圈空白边界，全部置为 0。
    for (int i = 0; i < m_row; ++i)
    {
        for (int j = 0; j < m_col; ++j)
        {
            m_pGameMap[i][j] = 0;
        }
    }
}

bool CGameLogic::IsBlank() const
{
    if (m_pGameMap == nullptr) return true;

    // 只检查真实游戏区域，不检查外圈空白边界。
    for (int i = 1; i < m_row - 1; ++i)
    {
        for (int j = 1; j < m_col - 1; ++j)
        {
            if (m_pGameMap[i][j] != 0)
                return false;
        }
    }

    return true;
}

void CGameLogic::GetPath(stack<Vertex>& path) const
{
    // stack 支持直接赋值，这里复制一份路径给外部使用。
    path = m_verList;
}

void CGameLogic::ClearPath()
{
    // 用空栈和 m_verList 交换，达到快速清空路径的目的。
    stack<Vertex> empty;
    m_verList.swap(empty);
}

bool CGameLogic::GetPrompt(Vertex& v1, Vertex& v2, stack<Vertex>& path)
{
    // 提示功能的核心：暴力遍历地图中的两两图片。
    // 找到第一对图片编号相同，并且可以连接的点，就返回 true。
    for (int i = 1; i < m_row - 1; ++i)
    {
        for (int j = 1; j < m_col - 1; ++j)
        {
            // 空白格子跳过。
            if (m_pGameMap[i][j] == 0) continue;

            for (int m = 1; m < m_row - 1; ++m)
            {
                for (int n = 1; n < m_col - 1; ++n)
                {
                    // 同一个位置跳过。
                    if (i == m && j == n) continue;

                    // 空白格子跳过。
                    if (m_pGameMap[m][n] == 0) continue;

                    // 图片编号不同，肯定不能消除，跳过。
                    if (m_pGameMap[i][j] != m_pGameMap[m][n]) continue;

                    Vertex a(i, j), b(m, n);

                    // IsLink 会判断是否满足连连看的连接规则。
                    // 如果可以连接，它内部还会保存路径到 m_verList。
                    if (IsLink(a, b))
                    {
                        v1 = a;
                        v2 = b;
                        GetPath(path);
                        return true;
                    }
                }
            }
        }
    }

    // 没有找到任何可消除的图片对。
    return false;
}

void CGameLogic::ResetMap()
{
    // 重排时只收集还没有被消除的图片。
    // 已经是 0 的空白位置不参与重排，这样空白位置会保持不变。
    vector<int> vals;

    for (int i = 1; i < m_row - 1; ++i)
    {
        for (int j = 1; j < m_col - 1; ++j)
        {
            if (m_pGameMap[i][j] != 0)
                vals.push_back(m_pGameMap[i][j]);
        }
    }

    // 打乱剩余图片的顺序。
    random_shuffle(vals.begin(), vals.end());

    // 按原来的非空位置重新填回去。
    int k = 0;
    for (int i = 1; i < m_row - 1; ++i)
    {
        for (int j = 1; j < m_col - 1; ++j)
        {
            if (m_pGameMap[i][j] != 0)
                m_pGameMap[i][j] = vals[k++];
        }
    }
}
