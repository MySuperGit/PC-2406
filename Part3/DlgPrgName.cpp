// DlgPrgName.cpp : implementation file
//

#include "stdafx.h"
#include "ic_bond.h"
#include "DlgPrgName.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// DlgPrgName dialog


DlgPrgName::DlgPrgName(CWnd* pParent /*=NULL*/)
	: CDialogBasEx(DlgPrgName::IDD, pParent)
{
	//{{AFX_DATA_INIT(DlgPrgName)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT

	
	memset(stname,0,MAX_PATH);
	memset(stDesc1,0,MAX_PATH);
}


void DlgPrgName::DoDataExchange(CDataExchange* pDX)
{
	CDialogBasEx::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(DlgPrgName)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(DlgPrgName, CDialogBasEx)
	//{{AFX_MSG_MAP(DlgPrgName)
	ON_WM_PAINT()
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDOK, &DlgPrgName::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &DlgPrgName::OnBnClickedCancel)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// DlgPrgName message handlers

BOOL DlgPrgName::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	
	mBtnOK.SubclassDlgItem(IDOK,this);
	mBtnCancel.SubclassDlgItem(IDCANCEL,this);

	mEditName.SubclassDlgItem(IDC_EDIT_PRG,this);
	mEditName.fEditType=2;
	mEditName.InitVal("0");
//	mEditName.SetParams(-50000000000,500000000000);
	
	mEditDesc.SubclassDlgItem(IDC_EDIT_DESC1,this);
	mEditDesc.fEditType=2;
	mEditDesc.InitVal("0");
//	mEditDesc.SetParams(-50000000000,500000000000);

	SetDlgItemText(IDC_EDIT_PRG,stname);
	SetDlgItemText(IDC_EDIT_DESC1,stDesc1);	
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void DlgPrgName::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	
	// TODO: Add your message handler code here
	
	// Do not call CDialog::OnPaint() for painting messages
}

void DlgPrgName::OnOK() 
{
	
	CString st;
	CString st4;
	GetDlgItemText(IDC_EDIT_PRG,st);
	GetDlgItemText(IDC_EDIT_DESC1,st4);

	memset(stname,0,MAX_PATH);
	memset(stDesc1,0,MAX_PATH);

	sprintf(stname,"%s",st.GetBuffer(st.GetLength()));
	sprintf(stDesc1,"%s",st4.GetBuffer(st4.GetLength()));

	int prg = atoi(st);
	g_MachDat.SetPara(id_cur_prg,prg);
	g_ProgDataBd.SetPrgID(prg);
	g_ProgDataBd.Empty();
	g_ProgDataEp.SetPrgID(prg);
	g_ProgDataEp.Empty();

	g_ProgDataBd.SetName(st4.GetBuffer(st4.GetLength()));
	g_ProgDataBd_B.SetName(st4.GetBuffer(st4.GetLength()));
	g_ProgDataWf1.SetName(st4.GetBuffer(st4.GetLength()));
	g_ProgDataWf_B.SetName(st4.GetBuffer(st4.GetLength()));
	g_ProgDataEp.SetName(st4.GetBuffer(st4.GetLength()));
	g_ProgBdRc.SetName(st4.GetBuffer(st4.GetLength()));
	
	g_ProgDataBd.Save();
	g_ProgDataBd_B.Save();
	g_ProgDataEp.Save();
	g_ProgDataWf1.Save();
	g_ProgDataWf_B.Save();
	g_ProgBdRc.Save();


	CDialog::OnOK();
}


void DlgPrgName::OnBnClickedOk()
{
	OnOK();
}


void DlgPrgName::OnBnClickedCancel()
{
	CDialog::OnCancel();
}