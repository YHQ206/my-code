#include "pch.h"
#include "LLK.h"
#include "afxdialogex.h"
#include "CGameLevelDlg.h"
#include "GameDlg.h"

IMPLEMENT_DYNAMIC(CGameLevelDlg, CDialogEx)

CGameLevelDlg::CGameLevelDlg(CWnd* pParent /*=nullptr*/)
    : CDialogEx(IDD_LEVEL_DIALOG, pParent)
{
}

CGameLevelDlg::~CGameLevelDlg()
{
}

void CGameLevelDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CGameLevelDlg, CDialogEx)
    ON_BN_CLICKED(IDC_BTN_EASY, &CGameLevelDlg::OnBnClickedBtnEasy)
    ON_BN_CLICKED(IDC_BTN_MED, &CGameLevelDlg::OnBnClickedBtnMed)
    ON_BN_CLICKED(IDC_BTN_HARD, &CGameLevelDlg::OnBnClickedBtnHard)
    ON_WM_PAINT()
END_MESSAGE_MAP()

BOOL CGameLevelDlg::OnInitDialog()
{
    CDialogEx::OnInitDialog();
    InitBackground();
    return TRUE;
}

void CGameLevelDlg::InitBackground()
{
    // 按你之前主界面设置背景的方式写
    // 比如加载背景图、准备绘图资源等
}

void CGameLevelDlg::OnPaint()
{
    CPaintDC dc(this);

    // 按之前主界面背景绘制方式画背景
}
void CGameLevelDlg::SetLevel(int level)
{
    CGameDlg dlg;
    dlg.SetMode(2);   // 先统一按“关卡模式”进入游戏界面
    this->ShowWindow(SW_HIDE);
    dlg.DoModal();
    this->ShowWindow(SW_SHOW);
}

void CGameLevelDlg::OnBnClickedBtnEasy()
{
    SetLevel(1);
}

void CGameLevelDlg::OnBnClickedBtnMed()
{
    SetLevel(2);
}

void CGameLevelDlg::OnBnClickedBtnHard()
{
    SetLevel(3);
}