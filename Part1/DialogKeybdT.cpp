// DialogKeybdT.cpp : implementation file
//

#include "stdafx.h"
#include "IC_Bond.h"
#include "DialogKeybdT.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// DialogKeybdT dialog


DialogKeybdT::DialogKeybdT(CWnd* pParent /*=NULL*/)
	: CDialogBasExt(DialogKeybdT::IDD, pParent)
{
	//{{AFX_DATA_INIT(DialogKeybdT)
	m_KeybData = _T("");
	//}}AFX_DATA_INIT
	KeybdPosX=680;
	KeybdPosY=400;
}


void DialogKeybdT::DoDataExchange(CDataExchange* pDX)
{
	CDialogBasExt::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(DialogKeybdT)
	DDX_Text(pDX, IDC_EDIT1, m_KeybData);
	DDX_Control(pDX, IDC_BUTTON_OK, m_Btnok);
	DDX_Control(pDX, IDC_BUTTON_ESC, m_Btnesc);

	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(DialogKeybdT, CDialogBasExt)
	//{{AFX_MSG_MAP(DialogKeybdT)
	ON_BN_CLICKED(IDC_BUTTON_OK, OnButtonOk)
	ON_BN_CLICKED(IDC_BUTTON_ESC, OnButtonEsc)
	ON_BN_CLICKED(IDC_BUTTON_LARR, OnButtonLarr)
	ON_BN_CLICKED(IDC_BUTTON_RARR, OnButtonRarr)
	ON_BN_CLICKED(IDC_BUTTON_NDEL, OnButtonNdel)
	ON_BN_CLICKED(IDC_BUTTON_N0, OnButtonN0)
	ON_BN_CLICKED(IDC_BUTTON_N1, OnButtonN1)
	ON_BN_CLICKED(IDC_BUTTON_N2, OnButtonN2)
	ON_BN_CLICKED(IDC_BUTTON_N3, OnButtonN3)
	ON_BN_CLICKED(IDC_BUTTON_N4, OnButtonN4)
	ON_BN_CLICKED(IDC_BUTTON_N5, OnButtonN5)
	ON_BN_CLICKED(IDC_BUTTON_N6, OnButtonN6)
	ON_BN_CLICKED(IDC_BUTTON_N7, OnButtonN7)
	ON_BN_CLICKED(IDC_BUTTON_N8, OnButtonN8)
	ON_BN_CLICKED(IDC_BUTTON_N9, OnButtonN9)
	ON_BN_CLICKED(IDC_BUTTON_NA, OnButtonNa)
	ON_BN_CLICKED(IDC_BUTTON_NB, OnButtonNb)
	ON_BN_CLICKED(IDC_BUTTON_NC, OnButtonNc)
	ON_BN_CLICKED(IDC_BUTTON_ND, OnButtonNd)
	ON_BN_CLICKED(IDC_BUTTON_NE, OnButtonNe)
	ON_BN_CLICKED(IDC_BUTTON_NF, OnButtonNf)
	ON_BN_CLICKED(IDC_BUTTON_NG, OnButtonNg)
	ON_BN_CLICKED(IDC_BUTTON_NH, OnButtonNh)
	ON_BN_CLICKED(IDC_BUTTON_NI, OnButtonNi)
	ON_BN_CLICKED(IDC_BUTTON_NJ, OnButtonNj)
	ON_BN_CLICKED(IDC_BUTTON_NK, OnButtonNk)
	ON_BN_CLICKED(IDC_BUTTON_NL, OnButtonNl)
	ON_BN_CLICKED(IDC_BUTTON_NM, OnButtonNm)
	ON_BN_CLICKED(IDC_BUTTON_NN, OnButtonNn)
	ON_BN_CLICKED(IDC_BUTTON_NO, OnButtonNo)
	ON_BN_CLICKED(IDC_BUTTON_NP, OnButtonNp)
	ON_BN_CLICKED(IDC_BUTTON_NQ, OnButtonNq)
	ON_BN_CLICKED(IDC_BUTTON_NR, OnButtonNr)
	ON_BN_CLICKED(IDC_BUTTON_NS, OnButtonNs)
	ON_BN_CLICKED(IDC_BUTTON_NT, OnButtonNt)
	ON_BN_CLICKED(IDC_BUTTON_NU, OnButtonNu)
	ON_BN_CLICKED(IDC_BUTTON_NV, OnButtonNv)
	ON_BN_CLICKED(IDC_BUTTON_NW, OnButtonNw)
	ON_BN_CLICKED(IDC_BUTTON_NX, OnButtonNx)
	ON_BN_CLICKED(IDC_BUTTON_NY, OnButtonNy)
	ON_BN_CLICKED(IDC_BUTTON_NZ, OnButtonNz)
	ON_BN_CLICKED(IDC_BUTTON_NDOT, OnButtonNdot)
	ON_BN_CLICKED(IDC_BUTTON_NPN, OnButtonNpn)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// DialogKeybdT message handlers

BOOL DialogKeybdT::OnInitDialog() 
{
	CDialogBasExt::OnInitDialog();

	mBtnLarr.SubclassDlgItem(IDC_BUTTON_LARR,this),
	mBtnRarr.SubclassDlgItem(IDC_BUTTON_RARR,this),
	mBtnNdel.SubclassDlgItem(IDC_BUTTON_NDEL,this),
	mBtnN0.SubclassDlgItem(IDC_BUTTON_N0,this),
	mBtnN1.SubclassDlgItem(IDC_BUTTON_N1,this),
	mBtnN2.SubclassDlgItem(IDC_BUTTON_N2,this),
	mBtnN3.SubclassDlgItem(IDC_BUTTON_N3,this),
	mBtnN4.SubclassDlgItem(IDC_BUTTON_N4,this),
	mBtnN5.SubclassDlgItem(IDC_BUTTON_N5,this),
	mBtnN6.SubclassDlgItem(IDC_BUTTON_N6,this),
	mBtnN7.SubclassDlgItem(IDC_BUTTON_N7,this),
	mBtnN8.SubclassDlgItem(IDC_BUTTON_N8,this),
	mBtnN9.SubclassDlgItem(IDC_BUTTON_N9,this),
	mBtnNa.SubclassDlgItem(IDC_BUTTON_NA,this),
	mBtnNb.SubclassDlgItem(IDC_BUTTON_NB,this),
	mBtnNc.SubclassDlgItem(IDC_BUTTON_NC,this),
	mBtnNd.SubclassDlgItem(IDC_BUTTON_ND,this),
	mBtnNe.SubclassDlgItem(IDC_BUTTON_NE,this),
	mBtnNf.SubclassDlgItem(IDC_BUTTON_NF,this),
	mBtnNg.SubclassDlgItem(IDC_BUTTON_NG,this),
	mBtnNh.SubclassDlgItem(IDC_BUTTON_NH,this),
	mBtnNi.SubclassDlgItem(IDC_BUTTON_NI,this),
	mBtnNj.SubclassDlgItem(IDC_BUTTON_NJ,this),
	mBtnNk.SubclassDlgItem(IDC_BUTTON_NK,this),
	mBtnNl.SubclassDlgItem(IDC_BUTTON_NL,this),
	mBtnNm.SubclassDlgItem(IDC_BUTTON_NM,this),
	mBtnNn.SubclassDlgItem(IDC_BUTTON_NN,this),
	mBtnNo.SubclassDlgItem(IDC_BUTTON_NO,this),
	mBtnNp.SubclassDlgItem(IDC_BUTTON_NP,this),
	mBtnNq.SubclassDlgItem(IDC_BUTTON_NQ,this),
	mBtnNr.SubclassDlgItem(IDC_BUTTON_NR,this),
	mBtnNs.SubclassDlgItem(IDC_BUTTON_NS,this),
	mBtnNt.SubclassDlgItem(IDC_BUTTON_NT,this),
	mBtnNu.SubclassDlgItem(IDC_BUTTON_NU,this),
	mBtnNv.SubclassDlgItem(IDC_BUTTON_NV,this),
	mBtnNw.SubclassDlgItem(IDC_BUTTON_NW,this),
	mBtnNx.SubclassDlgItem(IDC_BUTTON_NX,this),
	mBtnNy.SubclassDlgItem(IDC_BUTTON_NY,this),
	mBtnNz.SubclassDlgItem(IDC_BUTTON_NZ,this),
	mBtnNdot.SubclassDlgItem(IDC_BUTTON_NDOT,this),
	mBtnNpn.SubclassDlgItem(IDC_BUTTON_NPN,this);
	
	ModifyStyle(WS_CAPTION, 0); // ÒÆ³ý±êÌâÀ¸

	// TODO: Add extra initialization here
	//MoveWindow(KeybdPosX, KeybdPosY, 300, 380);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void DialogKeybdT::OnButtonOk() 
{
	// TODO: Add your control notification handler code here
	OnOK();
}

void DialogKeybdT::OnButtonEsc() 
{
	// TODO: Add your control notification handler code here
	
	OnOK();
	m_KeybData=m_KeybData2;
}



void DialogKeybdT::OnButtonLarr() 
{

	
}

void DialogKeybdT::OnButtonRarr() 
{

	
}

void DialogKeybdT::OnButtonNdel() 
{
	m_KeybData.Delete(m_KeybData.GetLength()-1);
	UpdateData(FALSE);
	
}

void DialogKeybdT::OnButtonN0() 
{
	m_KeybData=m_KeybData+"0";
	UpdateData(FALSE);
	
}

void DialogKeybdT::OnButtonN1() 
{
	m_KeybData=m_KeybData+"1";
	UpdateData(FALSE);
	
}

void DialogKeybdT::OnButtonN2() 
{
	m_KeybData=m_KeybData+"2";
	UpdateData(FALSE);
	
}

void DialogKeybdT::OnButtonN3() 
{
	m_KeybData=m_KeybData+"3";
	UpdateData(FALSE);
	
}

void DialogKeybdT::OnButtonN4() 
{
	m_KeybData=m_KeybData+"4";
	UpdateData(FALSE);
}

void DialogKeybdT::OnButtonN5() 
{
	m_KeybData=m_KeybData+"5";
	UpdateData(FALSE);
}

void DialogKeybdT::OnButtonN6() 
{
	m_KeybData=m_KeybData+"6";
	UpdateData(FALSE);
}

void DialogKeybdT::OnButtonN7() 
{
	m_KeybData=m_KeybData+"7";
	UpdateData(FALSE);
}

void DialogKeybdT::OnButtonN8() 
{
	m_KeybData=m_KeybData+"8";
	UpdateData(FALSE);
}

void DialogKeybdT::OnButtonN9() 
{
	m_KeybData=m_KeybData+"9";
	UpdateData(FALSE);
}

void DialogKeybdT::OnButtonNa() 
{
	m_KeybData=m_KeybData+"A";
	UpdateData(FALSE);
}

void DialogKeybdT::OnButtonNb() 
{
	m_KeybData=m_KeybData+"B";
	UpdateData(FALSE);
	
}

void DialogKeybdT::OnButtonNc() 
{
	m_KeybData=m_KeybData+"C";
	UpdateData(FALSE);
	
}

void DialogKeybdT::OnButtonNd() 
{
	m_KeybData=m_KeybData+"D";
	UpdateData(FALSE);
	
}

void DialogKeybdT::OnButtonNe() 
{
	m_KeybData=m_KeybData+"E";
	UpdateData(FALSE);
	
}

void DialogKeybdT::OnButtonNf() 
{
	m_KeybData=m_KeybData+"F";
	UpdateData(FALSE);
	
}

void DialogKeybdT::OnButtonNg() 
{
	m_KeybData=m_KeybData+"G";
	UpdateData(FALSE);
	
}

void DialogKeybdT::OnButtonNh() 
{
	m_KeybData=m_KeybData+"H";
	UpdateData(FALSE);
}

void DialogKeybdT::OnButtonNi() 
{
	m_KeybData=m_KeybData+"I";
	UpdateData(FALSE);	
}

void DialogKeybdT::OnButtonNj() 
{
	m_KeybData=m_KeybData+"J";
	UpdateData(FALSE);
}

void DialogKeybdT::OnButtonNk() 
{
	m_KeybData=m_KeybData+"K";
	UpdateData(FALSE);
}

void DialogKeybdT::OnButtonNl() 
{
	m_KeybData=m_KeybData+"L";
	UpdateData(FALSE);
}

void DialogKeybdT::OnButtonNm() 
{
	m_KeybData=m_KeybData+"M";
	UpdateData(FALSE);	
}

void DialogKeybdT::OnButtonNn() 
{
	m_KeybData=m_KeybData+"N";
	UpdateData(FALSE);
}

void DialogKeybdT::OnButtonNo() 
{
	m_KeybData=m_KeybData+"O";
	UpdateData(FALSE);
}

void DialogKeybdT::OnButtonNp() 
{
	m_KeybData=m_KeybData+"P";
	UpdateData(FALSE);
}

void DialogKeybdT::OnButtonNq() 
{
	m_KeybData=m_KeybData+"Q";
	UpdateData(FALSE);
}

void DialogKeybdT::OnButtonNr() 
{
	m_KeybData=m_KeybData+"R";
	UpdateData(FALSE);
}

void DialogKeybdT::OnButtonNs() 
{
	m_KeybData=m_KeybData+"S";
	UpdateData(FALSE);	
}

void DialogKeybdT::OnButtonNt() 
{
	m_KeybData=m_KeybData+"T";
	UpdateData(FALSE);	
}

void DialogKeybdT::OnButtonNu() 
{
	m_KeybData=m_KeybData+"U";
	UpdateData(FALSE);
}

void DialogKeybdT::OnButtonNv() 
{
	m_KeybData=m_KeybData+"V";
	UpdateData(FALSE);
}
void DialogKeybdT::OnButtonNw() 
{
	m_KeybData=m_KeybData+"W";
	UpdateData(FALSE);
}

void DialogKeybdT::OnButtonNx() 
{
	m_KeybData=m_KeybData+"X";
	UpdateData(FALSE);
}

void DialogKeybdT::OnButtonNy() 
{
	m_KeybData=m_KeybData+"Y";
	UpdateData(FALSE);
}

void DialogKeybdT::OnButtonNz() 
{
	m_KeybData=m_KeybData+"Z";
	UpdateData(FALSE);	
}

void DialogKeybdT::OnButtonNdot() 
{
	m_KeybData=m_KeybData+".";
	UpdateData(FALSE);
}

void DialogKeybdT::OnButtonNpn() 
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