#if !defined(AFX_DLGUIDIAGMTRSPAN_H__8E45BE0D_4602_435D_9AEA_7C0A2500FEF8__INCLUDED_)
#define AFX_DLGUIDIAGMTRSPAN_H__8E45BE0D_4602_435D_9AEA_7C0A2500FEF8__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgUiDiagMtrSpan.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// DlgUiDiagMtrSpan dialog

#include "DlgMtrDiagBase.h"
class DlgUiDiagMtrSpan : public CDialogBaseEx
{
// Construction
public:
	DlgUiDiagMtrSpan(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(DlgUiDiagMtrSpan)
	enum { IDD = IDD_UIDLG_MTRSP };
	CButtonEx	m_BtnSwPage;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(DlgUiDiagMtrSpan)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(DlgUiDiagMtrSpan)
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	afx_msg void OnBtnSwPage();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	DlgMtrDiagBase dlg[6];

	int mPage_ID;
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGUIDIAGMTRSPAN_H__8E45BE0D_4602_435D_9AEA_7C0A2500FEF8__INCLUDED_)
