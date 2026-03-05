#if !defined(AFX_DLGUIPARAPICK_H__2D577C6A_37BD_4FB0_A8FC_E3EAEE007CDC__INCLUDED_)
#define AFX_DLGUIPARAPICK_H__2D577C6A_37BD_4FB0_A8FC_E3EAEE007CDC__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgUIParaPick.h : header file
//


/////////////////////////////////////////////////////////////////////////////
// DlgUIParaPick dialog

class DlgUIParaPick : public CDialogBasEx
{
// Construction
public:
	DlgUIParaPick(CWnd* pParent = NULL);   // standard constructor

	CMyColorSmartEdit	m_Edit[MACH_DELAY_END-MACH_DELAY_START-1];
// Dialog Data
	//{{AFX_DATA(DlgUIParaPick)
	enum { IDD = IDD_UIDLG_PRA_PICK };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(DlgUIParaPick)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(DlgUIParaPick)
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

public:
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGUIPARAPICK_H__2D577C6A_37BD_4FB0_A8FC_E3EAEE007CDC__INCLUDED_)
