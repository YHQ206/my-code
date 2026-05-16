#pragma once

class CRankDlg : public CDialogEx
{
    DECLARE_DYNAMIC(CRankDlg)

public:
    CRankDlg(CWnd* pParent = nullptr);

#ifdef AFX_DESIGN_TIME
    enum { IDD = IDD_RANK_DIALOG };
#endif

protected:
    virtual void DoDataExchange(CDataExchange* pDX);
    virtual BOOL OnInitDialog();

    DECLARE_MESSAGE_MAP()

private:
    void RefreshList();
    void OnCbnSelchangeFilter();
    void OnBnClickedClear();

    CListCtrl m_listRank;
    CComboBox m_cmbFilter;
};
