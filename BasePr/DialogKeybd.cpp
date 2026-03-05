// DialogKeybd.cpp : 实现文件
//

#include "stdafx.h"
#include "BasePr.h"
#include "DialogKeybd.h"
#include "afxdialogex.h"


// DialogKeybd 对话框

//IMPLEMENT_DYNAMIC(DialogKeybd, CDialogBasExt)


	DialogKeybd::DialogKeybd(CWnd* pParent /*=NULL*/)
	: CDialogBasExt(DialogKeybd::IDD, pParent)
{
	//{{AFX_DATA_INIT(DialogKeybd)
	m_KeybData = _T("");
	//}}AFX_DATA_INIT

	KeybdPosX=680;
	KeybdPosY=400;
}


void DialogKeybd::DoDataExchange(CDataExchange* pDX)
{
	CDialogBasExt::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(DialogKeybd)
	DDX_Control(pDX, IDC_BUTTON_MRARR, m_BtnRArr);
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
	DDX_Text(pDX, IDC_EDIT2, m_KeybData2);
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
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// DialogKeybd message handlers


BOOL DialogKeybd::OnInitDialog() 
{
	CDialogBasExt::OnInitDialog();

	// TODO: Add extra initialization here
	MoveWindow(KeybdPosX, KeybdPosY, 392, 250);//300,380

	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}



void DialogKeybd::OnButtonDot() 
{
	m_KeybData=m_KeybData+".";
	UpdateData(FALSE);

}


void DialogKeybd::OnButtonOk() 
{
	// TODO: Add your control notification handler code here
	OnOK();
	if (m_KeybData.IsEmpty())
	{
		m_KeybData=m_KeybData2;
	}
}

void DialogKeybd::OnButtonEsc() 
{
	// TODO: Add your control notification handler code here

	OnOK();
	m_KeybData=m_KeybData2;
}

void DialogKeybd::OnButtonM1() 
{
	m_KeybData=m_KeybData+"1";
	UpdateData(FALSE);
}

void DialogKeybd::OnButtonM2() 
{
	m_KeybData=m_KeybData+"2";
	UpdateData(FALSE);
}

void DialogKeybd::OnButtonM3() 
{
	m_KeybData=m_KeybData+"3";
	UpdateData(FALSE);
}

void DialogKeybd::OnButtonM4() 
{
	m_KeybData=m_KeybData+"4";
	UpdateData(FALSE);
}

void DialogKeybd::OnButtonM5() 
{
	m_KeybData=m_KeybData+"5";
	UpdateData(FALSE);
}

void DialogKeybd::OnButtonM6() 
{
	m_KeybData=m_KeybData+"6";
	UpdateData(FALSE);
}

void DialogKeybd::OnButtonM7() 
{
	m_KeybData=m_KeybData+"7";
	UpdateData(FALSE);
}

void DialogKeybd::OnButtonM8() 
{
	m_KeybData=m_KeybData+"8";
	UpdateData(FALSE);	
}

void DialogKeybd::OnButtonM9() 
{
	m_KeybData=m_KeybData+"9";
	UpdateData(FALSE);
}

void DialogKeybd::OnButtonM0() 
{
	m_KeybData=m_KeybData+"0";
	UpdateData(FALSE);
}

void DialogKeybd::OnButtonMplus() 
{
	if (m_KeybData.GetLength() <1)
	{
		m_KeybData.Insert(0,"-");

		UpdateData(FALSE);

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

	UpdateData(FALSE);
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
	UpdateData(FALSE);
}
