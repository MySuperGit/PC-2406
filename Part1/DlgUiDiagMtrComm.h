#if !defined(AFX_DLGUIDIAGMTRCOMM_H__F8835179_5A97_402D_A4A1_528144BBE99C__INCLUDED_)
#define AFX_DLGUIDIAGMTRCOMM_H__F8835179_5A97_402D_A4A1_528144BBE99C__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgUiDiagMtrComm.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// DlgUiDiagMtrComm dialog

class DlgUiDiagMtrComm : public CDialog
{
// Construction
public:
	DlgUiDiagMtrComm(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(DlgUiDiagMtrComm)
	enum { IDD = IDD_DLG_COM_TEST };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(DlgUiDiagMtrComm)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(DlgUiDiagMtrComm)
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGUIDIAGMTRCOMM_H__F8835179_5A97_402D_A4A1_528144BBE99C__INCLUDED_)
