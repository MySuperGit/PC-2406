#if !defined(AFX_DLGMAINUIDIAG_H__81976B1B_89BB_412F_A08C_62C42F45762C__INCLUDED_)
#define AFX_DLGMAINUIDIAG_H__81976B1B_89BB_412F_A08C_62C42F45762C__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgMainUiDiag.h : header file
//

#define PAGE_MAX_MTR 6
/////////////////////////////////////////////////////////////////////////////
// DlgMainUiDiag dialog
#include "MyTabCtrl.h"
#include "DlgUiDiagMtrIO.h"
#include "DlgUIMtrIOPwm.h"
#include "DlgUiDiagMtrGeneral.h"

class DlgMainUiDiag : public CDialogBasEx
{
// Construction
public:
	DlgMainUiDiag(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(DlgMainUiDiag)
	enum { IDD = IDD_MAIN_UI_DIAGDLG };
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(DlgMainUiDiag)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(DlgMainUiDiag)
	afx_msg void OnSize(UINT nType, int cx, int cy);
	virtual BOOL OnInitDialog();
	afx_msg void OnSelchangeTab1(NMHDR* pNMHDR, LRESULT* pResult);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

public:
	CMyTabCtrl			MyTabCtrl;
	DlgUiDiagMtrGeneral	d_DlgUiDiagGeneral[7];
	DlgUiDiagMtrIO		d_DlgUiDiagMtrIO;
	DlgUIMtrIOPwm		d_DlgUiDiagMtrPwm;
	CDialog 			*pDlg[9];
	void 	ShowWnd(int id);
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGMAINUIDIAG_H__81976B1B_89BB_412F_A08C_62C42F45762C__INCLUDED_)
