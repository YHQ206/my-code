#include "pch.h"
#include "framework.h"
#include "LLK.h"
#include "GameDlg.h"
#include "afxdialogex.h"
#include "Global.h"
#include "ParamSetting.h"
#include "ScoreManager.h"
#include <mmsystem.h>

#pragma comment(lib, "winmm.lib")

IMPLEMENT_DYNAMIC(CGameDlg, CDialogEx)

BEGIN_MESSAGE_MAP(CGameDlg, CDialogEx)
    ON_WM_PAINT()
    ON_WM_LBUTTONUP()
    ON_WM_TIMER()
    ON_WM_CLOSE()
    ON_BN_CLICKED(IDC_BTN_START, &CGameDlg::OnBnClickedBtnStart)
    ON_BN_CLICKED(IDC_BTN_STOP, &CGameDlg::OnBnClickedBtnStop)
    ON_BN_CLICKED(IDC_BTN_PROMPT, &CGameDlg::OnBnClickedBtnPrompt)
    ON_BN_CLICKED(IDC_BTN_RESET, &CGameDlg::OnBnClickedBtnReset)

    ON_BN_CLICKED(IDC_BTN_BASIC, &CGameDlg::OnBnClickedBtnBasic)
    ON_BN_CLICKED(IDC_BTN_RELAX, &CGameDlg::OnBnClickedBtnRelax)
    ON_BN_CLICKED(IDC_BTN_LEVEL, &CGameDlg::OnBnClickedBtnLevel)
    ON_BN_CLICKED(IDC_BTN_RANK, &CGameDlg::OnBnClickedBtnRank)
    ON_BN_CLICKED(IDC_BTN_SET, &CGameDlg::OnBnClickedBtnSet)
    ON_BN_CLICKED(IDC_BTN_EXIT, &CGameDlg::OnBnClickedBtnExit)
END_MESSAGE_MAP()

CGameDlg::CGameDlg(CWnd* pParent /*=nullptr*/)
    : CDialogEx(IDD_GAME_DIALOG, pParent)
    , m_mode(0)
    , m_bPlaying(false)
    , m_bPause(false)
    , m_bFirstPoint(true)
    , m_bHasPrompt(false)
    , m_nGameTime(GAME_TOTAL_TIME)
    , m_nTotalTime(GAME_TOTAL_TIME)
    , m_dwStartTime(0)
{
    RecalcGameRect();
}

void CGameDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialogEx::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_PRB_TIME, m_gameProgress);
}

void CGameDlg::SetMode(int mode)
{
    m_mode = mode;
}

void CGameDlg::SetTotalTime(int totalTime)
{
    m_nTotalTime = totalTime;
    m_nGameTime = totalTime;
}

BOOL CGameDlg::OnInitDialog()
{
    CDialogEx::OnInitDialog();

    RecalcGameRect();
    InitMode(m_mode);
    InitBackground();
    InitElement();

    SetButton(TRUE, FALSE, FALSE, FALSE);

    if (m_mode == 1)
    {
        GetDlgItem(IDC_PRB_TIME)->ShowWindow(SW_HIDE);
        GetDlgItem(IDC_EDIT_TIME)->ShowWindow(SW_HIDE);
    }
    else
    {
        GetDlgItem(IDC_PRB_TIME)->ShowWindow(SW_SHOW);
        GetDlgItem(IDC_EDIT_TIME)->ShowWindow(SW_SHOW);
        InitTimeBar();
    }

    return TRUE;
}

void CGameDlg::RecalcGameRect()
{
    m_rtGameRect = CRect(
        MAP_LEFT,
        MAP_TOP,
        MAP_LEFT + ParamSetting::GameCols * PIC_WIDTH,
        MAP_TOP + ParamSetting::GameRows * PIC_HEIGHT
    );
}

BOOL CGameDlg::InitElement()
{
    HBITMAP hEleBmp = (HBITMAP)::LoadImageW(
        NULL, ParamSetting::ElementPath, IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
    HBITMAP hMaskBmp = (HBITMAP)::LoadImageW(
        NULL, ParamSetting::MaskPath, IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);

    if (hEleBmp == NULL || hMaskBmp == NULL)
    {
        AfxMessageBox(L"元素图片或掩码图片加载失败，请检查路径。");
        return FALSE;
    }

    CClientDC dc(this);

    if (m_dcEle.GetSafeHdc() == NULL)
        m_dcEle.CreateCompatibleDC(&dc);
    if (m_dcMask.GetSafeHdc() == NULL)
        m_dcMask.CreateCompatibleDC(&dc);

    if (m_bmpEle.GetSafeHandle() != NULL)
        m_bmpEle.DeleteObject();
    if (m_bmpMask.GetSafeHandle() != NULL)
        m_bmpMask.DeleteObject();

    m_bmpEle.Attach(hEleBmp);
    m_bmpMask.Attach(hMaskBmp);

    m_dcEle.SelectObject(&m_bmpEle);
    m_dcMask.SelectObject(&m_bmpMask);

    return TRUE;
}

void CGameDlg::SetButton(BOOL bStart, BOOL bStop, BOOL bPrompt, BOOL bReset)
{
    GetDlgItem(IDC_BTN_START)->EnableWindow(bStart);
    GetDlgItem(IDC_BTN_STOP)->EnableWindow(bStop);
    GetDlgItem(IDC_BTN_PROMPT)->EnableWindow(bPrompt);
    GetDlgItem(IDC_BTN_RESET)->EnableWindow(bReset);
}

void CGameDlg::TurnonBGMusic(CString path)
{
    // 调试：检查开关状态
    if (!ParamSetting::BgmOpen) {
        // 如果你运行程序弹出了这个框，说明你没在设置里开音乐
        // AfxMessageBox(_T("调试：BgmOpen 开关目前是关闭状态！")); 
        return;
    }

    // 1. 先关闭旧的，确保 alias 干净
    mciSendString(_T("close BGM"), NULL, 0, NULL);

    // 2. 获取绝对路径并转为短路径（解决 + 号和空格问题）
    TCHAR absPath[MAX_PATH] = { 0 };
    GetFullPathName(path, MAX_PATH, absPath, NULL);

    TCHAR shortPath[MAX_PATH] = { 0 };
    GetShortPathName(absPath, shortPath, MAX_PATH);

    // 3. 尝试打开 (显式指定 mpegvideo 类型对 mp3 更兼容)
    CString strCmd;
    strCmd.Format(_T("open %s type mpegvideo alias BGM"),
        (wcslen(shortPath) > 0) ? shortPath : absPath);

    MCIERROR err = mciSendString(strCmd, NULL, 0, NULL);
    if (err != 0) {
        TCHAR errText[256];
        mciGetErrorString(err, errText, 256);
        CString msg;
        msg.Format(_T("MCI 打开失败！\n错误码：%ld\n原因：%s\n路径：%s"), err, errText, absPath);
        AfxMessageBox(msg);
        return;
    }

    // 4. 尝试播放
    err = mciSendString(_T("play BGM repeat"), NULL, 0, NULL);
    if (err != 0) {
        AfxMessageBox(_T("MCI 播放指令执行失败！"));
    }
}

void CGameDlg::TurnoffBGMusic()
{
    mciSendString(_T("stop BGM"), NULL, 0, NULL);
    mciSendString(_T("close BGM"), NULL, 0, NULL);
}

void CGameDlg::PlayClickSound()
{
   
    PlaySound(ParamSetting::ClickSoundPath, NULL, SND_FILENAME | SND_ASYNC);
}

void CGameDlg::PlayClearSound()
{
  
    PlaySound(ParamSetting::ClearSoundPath, NULL, SND_FILENAME | SND_ASYNC);
}

void CGameDlg::UpdateMap()
{
    InitBackground();

    for (int i = 1; i <= ParamSetting::GameRows; ++i)
    {
        for (int j = 1; j <= ParamSetting::GameCols; ++j)
        {
            int id = m_gameControl.GetElement(i, j);
            if (id == 0) continue;

            int x = MAP_LEFT + (j - 1) * PIC_WIDTH;
            int y = MAP_TOP + (i - 1) * PIC_HEIGHT;

            int srcX = 0;
            int srcY = (id - 1) * PIC_HEIGHT;

            m_dcMem.BitBlt(x, y, PIC_WIDTH, PIC_HEIGHT, &m_dcMask, srcX, srcY, SRCPAINT);
            m_dcMem.BitBlt(x, y, PIC_WIDTH, PIC_HEIGHT, &m_dcEle, srcX, srcY, SRCAND);
        }
    }

    if (m_bHasPrompt)
    {
        DrawTipFrameToDC(&m_dcMem, m_promptFirst);
        DrawTipFrameToDC(&m_dcMem, m_promptSecond);
        DrawTipLineToDC(&m_dcMem, m_promptPath);
    }

    Invalidate(FALSE);
}

void CGameDlg::OnBnClickedBtnStart()
{
    RecalcGameRect();
    m_gameControl.StartGame(ParamSetting::GameRows, ParamSetting::GameCols, ParamSetting::PicNum);

    m_bPlaying = true;
    m_bPause = false;
    m_bFirstPoint = true;
    m_bHasPrompt = false;
    m_dwStartTime = GetTickCount();

    SetButton(FALSE, TRUE, TRUE, TRUE);
    SetDlgItemText(IDC_BTN_STOP, L"暂停游戏");

    if (ParamSetting::BgmOpen)
    {
        TurnonBGMusic(ParamSetting::BgmPath);
    }
    UpdateMap();

    if (m_mode != 1)
    {
        m_nGameTime = m_nTotalTime;
        InitTimeBar();
        SetTimer(GAME_TIMER_ID, 1000, NULL);
    }
}

void CGameDlg::OnBnClickedBtnStop()
{
    if (!m_bPlaying) return;

    m_bPause = !m_bPause;

    if (m_bPause)
    {
        SetDlgItemText(IDC_BTN_STOP, L"继续游戏");
        if (m_mode != 1)
            KillTimer(GAME_TIMER_ID);
    }
    else
    {
        SetDlgItemText(IDC_BTN_STOP, L"暂停游戏");
        if (m_mode != 1)
            SetTimer(GAME_TIMER_ID, 1000, NULL);
    }
}

bool CGameDlg::PointToVertex(CPoint pt, Vertex& v) const
{
    if (!m_rtGameRect.PtInRect(pt))
        return false;

    int col = (pt.x - MAP_LEFT) / PIC_WIDTH + 1;
    int row = (pt.y - MAP_TOP) / PIC_HEIGHT + 1;

    if (row < 1 || row > ParamSetting::GameRows || col < 1 || col > ParamSetting::GameCols)
        return false;

    v = Vertex(row, col);
    return true;
}

CPoint CGameDlg::GetPointByVertex(Vertex v) const
{
    int x = MAP_LEFT + (v.col - 1) * PIC_WIDTH + PIC_WIDTH / 2;
    int y = MAP_TOP + (v.row - 1) * PIC_HEIGHT + PIC_HEIGHT / 2;
    return CPoint(x, y);
}

void CGameDlg::DrawTipFrameToDC(CDC* pDC, Vertex v)
{
    if (pDC == nullptr || pDC->GetSafeHdc() == NULL)
        return;

    CBrush brush(RGB(255, 0, 0));

    CRect rt(
        MAP_LEFT + (v.col - 1) * PIC_WIDTH,
        MAP_TOP + (v.row - 1) * PIC_HEIGHT,
        MAP_LEFT + v.col * PIC_WIDTH,
        MAP_TOP + v.row * PIC_HEIGHT
    );

    pDC->FrameRect(&rt, &brush);
}

void CGameDlg::DrawTipLineToDC(CDC* pDC, stack<Vertex> path)
{
    if (pDC == nullptr || pDC->GetSafeHdc() == NULL)
        return;

    if (path.empty())
        return;

    vector<Vertex> vec;
    while (!path.empty())
    {
        vec.push_back(path.top());
        path.pop();
    }

    if (vec.empty())
        return;

    CPen pen(PS_SOLID, 2, RGB(0, 255, 0));
    CPen* pOldPen = pDC->SelectObject(&pen);

    CPoint pt = GetPointByVertex(vec[0]);
    pDC->MoveTo(pt);

    for (size_t i = 1; i < vec.size(); ++i)
    {
        pt = GetPointByVertex(vec[i]);
        pDC->LineTo(pt);
    }

    pDC->SelectObject(pOldPen);
}

void CGameDlg::DrawTipFrame(Vertex v)
{
    DrawTipFrameToDC(&m_dcMem, v);
    Invalidate(FALSE);
}

void CGameDlg::DrawTipLine(stack<Vertex> path)
{
    DrawTipLineToDC(&m_dcMem, path);
    Invalidate(FALSE);
}

void CGameDlg::OnLButtonUp(UINT nFlags, CPoint point)
{
    CDialogEx::OnLButtonUp(nFlags, point);

    if (!m_bPlaying || m_bPause)
        return;

    Vertex v;
    if (!PointToVertex(point, v))
        return;

    if (m_gameControl.GetElement(v.row, v.col) == 0)
        return;

    PlayClickSound();

    if (m_bFirstPoint)
    {
        m_selFirst = v;
        m_gameControl.SetFirstPoint(v);
        UpdateMap();
        DrawTipFrame(v);
        m_bFirstPoint = false;
    }
    else
    {
        m_selSecond = v;
        m_gameControl.SetSecondPoint(v);

        UpdateMap();
        DrawTipFrame(m_selFirst);
        DrawTipFrame(m_selSecond);

        stack<Vertex> path;
        if (m_gameControl.Link(path))
        {
            PlayClearSound();

            m_bHasPrompt = false;

            UpdateMap();
            DrawTipLine(path);
            UpdateWindow();

            Sleep(200);
            UpdateMap();


            if (m_gameControl.IsWin())
            {
                m_bPlaying = false;
                if (m_mode != 1)
                    KillTimer(GAME_TIMER_ID);

                TurnoffBGMusic();

                DWORD elapsed = (GetTickCount() - m_dwStartTime) / 1000;

                ScoreRecord rec;
                rec.elapsedSec = (int)elapsed;
                switch (m_mode)
                {
                case 0: rec.name = L"基本模式"; break;
                case 1: rec.name = L"休闲模式"; break;
                case 2: rec.name = L"关卡模式"; break;
                default: rec.name = L"未知模式"; break;
                }

                CTime now = CTime::GetCurrentTime();
                rec.date = now.Format(L"%Y-%m-%d %H:%M");
                ScoreManager::SaveScore(rec);

                CString msg;
                msg.Format(L"恭喜你，游戏胜利！\n用时: %d 秒", (int)elapsed);
                AfxMessageBox(msg);
                SetButton(TRUE, FALSE, FALSE, FALSE);
            }
        }

        m_bFirstPoint = true;
    }
}

void CGameDlg::OnBnClickedBtnPrompt()
{
    if (!m_bPlaying || m_bPause)
        return;

    Vertex v1, v2;
    stack<Vertex> path;

    if (m_gameControl.GetPrompt(v1, v2, path))
    {
        m_bHasPrompt = true;
        m_promptFirst = v1;
        m_promptSecond = v2;
        m_promptPath = path;

        UpdateMap();
    }
    else
    {
        m_bHasPrompt = false;
        UpdateMap();
        AfxMessageBox(L"当前没有可提示的图片，请重排。");
    }
}

void CGameDlg::OnBnClickedBtnReset()
{
    if (!m_bPlaying || m_bPause)
        return;

    m_bHasPrompt = false;
    m_gameControl.ResetMap();
    UpdateMap();
}

void CGameDlg::InitTimeBar()
{
    m_gameProgress.SetRange(0, m_nTotalTime);
    m_gameProgress.SetPos(m_nGameTime);

    CString str;
    str.Format(L"%d", m_nGameTime);
    SetDlgItemText(IDC_EDIT_TIME, str);
}

void CGameDlg::OnTimer(UINT_PTR nIDEvent)
{
    if (nIDEvent == GAME_TIMER_ID)
    {
        if (!m_bPlaying || m_bPause)
            return;

        --m_nGameTime;
        if (m_nGameTime < 0)
            m_nGameTime = 0;

        m_gameProgress.SetPos(m_nGameTime);

        CString str;
        str.Format(L"%d", m_nGameTime);
        SetDlgItemText(IDC_EDIT_TIME, str);

        if (m_nGameTime == 0)
        {
            KillTimer(GAME_TIMER_ID);
            m_bPlaying = false;

            m_bHasPrompt = false;
            m_gameControl.ClearMap();
            UpdateMap();
            TurnoffBGMusic();

            AfxMessageBox(L"时间到，游戏失败！");
            SetButton(TRUE, FALSE, FALSE, FALSE);
        }
    }

    CDialogEx::OnTimer(nIDEvent);
}

CString CGameDlg::GetBGPathByMode() const
{
    switch (m_mode)
    {
    case 0:
        return ParamSetting::BasicBgPath;
    case 1:
        return ParamSetting::RelaxBgPath;
    case 2:
        return ParamSetting::LevelBgPath;
    default:
        return ParamSetting::BasicBgPath;
    }
}

void CGameDlg::InitBackground()
{
    CString bgPath = GetBGPathByMode();

    HBITMAP hBmp = (HBITMAP)::LoadImageW(
        NULL,
        bgPath,
        IMAGE_BITMAP,
        0,
        0,
        LR_LOADFROMFILE
    );

    if (hBmp == NULL)
    {
        AfxMessageBox(L"背景图片加载失败，请检查图片路径是否正确。");
        return;
    }

    CClientDC dc(this);

    if (m_dcBG.GetSafeHdc() == NULL)
        m_dcBG.CreateCompatibleDC(&dc);
    if (m_dcMem.GetSafeHdc() == NULL)
        m_dcMem.CreateCompatibleDC(&dc);

    if (m_bmpBG.GetSafeHandle() != NULL)
        m_bmpBG.DeleteObject();
    if (m_bmpMem.GetSafeHandle() != NULL)
        m_bmpMem.DeleteObject();

    m_bmpBG.Attach(hBmp);
    m_dcBG.SelectObject(&m_bmpBG);

    BITMAP bmpInfo;
    m_bmpBG.GetBitmap(&bmpInfo);

    m_bmpMem.CreateCompatibleBitmap(&dc, bmpInfo.bmWidth, bmpInfo.bmHeight);
    m_dcMem.SelectObject(&m_bmpMem);

    m_dcMem.BitBlt(0, 0, bmpInfo.bmWidth, bmpInfo.bmHeight, &m_dcBG, 0, 0, SRCCOPY);
}

void CGameDlg::InitMode(int mode)
{
    switch (mode)
    {
    case 0:
        SetWindowText(L"欢乐连连看 - 基本模式");
        break;
    case 1:
        SetWindowText(L"欢乐连连看 - 休闲模式");
        break;
    case 2:
        SetWindowText(L"欢乐连连看 - 关卡模式");
        break;
    default:
        SetWindowText(L"欢乐连连看");
        break;
    }
}

void CGameDlg::OnPaint()
{
    CPaintDC dc(this);
    CRect rect;
    GetClientRect(&rect);

    if (m_dcMem.GetSafeHdc() != NULL)
        dc.BitBlt(0, 0, rect.Width(), rect.Height(), &m_dcMem, 0, 0, SRCCOPY);
}

void CGameDlg::OnClose()
{
    // TODO: 在此添加消息处理程序代码和/或调用默认值
    TurnoffBGMusic();
    CDialogEx::OnClose();
}

void CGameDlg::OnBnClickedBtnBasic() {}
void CGameDlg::OnBnClickedBtnRelax() {}
void CGameDlg::OnBnClickedBtnLevel() {}
void CGameDlg::OnBnClickedBtnRank() {}
void CGameDlg::OnBnClickedBtnSet() {}
void CGameDlg::OnBnClickedBtnExit() {}