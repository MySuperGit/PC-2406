#if !defined(AFX_DLGUIDIAGMTRJMP_H__EEC7D830_EFB3_4E27_B77F_8176793C999D__INCLUDED_)
#define AFX_DLGUIDIAGMTRJMP_H__EEC7D830_EFB3_4E27_B77F_8176793C999D__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgUiDiagMtrJmp.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// DlgUiDiagMtrJmp dialog
#include "DlgMtrDiagBase.h"
class DlgUiDiagMtrJmp : public CDialogBaseEx
{
// Construction
public:
	DlgUiDiagMtrJmp(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(DlgUiDiagMtrJmp)
	enum { IDD = IDD_UIDLG_MTR_JMP };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(DlgUiDiagMtrJmp)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(DlgUiDiagMtrJmp)
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	DlgMtrDiagBase dlg[5];
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGUIDIAGMTRJMP_H__EEC7D830_EFB3_4E27_B77F_8176793C999D__INCLUDED_)
