// DlgSaveAs.cpp : implementation file
//

#include "stdafx.h"
#include "ic_bond.h"
#include "DlgSaveAs.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// DlgSaveAs dialog


DlgSaveAs::DlgSaveAs(CWnd* pParent /*=NULL*/)
	: CDialogBasEx(DlgSaveAs::IDD, pParent)
{
	//{{AFX_DATA_INIT(DlgSaveAs)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	memset(stname,0,MAX_PATH);
}


void DlgSaveAs::DoDataExchange(CDataExchange* pDX)
{
	CDialogBasEx::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(DlgSaveAs)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(DlgSaveAs, CDialogBasEx)
	//{{AFX_MSG_MAP(DlgSaveAs)
	ON_WM_PAINT()
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDCANCEL, &DlgSaveAs::OnBnClickedCancel)
	ON_BN_CLICKED(IDOK, &DlgSaveAs::OnBnClickedOk)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// DlgSaveAs message handlers

BOOL DlgSaveAs::OnInitDialog() 
{
	CDialog::OnInitDialog();

	mBtnOK.SubclassDlgItem(IDOK,this);
	mBtnCancel.SubclassDlgItem(IDCANCEL,this);
	
	mEditName.SubclassDlgItem(IDC_EDIT_PRG,this);
	mEditName.fEditType=2;
	mEditName.InitVal("0");
	
	mEditDesc.SubclassDlgItem(IDC_EDIT_DESC1,this);
	mEditDesc.fEditType=2;
	mEditDesc.InitVal("0");
	
	SetDlgItemText(IDC_EDIT_PRG,stname);
	SetDlgItemText(IDC_EDIT_DESC1,stDesc1);	

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}


void DlgSaveAs::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	
	// TODO: Add your message handler code here
	
	// Do not call CDialog::OnPaint() for painting messages
}

void DlgSaveAs::OnOK() 
{
	CString st;
	CString st4;
	GetDlgItemText(IDC_EDIT_PRG,st);
	GetDlgItemText(IDC_EDIT_DESC1,st4);

	int rt = atoi(st);
	if (rt<=0)
	{
		return ;
	}
	CString st3;
	int oldid = theApp.cur_prg;
	theApp.cur_prg = rt;

	if (st4.GetLength() > 0)
	{
		g_ProgDataBd.SetName(st4.GetBuffer(st4.GetLength()));
		g_ProgDataBd_B.SetName(st4.GetBuffer(st4.GetLength()));
		g_ProgDataWf1.SetName(st4.GetBuffer(st4.GetLength()));
		g_ProgDataWf_B.SetName(st4.GetBuffer(st4.GetLength()));
		g_ProgDataEp.SetName(st4.GetBuffer(st4.GetLength()));
		g_ProgBdRc.SetName(st4.GetBuffer(st4.GetLength()));
	}

	theApp.SaveProg(theApp.cur_prg);
	g_Log.LogShow(st+"保存程式");
	theApp.cur_prg=oldid;

	g_Log.LogShow("程式另存为:"+st);	
	CDialog::OnOK();
}


void DlgSaveAs::OnBnClickedCancel()
{
	OnCancel();
}


void DlgSaveAs::OnBnClickedOk()
{
	OnOK();
}
