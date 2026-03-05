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
#include "GraphStatic.h" // 绘制产量所需类的头文件
#include "ProductionStats.h"

class DlgMainUiBond : public CDialogBasEx
{
// Construction
public:
	DlgMainUiBond(CWnd* pParent = NULL);   // standard constructor
	~DlgMainUiBond();
// Dialog Data
	//{{AFX_DATA(DlgMainUiBond)
	enum { IDD = IDD_MAIN_UI_BDDLG };

	CButtonEx	m_BtnStart, m_BtnStop;

	vector<int>		  m_VecBtnID;
	int				  m_iMaxBtn;
	CButtonEx*		  m_pAllBtn;

	vector<int>		  m_VecChkSnsID;
	int				  m_iMaxChkSns;
	CButton*		  m_pAllChkSns;

	vector<int>		  m_VecChkID;
	int				  m_iMaxChk;
	CButton*		  m_pAllChk;
	CComboBox m_ComBoxType;// 语言选择
//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
//		 UPH/耗材/统计
private:
    CListBox	m_listboxLog;
	CFont       m_Font;
	CString     stOld;
	CString     stccur;
	//CString   m_sMsg1;
	//CString   m_sMsg2;
	int         id, id2;
	CStringArray m_StrArray;
	void LogText(CString st);
	void LogText2(CString st);
protected:
    CBrush m_listBgColor;
	afx_msg void OnStcLogClr();
	afx_msg void OnBnClickedBtnSave();
	LRESULT OnLogToList(WPARAM wparam, LPARAM lParam);
    HBRUSH  OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(DlgMainUiBond)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	//{{AFX_MSG(DlgMainUiBond)
	afx_msg void OnSize(UINT nType, int cx, int cy);
	virtual BOOL OnInitDialog();
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	afx_msg void OnTimer(UINT nIDEvent);
	afx_msg void OnPaint();
	afx_msg LRESULT OnUserNotifyMain(WPARAM wParam,LPARAM lParam);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

private:
	int m_Num;
	int m_iEpCenterSel;
	double m_Score[100];
	double m_Posx[100];
	double m_Posy[100];
	double m_Angle[100];
	double m_Time;

	double GetCenterPos(double& posx,double& posy);
	double GetCenterPos(double& xpos, double& ypos, double& angle);

public:
	static void DoRecSocketData(LPSTR pBuf, LPVOID para);
	//void AutoRefresh();
	//void ManualRefresh();
	//void RefreshSns();
	//void ReadSns();
	int	 m_iSingleBtn;
	void CheckAbort();
	void EnableAllBtn(BOOL bEnable);
	void DoKeyMsg(int nKeyID);
public:
	afx_msg void OnBtnStart();
	afx_msg void OnBtnStop();
	afx_msg void OnBnClickedCheckDemo();
	afx_msg void OnBnClickedChkLastone();


	//afx_msg void OnBnClickedChkDnPkClawReady();
	//afx_msg void OnBnClickedChkSendClawReady();
	//afx_msg void OnBnClickedChkSendClaw2Ready();

	//afx_msg void OnBnClickedChkSjtabReady();
	//afx_msg void OnBnClickedChkDnCurForSj();
	//afx_msg void OnBnClickedChkDnSjOk();
	//afx_msg void OnBnClickedChkDnSjInsOk();
	//afx_msg void OnBnClickedChkBdtabReady();
	//afx_msg void OnBnClickedChkBdOk();
	//afx_msg void OnBnClickedChkBdtab2InSafePos();
	//afx_msg void OnBnClickedChkBdtab2InInputPos();

	//afx_msg void OnBnClickedBtnWfChg();
	//afx_msg void OnBnClickedBtnWfSrch();
	void BtnWfSrch(DB_PAGEID ePageId);// 查找晶片
	//afx_msg void OnBnClickedBtnWfSrchStart();
	void BtnWfSrchStart(DB_PAGEID ePageId);// 查找起点
	//afx_msg void OnBnClickedBtnNextWf();
	void BtnNextWf(DB_PAGEID ePageId);// 下一晶片
	//afx_msg void OnBnClickedBtnWfSrchTest();
	void BtnWfSrchTest(DB_PAGEID ePageId);
	//afx_msg void OnBnClickedBtnClearCollet();
	//afx_msg void OnBnClickedBtnWhRealg();
	//afx_msg void OnBnClickedBtnDieBdStep();
	void BtnDieBdStep();// A#单步固晶
	void BtnDieBdStep_B();// B#单步固晶
	//afx_msg void OnBnClickedBtnDieBdSig();
	void DieBdSig(DB_PAGEID ePageId);// A#单个固晶
	//afx_msg void OnBnClickedBtnDieBdAuto();
	void BtnDieBdAuto();// A#自动固晶
	void BtnDieBdAuto_B();
	//afx_msg void OnBnClickedBtnChangeBdtab();
	//afx_msg void OnBnClickedBtnDieBdAuto3();
	//afx_msg void OnBnClickedBtnDieBdAuto4();
	//afx_msg void OnBnClickedBtnDieBdAuto5();


	//afx_msg void OnBnClickedBtnSingleDnPk();
	void BtnSingleDnPk();
	//afx_msg void OnBnClickedBtnSingleDnSj();
	void BtnSingleDnSj();
	//afx_msg void OnBnClickedBtnSingleDnSjInspect();
	void BtnSingleDnSjInspect();
	//afx_msg void OnBnClickedBtnSginleSjtabOut();
	void BtnSginleSjtabOut();
	//afx_msg void OnBnClickedBtnSingleBdtabInput();
	void BtnSingleBdtabInput();

	//afx_msg void OnBnClickedBtnSingleBdtabOutput();
	void BtnSingleBdtabOutput();

	//afx_msg void OnBnClickedBtnBdtadToSafePos();
	//afx_msg void OnBnClickedBtnSingleBdtab2Input();	
	void BtnSingleBdtab2Input();	

	//afx_msg void OnBnClickedBtnSingleBdtab2Output();

	void AngleCal(int nPageID);
	//afx_msg void OnBnClickedBtnAngleCal();
	//afx_msg void OnBnClickedBtnAngleP();
	//afx_msg void OnBnClickedBtnAngleN();
	//afx_msg void OnBnClickedBtnChangeWb();
	void BtnEpAuto();
	void UpdateEpCenterRadio();
	void BtnSingleEp();
	//afx_msg void OnBnClickedBtnEpTabInput();
	void BtnEpTabInput();
	//afx_msg void OnBnClickedBtnEpTabOutput();
	void BtnEpTabOutput();
	//afx_msg void OnBnClickedChkBdtab2Reday();
	//afx_msg void OnBnClickedBtnEpTest();
	//afx_msg void OnBnClickedBtnEpRealg();
	//afx_msg void OnBnClickedBtnEpTabTrigPos();

	//afx_msg void OnBnClickedBtnSingleDnEpInspect();
	void BtnSingleDnEpInspect();
	afx_msg void OnBnClickedRadioCamera();
	afx_msg void OnBnClickedRadioEpxy();
	afx_msg void OnCbnSelchangeComboType();
	//afx_msg void OnBnClickedChkBdtabReadyB();
	//afx_msg void OnBnClickedBtnWfChgB();
	//afx_msg void OnBnClickedChkBdOkB();
	//afx_msg void OnBnClickedBtnWfSrchB();
	//afx_msg void OnBnClickedBtnWfSrchStartB();
	//afx_msg void OnBnClickedBtnNextWfB();
	//afx_msg void OnBnClickedBtnClearColletB();
	//afx_msg void OnBnClickedBtnDieBdStepB();
	//afx_msg void OnBnClickedBtnDieBdSigB();
	//afx_msg void OnBnClickedBtnDieBdAutoB();
	void BtnSinglePart2Input();
	//afx_msg void OnBnClickedBtnSinglePart2Input();
	//afx_msg void OnBnClickedBtnWfChangeInB();
	//afx_msg void OnBnClickedBtnWfChangeOutB();
	void WfChangeIn(DB_PAGEID ePageId);// 晶圆上料
	//afx_msg void OnBnClickedBtnWfChangeInA();
	void WfChangeOut(DB_PAGEID ePageId);// 晶圆下料
	//afx_msg void OnBnClickedBtnWfChangeOutA();
	//afx_msg void OnBnClickedBtnAngleCalB();
	//afx_msg void OnBnClickedChkWftabReadyA();
	//afx_msg void OnBnClickedChkWftabReadyB();
	//afx_msg void OnBnClickedBtnWfSrchTestB();

    // 绘制产量所需资源
    int m_Rtn;
    CGraphStatic m_staticGraph; // 自定义静态控件
    ProductionStats m_stats; // 添加统计类实例
    ProductionStats::DataType m_selectedDataType; // 当前选中的数据类型
    CStatic m_drawArea; // 用于绘图的静态控件
    afx_msg void OnBnClickedRadioProductionA();
    afx_msg void OnBnClickedRadioProductionB();
    void CheckRtn(int rtn);
    void InitDrawInfo();
	afx_msg void OnBnClickedRadio1();
	afx_msg void OnBnClickedConsumables();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGMAINUIBOND_H__04CF9E25_46BA_4289_9031_CAF268C7BCF0__INCLUDED_)
