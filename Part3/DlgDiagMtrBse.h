#pragma once

#include "cputimer.h"
// DlgDiagMtrBse 对话框

class DlgDiagMtrBse : public CDialogBasEx
{
	DECLARE_DYNAMIC(DlgDiagMtrBse)

	CMyColorSmartEdit m_EditStartPos;
	CMyColorSmartEdit m_EditEndPos;
	CMyColorSmartEdit m_EditMtrPos;
	CMyColorSmartEdit m_EditEncPos;
	CMyColorSmartEdit m_EditTime;
	CMyColorSmartEdit m_EditStartVel;
	CMyColorSmartEdit m_EditAcc;
	CMyColorSmartEdit m_EditMaxVel;
	CMyColorSmartEdit m_EditDec;
	CMyColorSmartEdit m_EditSTime;
	CMyColorSmartEdit m_EditConstVel;
	CMyColorSmartEdit m_EditConstVel_H;

	int m_iEditStartPos;
	int m_iEditEndPos;
	double m_dEditStartVel;
	double m_dEditMaxVel;
	double m_dEditAcc;
	double m_dEditDec;
	double m_dEditConstVel;
	double m_dEditConstVel_H;

	CButtonEx m_BtnStart;
	CButtonEx m_BtnEnd;
	CButtonEx m_BtnHome;

	CJogButton m_BtnJoyN;
	CJogButton m_BtnJoyP;
	CJogButton m_BtnJoyN_H;
	CJogButton m_BtnJoyP_H;

public:
	DlgDiagMtrBse(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~DlgDiagMtrBse();

// 对话框数据
	enum { IDD = IDD_DLG_DIAG_MTR_BASE };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持
	LRESULT OnEndEdit(WPARAM wp, LPARAM lp);
	DECLARE_MESSAGE_MAP()

private:
	int m_HomeMode;
	BOOL m_bUserMM; //MM单位
	CBaseMotor* m_pMotor;

	CCpuTimer m_tm;
public:
	void SetMtr(CBaseMotor* pMotor);
	void EnableAllBtn(BOOL bEnable);
public:
	void SetPara(CBaseMotor* pMotor, BOOL bUseMM, int mode = 0);
	virtual BOOL OnInitDialog();
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnBnClickedBtnToStart();
	afx_msg void OnBnClickedBtnToEnd();
	afx_msg void OnBnClickedChkLoopMove();
	afx_msg void OnBnClickedBtnHome();
	afx_msg void OnBnClickedBtnJoymvNLow();
};
