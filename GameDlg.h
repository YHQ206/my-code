#pragma once
#include "GameControl.h"

class CGameDlg : public CDialogEx
{
    DECLARE_DYNAMIC(CGameDlg)

public:
    CGameDlg(CWnd* pParent = nullptr);

#ifdef AFX_DESIGN_TIME
    enum { IDD = IDD_GAME_DIALOG };
#endif

    void SetMode(int mode);
    void SetTotalTime(int totalTime);

protected:
    virtual void DoDataExchange(CDataExchange* pDX);
    virtual BOOL OnInitDialog();
    afx_msg void OnPaint();
    afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
    afx_msg void OnTimer(UINT_PTR nIDEvent);
    afx_msg void OnClose();

    DECLARE_MESSAGE_MAP()

private:
    CDC m_dcMem;
    CDC m_dcBG;
    CBitmap m_bmpMem;
    int m_mode;

    CDC m_dcEle;
    CDC m_dcMask;
    CBitmap m_bmpBG;
    CBitmap m_bmpEle;
    CBitmap m_bmpMask;

    CGameControl m_gameControl;

    CRect m_rtGameRect;
    bool m_bPlaying;
    bool m_bPause;
    bool m_bFirstPoint;

    Vertex m_selFirst;
    Vertex m_selSecond;
    //修提示bug
    bool m_bHasPrompt;
    Vertex m_promptFirst;
    Vertex m_promptSecond;
    stack<Vertex> m_promptPath;

    CProgressCtrl m_gameProgress;
    int m_nGameTime;
    int m_nTotalTime;
    DWORD m_dwStartTime;

   
private:
    CString GetBGPathByMode() const;
    void InitBackground();
    void InitMode(int mode);
    void RecalcGameRect();

    BOOL InitElement();
    void UpdateMap();
    void SetButton(BOOL bStart, BOOL bStop, BOOL bPrompt, BOOL bReset);

    void DrawTipFrame(Vertex v);
    void DrawTipLine(stack<Vertex> path);
    void DrawTipFrameToDC(CDC* pDC, Vertex v);
    void DrawTipLineToDC(CDC* pDC, stack<Vertex> path);
    CPoint GetPointByVertex(Vertex v) const;
    bool PointToVertex(CPoint pt, Vertex& v) const;
    void InitTimeBar();

    void PlayClickSound();
    void PlayClearSound();

public:
    afx_msg void OnBnClickedBtnStart();
    afx_msg void OnBnClickedBtnStop();
    afx_msg void OnBnClickedBtnPrompt();
    afx_msg void OnBnClickedBtnReset();

    afx_msg void OnBnClickedBtnBasic();
    afx_msg void OnBnClickedBtnRelax();
    afx_msg void OnBnClickedBtnLevel();
    afx_msg void OnBnClickedBtnRank();
    afx_msg void OnBnClickedBtnSet();
    afx_msg void OnBnClickedBtnExit();
    void TurnonBGMusic(CString path);
    void TurnoffBGMusic();
};