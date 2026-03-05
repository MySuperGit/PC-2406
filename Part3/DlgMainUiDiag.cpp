// DlgMainUiDiag.cpp : implementation file
//

#include "stdafx.h"
#include "ic_bond.h"
#include "DlgMainUiDiag.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// DlgMainUiDiag dialog


DlgMainUiDiag::DlgMainUiDiag(CWnd* pParent /*=NULL*/)
	: CDialogBasEx(DlgMainUiDiag::IDD, pParent) {}


void DlgMainUiDiag::DoDataExchange(CDataExchange* pDX)
{
	CDialogBasEx::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(DlgMainUiDiag)
	DDX_Control(pDX,IDC_TAB1,MyTabCtrl);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(DlgMainUiDiag, CDialogBasEx)
	//{{AFX_MSG_MAP(DlgMainUiDiag)
	ON_WM_SIZE()
	ON_NOTIFY(TCN_SELCHANGE, IDC_TAB1, OnSelchangeTab1)
	//}}AFX_MSG_MAP
	ON_WM_SHOWWINDOW()
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// DlgMainUiDiag message handlers

	
void DlgMainUiDiag::OnSize(UINT nType, int cx, int cy) 
{
	CDialog::OnSize(nType, cx, cy);
	
}

void DlgMainUiDiag::OnSelchangeTab1(NMHDR* pNMHDR, LRESULT* pResult) 
{
	
	ShowWnd(MyTabCtrl.GetCurSel());
	
	*pResult = 0;
}

BOOL DlgMainUiDiag::OnInitDialog() 
{
	CDialog::OnInitDialog();

	int tempId = 0;
	MyTabCtrl.InsertItem(tempId++, "第一页");
	MyTabCtrl.InsertItem(tempId++, "第二页");
	MyTabCtrl.InsertItem(tempId++, "第三页");
	MyTabCtrl.InsertItem(tempId++, "输出");
	MyTabCtrl.InsertItem(tempId++, "输入/光源");

	CBaseMotor* pMtr[PAGE_MAX_MTR];
	BOOL bUseMM[PAGE_MAX_MTR] = { FALSE }; // 不需要额外的赋值操作
	int  i = 0, iMode[PAGE_MAX_MTR] = { 0,0,0,0,0,0 };

	for (i = 0; i < PAGE_MAX_MTR; i++)
	{
		pMtr[i] = NULL;
	}
	tempId = 0;
	pMtr[tempId++] = d_run.pMtrEPZ1;
	pMtr[tempId++] = d_run.pMtrEpTabX;
	pMtr[tempId++] = d_run.pMtrEpTabY;
	pMtr[tempId++] = d_run.pMtrRcTabX;
	pMtr[tempId++] = d_run.pMtrRcTabY;
	pMtr[tempId++] = d_run.pMtrPkRcY;
	d_DlgUiDiagGeneral[0].SetMtr(pMtr, bUseMM, iMode);//第1页

	for (i = 0; i < PAGE_MAX_MTR; i++)
	{
		pMtr[i] = NULL;
	}
	tempId = 0;
	pMtr[tempId++] = d_run.pMtrPkRcZ;
	pMtr[tempId++] = d_run.pMtrCutRcY;
	pMtr[tempId++] = d_run.pMtrCutRcZ;
	pMtr[tempId++] = d_run.pMtrCilpR;
	pMtr[tempId++] = d_run.pMtrOvenTabY;
	pMtr[tempId++] = d_run.pMtrOvenTabZ;
	d_DlgUiDiagGeneral[1].SetMtr(pMtr, bUseMM, iMode);//第2页

	for (i = 0; i < PAGE_MAX_MTR; i++)
	{
		pMtr[i] = NULL;
	}
	tempId = 0;
	pMtr[tempId++] = d_run.pMtrRMagLoadY;
	pMtr[tempId++] = d_run.pMtrRMagOutY;
	pMtr[tempId++] = d_run.pMtrOvenOutClaw;
	pMtr[tempId++] = d_run.pMtrRMagZ;
	pMtr[tempId++] = d_run.pMtrOvenPkClaw;
	d_DlgUiDiagGeneral[2].SetMtr(pMtr, bUseMM, iMode);//第2页

	d_DlgUiDiagMtrIO.Create(DlgUiDiagMtrIO::IDD, &MyTabCtrl);
	d_DlgUiDiagMtrPwm.Create(DlgUIMtrIOPwm::IDD, &MyTabCtrl);
	for (int i = 0; i < 3; i++)
	{
		d_DlgUiDiagGeneral[i].Create(DlgUiDiagMtrGeneral::IDD, &MyTabCtrl);
		pDlg[i] = &d_DlgUiDiagGeneral[i];
	}
	pDlg[3] = &d_DlgUiDiagMtrIO;
	pDlg[4] = &d_DlgUiDiagMtrPwm;

	//CRect tabRect, parentRect;
	//this->GetClientRect(&parentRect); // 父窗口的大小
	//this->GetClientRect(&parentRect);
	MyTabCtrl.MoveWindow(0, 0, 1256, 899); // 参考DlgMainBondWnd
	// 字体样式
	LOGFONT logft;
	CFont* ft = GetFont();
	ft->GetLogFont(&logft);
	logft.lfHeight = CV_TO_I(logft.lfHeight * 1.2); // 增加20%，并转成整数
	logft.lfWidth = CV_TO_I(logft.lfWidth * 1.2);
	logft.lfWeight = FW_BOLD/* 0.8*/; // 700 表示粗体 
	//CFont ftt; // 加粗不好看 YYL
	//ftt.CreateFontIndirect(&logft);
	//MyTabCtrl.SetFont(&ftt);
	// 页眉高度
	CSize tabSize;
	tabSize.cx = 0;
	tabSize.cy = 30; 
	MyTabCtrl.SetItemSize(tabSize);
	// 子窗口的位置, 內边距
	CRect tabRect;
	MyTabCtrl.GetClientRect(tabRect); 
	//tabRect.DeflateRect(10, 10);
	tabRect.left += 7;
	tabRect.top += 39; // tabSize + 内边距
	tabRect.right -= 7;
	tabRect.bottom -= 7;
	for (int i = 0; i < MyTabCtrl.GetItemCount(); i++)
	{
		pDlg[i]->MoveWindow(tabRect);
	}

	int id = 0;
	MyTabCtrl.SetCurSel(id);
	ShowWnd(id);

	return TRUE;
}

void DlgMainUiDiag::ShowWnd(int id)
{
	BOOL bShow = FALSE;
	for (int i = 0; i < MyTabCtrl.GetItemCount(); i++)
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
		pDlg[id]->ShowWindow(SW_SHOWNA);
	}
}


void DlgMainUiDiag::OnShowWindow(BOOL bShow, UINT nStatus)
{
	CDialogBasEx::OnShowWindow(bShow, nStatus);
	if (bShow)
	{
		for (int i=0;i<MyTabCtrl.GetItemCount();i++)
		{
			if (i == MyTabCtrl.GetCurSel())
			{
				pDlg[i]->ShowWindow(SW_SHOW);
			}
		}		
	}
	else
	{
		for (int i=0;i<MyTabCtrl.GetItemCount();i++)
		{
			pDlg[i]->ShowWindow(SW_HIDE);
		}	
	}
}
