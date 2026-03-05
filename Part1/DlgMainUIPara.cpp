// DlgMainUIPara.cpp : implementation file
//

#include "stdafx.h"
#include "ic_bond.h"
#include "DlgMainUIPara.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// DlgMainUIPara dialog


DlgMainUIPara::DlgMainUIPara(CWnd* pParent /*=NULL*/)
	: CDialogBasEx(DlgMainUIPara::IDD, pParent)
{
	for (int i=0;i<10;i++)
	{
		pDlg[i]=NULL;
	}
}


void DlgMainUIPara::DoDataExchange(CDataExchange* pDX)
{
	CDialogBasEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_TAB1, MyTabCtrl);
}


BEGIN_MESSAGE_MAP(DlgMainUIPara, CDialogBasEx)
	//{{AFX_MSG_MAP(DlgMainUIPara)
	ON_WM_SIZE()
	ON_NOTIFY(TCN_SELCHANGE, IDC_TAB1, OnSelchangeTab1)
	//}}AFX_MSG_MAP
	ON_WM_SHOWWINDOW()
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// DlgMainUIPara message handlers

void DlgMainUIPara::OnSize(UINT nType, int cx, int cy) 
{
	CDialog::OnSize(nType, cx, cy);
	
	// TODO: Add your message handler code here
	
}

void DlgMainUIPara::OnSelchangeTab1(NMHDR* pNMHDR, LRESULT* pResult) 
{
	
	ShowWnd(MyTabCtrl.GetCurSel());
	
	*pResult = 0;
}

BOOL DlgMainUIPara::OnInitDialog() 
{
	CDialog::OnInitDialog();

	MyTabCtrl.InsertItem(0, "延时参数"); // 延时参数
	MyTabCtrl.InsertItem(1,"固晶延时"); // 固晶延时
	d_DlgUIParaPick.Create(DlgUIParaPick::IDD,&MyTabCtrl);
	d_DlgUIParaDelay.Create(DlgUIParaDelay::IDD,&MyTabCtrl);
	pDlg[0] =  &d_DlgUIParaPick;
	pDlg[1] =  &d_DlgUIParaDelay;

	// tab 样式
	MyTabCtrl.MoveWindow(0, 0, 1256, 899);
	LOGFONT logft;
	CFont* ft = GetFont();
	ft->GetLogFont(&logft);
	logft.lfHeight = CV_TO_I(logft.lfHeight * 1.2);
	logft.lfWidth = CV_TO_I(logft.lfWidth * 1.2);
	logft.lfWeight = FW_BOLD;
	//CFont ftt; // 不加粗
	//ftt.CreateFontIndirect(&logft);
	//MyTabCtrl.SetFont(&ftt);
	CSize tabSize;
	tabSize.cx = 0;
	tabSize.cy = 30;
	MyTabCtrl.SetItemSize(tabSize);

	CRect tabRect;
	MyTabCtrl.GetClientRect(tabRect);
	tabRect.left += 7; // 內边距
	tabRect.top += 39;
	tabRect.bottom -= 7;
	tabRect.right -= 7;
	for (int i=0;i<MyTabCtrl.GetItemCount();i++)
	{
		pDlg[i]->MoveWindow(tabRect);
		
	}
	if (gDlgMainBondWnd) {
		gDlgMainBondWnd->SwitchMtrTab(0);
	}
	int id = 0;
	MyTabCtrl.SetCurSel(id);
	ShowWnd(id);

	return TRUE;  
}

void DlgMainUIPara::ShowWnd(int id)
{
/*
	BOOL bShow = FALSE;
	for (int i=0;i<MyTabCtrl.GetItemCount();i++)
	{
		if ( i== id)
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
		pDlg[id]->ShowWindow(SW_SHOWNA);
		if (gDlgMainBondWnd)
		{
			gDlgMainBondWnd->SwitchMtrTab(5);
		}
	}
*/
    for (int i = 0; i < MyTabCtrl.GetItemCount(); i++)
    {
        pDlg[i]->ShowWindow(i == id ? SW_SHOWNA : SW_HIDE);
    }

    if (gDlgMainBondWnd && id >= 0 && id < MyTabCtrl.GetItemCount())
    {
        gDlgMainBondWnd->SwitchMtrTab(5);
    }

}


void DlgMainUIPara::OnShowWindow(BOOL bShow, UINT nStatus)
{
	CDialogBasEx::OnShowWindow(bShow, nStatus);

	// TODO: 在此处添加消息处理程序代码
	if (bShow)
	{
		ShowWnd(MyTabCtrl.GetCurSel());
	}
	else
	{
		for (int i=0;i<MyTabCtrl.GetItemCount();i++)
		{
			pDlg[i]->ShowWindow(SW_HIDE);			
		}	
	}
}

void DlgMainUIPara::LanChange()
{
}