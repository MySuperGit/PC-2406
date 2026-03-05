#if !defined(AFX_DIALOGKEYBD_H__FE969064_BF8D_4015_BDD4_DC8A558CBFAF__INCLUDED_)
#define AFX_DIALOGKEYBD_H__FE969064_BF8D_4015_BDD4_DC8A558CBFAF__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DialogKeybd.h : header file
//

#include "resource.h"
#include "MyColorBtn.h"
/////////////////////////////////////////////////////////////////////////////
// DialogKeybd dialog

class DialogKeybd : public CDialogBasExt
{
// Construction
public:
	DialogKeybd(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(DialogKeybd)
	enum { IDD = IDD_DIALOG_KEYBD };
	CButton	m_BtnRArr;
	CButton	m_BtnLArr;
	CButton	m_BtnDel;
	CButton	m_BtnDot;
	CButton	m_BtnPlus;
	CButton	m_Btn0;
	CButton	m_Btn9;
	CButton	m_Btn8;
	CButton	m_Btn7;
	CButton	m_Btn6;
	CButton	m_Btn5;
	CButton	m_Btn4;
	CButton	m_Btn3;
	CButton	m_Btn2;
	CButton	m_Btn1;
	CButton	m_Btnok;
	CButton	m_Btnesc;
	CString m_KeybData;
	CString	m_KeybData2;
	int KeybdPosX;
	int KeybdPosY;

	BOOL m_bPass;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(DialogKeybd)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	BOOL OnInitDialog();

	// Generated message map functions
	//{{AFX_MSG(DialogKeybd)
	afx_msg void OnButtonOk();
	afx_msg void OnButtonEsc();
	afx_msg void OnButtonDot();
	afx_msg void OnButtonM1();
	afx_msg void OnButtonM2();
	afx_msg void OnButtonM3();
	afx_msg void OnButtonM4();
	afx_msg void OnButtonM5();
	afx_msg void OnButtonM6();
	afx_msg void OnButtonM7();
	afx_msg void OnButtonM8();
	afx_msg void OnButtonM9();
	afx_msg void OnButtonM0();
	afx_msg void OnButtonMplus();
	afx_msg void OnButtonMlarr();
	afx_msg void OnButtonMrarr();
	afx_msg void OnButtonMdel();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedBtnAdd1();
	afx_msg void OnBnClickedBtnAdd10();
	afx_msg void OnBnClickedBtnAdd100();
	afx_msg void OnBnClickedBtnAdd1000();
	afx_msg void OnBnClickedBtnAdd10000();
	afx_msg void OnBnClickedBtnMinus1();
	afx_msg void OnBnClickedBtnMinus10();
	afx_msg void OnBnClickedBtnMinus100();
	afx_msg void OnBnClickedBtnMinus1000();
	afx_msg void OnBnClickedBtnMinus10000();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DIALOGKEYBD_H__FE969064_BF8D_4015_BDD4_DC8A558CBFAF__INCLUDED_)
