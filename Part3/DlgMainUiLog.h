#if !defined(AFX_DLGMAINUILOG_H__2EF832AF_2812_4DC4_A7AD_0199C72746E8__INCLUDED_)
#define AFX_DLGMAINUILOG_H__2EF832AF_2812_4DC4_A7AD_0199C72746E8__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgMainUiLog.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// DlgMainUiLog dialog


class DlgMainUiLog : public CDialogBaseEx
{
// Construction
public:
	DlgMainUiLog(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(DlgMainUiLog)
	enum { IDD = IDD_MAIN_UI_LOGDLG };
	CListBox	m_listboxLog;
	CButtonEx   m_BtnSave;

	CButtonEx m_BtnClearBdTT;
	CButtonEx m_BtnClearBdCycle;
	CButtonEx m_BtnClearCutTT;
	CButtonEx m_BtnClearSmOutTT;

	CButtonEx m_BtnSjATimesClear;
	CButtonEx m_BtnSjBTimesClear;
	CButtonEx m_BtnMissDieTimesClear;

	CButtonEx m_BtnClearNZ;
	CButtonEx m_BtnClearEJP;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(DlgMainUiLog)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(DlgMainUiLog)
	virtual BOOL OnInitDialog();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnStcLogClr();
	//}}AFX_MSG
	LRESULT OnLogToList(WPARAM wparam,LPARAM lParam);
	DECLARE_MESSAGE_MAP()


public:
	CString m_sMsg1;
	CString m_sMsg2;
	void LogText(CString st);
	void LogText2(CString st);

	int prepLog1Length;
	int prepLog2Length;

	CString stOld;
	CString stccur;
	int id,id2;


	CStringArray m_StrArray;
	afx_msg void OnBnClickedBtnSave();

	
	CStatic m_StaticPC;
private:  
	CFont m_Font;
public:
	afx_msg void OnBnClickedBtnClear();
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnBnClickedBtnClearBdtt();
	afx_msg void OnBnClickedBtnClearBdtclcle();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnStnClickedStaticpc();
	afx_msg void OnBnClickedBtnSjATimesClear();
	afx_msg void OnBnClickedBtnSjBTimesClear();
	afx_msg void OnBnClickedBtnMissDieTimesClear();
	afx_msg void OnBnClickedBtnClearNz();
	afx_msg void OnBnClickedBtnClearEjp();
	afx_msg void OnBnClickedBtnClearCuttt();
	afx_msg void OnBnClickedBtnClearSmoutTt();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGMAINUILOG_H__2EF832AF_2812_4DC4_A7AD_0199C72746E8__INCLUDED_)
