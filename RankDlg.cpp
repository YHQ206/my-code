#include "pch.h"
#include "framework.h"
#include "LLK.h"
#include "RankDlg.h"
#include "ScoreManager.h"
#include "afxdialogex.h"

IMPLEMENT_DYNAMIC(CRankDlg, CDialogEx)

CRankDlg::CRankDlg(CWnd* pParent)
    : CDialogEx(IDD_RANK_DIALOG, pParent)
{
}

void CRankDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialogEx::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_LIST_RANK, m_listRank);
    DDX_Control(pDX, IDC_COMBO_FILTER, m_cmbFilter);
}

BEGIN_MESSAGE_MAP(CRankDlg, CDialogEx)
    ON_CBN_SELCHANGE(IDC_COMBO_FILTER, &CRankDlg::OnCbnSelchangeFilter)
    ON_BN_CLICKED(IDC_BTN_CLEAR, &CRankDlg::OnBnClickedClear)
END_MESSAGE_MAP()

BOOL CRankDlg::OnInitDialog()
{
    CDialogEx::OnInitDialog();

    m_listRank.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);
    m_listRank.InsertColumn(0, L"排名", LVCFMT_CENTER, 50);
    m_listRank.InsertColumn(1, L"模式", LVCFMT_CENTER, 100);
    m_listRank.InsertColumn(2, L"用时(秒)", LVCFMT_CENTER, 80);
    m_listRank.InsertColumn(3, L"日期", LVCFMT_CENTER, 100);

    m_cmbFilter.AddString(L"全部");
    m_cmbFilter.AddString(L"基本模式");
    m_cmbFilter.AddString(L"休闲模式");
    m_cmbFilter.AddString(L"关卡模式");
    m_cmbFilter.SetCurSel(0);

    RefreshList();

    return TRUE;
}

void CRankDlg::RefreshList()
{
    m_listRank.DeleteAllItems();

    CString filter;
    int sel = m_cmbFilter.GetCurSel();
    if (sel > 0)
        m_cmbFilter.GetLBText(sel, filter);

    std::vector<ScoreRecord> scores = ScoreManager::LoadScores();
    int rank = 1;
    for (int i = 0; i < (int)scores.size(); ++i)
    {
        if (!filter.IsEmpty() && scores[i].name != filter)
            continue;

        CString strRank;
        strRank.Format(L"%d", rank);
        int idx = m_listRank.InsertItem(rank - 1, strRank);
        m_listRank.SetItemText(idx, 1, scores[i].name);
        CString time;
        time.Format(L"%d", scores[i].elapsedSec);
        m_listRank.SetItemText(idx, 2, time);
        m_listRank.SetItemText(idx, 3, scores[i].date);
        ++rank;
    }

    if (m_listRank.GetItemCount() == 0)
    {
        m_listRank.InsertItem(0, L"--");
        m_listRank.SetItemText(0, 1, L"暂无记录");
        m_listRank.SetItemText(0, 2, L"--");
        m_listRank.SetItemText(0, 3, L"--");
    }
}

void CRankDlg::OnCbnSelchangeFilter()
{
    RefreshList();
}

void CRankDlg::OnBnClickedClear()
{
    if (AfxMessageBox(L"确定要清空所有排行榜记录吗？", MB_YESNO | MB_ICONQUESTION) == IDYES)
    {
        ScoreManager::ClearScores();
        RefreshList();
    }
}
