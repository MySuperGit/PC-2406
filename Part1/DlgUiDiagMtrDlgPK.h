#if !defined(AFX_DLGUIDIAGMTRDLGPK_H__64C44BE9_B814_442C_A7FB_DB64447FA5E9__INCLUDED_)
#define AFX_DLGUIDIAGMTRDLGPK_H__64C44BE9_B814_442C_A7FB_DB64447FA5E9__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgUiDiagMtrDlgPK.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// DlgUiDiagMtrDlgPK dialog
#include "DlgMtrDiagBase.h"

class DlgUiDiagMtrDlgPK : public CDialogBaseEx
{
// Construction
public:
	DlgUiDiagMtrDlgPK(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(DlgUiDiagMtrDlgPK)
	enum { IDD = IDD_UIDLG_MTR_PK };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(DlgUiDiagMtrDlgPK)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(DlgUiDiagMtrDlgPK)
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

#endif // !defined(AFX_DLGUIDIAGMTRDLGPK_H__64C44BE9_B814_442C_A7FB_DB64447FA5E9__INCLUDED_)
