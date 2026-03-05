// DlgMainUiSys.cpp : implementation file
//

#include "stdafx.h"
#include "ic_bond.h"
#include "DlgMainUiSys.h"
#include "DlgMainBondWnd.h"
#include "g_Func.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// DlgMainUiSys dialog


DlgMainUiSys::DlgMainUiSys(CWnd* pParent /*=NULL*/)
	: CDialogBasEx(DlgMainUiSys::IDD, pParent)
{
	//{{AFX_DATA_INIT(DlgMainUiSys)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	m_nMaxTab=0;
	for (int i=0;i<10;i++){
		pDlg[i] =NULL;
		
	}
}


void DlgMainUiSys::DoDataExchange(CDataExchange* pDX)
{
	CDialogBasEx::DoDataExchange(pDX);
	DDX_Control(pDX,IDC_TAB1,MyTabCtrl);
}


BEGIN_MESSAGE_MAP(DlgMainUiSys, CDialogBasEx)
	//{{AFX_MSG_MAP(DlgMainUiSys)
	ON_WM_SIZE()
	ON_NOTIFY(TCN_SELCHANGE, IDC_TAB1, OnSelchangeTab1)
	ON_WM_SHOWWINDOW()
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// DlgMainUiSys message handlers

void DlgMainUiSys::OnSize(UINT nType, int cx, int cy) 
{
	CDialog::OnSize(nType, cx, cy);	
	
}

void DlgMainUiSys::OnSelchangeTab1(NMHDR* pNMHDR, LRESULT* pResult) 
{	
	ShowWnd(MyTabCtrl.GetCurSel());	
	*pResult = 0;
}

BOOL DlgMainUiSys::OnInitDialog() 
{
	CDialog::OnInitDialog();
	int nIndex = 0;
	//MyTabCtrl.InsertItem(0, "A#固晶参数设置"); // 固晶台参数设置
	//MyTabCtrl.InsertItem(1, "B#固晶参数设置"); // 固晶台参数设置
	//MyTabCtrl.InsertItem(2, "取料参数设置"); // 取料与刷胶位置
	//MyTabCtrl.InsertItem(3, "刷胶检测位置"); // 刷胶检测位置
	MyTabCtrl.InsertItem(nIndex++, "点胶参数设置"); // 点胶参数设置
	MyTabCtrl.InsertItem(nIndex++, "跳线参数设置"); // 跳线参数设置
	MyTabCtrl.InsertItem(nIndex++, "烤炉参数设置"); // 烤炉参数设置
	MyTabCtrl.InsertItem(nIndex++, "炉温参数设置"); // 炉温参数设置
	MyTabCtrl.InsertItem(nIndex++, "点胶检测位置"); // 点胶检测位置
	//MyTabCtrl.InsertItem(nIndex++, "跳线检测位置"); // 跳线检测位置

	nIndex = 0;
	d_DlgSysBdTab_A.SetPageID(0);
	d_DlgSysBdTab_A.Create(DlgSysBdTab::IDD,&MyTabCtrl);
	/*pDlg[0] = &d_DlgSysBdTab_A;

	d_DlgSysBdTab_B.SetPageID(1);
	d_DlgSysBdTab_B.Create(DlgSysBdTab::IDD, &MyTabCtrl);
	pDlg[1] = &d_DlgSysBdTab_B;*/

	/*m_DlgUiSysDnPk.Create(DlgUiSysDnPk::IDD,&MyTabCtrl);

	d_DlgUiSysInspect.SetCurNum(1);
	d_DlgUiSysInspect.Create(DlgUiSysInspect::IDD,&MyTabCtrl);*/

	m_DlgSysEpRc.Create(DlgSysEpRc::IDD,&MyTabCtrl);
	pDlg[nIndex++] = &m_DlgSysEpRc;

	m_DlgUiSysRc.Create(DlgUiSysRc::IDD, &MyTabCtrl);
	pDlg[nIndex++] = &m_DlgUiSysRc;

	m_DlgSysOven.Create(DlgSysOven::IDD, &MyTabCtrl);
	pDlg[nIndex++] = &m_DlgSysOven;

	m_DlgSysTmpCfg.Create(DlgSysTmpCfg::IDD, &MyTabCtrl);
	pDlg[nIndex++] = &m_DlgSysTmpCfg;

	d_DlgUiSysInspect2.SetCurNum(2);
	d_DlgUiSysInspect2.Create(DlgUiSysInspect::IDD, &MyTabCtrl);
	pDlg[nIndex++] = &d_DlgUiSysInspect2;

	// 004关闭跳线检测
	//d_DlgUiSysInspect3.SetCurNum(3);
	//d_DlgUiSysInspect3.Create(DlgUiSysInspect::IDD, &MyTabCtrl);
	//pDlg[nIndex++] = &d_DlgUiSysInspect3;

	MyTabCtrl.MoveWindow(0, 0, 1009, 899);
	// 页眉高度
	CSize tabSize;
	tabSize.cx = 0;
	tabSize.cy = 30;
	MyTabCtrl.SetItemSize(tabSize);
	// 字体
	LOGFONT logft;
	CFont* ft = GetFont();
	ft->GetLogFont(&logft);
	logft.lfHeight = CV_TO_I(logft.lfHeight * 1.2);
	logft.lfWidth = CV_TO_I(logft.lfWidth * 1.2);
	logft.lfWeight = FW_BOLD;
	// 內边距
	CRect rc;
	MyTabCtrl.GetClientRect(rc);
	rc.left += 7;
	rc.top += 39;
	rc.bottom -= 7;
	rc.right -= 7;
	for (int i = 0; i < MyTabCtrl.GetItemCount(); i++)
	{
		pDlg[i]->MoveWindow(rc);
	}

	int id = 0;
	MyTabCtrl.SetCurSel(id);
	ShowWnd(id);
	
	return TRUE;  
}

void DlgMainUiSys::ShowWnd(int id)
{
	for (int i=0;i< MyTabCtrl.GetItemCount();i++)
	{
		if (id == i)
		{
			//pDlg[i]->ShowWindow(SW_SHOW);
			if (gDlgMainBondWnd)
				gDlgMainBondWnd->SwitchMtrTab(id);
		}
		else
		{
			pDlg[i]->ShowWindow(SW_HIDE);
		}	
	}
	pDlg[id]->ShowWindow(SW_SHOWNA);
}

void DlgMainUiSys::OnShowWindow(BOOL bShow, UINT nStatus) 
{
	CDialogBasEx::OnShowWindow(bShow, nStatus);
	if (bShow)
	{
		ShowWnd(MyTabCtrl.GetCurSel());
	}
	else
	{
		for (int i=0;i< MyTabCtrl.GetItemCount();i++)
		{	
			pDlg[i]->ShowWindow(SW_HIDE);
		}
	}	
	Update_UI();
}

void DlgMainUiSys::Update_UI()
{
	d_DlgSysBdTab_A.Update_UI();
	//d_DlgSysBdTab_B.Update_UI();
	//m_DlgUiSysDnPk.Update_UI();
	m_DlgUiSysRc.Update_UI();
	m_DlgSysEpRc.Update_UI();
	d_DlgUiSysInspect2.Update_UI();
	//d_DlgUiSysInspect3.Update_UI();
	m_DlgSysOven.Update_UI();
	m_DlgSysTmpCfg.UpdateUI();
}

void DlgMainUiSys::LanChange()
{
}