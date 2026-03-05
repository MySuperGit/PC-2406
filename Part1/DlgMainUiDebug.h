#pragma once
//#include "afxdialogex.h"
//
//

#if !defined(AFX_DLGMAINUIDEBUG_H__81976B1B_89BB_412F_A08C_62C42F45762C__INCLUDED_)
#define AFX_DLGMAINUIDEBUG_H__81976B1B_89BB_412F_A08C_62C42F45762C__INCLUDED_

//#if _MSC_VER > 1000
//#pragma once
//#endif // _MSC_VER > 1000
//// DlgMainUiDiag.h : header file
////

// DlgMainUiDebug 对话框

class DlgMainUiDebug : public CDialogBasEx
{
	DECLARE_DYNAMIC(DlgMainUiDebug)

public:
	DlgMainUiDebug(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~DlgMainUiDebug();
	enum { IDD = IDD_MAIN_UI_DEBUG };
	int m_iSingleDebug; // 0:单步调试 1:连续调试
	void SaveCurPtPos();

//// 对话框数据
//#ifdef AFX_DESIGN_TIME
//	enum { IDD = IDD_MAIN_UI_DEBUG };
//#endif
private:
	int			m_iMaxBtn;
	vector<int> m_VecBtnID;
	CButtonEx*	m_pAllBtn;

	int			m_iMaxChkSns;
	vector<int>	m_VecChkSnsID;
	CButton*	m_pAllChkSns;

	int			m_iMaxChk;
	vector<int>	m_VecChkID;
	CButton*	m_pAllChk;
	
	CMyColorSmartEdit m_EditCurBdGrp
		, m_EditCurBdPt, m_EditCurBdFd
		, m_EditCurBdGrp_B, m_EditCurBdPt_B
		, m_EditCurBdFd_B, m_EditCurEpGrp
		, m_EditCurEpPt, m_EditCurEpFd;

	int m_Num;// 角度计算部分
	int m_iEpCenterSel;
	double m_Score[100];
	double m_Posx[100];
	double m_Posy[100];
	double m_Angle[100];
	double m_Time;
	void EnableAllBtn(BOOL bEnable); // 禁用所有按钮
	void AngleCal(int nPageID); 
	double GetCenterPos(double& posx, double& posy);
	double GetCenterPos(double& xpos, double& ypos, double& angle);

	// 角度计算部分
	CJogButton pMtrContRotateP, 
        pMtrContRotateN,
        pMtrContRotateP_B,
        pMtrContRotateN_B;


protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持
	virtual BOOL OnInitDialog();
    afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
    afx_msg void OnTimer(UINT nIDEvent);
	void LoadCurPtPos();
	void SetEditParams();

	DECLARE_MESSAGE_MAP()
public:
	void WfChangeIn(DB_PAGEID ePageId);// 晶圆上料
	void WfChangeOut(DB_PAGEID ePageId);// 晶圆下料
	void BtnDieBdStep();// A#单步固晶
	void BtnDieBdStep_B();// B#单步固晶
	void BtnDieBdAuto_B();// B#自动固晶
	void BtnSinglePart2Input();
	void DieBdSig(DB_PAGEID ePageId);
	void BtnDieBdAuto();
	void BtnSingleDnEpInspect();
	void BtnSingleBdtab2Input();
	void BtnSingleBdtabOutput();
	void BtnSingleBdtabInput();
	void BtnSingleDnPk();
	void BtnSingleDnSjInspect();
	void BtnSingleDnSj();
	void BtnSginleSjtabOut();
	void BtnEpAuto();
	void BtnSingleEp();
	void BtnEpTabInput();
	void BtnEpTabOutput();
	void BtnWfSrchTest(DB_PAGEID ePageId);
	void BtnNextWf(DB_PAGEID ePageId);// 下一片
	void BtnWfSrchStart(DB_PAGEID ePageId);
	void BtnWfSrch(DB_PAGEID ePageId);
    void ManualRefresh();
    void RefreshSns();
    void ReadSns();
    void AutoRefresh();
	void MoveToBdPt();
	void MoveToBdPt_B();
	void MoveToEpPt();

	LRESULT OnEndEdit(WPARAM wp, LPARAM lp);
	afx_msg void OnBnClickedBtnEpNextFd();
	afx_msg void OnBnClickedBtnSingleEp();
	afx_msg void OnBnClickedBtnEpAuto();
	afx_msg void OnBnClickedBtnEpPrpeGrp();
	afx_msg void OnBnClickedBtnEpNextGrp();
	afx_msg void OnBnClickedBtnEpPrepPt();
	afx_msg void OnBnClickedBtnEpNextPt();
	afx_msg void OnBnClickedBtnEpPrepFd();
	afx_msg void OnBnClickedChkDnPkClawReady();
	afx_msg void OnBnClickedChkDnSjOk();
	afx_msg void OnBnClickedChkSjtabReady();
	afx_msg void OnBnClickedChkDnSjInsOk();
	afx_msg void OnBnClickedChkBdtabReady();
	afx_msg void OnBnClickedChkBdOk();
	afx_msg void OnBnClickedChkBdtabReadyB();
	afx_msg void OnBnClickedChkBdOkB();
	afx_msg void OnBnClickedChkSendClawReady();
	afx_msg void OnBnClickedChkWftabReadyA();
	afx_msg void OnBnClickedChkSendClaw2Ready();
	afx_msg void OnBnClickedChkWftabReadyB();
	afx_msg void OnBnClickedChkDnCurForSj();
	afx_msg void OnBnClickedChkPart2tabInPos();
	afx_msg void OnBnClickedBtnSingleDnPk();
	afx_msg void OnBnClickedBtnSginleSjtabOut();
	afx_msg void OnBnClickedBtnSingleDnSj();
	afx_msg void OnBnClickedBtnSingleDnSjInspect();
	afx_msg void OnBnClickedBtnSingleBdtabInput();
	afx_msg void OnBnClickedBtnSingleBdtabOutput();
	afx_msg void OnBnClickedBtnSingleBdtab2Input();
	afx_msg void OnBnClickedBtnSingleBdtab2Output();
	afx_msg void OnBnClickedBtnSinglePart2Input();
	afx_msg void OnBnClickedBtnChangeWb();
	afx_msg void OnBnClickedBtnWfChangeInA();
	afx_msg void OnBnClickedBtnWfChangeOutA();
	afx_msg void OnBnClickedBtnWfChg();
	afx_msg void OnBnClickedBtnWfSrchStart();
	afx_msg void OnBnClickedBtnWfSrchTest();
	afx_msg void OnBnClickedBtnNextWf();
	afx_msg void OnBnClickedBtnAngleP();
	afx_msg void OnBnClickedBtnAngleN();
	afx_msg void OnBnClickedBtnAngleCal();
	afx_msg void OnBnClickedBtnClearCollet();
	afx_msg void OnBnClickedBtnDieBdStep();
	afx_msg void OnBnClickedBtnDieBdSig();
	afx_msg void OnBnClickedBtnDieBdAuto();
	afx_msg void OnBnClickedBtnWfChangeInB();
	afx_msg void OnBnClickedBtnWfChangeOutB();
	afx_msg void OnBnClickedBtnWfChgB();
	afx_msg void OnBnClickedBtnWfSrchStartB();
	afx_msg void OnBnClickedBtnWfSrchTestB();
	afx_msg void OnBnClickedBtnNextWfB();
	afx_msg void OnBnClickedBtnAnglePB();
	afx_msg void OnBnClickedBtnAngleNB();
	afx_msg void OnBnClickedBtnAngleCalB();
	afx_msg void OnBnClickedBtnClearColletB();
	afx_msg void OnBnClickedBtnDieBdStepB();
	afx_msg void OnBnClickedBtnDieBdSigB();
	afx_msg void OnBnClickedBtnDieBdAutoB();
	afx_msg void OnBnClickedBtnEpTabOutput();
	afx_msg void OnBnClickedBtnSingleDnEpInspect();
	afx_msg void OnBnClickedBtnEpTabInput();
	afx_msg void OnBnClickedBtnWfSrch();
	afx_msg void OnBnClickedBtnWfSrchB();
	afx_msg void OnBnClickedChkRedayOut();
	afx_msg void OnBnClickedChkPart3Ep();
	afx_msg void OnBnClickedChkPart1Putout();
	afx_msg void OnBnClickedBtnBdNextFd();
	afx_msg void OnBnClickedBtnBdPrepFd();
	afx_msg void OnBnClickedBtnBdNextPt();
	afx_msg void OnBnClickedBtnBdPrepPt();
	afx_msg void OnBnClickedBtnBdNextGrp();
	afx_msg void OnBnClickedBtnBdPrpeGrp();
	afx_msg void OnBnClickedBtnBdPrpeGrp_B();
	afx_msg void OnBnClickedBtnBdNextGrp_B();
	afx_msg void OnBnClickedBtnBdPrepPt_B();
	afx_msg void OnBnClickedBtnBdNextPt_B();
	afx_msg void OnBnClickedBtnBdNextFd_B();
	afx_msg void OnBnClickedBtnBdPrepFd_B();
	afx_msg void OnBnClickedChkEptabReady();
	afx_msg void OnBnClickedChkEpOk();
	afx_msg void OnBnClickedChkEpTrig();
	afx_msg void OnBnClickedBtnEptabTrigpos();
	afx_msg void OnBnClickedBtnEpTest();

};
#endif // !defined(AFX_DLGMAINUIDEBUG_H__81976B1B_89BB_412F_A08C_62C42F45762C__INCLUDED_)
