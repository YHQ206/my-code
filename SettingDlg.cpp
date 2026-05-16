#include "pch.h"
#include "framework.h"
#include "LLK.h"
#include "SettingDlg.h"
#include "afxdialogex.h"
#include "ParamSetting.h"
#include "Global.h"

IMPLEMENT_DYNAMIC(CSettingDlg, CDialogEx)

BEGIN_MESSAGE_MAP(CSettingDlg, CDialogEx)
    ON_WM_PAINT()
    ON_BN_CLICKED(IDC_RADIO_OPEN, &CSettingDlg::OnBnClickedRadioOpen)
    ON_BN_CLICKED(IDC_RADIO_CLOSE, &CSettingDlg::OnBnClickedRadioClose)
    ON_BN_CLICKED(IDOK, &CSettingDlg::OnBnClickedOk)
END_MESSAGE_MAP()

CSettingDlg::CSettingDlg(CWnd* pParent /*=nullptr*/)
    : CDialogEx(IDD_SETTING_DIALOG, pParent)
    , m_nMusicState(1)
{
}

void CSettingDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialogEx::DoDataExchange(pDX);
}

BOOL CSettingDlg::OnInitDialog()
{
    CDialogEx::OnInitDialog();

    InitBackground();

    SetDlgItemInt(IDC_EDIT_ROW, ParamSetting::GameRows);
    SetDlgItemInt(IDC_EDIT_COL, ParamSetting::GameCols);
    SetDlgItemInt(IDC_EDIT_PIC, ParamSetting::PicNum);

    CComboBox* pThemeBox = (CComboBox*)GetDlgItem(IDC_COMBO_THEME);
    if (pThemeBox != nullptr)
    {
        pThemeBox->ResetContent();
        pThemeBox->AddString(L"默认主题");
        pThemeBox->AddString(L"主题2");
        pThemeBox->SetCurSel(ParamSetting::ThemeIndex);
    }

    m_nMusicState = ParamSetting::BgmOpen ? 1 : 0;
    CheckRadioButton(IDC_RADIO_OPEN, IDC_RADIO_CLOSE,
        m_nMusicState ? IDC_RADIO_OPEN : IDC_RADIO_CLOSE);

    return TRUE;
}

void CSettingDlg::InitBackground()
{
    CBitmap bmpBG;
    bmpBG.LoadBitmapW(IDB_SETTING_BG);

    CClientDC dc(this);
    m_dcMem.CreateCompatibleDC(&dc);
    m_dcMem.SelectObject(&bmpBG);
    m_bmpBG.Attach((HBITMAP)bmpBG.Detach());
}

void CSettingDlg::OnPaint()
{
    CPaintDC dc(this);
    CRect rect;
    GetClientRect(&rect);
    dc.BitBlt(0, 0, rect.Width(), rect.Height(), &m_dcMem, 0, 0, SRCCOPY);
    CDialogEx::OnPaint();
}

void CSettingDlg::OnBnClickedRadioOpen()
{
    m_nMusicState = 1;
}

void CSettingDlg::OnBnClickedRadioClose()
{
    m_nMusicState = 0;
}

void CSettingDlg::ApplySetting(int row, int col, int picNum, int themeIndex)
{
    ParamSetting::GameRows = row;
    ParamSetting::GameCols = col;
    ParamSetting::PicNum = picNum;
    ParamSetting::BgmOpen = (m_nMusicState == 1);
    ParamSetting::ApplyTheme(themeIndex);
}

void CSettingDlg::OnBnClickedOk()
{
    BOOL okRow = FALSE;
    BOOL okCol = FALSE;
    BOOL okPic = FALSE;

    UINT row = GetDlgItemInt(IDC_EDIT_ROW, &okRow, FALSE);
    UINT col = GetDlgItemInt(IDC_EDIT_COL, &okCol, FALSE);
    UINT picNum = GetDlgItemInt(IDC_EDIT_PIC, &okPic, FALSE);

    if (!okRow || !okCol || !okPic)
    {
        AfxMessageBox(L"行数、列数、图片个数都必须输入数字。\n请重新检查。");
        return;
    }

    if (row <= 0 || col <= 0 || picNum <= 0)
    {
        AfxMessageBox(L"行数、列数、图片个数都必须大于0。\n请重新输入。");
        return;
    }

    if ((row * col) % 2 != 0)
    {
        AfxMessageBox(L"地图总格子数必须是偶数，否则图片无法两两配对。\n建议修改行数或列数。");
        return;
    }

    UINT maxPicNum = min(row * col / 2, (UINT)MAX_PIC_TYPE_COUNT);
    if (picNum > maxPicNum)
    {
        CString str;
        str.Format(L"当前设置下，图片个数最大只能是 %u。\n请重新输入。", maxPicNum);
        AfxMessageBox(str);
        return;
    }

    int themeIndex = 0;
    CComboBox* pThemeBox = (CComboBox*)GetDlgItem(IDC_COMBO_THEME);
    if (pThemeBox != nullptr)
    {
        themeIndex = pThemeBox->GetCurSel();
        if (themeIndex < 0)
            themeIndex = 0;
    }

    ApplySetting((int)row, (int)col, (int)picNum, themeIndex);
    CDialogEx::OnOK();
}
