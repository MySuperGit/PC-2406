// DlgMsgBox.cpp : implementation file
//

#include "stdafx.h"
#include "ic_bond.h"
#include "DlgMsgBox.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// DlgMsgBox dialog


DlgMsgBox::DlgMsgBox(CWnd* pParent /*=NULL*/)
	: CDialogBasEx(DlgMsgBox::IDD, pParent)
{
	//{{AFX_DATA_INIT(DlgMsgBox)
	//}}AFX_DATA_INIT
	m_mode=OK_CAN_RED;
	strNote.Format("%s", ",按[确定]继续运行，按[取消]停止运行");	// ",按[确定]继续运行，按[取消]停止运行"
	//if (mBrush.GetSafeHandle())
	//{
	//	mBrush.DeleteObject();
	//}

	//mBrush.CreateSolidBrush(RGB(150, 211, 250));
}


void DlgMsgBox::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(DlgMsgBox)
	DDX_Control(pDX, IDOK, m_BtnOK);
	DDX_Control(pDX, IDCANCEL, m_BtnCancel);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(DlgMsgBox, CDialogBasEx)
	//{{AFX_MSG_MAP(DlgMsgBox)
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDOK, &DlgMsgBox::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &DlgMsgBox::OnBnClickedCancel)
	ON_WM_TIMER()
	ON_STN_CLICKED(IDC_STATIC_TXT, &DlgMsgBox::OnStnClickedStaticTxt)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// DlgMsgBox message handlers

BOOL DlgMsgBox::OnInitDialog() 
{
	CDialog::OnInitDialog();
	CenterWindow();
	//ModifyStyle(WS_CAPTION, 0); // 移除标题栏

	m_BtnOK.SetColor(CButtonST::BTNST_COLOR_BK_OUT, RGB(50, 200, 50), FALSE);
	m_BtnOK.SetColor(CButtonST::BTNST_COLOR_BK_FOCUS, RGB(50, 200, 50), FALSE);
	m_BtnOK.SetColor(CButtonST::BTNST_COLOR_BK_IN, RGB(50, 200, 50), FALSE);
	m_BtnOK.OffsetColor(CButtonST::BTNST_COLOR_BK_IN, 30, FALSE);
	m_BtnCancel.SetColor(CButtonST::BTNST_COLOR_BK_OUT, RGB(255, 99, 99), FALSE);
	m_BtnCancel.SetColor(CButtonST::BTNST_COLOR_BK_FOCUS, RGB(255, 99, 99), FALSE);
	m_BtnCancel.SetColor(CButtonST::BTNST_COLOR_BK_IN, RGB(255, 99, 99), FALSE);
	m_BtnCancel.OffsetColor(CButtonST::BTNST_COLOR_BK_IN, 30, FALSE);
	
	switch(m_mode)
	{
	case OK_CAN_RED:
		{
			GetDlgItem(IDC_STATIC_TXT)->SetWindowText(strTxt);
			d_run.LED_Red();
		}
		break;

	case OK_CAN_YEW:
		{
			GetDlgItem(IDC_STATIC_TXT)->SetWindowText(strTxt);
			d_run.LED_Yellow();
		}
		break;

	case OK_RED:
		{
			GetDlgItem(IDC_STATIC_TXT)->SetWindowText(strTxt);
			GetDlgItem(IDCANCEL)->ShowWindow(FALSE);
			GetDlgItem(IDCANCEL)->EnableWindow(FALSE);
			d_run.LED_Red();
		}
		break;

	case OK_YEW:
		{
			GetDlgItem(IDC_STATIC_TXT)->SetWindowText(strTxt);
			GetDlgItem(IDCANCEL)->ShowWindow(FALSE);
			GetDlgItem(IDCANCEL)->EnableWindow(FALSE);
			d_run.LED_Yellow();
		}
		break;

	case OK_ABORT:
		{
			GetDlgItem(IDC_STATIC_TXT)->SetWindowText(strTxt);
			GetDlgItem(IDCANCEL)->ShowWindow(FALSE);
			GetDlgItem(IDCANCEL)->EnableWindow(FALSE);
			d_run.LED_Red();
			SetTimer(1000,100,0);
		}
		break;

	case OK_CAN_INPUT_LC:
		{

			GetDlgItem(IDC_STATIC_TXT)->SetWindowText(strTxt);
			d_run.LED_Red();
			SetTimer(1001,5000,0);
		}
		break;
	case OK_CAN_STEP:
		{
			GetDlgItem(IDC_STATIC_TXT)->SetWindowText(strTxt);

			GetDlgItem(IDOK)->SetWindowText("下一步");
			GetDlgItem(IDCANCEL)->SetWindowText("退出");
		}
		break;
	}
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void DlgMsgBox::OnOK() 
{
	
	d_run.LED_Yellow();
	EndModalLoop(IDOK);
	
}

void DlgMsgBox::OnCancel() 
{	
	d_run.LED_Yellow();
	
	CDialogBasEx::OnCancel();
}

void DlgMsgBox::SetMode( CString str,MsgMode mode )
{
	strTxt = str;
	m_mode = mode;
}


void DlgMsgBox::OnBnClickedOk()
{
	d_run.LED_Yellow();

	CDialogBasEx::OnOK();
}

void DlgMsgBox::OnBnClickedCancel()
{
	d_run.LED_Yellow();

	CDialogBasEx::OnCancel();
}

void DlgMsgBox::OnTimer(UINT_PTR nIDEvent)
{
	if (1000 == nIDEvent)
	{
		if (!d_run.pInBit[IN_ABORT]->Get())
		{
			KillTimer(1000);
			OnBnClickedOk();
		}
	}
	else if (1001 == nIDEvent)
	{
		d_run.LED_Yellow();
	}
	CDialogBasEx::OnTimer(nIDEvent);
}

void DlgMsgBox::OnStnClickedStaticTxt()
{
	// TODO: 在此添加控件通知处理程序代码
}
