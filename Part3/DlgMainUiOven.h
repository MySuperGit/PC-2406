#pragma once

#define OVEN_T_MAP_X          10    
#define OVEN_T_MAP_Y          550   
#define OVEN_T_MAP_W          620    // 炉温曲线图宽
#define OVEN_T_MAP_H          420    // 炉温曲线图高


// DlgMainUiOven 对话框

class DlgMainUiOven : public CDialogBasEx
{
public:
	DlgMainUiOven(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~DlgMainUiOven();
	enum { IDD = IDD_MAIN_UI_OVENDLG };

public:
	CMyColorBtn m_MyColorBtns[AREA_MAX];
	CMyColorBtn m_MyColorBtns2[AREA_MAX];
	CMyColorBtn m_sBtnCurrT[HOT_AREA_MAX];
	//CMyColorBtn m_sBtnSetT[HOT_AREA_MAX];

	CButtonEx m_sBtnEmptyStatus;// 清空所有区域料片状态
	CButtonEx m_sBtnListenSwSet;// 监控开关设置
	CButtonEx m_sBtnOpenOP;//  开启所有加热棒

	void UpdateLogLevel();	
	static void CallWritePort(PVOID lParam);
	//CButton m_pChkLoopTest;
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	void AutoRefresh();
public:
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	afx_msg void OnTimer(UINT nIDEvent);
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedBtnSingleOvenLoop();
	void OvenLoopTest();
	afx_msg void OnBnClickedChkOvenLoopTest();
	afx_msg void OnBnClickedChkLastone();
	afx_msg void OnBnClickedBtnEmptyStatus();
	afx_msg void OnBnClickedBtnListenSw();
	afx_msg void OnPaint();
	void OpenAllOP();
	afx_msg void OnBnClickedBtnOpenOp();
};
