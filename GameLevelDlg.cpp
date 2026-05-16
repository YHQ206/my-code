#include "pch.h"
#include "framework.h"
#include "LLK.h"
#include "GameLevelDlg.h"
#include "GameDlg.h"
#include "afxdialogex.h"
#include "Global.h"

IMPLEMENT_DYNAMIC(CGameLevelDlg, CDialogEx)

CGameLevelDlg::CGameLevelDlg(CWnd* pParent /*=nullptr*/)
    : CDialogEx(IDD_LEVEL_DIALOG, pParent)
{
}

void CGameLevelDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CGameLevelDlg, CDialogEx)
    ON_WM_PAINT()
    ON_BN_CLICKED(IDC_BTN_EASY, &CGameLevelDlg::OnBnClickedBtnEasy)
    ON_BN_CLICKED(IDC_BTN_MED, &CGameLevelDlg::OnBnClickedBtnMed)
    ON_BN_CLICKED(IDC_BTN_HARD, &CGameLevelDlg::OnBnClickedBtnHard)
END_MESSAGE_MAP()

BOOL CGameLevelDlg::OnInitDialog()
{
    CDialogEx::OnInitDialog();
    InitBackground();
    return TRUE;
}

void CGameLevelDlg::InitBackground()
{
    CClientDC dc(this);

    if (m_dcMem.GetSafeHdc() == NULL)
        m_dcMem.CreateCompatibleDC(&dc);

    if (m_bmpBG.GetSafeHandle() != NULL)
        m_bmpBG.DeleteObject();

    m_bmpBG.LoadBitmapW(IDB_LEVEL_BG);
    m_dcMem.SelectObject(&m_bmpBG);
}

void CGameLevelDlg::OnPaint()
{
    CPaintDC dc(this);
    CRect rect;
    GetClientRect(&rect);

    if (m_dcMem.GetSafeHdc() != NULL)
        dc.BitBlt(0, 0, rect.Width(), rect.Height(), &m_dcMem, 0, 0, SRCCOPY);
}

void CGameLevelDlg::SetLevel(int level)
{
    int totalTime = LEVEL_EASY_TIME;

    switch (level)
    {
    case 0:
        totalTime = LEVEL_EASY_TIME;
        break;
    case 1:
        totalTime = LEVEL_MED_TIME;
        break;
    case 2:
        totalTime = LEVEL_HARD_TIME;
        break;
    default:
        totalTime = LEVEL_EASY_TIME;
        break;
    }

    CGameDlg dlg;
    dlg.SetMode(2);
    dlg.SetTotalTime(totalTime);
    dlg.DoModal();
}

void CGameLevelDlg::OnBnClickedBtnEasy()
{
    SetLevel(0);
}

void CGameLevelDlg::OnBnClickedBtnMed()
{
    SetLevel(1);
}

void CGameLevelDlg::OnBnClickedBtnHard()
{
    SetLevel(2);
}