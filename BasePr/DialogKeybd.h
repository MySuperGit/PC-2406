#pragma once


// DialogKeybd ¶Ô»°¿ò

#include "resource.h"
#include "DialogBasExt.h"
#include "ButtonEx.h"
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
	CButtonEx	m_BtnRArr;
	CButtonEx	m_BtnLArr;
	CButtonEx	m_BtnDel;
	CButtonEx	m_BtnDot;
	CButtonEx	m_BtnPlus;
	CButtonEx	m_Btn0;
	CButtonEx	m_Btn9;
	CButtonEx	m_Btn8;
	CButtonEx	m_Btn7;
	CButtonEx	m_Btn6;
	CButtonEx	m_Btn5;
	CButtonEx	m_Btn4;
	CButtonEx	m_Btn3;
	CButtonEx	m_Btn2;
	CButtonEx	m_Btn1;
	CButtonEx	m_Btnok;
	CButtonEx	m_Btnesc;
	CString	m_KeybData;
	CString	m_KeybData2;
	int KeybdPosX;
	int KeybdPosY;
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
};
