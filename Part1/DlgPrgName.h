#if !defined(AFX_DLGPRGNAME_H__BEBE16DF_5AE8_4235_A18B_EB6C927B623D__INCLUDED_)
#define AFX_DLGPRGNAME_H__BEBE16DF_5AE8_4235_A18B_EB6C927B623D__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgPrgName.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// DlgPrgName dialog

class DlgPrgName : public CDialogBasExt
{
// Construction
public:
	DlgPrgName(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(DlgPrgName)
	enum { IDD = IDD_DLG_PRG_NAME };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(DlgPrgName)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(DlgPrgName)
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
private:
	CMyColorSmartEdit mEditName;
	CMyColorSmartEdit mEditDesc;

	CButtonEx mBtnOK;
	CButtonEx mBtnCancel;


public:
	char stname[MAX_PATH];
	char stDesc1[MAX_PATH];
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();

};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGPRGNAME_H__BEBE16DF_5AE8_4235_A18B_EB6C927B623D__INCLUDED_)
