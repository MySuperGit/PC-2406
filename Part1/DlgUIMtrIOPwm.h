#if !defined(AFX_DLGUIMTRIOPWM_H__2EFA5484_03D9_4905_94FA_0246272CE399__INCLUDED_)
#define AFX_DLGUIMTRIOPWM_H__2EFA5484_03D9_4905_94FA_0246272CE399__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgUIMtrIOPwm.h : header file
//
#include "DlgUIMtrIOPwm.h"
/////////////////////////////////////////////////////////////////////////////
// DlgUIMtrIOPwm dialog

class DlgUIMtrIOPwm : public CDialogBasEx
{
// Construction
public:
	DlgUIMtrIOPwm(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(DlgUIMtrIOPwm)
	enum { IDD = IDD_UIDLG_MTR_PWM };

	CMyColorSmartEdit m_EditSj;		// 刷胶检测光源
	CMyColorSmartEdit m_EditBd;		// A固晶台光源
	CMyColorSmartEdit m_EditWf;		// A晶圆台光源
	CMyColorSmartEdit m_EditWf2;	// A晶圆台测灯
	CMyColorSmartEdit m_EditBd_B;	// B固晶台光源
	CMyColorSmartEdit m_EditWf_B;	// B晶圆台光源
	CMyColorSmartEdit m_EditWf2_B;	// B晶圆台测灯
	CMyColorSmartEdit m_EditEp;
	CMyColorSmartEdit m_EditPkRc;
	CMyColorSmartEdit m_EditRc;
	CMyColorSmartEdit m_EditEp1;
	CMyColorSmartEdit m_EditEp2;

	CAutoRepeatButton m_BtnSjInc;
	CAutoRepeatButton m_BtnSjDec;
	CAutoRepeatButton m_BtnBdInc;
	CAutoRepeatButton m_BtnBdDec;
	CAutoRepeatButton m_BtnWfInc;
	CAutoRepeatButton m_BtnWfDec;
	CAutoRepeatButton m_BtnWfInc2;
	CAutoRepeatButton m_BtnWfDec2;
	CAutoRepeatButton m_BtnBdInc_B;
	CAutoRepeatButton m_BtnBdDec_B;
	CAutoRepeatButton m_BtnWfInc_B;
	CAutoRepeatButton m_BtnWfDec_B;
	CAutoRepeatButton m_BtnWfInc2_B;
	CAutoRepeatButton m_BtnWfDec2_B;
	CAutoRepeatButton m_BtnEpInc;
	CAutoRepeatButton m_BtnEpDec;
	CAutoRepeatButton m_BtnPkRcInc;
	CAutoRepeatButton m_BtnPkRcDec;
	CAutoRepeatButton m_BtnRcInc;
	CAutoRepeatButton m_BtnRcDec;
	CAutoRepeatButton m_BtnEp1Inc;
	CAutoRepeatButton m_BtnEp1Dec;
	CAutoRepeatButton m_BtnEp2Inc;
	CAutoRepeatButton m_BtnEp2Dec;
	//}}AFX_DATA

	CButton m_BtnInSns[16 * 3];

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(DlgUIMtrIOPwm)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(DlgUIMtrIOPwm)
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);

	afx_msg void OnTimer(UINT nIDEvent);
	//}}AFX_MSG
	LRESULT OnEndEdit(WPARAM wp,LPARAM lp);
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBtnSjInc();
	afx_msg void OnBtnSjDec();
	afx_msg void OnBnClickedBtnBdInc();
	afx_msg void OnBnClickedBtnBdDec();
	afx_msg void OnBnClickedBtnWfInc();
	afx_msg void OnBnClickedBtnWfDec();
	afx_msg void OnBnClickedBtnWfInc2();
	afx_msg void OnBnClickedBtnWfDec2();
	afx_msg void OnBnClickedBtnEpInc();
	afx_msg void OnBnClickedBtnEpDec();
	afx_msg void OnBnClickedBtnPkRcInc();
	afx_msg void OnBnClickedBtnPkRcDec();
	afx_msg void OnBnClickedBtnRcInc();
	afx_msg void OnBnClickedBtnRcDec();
public:
	void UpdatePwmValue();

public:
	void Update_UI();
	afx_msg void OnBnClickedBtnEp1Inc();
	afx_msg void OnBnClickedBtnEp1Dec();
	afx_msg void OnBnClickedBtnEp2Inc();
	afx_msg void OnBnClickedBtnEp2Dec();
	afx_msg void OnBnClickedBtnBdBInc();
	afx_msg void OnBnClickedBtnBdBDec();
	afx_msg void OnBnClickedBtnWfBInc();
	afx_msg void OnBnClickedBtnWfBDec();
	afx_msg void OnBnClickedBtnWf2BInc();
	afx_msg void OnBnClickedBtnWf2BDec();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGUIMTRIOPWM_H__2EFA5484_03D9_4905_94FA_0246272CE399__INCLUDED_)
