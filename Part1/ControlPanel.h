#pragma once
#include "resource.h"
#include "MyDialogBar.h"
#include "MyTabCtrl.h"

#include "DlgAutoBond.h"
#include "DlgSysSet.h"
#include "DlgWaferSet.h"
#include "DlgEpWh.h"
#include "DlgDieWh.h"


#define MAX_TAB	5


// CControlPanel 对话框

class CControlPanel : public CMyDialogBar
{
	DECLARE_DYNAMIC(CControlPanel)

public:
	CControlPanel(void);
	virtual ~CControlPanel();

// 对话框数据
	enum { IDD = IDD_CONTRLPANEL };

	
	void ShowTab(int nIndex); //显示对话页面

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持
	virtual BOOL OnInitDialog();
	afx_msg void OnTcnSelchangeTabMain(NMHDR *pNMHDR, LRESULT *pResult);

	DECLARE_MESSAGE_MAP()

public:
	CMyTabCtrl m_tabCtrl;	   //加工界面
	DlgAutoBond m_DlgAutoBd;
	DlgSysSet	m_DlgSysSet;
	DlgWaferSet	m_DlgWaferSet;
	DlgEpWh		m_DlgEpWh;
	DlgDieWh	m_DlgDieWh;
	int m_nCurSelTab;//当前选择的TAB
	CDialog* m_pDialogs[MAX_TAB];//存放对话框指针以便快速切换
	
	
public:
	afx_msg void OnPaint();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
public:
	CBrush mBrush;	
public:
	afx_msg void OnSize(UINT nType, int cx, int cy);
};
