// DlgUiDiagMtrIO.cpp : implementation file
//

#include "stdafx.h"
#include "ic_bond.h"
#include "DlgUiDiagMtrIO.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// DlgUiDiagMtrIO dialog


DlgUiDiagMtrIO::DlgUiDiagMtrIO(CWnd* pParent /*=NULL*/)
	: CDialogBasEx(DlgUiDiagMtrIO::IDD, pParent)
{
	//{{AFX_DATA_INIT(DlgUiDiagMtrIO)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void DlgUiDiagMtrIO::DoDataExchange(CDataExchange* pDX)
{
	CDialogBasEx::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(DlgUiDiagMtrIO)

	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(DlgUiDiagMtrIO, CDialogBasEx)
	//{{AFX_MSG_MAP(DlgUiDiagMtrIO)
	ON_WM_PAINT()
	ON_WM_SHOWWINDOW()
	ON_WM_TIMER()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// DlgUiDiagMtrIO message handlers

BOOL DlgUiDiagMtrIO::OnInitDialog() 
{
	CDialog::OnInitDialog();

	int outid[MAX_CARD*16] =
	{
		IDC_CHECK_O1,IDC_CHECK_O2,IDC_CHECK_O3,IDC_CHECK_O4,IDC_CHECK_O5,IDC_CHECK_O6,IDC_CHECK_O7,IDC_CHECK_O8,
		IDC_CHECK_O9,IDC_CHECK_O10,IDC_CHECK_O11,IDC_CHECK_O12,IDC_CHECK_O13,IDC_CHECK_O14,IDC_CHECK_O15,IDC_CHECK_O16,	
		IDC_CHECK_O17,IDC_CHECK_O18,IDC_CHECK_O19,IDC_CHECK_O20,IDC_CHECK_O21,IDC_CHECK_O22,IDC_CHECK_O23,IDC_CHECK_O24,
		IDC_CHECK_O25,IDC_CHECK_O26,IDC_CHECK_O27,IDC_CHECK_O28,IDC_CHECK_O29,IDC_CHECK_O30,IDC_CHECK_O31,IDC_CHECK_O32,
		IDC_CHECK_O33,IDC_CHECK_O34,IDC_CHECK_O35,IDC_CHECK_O36,IDC_CHECK_O37,IDC_CHECK_O38,IDC_CHECK_O39,IDC_CHECK_O40,
		IDC_CHECK_O41,IDC_CHECK_O42,IDC_CHECK_O43,IDC_CHECK_O44,IDC_CHECK_O45,IDC_CHECK_O46,IDC_CHECK_O47,IDC_CHECK_O48,
		IDC_CHECK_O49,IDC_CHECK_O50,IDC_CHECK_O51,IDC_CHECK_O52,IDC_CHECK_O53,IDC_CHECK_O54,IDC_CHECK_O55,IDC_CHECK_O56,
		IDC_CHECK_O57,IDC_CHECK_O58,IDC_CHECK_O59,IDC_CHECK_O60,IDC_CHECK_O61,IDC_CHECK_O62,IDC_CHECK_O63,IDC_CHECK_O64,
	};

	for (int i=0;i<MAX_CARD*16;i++)
	{
		m_BtnCheckOut[i].SubclassDlgItem(outid[i],this);
		m_BtnCheckOut[i].Init(d_run.pOutBit[i]);
	}
	
	return TRUE;
}

void DlgUiDiagMtrIO::OnPaint() 
{
	CPaintDC dc(this);
}

void DlgUiDiagMtrIO::OnShowWindow(BOOL bShow, UINT nStatus) 
{
	CDialog::OnShowWindow(bShow, nStatus);
	if (bShow)
	{
		for (int i=0;i<MAX_CARD*16;i++)
		{
			m_BtnCheckOut[i].Refresh();
		}		
	}
}


void DlgUiDiagMtrIO::OnTimer(UINT nIDEvent) 
{

	CDialogBasEx::OnTimer(nIDEvent);
}
