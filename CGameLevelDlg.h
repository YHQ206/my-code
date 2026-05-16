#pragma once
#include "afxdialogex.h"

class CGameLevelDlg : public CDialogEx
{
    DECLARE_DYNAMIC(CGameLevelDlg)

public:
    CGameLevelDlg(CWnd* pParent = nullptr);
    virtual ~CGameLevelDlg();

#ifdef AFX_DESIGN_TIME
    enum { IDD = IDD_LEVEL_DIALOG };
#endif

protected:
    virtual void DoDataExchange(CDataExchange* pDX);

    DECLARE_MESSAGE_MAP()

public:
    void SetLevel(int level);   // 统一设置关卡
    void InitBackground();      // 初始化背景

protected:
    virtual BOOL OnInitDialog();
    afx_msg void OnPaint();

public:
    afx_msg void OnBnClickedBtnEasy();
    afx_msg void OnBnClickedBtnMed();
    afx_msg void OnBnClickedBtnHard();
};