#if !defined(AFX_DLGMAINUIPARA_H__9C030ADD_2495_4994_9FC6_CC535E275D59__INCLUDED_)
#define AFX_DLGMAINUIPARA_H__9C030ADD_2495_4994_9FC6_CC535E275D59__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgMainUIPara.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// DlgMainUIPara dialog
#include "MyTabCtrl.h"
#include "DlgUIParaPick.h"
#include "DlgUIParaDelay.h"

//#include "DlgUiParaSaiPan.h"
//#include "DlgUiParaEpXy.h"
//#include "DlgUiParaJump.h"

class DlgMainUIPara : public CDialogBasEx
{
// Construction
public:
	DlgMainUIPara(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(DlgMainUIPara)
	enum { IDD = IDD_MAIN_UI_PRADLG };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(DlgMainUIPara)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(DlgMainUIPara)
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnSelchangeTab1(NMHDR* pNMHDR, LRESULT* pResult);
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

public:
	CMyTabCtrl MyTabCtrl;
	DlgUIParaPick	d_DlgUIParaPick;
	DlgUIParaDelay  d_DlgUIParaDelay;
//	DlgUiParaSaiPan	d_DlgUiParaSaiPan;
//	DlgUiParaEpXy	d_DlgUiParaEpXy;
//	DlgUiParaJmp	d_DlgUiParaJmp;
//	DlgUiParaOther   d_DlgUiParaOther;

	CDialog 	*pDlg[10];
	void 	ShowWnd(int id);
	void	LanChange();
public:
	int m_nMaxTab;
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGMAINUIPARA_H__9C030ADD_2495_4994_9FC6_CC535E275D59__INCLUDED_)
