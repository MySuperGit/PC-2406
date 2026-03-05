#pragma once


// DlgUiJogMvTo 对话框
#include "DialogBaseEx.h"
#include "ButtonEx.h"
#include "JogButton.h"

#include "MyColorSmartEdit.h"


class DlgUiJogMvTo : public CDialogBasEx
{
	// Construction
public:
	DlgUiJogMvTo(CWnd* pParent = NULL);   // standard constructor
	// Dialog Data
	//{{AFX_DATA(DlgUiJogMvTo)
	enum { IDD = IDD_UIDLG_MTR_JOG_MVTO };
	CJogButton	m_BtnMoveInc, m_BtnMoveDec;
	CButtonEx	m_BtnMoveTo
		, m_BtnMovetoStop
		, m_BtnMovePosF
		, m_BtnMovePosN
		, m_BtnHome;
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
	void SetPosMove(double dPos) { m_dPos = dPos;}
	int Start();
	int Stop();
public:
	CMyColorSmartEdit m_Edt_POS_JOG_DST;
	CMyColorSmartEdit m_EdtMovePos;
public:
	int m_Mode; //0mm单位，1脉冲单位,2度
	int m_HomeMode; //0：home，1：HomeZero
	CBaseMotor *m_pMtr;
	BOOL bTime;
	double m_dPos;
	afx_msg void OnBnClickedBtnMovetoHome();
};