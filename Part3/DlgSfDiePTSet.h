#if !defined(AFX_DLGSFDIEPTSET_H__2EA5D828_4CFC_4028_B8F8_4318983702C9__INCLUDED_)
#define AFX_DLGSFDIEPTSET_H__2EA5D828_4CFC_4028_B8F8_4318983702C9__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgSfDiePTSet.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// DlgSfDiePTSet dialog

class DlgSfDiePTSet : public CDialog
{
// Construction
public:
	DlgSfDiePTSet(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(DlgSfDiePTSet)
	enum { IDD = IDD_UIDLG_TP_SET };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(DlgSfDiePTSet)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(DlgSfDiePTSet)
		// NOTE: the ClassWizard will add member functions here
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGSFDIEPTSET_H__2EA5D828_4CFC_4028_B8F8_4318983702C9__INCLUDED_)
