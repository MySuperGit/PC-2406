#if !defined(AFX_DLGUIDIAGMTRIO_H__D532873C_0570_4C11_AF5F_ACFB1073A880__INCLUDED_)
#define AFX_DLGUIDIAGMTRIO_H__D532873C_0570_4C11_AF5F_ACFB1073A880__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgUiDiagMtrIO.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// DlgUiDiagMtrIO dialog

#include "IoCheckButton.h"

class DlgUiDiagMtrIO : public CDialogBasEx
{
// Construction
public:
	DlgUiDiagMtrIO(CWnd* pParent = NULL);   // standard constructor


// Dialog Data
	//{{AFX_DATA(DlgUiDiagMtrIO)
	enum { IDD = IDD_UIDLG_MTR_IO };

	CIoCheckButton	m_BtnCheckOut[16*MAX_CARD];
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(DlgUiDiagMtrIO)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(DlgUiDiagMtrIO)
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	afx_msg void OnTimer(UINT nIDEvent);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGUIDIAGMTRIO_H__D532873C_0570_4C11_AF5F_ACFB1073A880__INCLUDED_)
