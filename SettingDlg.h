#pragma once

class CSettingDlg : public CDialogEx
{
    DECLARE_DYNAMIC(CSettingDlg)

public:
    CSettingDlg(CWnd* pParent = nullptr);

#ifdef AFX_DESIGN_TIME
    enum { IDD = IDD_SETTING_DIALOG };
#endif

protected:
    virtual void DoDataExchange(CDataExchange* pDX);
    virtual BOOL OnInitDialog();
    afx_msg void OnPaint();
    DECLARE_MESSAGE_MAP()

private:
    CDC m_dcMem;
    CBitmap m_bmpBG;
    int m_nMusicState;

private:
    void InitBackground();
    void ApplySetting(int row, int col, int picNum, int themeIndex);

public:
    afx_msg void OnBnClickedRadioOpen();
    afx_msg void OnBnClickedRadioClose();
    afx_msg void OnBnClickedOk();
};
