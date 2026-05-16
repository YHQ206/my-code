#pragma once
#include "GameDlg.h"

class CLLKDlg : public CDialogEx
{
public:
    CLLKDlg(CWnd* pParent = nullptr);

#ifdef AFX_DESIGN_TIME
    enum { IDD = IDD_LLK_DIALOG };
#endif

protected:
    virtual void DoDataExchange(CDataExchange* pDX);

protected:
    HICON m_hIcon;

    virtual BOOL OnInitDialog();
    afx_msg void OnPaint();
    afx_msg HCURSOR OnQueryDragIcon();

    DECLARE_MESSAGE_MAP()

private:
    CDC m_dcMem;
    CBitmap m_bmpMain;
    CBitmap m_bmpMem;
    void InitBackground();

public:
    afx_msg void OnBnClickedBtnBasic();
    afx_msg void OnBnClickedBtnRelax();
    afx_msg void OnBnClickedBtnLevel();
    afx_msg void OnBnClickedBtnSet();
    afx_msg void OnBnClickedBtnRank();
    afx_msg void OnBnClickedBtnHelp();
    afx_msg void OnBnClickedBtnExit();
};