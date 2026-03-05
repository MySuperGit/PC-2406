#pragma once


// DlgUiJogMvTo 对话框
#include "DialogBaseEx.h"
#include "ButtonEx.h"
#include "JogButton.h"
#include "MyColorSmartEdit.h"



class DlgUiJogMvTo : public CDialogBaseEx
{
	// Construction
public:
	DlgUiJogMvTo(CWnd* pParent = NULL);   // standard constructor

	// Dialog Data
	//{{AFX_DATA(DlgUiJogMvTo)
	enum { IDD = IDD_UIDLG_MTR_JOG_MVTO };
	CButtonEx	m_BtnMoveTo;
	CJogButton	m_BtnMoveInc;
	CJogButton	m_BtnMoveDec;
	CButtonEx m_BtnMovetoStop;
	CButtonEx  m_BtnMovePosF;
	CButtonEx  m_BtnMovePosN;
	CButton	m_BtnChkFastMv;
	CButtonEx  m_BtnHome;
	//}}AFX_DATA


	// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(DlgUiJogMvTo)
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

	// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(DlgUiJogMvTo)
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	afx_msg void OnBtnMoveto();
	afx_msg void OnBtnMoveInc();
	afx_msg void OnBtnMoveDec();
	afx_msg void OnBtnMovePosN();
	afx_msg void OnBtnMovePosF();
	afx_msg void OnTimer(UINT nIDEvent);
	afx_msg void OnBtnMovetoStop();
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	afx_msg void OnCheckFastMv();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	int InitMtrBase(CBaseMotor *pMtrBase=NULL,int homeMode = 0,int mode=1);
	int Start();
	int Stop();
	void UpDateLan();
public:
	CMyColorSmartEdit m_Edt_POS_JOG_DST;
	CMyColorSmartEdit m_EdtMovePos;
public:
	int m_Mode; //0mm单位，1脉冲单位,2度
	int m_HomeMode; //0：home，1：home2
	CBaseMotor *m_pMtr;
	BOOL bTime;
	afx_msg void OnBnClickedBtnMovetoHome();
};