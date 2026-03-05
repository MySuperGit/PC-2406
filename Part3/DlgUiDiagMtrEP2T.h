#if !defined(AFX_DLGUIDIAGMTREP2T_H__7B24574D_2A3C_49E8_BE44_21DE7F67B846__INCLUDED_)
#define AFX_DLGUIDIAGMTREP2T_H__7B24574D_2A3C_49E8_BE44_21DE7F67B846__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgUiDiagMtrEP2T.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// DlgUiDiagMtrEP2T dialog
#include "DlgMtrDiagBase.h"
class DlgUiDiagMtrEP2T : public CDialogBaseEx
{
// Construction
public:
	DlgUiDiagMtrEP2T(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(DlgUiDiagMtrEP2T)
	enum { IDD = IDD_UIDLG_MTR_EP2T };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(DlgUiDiagMtrEP2T)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(DlgUiDiagMtrEP2T)
	virtual BOOL OnInitDialog();
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	afx_msg void OnPaint();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	DlgMtrDiagBase dlg[8];
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGUIDIAGMTREP2T_H__7B24574D_2A3C_49E8_BE44_21DE7F67B846__INCLUDED_)
