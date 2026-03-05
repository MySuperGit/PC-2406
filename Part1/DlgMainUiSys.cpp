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
	for (int i=0;i<10;i++){
		pDlg[i] =NULL;
		
	}
}


void DlgMainUiSys::DoDataExchange(CDataExchange* pDX)
{
	CDialogBasEx::DoDataExchange(pDX);
	DDX_Control(pDX,IDC_TAB1,MyTabCtrl);
	//{{AFX_DATA_MAP(DlgMainUiSys)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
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
	MyTabCtrl.InsertItem(nIndex++, "取料参数");
	MyTabCtrl.InsertItem(nIndex++, "A#固晶参数");
	MyTabCtrl.InsertItem(nIndex++, "B#固晶参数");
	MyTabCtrl.InsertItem(nIndex++, "晶圆台上下料");
	MyTabCtrl.InsertItem(nIndex++, "刷胶检测");
	//MyTabCtrl.InsertItem(nIndex++, "点胶参数");
	//MyTabCtrl.InsertItem(nIndex++, "点胶检测");
	
	d_DlgSysBdTab_A.SetPageID(0);
	d_DlgSysBdTab_A.Create(DlgSysBdTab::IDD, &MyTabCtrl);
	d_DlgSysBdTab_B.SetPageID(1);
	d_DlgSysBdTab_B.Create(DlgSysBdTab::IDD, &MyTabCtrl);
	m_DlgUiSysDnPk.Create(DlgUiSysDnPk::IDD,&MyTabCtrl);
	d_DlgUiSysInspect.SetCurNum(1);
	d_DlgUiSysInspect.Create(DlgUiSysInspect::IDD,&MyTabCtrl);
	//m_DlgSysEpRc.Create(DlgSysEpRc::IDD,&MyTabCtrl);
	d_DlgUiSysWfChange.Create(DlgUiSysWfChange::IDD, &MyTabCtrl);

	nIndex = 0;
	pDlg[nIndex++] = &m_DlgUiSysDnPk;
	pDlg[nIndex++] = &d_DlgSysBdTab_A;
	pDlg[nIndex++] = &d_DlgSysBdTab_B;
	pDlg[nIndex++] = &d_DlgUiSysWfChange;
	pDlg[nIndex++] = &d_DlgUiSysInspect;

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
	BOOL bShow = FALSE;
	for (int i=0;i< MyTabCtrl.GetItemCount();i++)
	{
		if (id == i)
		{
			bShow = TRUE;
		}
		else
		{
			pDlg[i]->ShowWindow(SW_HIDE);
		}	
	}
	if (bShow)
	{
		if (gDlgMainBondWnd)
			gDlgMainBondWnd->SwitchMtrTab(id);
		pDlg[id]->ShowWindow(SW_SHOWNA);
	}
	
}

void DlgMainUiSys::OnShowWindow(BOOL bShow, UINT nStatus) 
{
	CDialogBasEx::OnShowWindow(bShow, nStatus);
	if (bShow)
	{
		Update_UI();
		ShowWnd(MyTabCtrl.GetCurSel());
	}
	else
	{
		for (int i=0;i< MyTabCtrl.GetItemCount();i++)
		{	
			pDlg[i]->ShowWindow(SW_HIDE);
		}
	}	
	
}

void DlgMainUiSys::Update_UI()
{
}

void DlgMainUiSys::LanChange()
{
}