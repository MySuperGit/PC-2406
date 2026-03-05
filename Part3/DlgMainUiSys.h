#if !defined(AFX_DLGMAINUISYS_H__C0B59E07_9069_4BC2_AF3C_7B4D0DBE1D0F__INCLUDED_)
#define AFX_DLGMAINUISYS_H__C0B59E07_9069_4BC2_AF3C_7B4D0DBE1D0F__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgMainUiSys.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// DlgMainUiSys dialog
#include "MyTabCtrl.h"
#include "DlgSysBdTab.h"
#include "DlgUiSysDnPk.h"
#include "DlgUiSysInspect.h"
#include "DlgSysEpRc.h"
#include "DlgUiSysRc.h"
#include "DlgSysOven.h"
#include "DlgSysTmpCfg.h"

class DlgMainUiSys : public CDialogBasEx
{
// Construction
public:
	DlgMainUiSys(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(DlgMainUiSys)
	enum { IDD = IDD_MAIN_UI_SYSDLG };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(DlgMainUiSys)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(DlgMainUiSys)
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnSelchangeTab1(NMHDR* pNMHDR, LRESULT* pResult);
	virtual BOOL OnInitDialog();
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

public:
	CMyTabCtrl		MyTabCtrl;
	DlgSysBdTab		d_DlgSysBdTab_A;// A固晶台参数设置
	//DlgSysBdTab		d_DlgSysBdTab_B;// B固晶台参数设置
	/*DlgUiSysDnPk    m_DlgUiSysDnPk;*/
	DlgSysEpRc		m_DlgSysEpRc;
	DlgUiSysInspect d_DlgUiSysInspect1;
	DlgUiSysInspect d_DlgUiSysInspect2;
	DlgUiSysInspect d_DlgUiSysInspect3;
	DlgUiSysRc		m_DlgUiSysRc;
	DlgSysOven		m_DlgSysOven;
	DlgSysTmpCfg	m_DlgSysTmpCfg;


	CDialog 	*pDlg[10];
	void 	ShowWnd(int id);
	int m_nMaxTab;
public:
	void Update_UI();
	void LanChange();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGMAINUISYS_H__C0B59E07_9069_4BC2_AF3C_7B4D0DBE1D0F__INCLUDED_)
