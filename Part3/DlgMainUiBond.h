#if !defined(AFX_DLGMAINUIBOND_H__04CF9E25_46BA_4289_9031_CAF268C7BCF0__INCLUDED_)
#define AFX_DLGMAINUIBOND_H__04CF9E25_46BA_4289_9031_CAF268C7BCF0__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgMainUiBond.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// DlgMainUiBond dialog
#include "MyColorSmartEdit.h"
#include "DlgMainBondWnd.h"
#include "afxwin.h"


class DlgMainUiBond : public CDialogBasEx
{
// Construction
public:
	DlgMainUiBond(CWnd* pParent = NULL);   // standard constructor
	~DlgMainUiBond();
// Dialog Data
	//{{AFX_DATA(DlgMainUiBond)
	enum { IDD = IDD_MAIN_UI_BDDLG };

	CButtonEx	m_BtnStart;
	CButtonEx	m_BtnStop;
	CButtonEx	m_BtnOvenStop;

	vector<int>		  m_VecBtnID;
	int				      m_iMaxBtn;
	CButtonEx*		  m_pAllBtn;
	vector<CButtonEx*> m_pVecOvenBtn;
	void CreateOvenBtn(int id);

	vector<int>		  m_VecChkSnsID;
	int				  m_iMaxChkSns;
	CButton*		  m_pAllChkSns;

	vector<int>		  m_VecChkID;
	int				  m_iMaxChk;
	CButton*		  m_pAllChk;

	// Ã˘Ã¯œﬂ
	CMyColorSmartEdit m_EditCurBdGrp;
	CMyColorSmartEdit m_EditCurBdPt;
	CMyColorSmartEdit m_EditCurBdFd;

	// πÃæßB
	CMyColorSmartEdit m_EditCurBdGrp_B;
	CMyColorSmartEdit m_EditCurBdPt_B;
	CMyColorSmartEdit m_EditCurBdFd_B;

	// µ„Ω∫
	CMyColorSmartEdit m_EditCurEpGrp;
	CMyColorSmartEdit m_EditCurEpPt;
	CMyColorSmartEdit m_EditCurEpFd;

	// ¡œ∫–
	CMyColorSmartEdit m_EditCurSlotR;

	CComboBox m_ComBoxType;// ”Ô—‘—°‘Ò

	//}}AFX_DATA

public:
	void DoRXPart2PutOutFinished();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(DlgMainUiBond)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(DlgMainUiBond)
	afx_msg void OnSize(UINT nType, int cx, int cy);
	virtual BOOL OnInitDialog();
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	afx_msg void OnTimer(UINT nIDEvent);
	afx_msg void OnPaint();
	afx_msg LRESULT OnUserNotifyMain(WPARAM wParam,LPARAM lParam);
	//}}AFX_MSG
	LRESULT OnEndEdit(WPARAM wp,LPARAM lp);
	DECLARE_MESSAGE_MAP()

private:
	int m_Num;
	int m_iEpCenterSel;
	double m_Score[100];
	double m_Posx[100];
	double m_Posy[100];
	double m_Angle[100];
	double m_Time;
	CListBox	m_listboxLog;
	CBrush m_listBgColor;

	double GetCenterPos(double& posx,double& posy);
	double GetCenterPos(double& xpos, double& ypos, double& angle);

	int id, id2;
	CString stccur;

	CStringArray m_StrArray;
	void LogText(CString st);
	void LogText2(CString st);
	afx_msg void OnStcLogClr();
	afx_msg void OnBnClickedBtnSave();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	LRESULT OnLogToList(WPARAM wparam, LPARAM lParam);

public:
	static void DoRecSocketData(LPSTR pBuf, LPVOID para);
	void AutoRefresh();
	void ManualRefresh();
	void RefreshSns();
	void ReadSns();
	void CheckAbort();
	void SetEditParams();
	void EnableAllBtn(BOOL bEnable);

	void LoadCurPtPos();
	void SaveCurPtPos();

public:
	afx_msg void OnBtnStart();
	afx_msg void OnBtnStop();
	afx_msg void OnBnClickedCheckDemo();
	afx_msg void OnBnClickedChkLastone();

	afx_msg void OnBnClickedBtnBdPrpeGrp();
	afx_msg void OnBnClickedBtnBdNextGrp();
	afx_msg void OnBnClickedBtnBdPrepPt();
	afx_msg void OnBnClickedBtnBdNextPt();
	afx_msg void OnBnClickedBtnBdNextFd();
	afx_msg void OnBnClickedBtnBdPrepFd();
	void MoveToBdPt();
	void MoveToBdPt_B();

	afx_msg void OnBnClickedBtnBdPrpeGrp_B();
	afx_msg void OnBnClickedBtnBdNextGrp_B();
	afx_msg void OnBnClickedBtnBdPrepPt_B();
	afx_msg void OnBnClickedBtnBdNextPt_B();
	afx_msg void OnBnClickedBtnBdNextFd_B();
	afx_msg void OnBnClickedBtnBdPrepFd_B();

	afx_msg void OnBnClickedChkDnPkClawReady();
	afx_msg void OnBnClickedChkSendClawReady();
	afx_msg void OnBnClickedChkSendClaw2Ready();

	afx_msg void OnBnClickedChkSjtabReady();
	afx_msg void OnBnClickedChkDnCurForSj();
	afx_msg void OnBnClickedChkDnSjOk();
	afx_msg void OnBnClickedChkDnSjInsOk();
	afx_msg void OnBnClickedChkBdtabReady();
	afx_msg void OnBnClickedChkBdOk();
	afx_msg void OnBnClickedChkBdtab2InSafePos();
	afx_msg void OnBnClickedChkBdtab2InInputPos();

	afx_msg void OnBnClickedBtnWfChg();
	afx_msg void OnBnClickedBtnWfSrch();
	void BtnWfSrch();
	afx_msg void OnBnClickedBtnWfSrchStart();
	void BtnWfSrchStart();
	afx_msg void OnBnClickedBtnNextWf();
	void BtnNextWf();
	afx_msg void OnBnClickedBtnWfSrchTest();
	void BtnWfSrchTest();
	afx_msg void OnBnClickedBtnClearCollet();
	afx_msg void OnBnClickedBtnWhRealg();
	afx_msg void OnBnClickedBtnDieBdStep();
	void BtnDieBdStep();
	void BtnDieBdStep_B();
	afx_msg void OnBnClickedBtnDieBdSig();
	int m_iSingleBtn;
	void DieBdSig();
	afx_msg void OnBnClickedBtnDieBdAuto();
	void BtnDieBdAuto();
	void BtnDieBdAuto_B();
	afx_msg void OnBnClickedBtnChangeBdtab();
	afx_msg void OnBnClickedBtnDieBdAuto3();
	afx_msg void OnBnClickedBtnDieBdAuto4();
	afx_msg void OnBnClickedBtnDieBdAuto5();


	afx_msg void OnBnClickedBtnSingleDnPk();
	void BtnSingleDnPk();
	afx_msg void OnBnClickedBtnSingleDnSj();
	void BtnSingleDnSj();
	afx_msg void OnBnClickedBtnSingleDnSjInspect();
	void BtnSingleDnSjInspect();
	afx_msg void OnBnClickedBtnSginleSjtabOut();
	void BtnSginleSjtabOut();
	afx_msg void OnBnClickedBtnSingleBdtabInput();
	void BtnSingleBdtabInput();

	afx_msg void OnBnClickedBtnSingleBdtabOutput();
	void BtnSingleBdtabOutput();

	afx_msg void OnBnClickedBtnBdtadToSafePos();
	afx_msg void OnBnClickedBtnSingleBdtab2Input();	
	void BtnSingleBdtab2Input();	

	afx_msg void OnBnClickedBtnSingleBdtab2Output();

	afx_msg void OnBnClickedBtnAngleCal();
	afx_msg void OnBnClickedBtnAngleP();
	afx_msg void OnBnClickedBtnAngleN();
	afx_msg void OnBnClickedBtnChangeWb();
	afx_msg void OnBnClickedBtnEpAuto();
	void BtnEpAuto();

	void MoveToEpPt();
	void UpdateEpCenterRadio();

	afx_msg void OnBnClickedBtnEpPrpeGrp();
	afx_msg void OnBnClickedBtnEpNextGrp();
	afx_msg void OnBnClickedBtnEpPrepPt();
	afx_msg void OnBnClickedBtnEpNextPt();
	afx_msg void OnBnClickedBtnEpPrepFd();
	afx_msg void OnBnClickedBtnEpNextFd();
	afx_msg void OnBnClickedBtnSingleEp();
	void BtnSingleEp();
	afx_msg void OnBnClickedChkEptabReady();
	afx_msg void OnBnClickedChkEpOk();
	afx_msg void OnBnClickedBtnEpTabInput();
	void BtnEpTabInput();
	afx_msg void OnBnClickedBtnEpTabOutput();
	void BtnEpTabOutput();
	afx_msg void OnBnClickedChkBdtab2Reday();
	afx_msg void OnBnClickedBtnEpTest();
	afx_msg void OnBnClickedBtnEpRealg();
	afx_msg void OnBnClickedBtnEpTabTrigPos();

	afx_msg void OnBnClickedBtnSingleDnEpInspect();
	void BtnSingleDnEpInspect();
	afx_msg void OnBnClickedChkEpTrig();
	afx_msg void OnBnClickedRadioCamera();
	afx_msg void OnBnClickedRadioEpxy();
	afx_msg void OnCbnSelchangeComboType();
	afx_msg void OnBnClickedChkBdtabReadyB();
	afx_msg void OnBnClickedBtnWfChgB();
	afx_msg void OnBnClickedChkBdOkB();
	afx_msg void OnBnClickedBtnWfSrchB();
	afx_msg void OnBnClickedBtnWfSrchStartB();
	afx_msg void OnBnClickedBtnNextWfB();
	afx_msg void OnBnClickedBtnClearColletB();
	afx_msg void OnBnClickedBtnDieBdStepB();
	afx_msg void OnBnClickedBtnDieBdSigB();
	afx_msg void OnBnClickedBtnDieBdAutoB();
	afx_msg void OnBnClickedButton19();
	void BtnSignleStepBdRc();
	afx_msg void OnBnClickedBtnSignleStepBdRc();
	afx_msg void OnBnClickedChkBdRcOk();
	afx_msg void OnBnClickedChkPkRcReady();
	afx_msg void OnBnClickedChkRxPart2Putout();
	afx_msg void OnBnClickedChkRctabReady();
	afx_msg void OnBnClickedBtnManualPutRc();
	afx_msg void OnBnClickedBtnSingleRctabIn();
	afx_msg void OnBnClickedBtnSingleSendRc();
	void BtnContBdRc();
	afx_msg void OnBnClickedBtnContBdRc();                                          
	afx_msg void OnBnClickedChkSmclawReady();
	afx_msg void OnBnClickedBtnSignleBdRc();
	afx_msg void OnBnClickedBtnSingleRctabOut();
	afx_msg void OnBnClickedChkSmtabReady2();
	afx_msg void OnBnClickedChkSmtabReady();
	afx_msg void OnBnClickedBtnSingleSend2Putout();
	afx_msg void OnBnClickedBtnSingleSmPk();
	afx_msg void OnBnClickedBtnSingleSmOut();
	afx_msg void OnBnClickedBtnSingleOvenInXPush();
	afx_msg void OnBnClickedChkOvenEntranceReady();
	afx_msg void OnBnClickedBtnSingleOvenOutXPush();
	afx_msg void OnBnClickedChkOvenExitReady();
	afx_msg void OnBnClickedBtnSingleOvenLoop();
	afx_msg void OnBnClickedBtnSingleSeparatePkStrip();
	afx_msg void OnBnClickedBtnSingleSeparateOutStrip();
	afx_msg void OnBnClickedBtnSingleSeparatePkSm();
	afx_msg void OnBnClickedBtnSingleSeparateOutSm();
	afx_msg void OnBnClickedChkSeparateTabStripReady();
	afx_msg void OnBnClickedChkSeparateTabSmReady();
	afx_msg void OnBnClickedChkSeparateClawStripReady();
	afx_msg void OnBnClickedChkSeparateClawSmReady();
	afx_msg void OnBnClickedChkStripExitReady();
	afx_msg void OnBnClickedBtnSingleRmagOut();
	afx_msg void OnBnClickedBtnRmagLoad();
	afx_msg void OnBnClickedBtnRmagUnload();
	afx_msg void OnBnClickedBtnSlotPreR();
	afx_msg void OnBnClickedBtnSlotNextR();
	afx_msg void OnBnClickedBtnOvenStop();
	afx_msg void OnBnClickedBtnSingleInspect3();
	afx_msg void OnBnClickedChkIns3Ok();
	afx_msg void OnBnClickedButOvenCycle();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGMAINUIBOND_H__04CF9E25_46BA_4289_9031_CAF268C7BCF0__INCLUDED_)
