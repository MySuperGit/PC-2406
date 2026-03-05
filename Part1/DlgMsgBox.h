#if !defined(AFX_DLGMSGBOX_H__51B8EAF4_7F65_41D6_8706_1435E4E585DA__INCLUDED_)
#define AFX_DLGMSGBOX_H__51B8EAF4_7F65_41D6_8706_1435E4E585DA__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgMsgBox.h : header file
//
#include "IC_Bond.h"
#include "ButtonSt\BtnST.h"
/////////////////////////////////////////////////////////////////////////////
// DlgMsgBox dialog

class DlgMsgBox : public CDialogBasEx
{
// Construction
public:
	DlgMsgBox(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(DlgMsgBox)
	enum { IDD = IDD_DLG_MSGBOX };
	CButtonST	m_BtnOK;
	CButtonST	m_BtnCancel;
	//CButton	m_BtnOK;
	//CButton	m_BtnCancel;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(DlgMsgBox)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(DlgMsgBox)
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	virtual void OnCancel();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

private:
	CString strTxt;
	MsgMode m_mode;
	CString strNote;
public:
	void SetMode(CString str,MsgMode mode);

	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnStnClickedStaticTxt();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGMSGBOX_H__51B8EAF4_7F65_41D6_8706_1435E4E585DA__INCLUDED_)
