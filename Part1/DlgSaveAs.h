#if !defined(AFX_DLGSAVEAS_H__FD8CA1A1_6C49_4B1C_8917_A0A9D2FF6BB7__INCLUDED_)
#define AFX_DLGSAVEAS_H__FD8CA1A1_6C49_4B1C_8917_A0A9D2FF6BB7__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgSaveAs.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// DlgSaveAs dialog

class DlgSaveAs : public CDialogBasExt
{
// Construction
public:
	DlgSaveAs(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(DlgSaveAs)
	enum { IDD = IDD_DLG_SAVE_AS };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(DlgSaveAs)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(DlgSaveAs)
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
private:
	CMyColorSmartEdit mEditName;
	CMyColorSmartEdit mEditDesc;

	CButtonEx  mBtnOK;
	CButtonEx mBtnCancel;
public:
	char stname[MAX_PATH];
	char stDesc1[MAX_PATH];
	afx_msg void OnBnClickedCancel();
	afx_msg void OnBnClickedOk();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGSAVEAS_H__FD8CA1A1_6C49_4B1C_8917_A0A9D2FF6BB7__INCLUDED_)
