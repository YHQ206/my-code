#include "pch.h"
#include "framework.h"
#include "LLK.h"
#include "HelpDlg.h"
#include "afxdialogex.h"

IMPLEMENT_DYNAMIC(CHelpDlg, CDialogEx)

CHelpDlg::CHelpDlg(CWnd* pParent)
    : CDialogEx(IDD_HELP_DIALOG, pParent)
{
}

void CHelpDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CHelpDlg, CDialogEx)
END_MESSAGE_MAP()

BOOL CHelpDlg::OnInitDialog()
{
    CDialogEx::OnInitDialog();

    m_fontTitle.CreateFont(
        20, 0, 0, 0, FW_BOLD,
        FALSE, FALSE, 0,
        DEFAULT_CHARSET,
        OUT_DEFAULT_PRECIS,
        CLIP_DEFAULT_PRECIS,
        DEFAULT_QUALITY,
        DEFAULT_PITCH | FF_DONTCARE,
        L"Microsoft YaHei");

    GetDlgItem(IDC_STATIC_TITLE)->SetFont(&m_fontTitle);
    GetDlgItem(IDC_STATIC_TITLE2)->SetFont(&m_fontTitle);
    GetDlgItem(IDC_STATIC_TITLE3)->SetFont(&m_fontTitle);

    return TRUE;
}
