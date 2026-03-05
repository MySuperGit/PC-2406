// DlgSysTime.cpp : implementation file
//

#include "stdafx.h"
#include "ic_bond.h"
#include "DlgSysTime.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// DlgSysTime dialog


DlgSysTime::DlgSysTime(CWnd* pParent /*=NULL*/)
	: CDialogBasEx(DlgSysTime::IDD, pParent)
{
	//{{AFX_DATA_INIT(DlgSysTime)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void DlgSysTime::DoDataExchange(CDataExchange* pDX)
{
	CDialogBasEx::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(DlgSysTime)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(DlgSysTime, CDialogBasEx)
	//{{AFX_MSG_MAP(DlgSysTime)
	ON_WM_SHOWWINDOW()
	ON_WM_PAINT()
	ON_WM_TIMER()
	//}}AFX_MSG_MAP
	ON_STN_CLICKED(IDC_STATIC_VERSION, &DlgSysTime::OnStnClickedStaticVersion)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// DlgSysTime message handlers


CString DlgSysTime::GetCompileDateTime()
{
	const char* szEnglishMonth[12] = {
		"Jan","Feb","Mar","Apr","May","Jun",
		"Jul","Aug","Sep","Oct","Nov","Dec" };

	CString strRet;
	char szTmpDate[100] = { 0 };
	char szTmpTime[100] = { 0 };
	char szMonth[10] = { 0 };
	wchar_t szDateTime[250] = { 0 };
	int iYear, iMonth, iDay;
	int iHour, iMin, iSec;

	//获取编译日期、时间 
	sprintf_s(szTmpDate, "%s", __DATE__); //"Sep 18 2010" 
	sprintf_s(szTmpTime, "%s", __TIME__); //"10:59:19" 

	memcpy(szMonth, szTmpDate, 3);
	for (int i = 0; i < 12; i++)
	{
		if (strncmp(szMonth, szEnglishMonth[i], 3) == 0)
		{
			iMonth = i + 1;
			break;
		}
	}
	memset(szMonth, 0, 10);
	memcpy(szMonth, szTmpDate + 4, 2);
	iDay = atoi(szMonth);

	memset(szMonth, 0, 10);
	memcpy(szMonth, szTmpDate + 7, 4);
	iYear = atoi(szMonth) - 2000;

	memset(szMonth, 0, 10);
	memcpy(szMonth, szTmpTime, 2);
	iHour = atoi(szMonth);

	memset(szMonth, 0, 10);
	memcpy(szMonth, szTmpTime + 3, 2);
	iMin = atoi(szMonth);

	memset(szMonth, 0, 10);
	memcpy(szMonth, szTmpTime + 6, 2);
	iSec = atoi(szMonth);

	strRet.Format(_T("VER:2.%d%02d%02d-%02d%02d"), iYear, iMonth, iDay, iHour, iMin);

	return strRet;
}

BOOL DlgSysTime::OnInitDialog() 
{
	CDialogBasEx::OnInitDialog();
	
	// TODO: Add extra initialization here
	GetDlgItem(IDC_STATIC_VERSION)->SetWindowText(GetCompileDateTime());


	SetTimer(9991,100,0);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void DlgSysTime::OnShowWindow(BOOL bShow, UINT nStatus) 
{
	CDialogBasEx::OnShowWindow(bShow, nStatus);
	
	// TODO: Add your message handler code here
	
}

void DlgSysTime::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	
	// TODO: Add your message handler code here
	
	// Do not call CDialog::OnPaint() for painting messages
}

void DlgSysTime::OnTimer(UINT nIDEvent) 
{
	// TODO: Add your message handler code here and/or call default
	if (nIDEvent==9991)
	{
	
		tm = CTime::GetCurrentTime();
		str = tm.Format("DATE:%Y-%m-%d\rTIME:%X");
		GetDlgItem(IDC_STATIC_SYSTIME)->SetWindowText(str);
	}
	
	CDialogBasEx::OnTimer(nIDEvent);
}

void DlgSysTime::OnStnClickedStaticVersion()
{
	// TODO: 在此添加控件通知处理程序代码
}
