#include "pch.h"
#include "framework.h"
#include "LLK.h"
#include "LLKDlg.h"
#include "GameLevelDlg.h"
#include "SettingDlg.h"
#include "HelpDlg.h"
#include "RankDlg.h"
#include "ParamSetting.h"
#include "afxdialogex.h"
#include "Global.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

BEGIN_MESSAGE_MAP(CLLKDlg, CDialogEx)
    ON_WM_PAINT()
    ON_WM_QUERYDRAGICON()
    ON_BN_CLICKED(IDC_BTN_BASIC, &CLLKDlg::OnBnClickedBtnBasic)
    ON_BN_CLICKED(IDC_BTN_RELAX, &CLLKDlg::OnBnClickedBtnRelax)
    ON_BN_CLICKED(IDC_BTN_LEVEL, &CLLKDlg::OnBnClickedBtnLevel)
    ON_BN_CLICKED(IDC_BTN_SET, &CLLKDlg::OnBnClickedBtnSet)
    ON_BN_CLICKED(IDC_BTN_RANK, &CLLKDlg::OnBnClickedBtnRank)
    ON_BN_CLICKED(IDC_BTN_HELP, &CLLKDlg::OnBnClickedBtnHelp)
    ON_BN_CLICKED(IDC_BTN_EXIT, &CLLKDlg::OnBnClickedBtnExit)
END_MESSAGE_MAP()

CLLKDlg::CLLKDlg(CWnd* pParent /*=nullptr*/)
    : CDialogEx(IDD_LLK_DIALOG, pParent)
{
    m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CLLKDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialogEx::DoDataExchange(pDX);
}

BOOL CLLKDlg::OnInitDialog()
{
    CDialogEx::OnInitDialog();

    SetIcon(m_hIcon, TRUE);
    SetIcon(m_hIcon, FALSE);

    CenterWindow();

    InitBackground();
    return TRUE;
}

void CLLKDlg::InitBackground()
{
    CClientDC dc(this);

    if (m_dcMem.GetSafeHdc() == NULL)
        m_dcMem.CreateCompatibleDC(&dc);

    if (m_bmpMain.GetSafeHandle() != NULL)
        m_bmpMain.DeleteObject();

    HBITMAP hBmp = (HBITMAP)::LoadImageW(
        NULL,
        ParamSetting::MainBgPath,
        IMAGE_BITMAP,
        0,
        0,
        LR_LOADFROMFILE
    );

    if (hBmp != NULL)
    {
        m_bmpMain.Attach(hBmp);
    }
    else
    {
        m_bmpMain.LoadBitmapW(IDB_MAIN);
    }

    // Create a source DC with the original bitmap
    CDC dcSrc;
    dcSrc.CreateCompatibleDC(&dc);
    dcSrc.SelectObject(&m_bmpMain);

    BITMAP bmpInfo;
    m_bmpMain.GetBitmap(&bmpInfo);

    // Create a new memory bitmap matching client area size
    CRect rect;
    GetClientRect(&rect);
    if (m_bmpMem.GetSafeHandle() != NULL)
        m_bmpMem.DeleteObject();
    m_bmpMem.CreateCompatibleBitmap(&dc, rect.Width(), rect.Height());
    m_dcMem.SelectObject(&m_bmpMem);

    // Stretch the background to fill the entire client area
    SetStretchBltMode(m_dcMem.GetSafeHdc(), HALFTONE);
    m_dcMem.StretchBlt(0, 0, rect.Width(), rect.Height(),
        &dcSrc, 0, 0, bmpInfo.bmWidth, bmpInfo.bmHeight, SRCCOPY);

    dcSrc.DeleteDC();
}

void CLLKDlg::OnPaint()
{
    if (IsIconic())
    {
        CPaintDC dc(this);
        SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

        int cxIcon = GetSystemMetrics(SM_CXICON);
        int cyIcon = GetSystemMetrics(SM_CYICON);
        CRect rect;
        GetClientRect(&rect);
        int x = (rect.Width() - cxIcon + 1) / 2;
        int y = (rect.Height() - cyIcon + 1) / 2;

        dc.DrawIcon(x, y, m_hIcon);
    }
    else
    {
        CPaintDC dc(this);
        CRect rect;
        GetClientRect(&rect);
        dc.BitBlt(0, 0, rect.Width(), rect.Height(), &m_dcMem, 0, 0, SRCCOPY);
        CDialogEx::OnPaint();
    }
}

HCURSOR CLLKDlg::OnQueryDragIcon()
{
    return static_cast<HCURSOR>(m_hIcon);
}

void CLLKDlg::OnBnClickedBtnBasic()
{
    CGameDlg dlg;
    dlg.SetMode(0);
    dlg.SetTotalTime(GAME_TOTAL_TIME);
    dlg.DoModal();
}

void CLLKDlg::OnBnClickedBtnRelax()
{
    CGameDlg dlg;
    dlg.SetMode(1);
    dlg.DoModal();
}

void CLLKDlg::OnBnClickedBtnLevel()
{
    CGameLevelDlg dlg;
    dlg.DoModal();
}

void CLLKDlg::OnBnClickedBtnSet()
{
    CSettingDlg dlg;
    if (dlg.DoModal() == IDOK)
    {
        InitBackground();
        Invalidate(FALSE);
    }
}

void CLLKDlg::OnBnClickedBtnRank()
{
    CRankDlg dlg;
    dlg.DoModal();
}

void CLLKDlg::OnBnClickedBtnHelp()
{
    CHelpDlg dlg;
    dlg.DoModal();
}

void CLLKDlg::OnBnClickedBtnExit()
{
    EndDialog(IDCANCEL);
}