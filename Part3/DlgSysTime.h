#if !defined(AFX_DLGSYSTIME_H__F16059B0_9350_4A55_95DF_E79E2C515CEC__INCLUDED_)
#define AFX_DLGSYSTIME_H__F16059B0_9350_4A55_95DF_E79E2C515CEC__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgSysTime.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// DlgSysTime dialog

class DlgSysTime : public CDialogBasEx
{
// Construction
public:
	DlgSysTime(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(DlgSysTime)
	enum { IDD = IDD_DLG_SYS_TIME };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(DlgSysTime)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(DlgSysTime)
	virtual BOOL OnInitDialog();
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	afx_msg void OnPaint();
	afx_msg void OnTimer(UINT nIDEvent);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

private:
		CTime tm;
		CString str; //获取系统时间 　　
		CString GetCompileDateTime();
private:


public:
	afx_msg void OnStnClickedStaticSystime();
	afx_msg void OnStnClickedStaticVersion();
	afx_msg void OnStnClickedStaticSystime2();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGSYSTIME_H__F16059B0_9350_4A55_95DF_E79E2C515CEC__INCLUDED_)
