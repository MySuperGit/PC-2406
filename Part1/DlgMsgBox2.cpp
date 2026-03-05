// DlgMsgBox2.cpp : implementation file
//

#include "stdafx.h"
#include "ic_bond.h"
#include "DlgMsgBox2.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDlgMsgBox2 dialog


CDlgMsgBox2::CDlgMsgBox2(CWnd* pParent /*=NULL*/)
	: CDialogBasEx(CDlgMsgBox2::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDlgMsgBox2)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	m_mode=OK_RED;
}


void CDlgMsgBox2::DoDataExchange(CDataExchange* pDX)
{
	CDialogBasEx::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlgMsgBox2)
	DDX_Control(pDX, IDYES, m_BtnYes);
	DDX_Control(pDX, IDNO, m_BtnNO);
	DDX_Control(pDX, IDCANCEL, m_BtnCancel);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDlgMsgBox2, CDialogBasEx)
	//{{AFX_MSG_MAP(CDlgMsgBox2)
	ON_WM_PAINT()
	ON_BN_CLICKED(IDYES, OnYes)
	ON_BN_CLICKED(IDNO, OnNo)
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDCANCEL, &CDlgMsgBox2::OnBnClickedCancel)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgMsgBox2 message handlers

BOOL CDlgMsgBox2::OnInitDialog() 
{
	CDialog::OnInitDialog();
	//ModifyStyle(WS_CAPTION, 0); // ÒÆ³ý±êÌâÀ¸

	GetDlgItem(IDC_STATIC_TXT)->SetWindowText(strTxt);
	{
		switch(m_mode)
		{
		case OK_CAN_RED:
			{
				d_run.LED_Red();
			}
			break;

		case OK_CAN_YEW:
			{
				d_run.LED_Yellow();
			}
			break;

		case OK_RED:
			{
				GetDlgItem(IDCANCEL)->ShowWindow(FALSE);
				GetDlgItem(IDCANCEL)->EnableWindow(FALSE);
				d_run.LED_Red();
			}
			break;

		case OK_YEW:
			{
				GetDlgItem(IDCANCEL)->ShowWindow(FALSE);
				GetDlgItem(IDCANCEL)->EnableWindow(FALSE);
				d_run.LED_Yellow();
			}
			break;

		case OK_ABORT:
			{
				GetDlgItem(IDCANCEL)->ShowWindow(FALSE);
				GetDlgItem(IDCANCEL)->EnableWindow(FALSE);
				d_run.LED_Red();
				SetTimer(1000,100,0);
			}
			break;

		case OK_CAN_INPUT_LC:
			{
				d_run.LED_Red();
				SetTimer(1001,5000,0);
			}
			break;
		}
	}
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CDlgMsgBox2::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	
}

void CDlgMsgBox2::OnYes() 
{
	d_run.LED_Yellow();
	EndModalLoop(IDYES);
	
}

void CDlgMsgBox2::OnNo() 
{
	d_run.LED_Yellow();
	EndModalLoop(IDNO);
}

void CDlgMsgBox2::OnCancel() 
{
	d_run.LED_Yellow();
	EndModalLoop(IDCANCEL);	
}


void CDlgMsgBox2::SetMode( CString str,MsgMode mode )
{
	strTxt = str;
	m_mode = mode;
}

void CDlgMsgBox2::OnBnClickedCancel()
{
	OnCancel();
}