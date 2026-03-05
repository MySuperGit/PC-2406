#if !defined(AFX_DLGMAINUIPRG_H__69B333C8_1EEC_4C4F_804E_D2E0584E469E__INCLUDED_)
#define AFX_DLGMAINUIPRG_H__69B333C8_1EEC_4C4F_804E_D2E0584E469E__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgMainUiPrg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// DlgMainUiPrg dialog

#define ID_WM_MY_PRG_CHANG	999911
#define ID_WM_MY_PRG_SAVE	999912


#include "DlgUiPrgEdt1.h"
#include "MyTabCtrl.h"
#include "DlgUiPrgWf1.h"
#include "DlgUiPrgWfR.h"
#include "PrgEpcDlg.h"

class DlgMainUiPrg : public CDialogBasEx
{
// Construction
public:
	DlgMainUiPrg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(DlgMainUiPrg)
	enum { IDD = IDD_MAIN_UI_PRGDLG };
	CButtonEx	mBtnPrgSaveAs;
	CButtonEx	mBtnPrgEmpty;
	CButtonEx	mBtnPrgLoad;
	CButtonEx	mBtnPrgSave;
	CButtonEx	mBtnPrgNew;
	CButtonEx	mBtnPrgLoad1;
	CMyColorSmartEdit m_EditPrgDesc;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(DlgMainUiPrg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(DlgMainUiPrg)
	afx_msg void OnBtnPrgLoad();
	afx_msg void OnBtnPrgNew();
	afx_msg void OnBtnPrgSave();
	afx_msg void OnBtnPrgSaveas();
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	afx_msg void OnBtnPrgEmpty();
	afx_msg void OnSelchangeTab1Ctrl(NMHDR* pNMHDR, LRESULT* pResult);
	virtual BOOL OnInitDialog();
	afx_msg void OnCheckPrgEdt1();
	afx_msg void OnBtnPrgLoad1();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

public:
	LRESULT Msg_PrgChng(WPARAM w,LPARAM l);
	LRESULT Msg_PrgSave(WPARAM w,LPARAM l);

public:
	int UpdatePrgTotal();
	int  UpdatePrgInfo(int prg);

	void ShowWnd(int id);
	void HideWnd();
public:
	DlgUiPrgEdt1 d_DlgUiPrgEdtEpA1;
	DlgUiPrgEdt1 d_DlgUiPrgEdtEpB2;
	DlgUiPrgEdt1 d_DlgUiPrgEdtBd;
	DlgUiPrgEdt1 d_DlgUiPrgEdtBd_B;
	DlgUiPrgEdt1 d_DlgUiPrgEdtEpB;	// µ„Ω∫
	DlgUiPrgEdt1 d_DlgUiPrgEdtPkRc;
	DlgUiPrgEdt1 d_DlgUiPrgEdtRc;
	DlgUiPrgWf1  d_DlgUiPrgRWf;
	DlgUiPrgWf1  d_DlgUiPrgRWf_B;
	DlgUiPrgWfR  d_DlgUiPrgWfR_A;
	DlgUiPrgWfR  d_DlgUiPrgWfR_B;
	CPrgEpcDlg d_prgEpcDlg;// ≈≈Ω∫


	CDialog 	*pDlg[10];
	CMyTabCtrl MyTabCtrl;
	int m_nMaxTab;



public:
	void Update_UI();
	void LanChange();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGMAINUIPRG_H__69B333C8_1EEC_4C4F_804E_D2E0584E469E__INCLUDED_)
