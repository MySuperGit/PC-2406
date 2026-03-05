#if !defined(AFX_DLGUIPROGWF_H__D4A9C45F_FCEB_412A_9C94_ED888D9D3C5C__INCLUDED_)
#define AFX_DLGUIPROGWF_H__D4A9C45F_FCEB_412A_9C94_ED888D9D3C5C__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgUiProgWf.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// DlgUiProgWf dialog

class DlgUiProgWf : public CDialog
{
// Construction
public:
	DlgUiProgWf(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(DlgUiProgWf)
	enum { IDD = IDD_UIDLG_PRG_WF1 };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(DlgUiProgWf)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(DlgUiProgWf)
		// NOTE: the ClassWizard will add member functions here
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGUIPROGWF_H__D4A9C45F_FCEB_412A_9C94_ED888D9D3C5C__INCLUDED_)
