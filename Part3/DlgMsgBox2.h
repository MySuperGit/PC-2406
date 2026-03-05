#if !defined(AFX_DLGMSGBOX2_H__0DF8E58B_E332_492E_85BD_D667F163B9E4__INCLUDED_)
#define AFX_DLGMSGBOX2_H__0DF8E58B_E332_492E_85BD_D667F163B9E4__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgMsgBox2.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDlgMsgBox2 dialog

class CDlgMsgBox2 : public CDialogBasEx
{
// Construction
public:
	CDlgMsgBox2(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDlgMsgBox2)
	enum { IDD = IDD_DLG_MSGBOX2 };
	CButtonEx	m_BtnYes;
	CButtonEx	m_BtnNO;
	CButtonEx	m_BtnCancel;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDlgMsgBox2)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CDlgMsgBox2)
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg void OnYes();
	afx_msg void OnNo();
	virtual void OnCancel();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
private:
	CString strTxt;
	MsgMode m_mode;
public:
	void SetMode( CString str,MsgMode mode );

	afx_msg void OnBnClickedCancel();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGMSGBOX2_H__0DF8E58B_E332_492E_85BD_D667F163B9E4__INCLUDED_)
