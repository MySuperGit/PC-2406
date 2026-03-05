// DlgUIParaPick.cpp : implementation file
//

#include "stdafx.h"
#include "ic_bond.h"
#include "DlgUIParaPick.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// DlgUIParaPick dialog

DlgUIParaPick::DlgUIParaPick(CWnd* pParent /*=NULL*/)
	: CDialogBasEx(DlgUIParaPick::IDD, pParent)
{
	//{{AFX_DATA_INIT(DlgUIParaPick)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void DlgUIParaPick::DoDataExchange(CDataExchange* pDX)
{
	CDialogBasEx::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(DlgUIParaPick)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(DlgUIParaPick, CDialogBasEx)
	//{{AFX_MSG_MAP(DlgUIParaPick)
	ON_WM_PAINT()
	ON_WM_SHOWWINDOW()

	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// DlgUIParaPick message handlers

BOOL DlgUIParaPick::OnInitDialog() 
{
	CDialog::OnInitDialog();

	int EditID[] = {
		IDC_EDIT_PK1,IDC_EDIT_PK2,IDC_EDIT_PK3,IDC_EDIT_PK4,IDC_EDIT_PK5,
		IDC_EDIT_PK6,IDC_EDIT_PK7,IDC_EDIT_PK8,IDC_EDIT_PK9,IDC_EDIT_PK10,
		IDC_EDIT_PK11,IDC_EDIT_PK12,IDC_EDIT_PK13,IDC_EDIT_PK14,IDC_EDIT_PK15,
		IDC_EDIT_PK16,IDC_EDIT_PK17,IDC_EDIT_PK18,IDC_EDIT_PK19,IDC_EDIT_PK20,
		IDC_EDIT_PK21,IDC_EDIT_PK22,IDC_EDIT_PK23,IDC_EDIT_PK24,IDC_EDIT_PK25,
		IDC_EDIT_PK26,IDC_EDIT_PK27,IDC_EDIT_PK28,IDC_EDIT_PK29,IDC_EDIT_PK30,
		IDC_EDIT_PK31,IDC_EDIT_PK32,IDC_EDIT_PK33,IDC_EDIT_PK34,IDC_EDIT_PK35,
		IDC_EDIT_PK36,IDC_EDIT_PK37,IDC_EDIT_PK38,IDC_EDIT_PK39,IDC_EDIT_PK40
	};

	int nMin=-1,nVal=0,nMax = 10000000;

	for (int i=0;i<MACH_DELAY_END-MACH_DELAY_START-1;i++)
	{
		m_Edit[i].SubclassDlgItem(EditID[i],this);

		m_Edit[i].InitVal(nVal);
		m_Edit[i].SetParams(nMax,nMin);
	}

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void DlgUIParaPick::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	
	// TODO: Add your message handler code here
	
	// Do not call CDialog::OnPaint() for painting messages
}


void DlgUIParaPick::OnShowWindow(BOOL bShow, UINT nStatus) 
{
	CDialog::OnShowWindow(bShow, nStatus);

	if (bShow)
	{
		for (int i=0;i<MACH_DELAY_END-MACH_DELAY_START-1;i++)
		{
			m_Edit[i].InitVal(g_MachDat.GetPara((MachID)(MACH_DELAY_START+i+1)));
		}
	}
	else
	{
		for (int i=0;i<MACH_DELAY_END-MACH_DELAY_START-1;i++)
		{
			g_MachDat.SetPara((MachID)(MACH_DELAY_START+i+1),m_Edit[i].GetNval());
		}	

		g_MachDat.Save();
	}
	
}