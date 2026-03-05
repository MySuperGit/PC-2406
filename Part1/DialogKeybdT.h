#if !defined(AFX_DIALOGKEYBDT_H__15DD515C_80EE_4432_8933_8168C9172912__INCLUDED_)
#define AFX_DIALOGKEYBDT_H__15DD515C_80EE_4432_8933_8168C9172912__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DialogKeybdT.h : header file
//

#include "resource.h"
#include "MyColorBtn.h"
/////////////////////////////////////////////////////////////////////////////
// DialogKeybdT dialog

class DialogKeybdT : public CDialogBasExt
{
// Construction
public:
	DialogKeybdT(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(DialogKeybdT)
	enum { IDD = IDD_DIALOG_KEYBD1 };
		// NOTE: the ClassWizard will add data members here

	CButtonEx	m_Btnok;
	CButtonEx	m_Btnesc;
	CString		m_KeybData;
	CString		m_KeybData2;
	int			KeybdPosX;
	int			KeybdPosY;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(DialogKeybdT)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	BOOL OnInitDialog();
	// Generated message map functions
	//{{AFX_MSG(DialogKeybdT)
	afx_msg void OnButtonOk();
	afx_msg void OnButtonEsc();
	afx_msg void OnButtonLarr();
	afx_msg void OnButtonRarr();
	afx_msg void OnButtonNdel();
	afx_msg void OnButtonN0();
	afx_msg void OnButtonN1();
	afx_msg void OnButtonN2();
	afx_msg void OnButtonN3();
	afx_msg void OnButtonN4();
	afx_msg void OnButtonN5();
	afx_msg void OnButtonN6();
	afx_msg void OnButtonN7();
	afx_msg void OnButtonN8();
	afx_msg void OnButtonN9();
	afx_msg void OnButtonNa();
	afx_msg void OnButtonNb();
	afx_msg void OnButtonNc();
	afx_msg void OnButtonNd();
	afx_msg void OnButtonNe();
	afx_msg void OnButtonNf();
	afx_msg void OnButtonNg();
	afx_msg void OnButtonNh();
	afx_msg void OnButtonNi();
	afx_msg void OnButtonNj();
	afx_msg void OnButtonNk();
	afx_msg void OnButtonNl();
	afx_msg void OnButtonNm();
	afx_msg void OnButtonNn();
	afx_msg void OnButtonNo();
	afx_msg void OnButtonNp();
	afx_msg void OnButtonNq();
	afx_msg void OnButtonNr();
	afx_msg void OnButtonNs();
	afx_msg void OnButtonNt();
	afx_msg void OnButtonNu();
	afx_msg void OnButtonNv();
	afx_msg void OnButtonNw();
	afx_msg void OnButtonNx();
	afx_msg void OnButtonNy();
	afx_msg void OnButtonNz();
	afx_msg void OnButtonNdot();
	afx_msg void OnButtonNpn();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
		
public:
	CButtonEx	mBtnLarr,
	mBtnRarr,
	mBtnNdel,
	mBtnN0,
	mBtnN1,
	mBtnN2,
	mBtnN3,
	mBtnN4,
	mBtnN5,
	mBtnN6,
	mBtnN7,
	mBtnN8,
	mBtnN9,
	mBtnNa,
	mBtnNb,
	mBtnNc,
	mBtnNd,
	mBtnNe,
	mBtnNf,
	mBtnNg,
	mBtnNh,
	mBtnNi,
	mBtnNj,
	mBtnNk,
	mBtnNl,
	mBtnNm,
	mBtnNn,
	mBtnNo,
	mBtnNp,
	mBtnNq,
	mBtnNr,
	mBtnNs,
	mBtnNt,
	mBtnNu,
	mBtnNv,
	mBtnNw,
	mBtnNx,
	mBtnNy,
	mBtnNz,
	mBtnNdot,
	mBtnNpn;
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DIALOGKEYBDT_H__15DD515C_80EE_4432_8933_8168C9172912__INCLUDED_)
