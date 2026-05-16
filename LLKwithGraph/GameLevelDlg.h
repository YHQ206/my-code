#pragma once

class CGameLevelDlg : public CDialogEx
{
    DECLARE_DYNAMIC(CGameLevelDlg)

public:
    CGameLevelDlg(CWnd* pParent = nullptr);

#ifdef AFX_DESIGN_TIME
    enum { IDD = IDD_LEVEL_DIALOG };
#endif

protected:
    virtual void DoDataExchange(CDataExchange* pDX);
    virtual BOOL OnInitDialog();
    afx_msg void OnPaint();
    DECLARE_MESSAGE_MAP()

private:
    CDC m_dcMem;
    CBitmap m_bmpBG;

private:
    void InitBackground();
    void SetLevel(int level);

public:
    afx_msg void OnBnClickedBtnEasy();
    afx_msg void OnBnClickedBtnMed();
    afx_msg void OnBnClickedBtnHard();
};
