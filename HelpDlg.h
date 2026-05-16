#pragma once

class CHelpDlg : public CDialogEx
{
    DECLARE_DYNAMIC(CHelpDlg)

public:
    CHelpDlg(CWnd* pParent = nullptr);

#ifdef AFX_DESIGN_TIME
    enum { IDD = IDD_HELP_DIALOG };
#endif

protected:
    virtual void DoDataExchange(CDataExchange* pDX);
    virtual BOOL OnInitDialog();

    DECLARE_MESSAGE_MAP()

private:
    CFont m_fontTitle;
};
