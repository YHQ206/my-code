#include "pch.h"
#include "GameControl.h"

CGameControl::CGameControl()
{
    m_first = Vertex();
    m_second = Vertex();
    m_helpFirst = Vertex();
    m_helpSecond = Vertex();
}

void CGameControl::StartGame(int row, int col, int picNum)
{
    m_graphLogic.InitMap(row, col, picNum);
    m_first = Vertex();
    m_second = Vertex();
}

int CGameControl::GetElement(int row, int col) 
{
    return m_graphLogic.GetElement(row, col);
}

void CGameControl::SetFirstPoint(Vertex v)
{
    m_first = v;
}

void CGameControl::SetSecondPoint(Vertex v)
{
    m_second = v;
}

bool CGameControl::Link(stack<Vertex>& path)
{
    if (m_graphLogic.IsLink(m_first, m_second))
    {
        path = m_graphLogic.GetVerList();

        m_graphLogic.Clear(m_first, m_second);

        return true;
    }

    return false;
}

bool CGameControl::IsWin()
{
    return m_graphLogic.IsBlank();
}

bool CGameControl::GetPrompt(Vertex& v1, Vertex& v2, stack<Vertex>& path)
{
    if (m_graphLogic.GetPrompt(v1, v2))
    {
        path = m_graphLogic.GetVerList();

        m_helpFirst = v1;
        m_helpSecond = v2;

        return true;
    }

    return false;
}

void CGameControl::ResetMap()
{
    m_graphLogic.ResetMap();
}

void CGameControl::ClearMap()
{
    m_graphLogic.ClearMap();
}