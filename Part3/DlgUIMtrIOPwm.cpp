// DlgUIMtrIOPwm.cpp : implementation file
//

#include "stdafx.h"
#include "ic_bond.h"
#include "DlgUIMtrIOPwm.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// DlgUIMtrIOPwm dialog


DlgUIMtrIOPwm::DlgUIMtrIOPwm(CWnd* pParent /*=NULL*/)
	: CDialogBasEx(DlgUIMtrIOPwm::IDD, pParent)
{
	//{{AFX_DATA_INIT(DlgUIMtrIOPwm)
	//}}AFX_DATA_INIT

}


void DlgUIMtrIOPwm::DoDataExchange(CDataExchange* pDX)
{
	CDialogBasEx::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(DlgUIMtrIOPwm)
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(DlgUIMtrIOPwm, CDialogBasEx)
	//{{AFX_MSG_MAP(DlgUIMtrIOPwm)
	ON_WM_PAINT()
	ON_WM_SHOWWINDOW()
	ON_BN_CLICKED(IDC_BTN_SJ_INC, OnBtnSjInc)
	ON_BN_CLICKED(IDC_BTN_SJ_DEC, OnBtnSjDec)
	ON_WM_TIMER()
	
	//}}AFX_MSG_MAP
	ON_MESSAGE(WM_USER_END_EDIT,&DlgUIMtrIOPwm::OnEndEdit)
	ON_BN_CLICKED(IDC_BTN_BD_INC, &DlgUIMtrIOPwm::OnBnClickedBtnBdInc)
	ON_BN_CLICKED(IDC_BTN_BD_DEC, &DlgUIMtrIOPwm::OnBnClickedBtnBdDec)
	ON_BN_CLICKED(IDC_BTN_WF_INC, &DlgUIMtrIOPwm::OnBnClickedBtnWfInc)
	ON_BN_CLICKED(IDC_BTN_WF_DEC, &DlgUIMtrIOPwm::OnBnClickedBtnWfDec)
	ON_BN_CLICKED(IDC_BTN_WF_INC2, &DlgUIMtrIOPwm::OnBnClickedBtnWfInc2)
	ON_BN_CLICKED(IDC_BTN_WF_DEC2, &DlgUIMtrIOPwm::OnBnClickedBtnWfDec2)
	ON_BN_CLICKED(IDC_BTN_BD_B_INC, &DlgUIMtrIOPwm::OnBnClickedBtnBdBInc)
	ON_BN_CLICKED(IDC_BTN_BD_B_DEC, &DlgUIMtrIOPwm::OnBnClickedBtnBdBDec)
	ON_BN_CLICKED(IDC_BTN_WF_B_INC, &DlgUIMtrIOPwm::OnBnClickedBtnWfBInc)
	ON_BN_CLICKED(IDC_BTN_WF_B_DEC, &DlgUIMtrIOPwm::OnBnClickedBtnWfBDec)
	ON_BN_CLICKED(IDC_BTN_WF2_B_INC, &DlgUIMtrIOPwm::OnBnClickedBtnWf2BInc)
	ON_BN_CLICKED(IDC_BTN_WF2_B_DEC, &DlgUIMtrIOPwm::OnBnClickedBtnWf2BDec)
	ON_BN_CLICKED(IDC_BTN_PK_RC_INC, &DlgUIMtrIOPwm::OnBnClickedBtnPkRcInc)
	ON_BN_CLICKED(IDC_BTN_PK_RC_DEC, &DlgUIMtrIOPwm::OnBnClickedBtnPkRcDec)
	ON_BN_CLICKED(IDC_BTN_EP_INC, &DlgUIMtrIOPwm::OnBnClickedBtnEpInc)
	ON_BN_CLICKED(IDC_BTN_EP_DEC, &DlgUIMtrIOPwm::OnBnClickedBtnEpDec)
	ON_BN_CLICKED(IDC_BTN_RC_INC, &DlgUIMtrIOPwm::OnBnClickedBtnRcInc)
	ON_BN_CLICKED(IDC_BTN_RC_DEC, &DlgUIMtrIOPwm::OnBnClickedBtnRcDec)
	ON_BN_CLICKED(IDC_BTN_EP1_INC, &DlgUIMtrIOPwm::OnBnClickedBtnEp1Inc)
	ON_BN_CLICKED(IDC_BTN_EP1_DEC, &DlgUIMtrIOPwm::OnBnClickedBtnEp1Dec)
	ON_BN_CLICKED(IDC_BTN_EP2_INC, &DlgUIMtrIOPwm::OnBnClickedBtnEp2Inc)
	ON_BN_CLICKED(IDC_BTN_EP2_DEC, &DlgUIMtrIOPwm::OnBnClickedBtnEp2Dec)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// DlgUIMtrIOPwm message handlers

BOOL DlgUIMtrIOPwm::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here
	m_EditSj.SubclassDlgItem(IDC_EDIT_SJ,this);
	m_EditBd.SubclassDlgItem(IDC_EDIT_BD,this);
	m_EditWf.SubclassDlgItem(IDC_EDIT_WF,this);
	m_EditWf2.SubclassDlgItem(IDC_EDIT_WF2,this);
	m_EditBd_B.SubclassDlgItem(IDC_EDIT_BD_B, this);
	m_EditWf_B.SubclassDlgItem(IDC_EDIT_WF_B, this);
	m_EditWf2_B.SubclassDlgItem(IDC_EDIT_WF2_B, this);
	m_EditEp.SubclassDlgItem(IDC_EDIT_EP,this);
	m_EditPkRc.SubclassDlgItem(IDC_EDIT_PK_RC,this);
	m_EditRc.SubclassDlgItem(IDC_EDIT_RC_INC,this);
	m_EditEp1.SubclassDlgItem(IDC_EDIT_EP_1,this);
	m_EditEp2.SubclassDlgItem(IDC_EDIT_EP_2,this);

	m_BtnSjInc.SubclassDlgItem(IDC_BTN_SJ_INC,this);
	m_BtnSjDec.SubclassDlgItem(IDC_BTN_SJ_DEC,this);

	m_BtnBdInc.SubclassDlgItem(IDC_BTN_BD_INC,this);
	m_BtnBdDec.SubclassDlgItem(IDC_BTN_BD_DEC,this);
	m_BtnWfInc.SubclassDlgItem(IDC_BTN_WF_INC,this);
	m_BtnWfDec.SubclassDlgItem(IDC_BTN_WF_DEC,this);
	m_BtnWfInc2.SubclassDlgItem(IDC_BTN_WF_INC2,this);
	m_BtnWfDec2.SubclassDlgItem(IDC_BTN_WF_DEC2,this);

	m_BtnBdInc_B.SubclassDlgItem(IDC_BTN_BD_B_INC, this);
	m_BtnBdDec_B.SubclassDlgItem(IDC_BTN_BD_B_DEC, this);
	m_BtnWfInc_B.SubclassDlgItem(IDC_BTN_WF_B_INC, this);
	m_BtnWfDec_B.SubclassDlgItem(IDC_BTN_WF_B_DEC, this);
	m_BtnWfInc2_B.SubclassDlgItem(IDC_BTN_WF2_B_INC, this);
	m_BtnWfDec2_B.SubclassDlgItem(IDC_BTN_WF2_B_DEC, this);

	m_BtnEpInc.SubclassDlgItem(IDC_BTN_EP_INC,this);
	m_BtnEpDec.SubclassDlgItem(IDC_BTN_EP_DEC,this);
	m_BtnPkRcInc.SubclassDlgItem(IDC_BTN_PK_RC_INC,this);
	m_BtnPkRcDec.SubclassDlgItem(IDC_BTN_PK_RC_DEC,this);
	m_BtnRcInc.SubclassDlgItem(IDC_BTN_RC_INC,this);
	m_BtnRcDec.SubclassDlgItem(IDC_BTN_RC_DEC,this);
	m_BtnEp1Inc.SubclassDlgItem(IDC_BTN_EP1_INC, this);
	m_BtnEp1Dec.SubclassDlgItem(IDC_BTN_EP1_DEC, this);
	m_BtnEp2Inc.SubclassDlgItem(IDC_BTN_EP2_INC, this);
	m_BtnEp2Dec.SubclassDlgItem(IDC_BTN_EP2_DEC, this);

	int Min =0,Val = 0,Max=1000; 
	m_EditSj.InitVal(Val);
	m_EditSj.SetParams(Max,Min);

	m_EditBd.InitVal(Val);
	m_EditBd.SetParams(Max,Min);

	m_EditWf.InitVal(Val);
	m_EditWf.SetParams(Max,Min);

	m_EditWf2.InitVal(Val);
	m_EditWf2.SetParams(Max,Min);


	m_EditBd_B.InitVal(Val);
	m_EditBd_B.SetParams(Max, Min);

	m_EditWf_B.InitVal(Val);
	m_EditWf_B.SetParams(Max, Min);

	m_EditWf2_B.InitVal(Val);
	m_EditWf2_B.SetParams(Max, Min);

	m_EditEp.InitVal(Val);
	m_EditEp.SetParams(Max,Min);

	m_EditEp1.InitVal(Val);
	m_EditEp1.SetParams(Max,Min);

	m_EditEp2.InitVal(Val);
	m_EditEp2.SetParams(Max,Min);

	m_EditPkRc.InitVal(Val);
	m_EditPkRc.SetParams(Max,Min);

	m_EditRc.InitVal(Val);
	m_EditRc.SetParams(Max,Min);

	// 输入信号按钮排序
	int InId[50] =
	{
		IDC_RADIO_SNS1,IDC_RADIO_SNS2,IDC_RADIO_SNS3,IDC_RADIO_SNS4,IDC_RADIO_SNS5,IDC_RADIO_SNS6,IDC_RADIO_SNS7,IDC_RADIO_SNS8,
		IDC_RADIO_SNS9,IDC_RADIO_SNS10,IDC_RADIO_SNS11,IDC_RADIO_SNS12,IDC_RADIO_SNS13,IDC_RADIO_SNS14,IDC_RADIO_SNS15,IDC_RADIO_SNS16,

		IDC_RADIO_SNS17,IDC_RADIO_SNS18,IDC_RADIO_SNS19,IDC_RADIO_SNS20,IDC_RADIO_SNS21,IDC_RADIO_SNS22,IDC_RADIO_SNS23,IDC_RADIO_SNS24,
		IDC_RADIO_SNS25,IDC_RADIO_SNS26,IDC_RADIO_SNS27,IDC_RADIO_SNS28,IDC_RADIO_SNS29,IDC_RADIO_SNS30,IDC_RADIO_SNS31,IDC_RADIO_SNS32,

		IDC_RADIO_SNS33,IDC_RADIO_SNS34,IDC_RADIO_SNS35,IDC_RADIO_SNS36,IDC_RADIO_SNS37,IDC_RADIO_SNS38,IDC_RADIO_SNS39,IDC_RADIO_SNS40,
		IDC_RADIO_SNS41,IDC_RADIO_SNS42,IDC_RADIO_SNS43,IDC_RADIO_SNS44,IDC_RADIO_SNS45,IDC_RADIO_SNS46,IDC_RADIO_SNS47,IDC_RADIO_SNS48,
		
		IDC_RADIO_SNS49,IDC_RADIO_SNS50
	};

	// 只需绑定有效输入口控件id
	for (int i = 0; i < INBIT_INDEX_END; i++)
	{
		m_BtnInSns[i].SubclassDlgItem(InId[i], this);
	}

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void DlgUIMtrIOPwm::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	
	// TODO: Add your message handler code here
	
	// Do not call CDialog::OnPaint() for painting messages
}

void DlgUIMtrIOPwm::UpdatePwmValue()
{
	d_run.UpdatePwmValue();
}

void DlgUIMtrIOPwm::OnShowWindow(BOOL bShow, UINT nStatus) 
{
	CDialog::OnShowWindow(bShow, nStatus);
	if (bShow)
	{		
		m_EditSj.InitVal(g_MachDat.GetPara(MACH_SJ_LIGHT));
		m_EditWf2.InitVal(g_MachDat.GetPara(MACH_WF_LIGHT2));
		m_EditBd.InitVal(g_Ins.GetPara(eCCD_WH1,eLIGHT));
		m_EditWf.InitVal(g_Ins.GetPara(eCCD_WF1,eLIGHT));

		m_EditWf2_B.InitVal(g_MachDat.GetPara(MACH_WF_LIGHT2_B));
		m_EditBd_B.InitVal(g_Ins.GetPara(eCCD_WH2, eLIGHT));
		m_EditWf_B.InitVal(g_Ins.GetPara(eCCD_WF2, eLIGHT));


		m_EditEp.InitVal(g_MachDat.GetPara(MACH_EPCAL_LIGHT));
		//m_EditEp1.InitVal(g_MachDat.GetPara(MACH_EP_LIGHT1));
		//m_EditEp2.InitVal(g_MachDat.GetPara(MACH_EP_LIGHT2));
		//m_EditPkRc.InitVal(g_MachDat.GetPara(MACH_PK_RC_LIGHT));
		m_EditRc.InitVal(g_MachDat.GetPara(MACH_RC_LIGHT));

		UpdatePwmValue();

		SetTimer(9930,100,0);
	}
	else
	{
		g_MachDat.SetPara(MACH_SJ_LIGHT,m_EditSj.GetNval());
		g_MachDat.SetPara(MACH_WF_LIGHT2,m_EditWf2.GetNval());
		g_Ins.SetPara(eCCD_WH1,eLIGHT,m_EditBd.GetNval());
		g_Ins.SetPara(eCCD_WF1,eLIGHT,m_EditWf.GetNval());

		g_MachDat.SetPara(MACH_WF_LIGHT2_B, m_EditWf2_B.GetNval());
		g_Ins.SetPara(eCCD_WH2, eLIGHT, m_EditBd_B.GetNval());
		g_Ins.SetPara(eCCD_WF2, eLIGHT, m_EditWf_B.GetNval());
		g_MachDat.SetPara(MACH_EPCAL_LIGHT,m_EditEp.GetNval());
		/*g_MachDat.SetPara(MACH_EP_LIGHT1,m_EditEp1.GetNval());
		g_MachDat.SetPara(MACH_EP_LIGHT2,m_EditEp2.GetNval());*/
		//g_MachDat.SetPara(MACH_PK_RC_LIGHT,m_EditPkRc.GetNval());
		g_MachDat.SetPara(MACH_RC_LIGHT,m_EditRc.GetNval());

// 		g_PRData.SetPRPara(ID_WH_CAM_COAX,g_MachDat.GetPara(MACH_BD_LIGHT));
// 		g_PRData.SetPRPara(ID_WF1_CAM_COAX,g_MachDat.GetPara(MACH_WF_LIGHT));

		KillTimer(9930);
	}
	
}

LRESULT DlgUIMtrIOPwm::OnEndEdit( WPARAM wp,LPARAM lp )
{
	UINT iID = wp;
	switch (iID)
	{
	case IDC_EDIT_SJ:
		{	
			d_run.pwm_SjLight->Out(m_EditSj.GetNval());
		}
		break;

	case IDC_EDIT_BD:
		{	
			d_run.pwm_BdLight->Out(m_EditBd.GetNval());
		}
		break;
	case IDC_EDIT_WF:
		{	
			d_run.pwm_WfLight->Out(m_EditWf.GetNval());
		}
		break;

	case IDC_EDIT_WF2:
		{	
			d_run.pwm_WfLight2->Out(m_EditWf2.GetNval());
		}
		break;

	case IDC_EDIT_BD_B:
	{
		d_run.pwm_BdLight_B->Out(m_EditBd_B.GetNval());
	}
	break;
	case IDC_EDIT_WF_B:
	{
		d_run.pwm_WfLight_B->Out(m_EditWf_B.GetNval());
	}
	break;

	case IDC_EDIT_WF2_B:
	{
		d_run.pwm_WfLight2_B->Out(m_EditWf2_B.GetNval());
	}
	break;


	case IDC_EDIT_EP:
		{	
			d_run.pwm_EpCalLight->Out(m_EditEp.GetNval());
		}
		break;
	case IDC_EDIT_EP_1:
		{	
			d_run.pwm_EpLight1->Out(m_EditEp1.GetNval());
		}
		break;
	case IDC_EDIT_EP_2:
		{	
			d_run.pwm_EpLight2->Out(m_EditEp2.GetNval());
		}
		break;

	//case IDC_EDIT_PK_RC:
	//	{	
	//		d_run.pwm_PkRcLight->Out(m_EditPkRc.GetNval());
	//	}
	//	break;

	//case IDC_EDIT_RC_INC:
	//	{
	//		d_run.pwm_RcLight->Out(m_EditRc.GetNval());
	//	}

	}
	return 0;
}




void DlgUIMtrIOPwm::OnTimer(UINT nIDEvent) 
{
	if(nIDEvent==9930)
	{
		CheckDlgButton(IDC_RADIO_SNS_MISSDIE, d_run.pIn_MissDie->Get());
		for (int i = 0; i < INBIT_INDEX_END; i++)
		{
			m_BtnInSns[i].SetCheck(d_run.pInBit[i]->Get());
		}
	}	
	CDialogBasEx::OnTimer(nIDEvent);
}

void DlgUIMtrIOPwm::OnBtnSjInc() 
{
	int value = m_EditSj.GetNval();
	++value;
	if (value >= 1000)
	{
		value =1000;
	}
	if (d_run.pwm_SjLight)
	{
		d_run.pwm_SjLight->Out(value);
	}
	m_EditSj.InitVal(value);
}

void DlgUIMtrIOPwm::OnBtnSjDec() 
{
	int value = m_EditSj.GetNval();
	--value;
	if (value <= 0)
	{
		value =0;
	}
	if (d_run.pwm_SjLight)
	{
		d_run.pwm_SjLight->Out(value);
	}
	m_EditSj.InitVal(value);
}


void DlgUIMtrIOPwm::OnBnClickedBtnBdInc()
{
	int value = m_EditBd.GetNval();
	++value;
	if (value >= 1000)
	{
		value =1000;
	}
	if (d_run.pwm_BdLight)
	{
		d_run.pwm_BdLight->Out(value);
	}
	m_EditBd.InitVal(value);
}


void DlgUIMtrIOPwm::OnBnClickedBtnBdDec()
{
	int value = m_EditBd.GetNval();
	--value;
	if (value < 0)
	{
		value =0;
	}
	if (d_run.pwm_BdLight)
	{
		d_run.pwm_BdLight->Out(value);
	}
	m_EditBd.InitVal(value);
}


void DlgUIMtrIOPwm::OnBnClickedBtnWfInc()
{
	int value = m_EditWf.GetNval();
	++value;
	if (value >= 1000)
	{
		value =1000;
	}
	if (d_run.pwm_WfLight)
	{
		d_run.pwm_WfLight->Out(value);
	}
	m_EditWf.InitVal(value);
}


void DlgUIMtrIOPwm::OnBnClickedBtnWfDec()
{
	int value = m_EditWf.GetNval();
	--value;
	if (value < 0)
	{
		value =0;
	}
	if (d_run.pwm_WfLight)
	{
		d_run.pwm_WfLight->Out(value);
	}
	m_EditWf.InitVal(value);
}

void DlgUIMtrIOPwm::OnBnClickedBtnWfInc2()
{
	int value = m_EditWf2.GetNval();
	++value;
	if (value >= 1000)
	{
		value =1000;
	}
	if (d_run.pwm_WfLight2)
	{
		d_run.pwm_WfLight2->Out(value);
	}
	m_EditWf2.InitVal(value);
}


void DlgUIMtrIOPwm::OnBnClickedBtnWfDec2()
{
	int value = m_EditWf2.GetNval();
	--value;
	if (value < 0)
	{
		value =0;
	}
	if (d_run.pwm_WfLight2)
	{
		d_run.pwm_WfLight2->Out(value);
	}
	m_EditWf2.InitVal(value);
}


void DlgUIMtrIOPwm::OnBnClickedBtnEpInc()
{
	int value = m_EditEp.GetNval();
	++value;
	if (value >= 1000)
	{
		value =1000;
	}
	if (d_run.pwm_EpCalLight)
	{
		d_run.pwm_EpCalLight->Out(value);
	}
	m_EditEp.InitVal(value);
}


void DlgUIMtrIOPwm::OnBnClickedBtnEpDec()
{
	int value = m_EditEp.GetNval();
	--value;
	if (value < 0)
	{
		value =0;
	}
	if (d_run.pwm_EpCalLight)
	{
		d_run.pwm_EpCalLight->Out(value);
	}
	m_EditEp.InitVal(value);
}



void DlgUIMtrIOPwm::OnBnClickedBtnPkRcInc()
{
	//int value = m_EditPkRc.GetNval();
	//++value;
	//if (value >= 1000)
	//{
	//	value =1000;
	//}
	//if (d_run.pwm_PkRcLight)
	//{
	//	d_run.pwm_PkRcLight->Out(value);
	//}
	//m_EditPkRc.InitVal(value);
}


void DlgUIMtrIOPwm::OnBnClickedBtnPkRcDec()
{
	//int value = m_EditPkRc.GetNval();
	//--value;
	//if (value < 0)
	//{
	//	value =0;
	//}
	//if (d_run.pwm_PkRcLight)
	//{
	//	d_run.pwm_PkRcLight->Out(value);
	//}
	//m_EditPkRc.InitVal(value);
}




void DlgUIMtrIOPwm::OnBnClickedBtnRcInc()
{
	int value = m_EditRc.GetNval();
	++value;
	if (value >= 1000)
	{
		value =1000;
	}
	if (d_run.pwm_RcLight)
	{
		d_run.pwm_RcLight->Out(value);
	}
	m_EditRc.InitVal(value);
}


void DlgUIMtrIOPwm::OnBnClickedBtnRcDec()
{
	int value = m_EditRc.GetNval();
	--value;
	if (value < 0)
	{
		value =0;
	}
	if (d_run.pwm_RcLight)
	{
		d_run.pwm_RcLight->Out(value);
	}
	m_EditRc.InitVal(value);
}




void DlgUIMtrIOPwm::OnBnClickedBtnEp1Inc()
{
	int value = m_EditEp1.GetNval();
	++value;
	if (value >= 1000)
	{
		value =1000;
	}
	if (d_run.pwm_EpLight1)
	{
		d_run.pwm_EpLight1->Out(value);
	}
	m_EditEp1.InitVal(value);
}


void DlgUIMtrIOPwm::OnBnClickedBtnEp1Dec()
{
	int value = m_EditEp1.GetNval();
	--value;
	if (value < 0)
	{
		value =0;
	}
	if (d_run.pwm_EpLight1)
	{
		d_run.pwm_EpLight1->Out(value);
	}
	m_EditEp1.InitVal(value);
}


void DlgUIMtrIOPwm::OnBnClickedBtnEp2Inc()
{
	int value = m_EditEp2.GetNval();
	++value;
	if (value >= 1000)
	{
		value =1000;
	}
	if (d_run.pwm_EpLight2)
	{
		d_run.pwm_EpLight2->Out(value);
	}
	m_EditEp2.InitVal(value);
}


void DlgUIMtrIOPwm::OnBnClickedBtnEp2Dec()
{
	int value = m_EditEp2.GetNval();
	--value;
	if (value < 0)
	{
		value =0;
	}
	if (d_run.pwm_EpLight2)
	{
		d_run.pwm_EpLight2->Out(value);
	}
	m_EditEp2.InitVal(value);
}

void DlgUIMtrIOPwm::OnBnClickedBtnBdBInc()
{
	int value = m_EditBd_B.GetNval();
	++value;
	if (value >= 1000)
	{
		value = 1000;
	}
	if (d_run.pwm_BdLight_B)
	{
		d_run.pwm_BdLight_B->Out(value);
	}
	m_EditBd_B.InitVal(value);
}


void DlgUIMtrIOPwm::OnBnClickedBtnBdBDec()
{
	int value = m_EditBd_B.GetNval();
	--value;
	if (value < 0)
	{
		value = 0;
	}
	if (d_run.pwm_BdLight_B)
	{
		d_run.pwm_BdLight_B->Out(value);
	}
	m_EditBd_B.InitVal(value);
}


void DlgUIMtrIOPwm::OnBnClickedBtnWfBInc()
{
	int value = m_EditWf_B.GetNval();
	++value;
	if (value >= 1000)
	{
		value = 1000;
	}
	if (d_run.pwm_WfLight_B)
	{
		d_run.pwm_WfLight_B->Out(value);
	}
	m_EditWf_B.InitVal(value);
}


void DlgUIMtrIOPwm::OnBnClickedBtnWfBDec()
{
	int value = m_EditWf_B.GetNval();
	--value;
	if (value < 0)
	{
		value = 0;
	}
	if (d_run.pwm_WfLight_B)
	{
		d_run.pwm_WfLight_B->Out(value);
	}
	m_EditWf_B.InitVal(value);
}


void DlgUIMtrIOPwm::OnBnClickedBtnWf2BInc()
{
	int value = m_EditWf2_B.GetNval();
	++value;
	if (value >= 1000)
	{
		value = 1000;
	}
	if (d_run.pwm_WfLight2_B)
	{
		d_run.pwm_WfLight2_B->Out(value);
	}
	m_EditWf2_B.InitVal(value);
}


void DlgUIMtrIOPwm::OnBnClickedBtnWf2BDec()
{
	int value = m_EditWf2_B.GetNval();
	--value;
	if (value < 0)
	{
		value = 0;
	}
	if (d_run.pwm_WfLight2_B)
	{
		d_run.pwm_WfLight2_B->Out(value);
	}
	m_EditWf2_B.InitVal(value);
}
