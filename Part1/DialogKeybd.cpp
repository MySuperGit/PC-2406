// DialogKeybd.cpp : implementation file
//

#include "stdafx.h"
#include "IC_Bond.h"
#include "DialogKeybd.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// DialogKeybd dialog


DialogKeybd::DialogKeybd(CWnd* pParent /*=NULL*/)
	: CDialogBasExt(DialogKeybd::IDD, pParent)
{
	//{{AFX_DATA_INIT(DialogKeybd)
	m_KeybData = _T("");
	//}}AFX_DATA_INIT

	KeybdPosX=680;
	KeybdPosY=400;

	m_bPass = FALSE;
}

void DialogKeybd::DoDataExchange(CDataExchange* pDX)
{
	//CDialogBasExt::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(DialogKeybd)
	/*DDX_Control(pDX, IDC_BUTTON_MRARR, m_BtnRArr);
	DDX_Control(pDX, IDC_BUTTON_MLARR, m_BtnLArr);
	DDX_Control(pDX, IDC_BUTTON_MDEL, m_BtnDel);
	DDX_Control(pDX, IDC_BUTTON_DOT, m_BtnDot);
	DDX_Control(pDX, IDC_BUTTON_MPLUS, m_BtnPlus);
	DDX_Control(pDX, IDC_BUTTON_M0, m_Btn0);
	DDX_Control(pDX, IDC_BUTTON_M9, m_Btn9);
	DDX_Control(pDX, IDC_BUTTON_M8, m_Btn8);
	DDX_Control(pDX, IDC_BUTTON_M7, m_Btn7);
	DDX_Control(pDX, IDC_BUTTON_M6, m_Btn6);
	DDX_Control(pDX, IDC_BUTTON_M5, m_Btn5);
	DDX_Control(pDX, IDC_BUTTON_M4, m_Btn4);
	DDX_Control(pDX, IDC_BUTTON_M3, m_Btn3);
	DDX_Control(pDX, IDC_BUTTON_M2, m_Btn2);
	DDX_Control(pDX, IDC_BUTTON_M1, m_Btn1);
	DDX_Control(pDX, IDC_BUTTON_OK, m_Btnok);
	DDX_Control(pDX, IDC_BUTTON_ESC, m_Btnesc);
	DDX_Text(pDX, IDC_EDIT1, m_KeybData);
	DDX_Text(pDX, IDC_EDIT2, m_KeybData2);*/
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(DialogKeybd, CDialogBasExt)
	//{{AFX_MSG_MAP(DialogKeybd)
	ON_BN_CLICKED(IDC_BUTTON_OK, OnButtonOk)
	ON_BN_CLICKED(IDC_BUTTON_ESC, OnButtonEsc)
	ON_BN_CLICKED(IDC_BUTTON_DOT, OnButtonDot)
	ON_BN_CLICKED(IDC_BUTTON_M1, OnButtonM1)
	ON_BN_CLICKED(IDC_BUTTON_M2, OnButtonM2)
	ON_BN_CLICKED(IDC_BUTTON_M3, OnButtonM3)
	ON_BN_CLICKED(IDC_BUTTON_M4, OnButtonM4)
	ON_BN_CLICKED(IDC_BUTTON_M5, OnButtonM5)
	ON_BN_CLICKED(IDC_BUTTON_M6, OnButtonM6)
	ON_BN_CLICKED(IDC_BUTTON_M7, OnButtonM7)
	ON_BN_CLICKED(IDC_BUTTON_M8, OnButtonM8)
	ON_BN_CLICKED(IDC_BUTTON_M9, OnButtonM9)
	ON_BN_CLICKED(IDC_BUTTON_M0, OnButtonM0)
	ON_BN_CLICKED(IDC_BUTTON_MPLUS, OnButtonMplus)
	ON_BN_CLICKED(IDC_BUTTON_MLARR, OnButtonMlarr)
	ON_BN_CLICKED(IDC_BUTTON_MRARR, OnButtonMrarr)
	ON_BN_CLICKED(IDC_BUTTON_MDEL, OnButtonMdel)
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDC_BTN_ADD_1, &DialogKeybd::OnBnClickedBtnAdd1)
	ON_BN_CLICKED(IDC_BTN_ADD_10, &DialogKeybd::OnBnClickedBtnAdd10)
	ON_BN_CLICKED(IDC_BTN_ADD_100, &DialogKeybd::OnBnClickedBtnAdd100)
	ON_BN_CLICKED(IDC_BTN_ADD_1000, &DialogKeybd::OnBnClickedBtnAdd1000)
	ON_BN_CLICKED(IDC_BTN_ADD_10000, &DialogKeybd::OnBnClickedBtnAdd10000)
	ON_BN_CLICKED(IDC_BTN_MINUS_1, &DialogKeybd::OnBnClickedBtnMinus1)
	ON_BN_CLICKED(IDC_BTN_MINUS_10, &DialogKeybd::OnBnClickedBtnMinus10)
	ON_BN_CLICKED(IDC_BTN_MINUS_100, &DialogKeybd::OnBnClickedBtnMinus100)
	ON_BN_CLICKED(IDC_BTN_MINUS_1000, &DialogKeybd::OnBnClickedBtnMinus1000)
	ON_BN_CLICKED(IDC_BTN_MINUS_10000, &DialogKeybd::OnBnClickedBtnMinus10000)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// DialogKeybd message handlers


BOOL DialogKeybd::OnInitDialog() 
{
	CDialog::OnInitDialog();
	ModifyStyle(WS_CAPTION, 0); // ÒÆ³ý±êÌâÀ¸

	m_BtnRArr.SubclassDlgItem(IDC_BUTTON_MRARR, this);
	m_BtnLArr.SubclassDlgItem(IDC_BUTTON_MLARR, this);
	m_BtnDel.SubclassDlgItem(IDC_BUTTON_MDEL, this);
	m_BtnDot.SubclassDlgItem(IDC_BUTTON_DOT, this);
	m_BtnPlus.SubclassDlgItem(IDC_BUTTON_MPLUS, this);
	m_Btn0.SubclassDlgItem(IDC_BUTTON_M0, this);
	m_Btn9.SubclassDlgItem(IDC_BUTTON_M9, this);
	m_Btn8.SubclassDlgItem(IDC_BUTTON_M8, this);
	m_Btn7.SubclassDlgItem(IDC_BUTTON_M7, this);
	m_Btn6.SubclassDlgItem(IDC_BUTTON_M6, this);
	m_Btn5.SubclassDlgItem(IDC_BUTTON_M5, this);
	m_Btn4.SubclassDlgItem(IDC_BUTTON_M4, this);
	m_Btn3.SubclassDlgItem(IDC_BUTTON_M3, this);
	m_Btn2.SubclassDlgItem(IDC_BUTTON_M2, this);
	m_Btn1.SubclassDlgItem(IDC_BUTTON_M1, this);
	m_Btnok.SubclassDlgItem(IDC_BUTTON_OK, this);
	m_Btnesc.SubclassDlgItem(IDC_BUTTON_ESC, this);


	GetDlgItem(IDC_EDIT1)->SetWindowText(m_KeybData);
	GetDlgItem(IDC_EDIT2)->SetWindowText(m_KeybData2);

	

	//MoveWindow(KeybdPosX, KeybdPosY, 370, 260);//300,380
	
	if (m_bPass)
	{
		MoveWindow(KeybdPosX, KeybdPosY, 380, 255);
		((CEdit*)GetDlgItem(IDC_EDIT1))->SetPasswordChar('*');
		//((CEdit*)GetDlgItem(IDC_EDIT1))->LimitText(6);
		m_KeybData = "";
		m_KeybData2 = "";
		UpdateData(FALSE);
		((CEdit*)GetDlgItem(IDC_EDIT1))->SetWindowTextA("");
		GetDlgItem(IDC_EDIT2)->SetWindowText("");
	}
	else
	{
		MoveWindow(KeybdPosX, KeybdPosY, 380, 360);
	}

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}



void DialogKeybd::OnButtonDot() 
{
	m_KeybData=m_KeybData+".";
	GetDlgItem(IDC_EDIT1)->SetWindowText(m_KeybData);
	//UpdateData(FALSE);
		
}


void DialogKeybd::OnButtonOk() 
{
	OnOK();
	if (m_KeybData.IsEmpty())
	{
		m_KeybData=m_KeybData2;
	}
}

void DialogKeybd::OnButtonEsc() 
{
	
	OnCancel();
	m_KeybData=m_KeybData2;
}

void DialogKeybd::OnButtonM1() 
{
	m_KeybData=m_KeybData+"1";
	GetDlgItem(IDC_EDIT1)->SetWindowText(m_KeybData);
	//UpdateData(FALSE);
}

void DialogKeybd::OnButtonM2() 
{
	m_KeybData=m_KeybData+"2";
	GetDlgItem(IDC_EDIT1)->SetWindowText(m_KeybData);
	//UpdateData(FALSE);
}

void DialogKeybd::OnButtonM3() 
{
	m_KeybData=m_KeybData+"3";
	GetDlgItem(IDC_EDIT1)->SetWindowText(m_KeybData);
	//UpdateData(FALSE);
}

void DialogKeybd::OnButtonM4() 
{
	m_KeybData=m_KeybData+"4";
	GetDlgItem(IDC_EDIT1)->SetWindowText(m_KeybData);
	//UpdateData(FALSE);
}

void DialogKeybd::OnButtonM5() 
{
	m_KeybData=m_KeybData+"5";
	GetDlgItem(IDC_EDIT1)->SetWindowText(m_KeybData);
	//UpdateData(FALSE);
}

void DialogKeybd::OnButtonM6() 
{
	m_KeybData=m_KeybData+"6";
	GetDlgItem(IDC_EDIT1)->SetWindowText(m_KeybData);
	//UpdateData(FALSE);
}

void DialogKeybd::OnButtonM7() 
{
	m_KeybData=m_KeybData+"7";
	GetDlgItem(IDC_EDIT1)->SetWindowText(m_KeybData);
	//UpdateData(FALSE);
}

void DialogKeybd::OnButtonM8() 
{
	m_KeybData=m_KeybData+"8";
	GetDlgItem(IDC_EDIT1)->SetWindowText(m_KeybData);
	//UpdateData(FALSE);
}

void DialogKeybd::OnButtonM9() 
{
	m_KeybData=m_KeybData+"9";
	GetDlgItem(IDC_EDIT1)->SetWindowText(m_KeybData);
	//UpdateData(FALSE);
}

void DialogKeybd::OnButtonM0() 
{
	m_KeybData=m_KeybData+"0";
	GetDlgItem(IDC_EDIT1)->SetWindowText(m_KeybData);
	//UpdateData(FALSE);
}

void DialogKeybd::OnButtonMplus() 
{
	if (m_KeybData.GetLength() <1)
	{
		m_KeybData.Insert(0,"-");
		
		GetDlgItem(IDC_EDIT1)->SetWindowText(m_KeybData);
		//UpdateData(FALSE);
		
		return;
		
	}
	if (m_KeybData[0] == '-')
	{
		m_KeybData.Delete(0);
	}
	else //if (m_KeybData[0] != '-')
	{
		m_KeybData.Insert(0,"-");
	}
	
	GetDlgItem(IDC_EDIT1)->SetWindowText(m_KeybData);
	//UpdateData(FALSE);
}

void DialogKeybd::OnButtonMlarr() 
{
	// TODO: Add your control notification handler code here
	
}

void DialogKeybd::OnButtonMrarr() 
{
	// TODO: Add your control notification handler code here
	
}

void DialogKeybd::OnButtonMdel() 
{
	m_KeybData.Delete(m_KeybData.GetLength()-1);
	GetDlgItem(IDC_EDIT1)->SetWindowText(m_KeybData);
	//UpdateData(FALSE);
}


void DialogKeybd::OnBnClickedBtnAdd1()
{
	int a = 0;
	if (m_KeybData.IsEmpty())
	{
		a = atoi(m_KeybData2);
	}
	else
	{
		a = atoi(m_KeybData);
	}
	a += 1;
	m_KeybData.Format("%d", a);
	GetDlgItem(IDC_EDIT1)->SetWindowText(m_KeybData);
}


void DialogKeybd::OnBnClickedBtnAdd10()
{
	int a = 0;
	if (m_KeybData.IsEmpty())
	{
		a = atoi(m_KeybData2);
	}
	else
	{
		a = atoi(m_KeybData);
	}
	a += 10;
	m_KeybData.Format("%d", a);
	GetDlgItem(IDC_EDIT1)->SetWindowText(m_KeybData);
}


void DialogKeybd::OnBnClickedBtnAdd100()
{
	int a = 0;
	if (m_KeybData.IsEmpty())
	{
		a = atoi(m_KeybData2);
	}
	else
	{
		a = atoi(m_KeybData);
	}
	a += 100;
	m_KeybData.Format("%d", a);
	GetDlgItem(IDC_EDIT1)->SetWindowText(m_KeybData);
}


void DialogKeybd::OnBnClickedBtnAdd1000()
{
	int a = 0;
	if (m_KeybData.IsEmpty())
	{
		a = atoi(m_KeybData2);
	}
	else
	{
		a = atoi(m_KeybData);
	}
	a += 1000;
	m_KeybData.Format("%d", a);
	GetDlgItem(IDC_EDIT1)->SetWindowText(m_KeybData);
}


void DialogKeybd::OnBnClickedBtnAdd10000()
{
	int a = 0;
	if (m_KeybData.IsEmpty())
	{
		a = atoi(m_KeybData2);
	}
	else
	{
		a = atoi(m_KeybData);
	}
	a += 10000;
	m_KeybData.Format("%d", a);
	GetDlgItem(IDC_EDIT1)->SetWindowText(m_KeybData);
}


void DialogKeybd::OnBnClickedBtnMinus1()
{
	int a = 0;
	if (m_KeybData.IsEmpty())
	{
		a = atoi(m_KeybData2);
	}
	else
	{
		a = atoi(m_KeybData);
	}
	a -= 1;
	m_KeybData.Format("%d", a);
	GetDlgItem(IDC_EDIT1)->SetWindowText(m_KeybData);
}


void DialogKeybd::OnBnClickedBtnMinus10()
{
	int a = 0;
	if (m_KeybData.IsEmpty())
	{
		a = atoi(m_KeybData2);
	}
	else
	{
		a = atoi(m_KeybData);
	}
	a -= 10;
	m_KeybData.Format("%d", a);
	GetDlgItem(IDC_EDIT1)->SetWindowText(m_KeybData);
}


void DialogKeybd::OnBnClickedBtnMinus100()
{
	int a = 0;
	if (m_KeybData.IsEmpty())
	{
		a = atoi(m_KeybData2);
	}
	else
	{
		a = atoi(m_KeybData);
	}
	a -= 100;
	m_KeybData.Format("%d", a);
	GetDlgItem(IDC_EDIT1)->SetWindowText(m_KeybData);
}


void DialogKeybd::OnBnClickedBtnMinus1000()
{
	int a = 0;
	if (m_KeybData.IsEmpty())
	{
		a = atoi(m_KeybData2);
	}
	else
	{
		a = atoi(m_KeybData);
	}
	a -= 1000;
	m_KeybData.Format("%d", a);
	GetDlgItem(IDC_EDIT1)->SetWindowText(m_KeybData);
}


void DialogKeybd::OnBnClickedBtnMinus10000()
{
	int a = 0;
	if (m_KeybData.IsEmpty())
	{
		a = atoi(m_KeybData2);
	}
	else
	{
		a = atoi(m_KeybData);
	}
	a -= 10000;
	m_KeybData.Format("%d", a);
	GetDlgItem(IDC_EDIT1)->SetWindowText(m_KeybData);
}