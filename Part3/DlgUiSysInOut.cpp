// DlgUiSysInOut.cpp : 实现文件
//

#include "stdafx.h"
#include "IC_Bond.h"
#include "DlgUiSysInOut.h"
#include "afxdialogex.h"


// DlgUiSysInOut 对话框

IMPLEMENT_DYNAMIC(DlgUiSysInOut, CDialogBasEx)

DlgUiSysInOut::DlgUiSysInOut(CWnd* pParent /*=NULL*/)
	: CDialogBasEx(DlgUiSysInOut::IDD, pParent)
{
	m_pMtrX1 = NULL;
	m_pMtrX2 = NULL;
	m_pMtrX3 = NULL;
	m_pMtrX4 = NULL;
	m_pMtrZ = NULL;
	m_pMtrX = NULL;
	m_pMtrOutX = NULL;
	m_pMtrOutY = NULL;
	m_pMtrOutZ = NULL;


		m_nVal_TOP_LAYER = 0;
	   m_nVal_BOTTOM_LAYER = 0;
	   m_nVal_LAYER_NUM = 0; 
	   m_nVal_LAYER_DIST = 0; 
	   m_nVal_CUR_LAYER = 0;
	   m_nVal_SendInInX = 0,
	   m_nVal_SendInOutX = 0,


	   m_nVal_SendInX1 = 0;
	   m_nVal_SendInX1Out = 0;
	   m_nVal_SendInX2 = 0;
	   m_nVal_SendInX2Out = 0;
	   m_nVal_SendInX3 = 0;
	   m_nVal_SendInX3Out = 0;
	   m_nVal_SendInX4 =0;
	   m_nVal_SendInX4Out = 0;

	   m_nVal_SendOutXPick = 0;
	   m_nVal_SendOutX = 0;
	   m_nVal_SendOutY = 0;
	   m_nVal_SendOutZ = 0;

}

DlgUiSysInOut::~DlgUiSysInOut()
{
}

void DlgUiSysInOut::DoDataExchange(CDataExchange* pDX)
{
	CDialogBasEx::DoDataExchange(pDX);


}


BEGIN_MESSAGE_MAP(DlgUiSysInOut, CDialogBasEx)
ON_BN_CLICKED(IDC_BTN_MV_TOP_LAYER, &DlgUiSysInOut::OnBtnClickedMvTopLayer)
ON_BN_CLICKED(IDC_BTN_MV_BOTTOM_LAYER, &DlgUiSysInOut::OnBtnClickedmvBottomLayer)
ON_BN_CLICKED(IDC_BTN_LAYER_NUM, &DlgUiSysInOut::OnBtnClickedLayerNum)
ON_BN_CLICKED(IDC_BTN_PREP_LAYER, &DlgUiSysInOut::OnBtnClickedPrepLayer)
ON_BN_CLICKED(IDC_BTN_NEXT_LAYER, &DlgUiSysInOut::OnBtnClickedNextLayer)

ON_BN_CLICKED(IDC_BTN_MV_SENDIN_X1, &DlgUiSysInOut::OnBtnClickedMvSendinX1)
ON_BN_CLICKED(IDC_BTN_MV_SENDIN_X1_OUT, &DlgUiSysInOut::OnBtnClickedMvSendinX1Out)
ON_BN_CLICKED(IDC_BTN_MV_SENDIN_X2, &DlgUiSysInOut::OnBtnClickedMvSendinX2)
ON_BN_CLICKED(IDC_BTN_MV_SENDIN_X2_OUT, &DlgUiSysInOut::OnBtnClickedMvSendinX2Out)
ON_BN_CLICKED(IDC_BTN_MV_SENDIN_X3, &DlgUiSysInOut::OnBtnClickedMvSendinX3)
ON_BN_CLICKED(IDC_BTN_MV_SENDIN_X3_OUT, &DlgUiSysInOut::OnBtnClickedMvSendinX3Out)
ON_BN_CLICKED(IDC_BTN_MV_SENDIN_X4, &DlgUiSysInOut::OnBtnClickedMvSendinX4)
ON_BN_CLICKED(IDC_BTN_MV_SENDIN_X4_OUT, &DlgUiSysInOut::OnBtnClickedMvSendinX4Out)

ON_BN_CLICKED(IDC_BTN_SEND_OUT_X_PICK_MV, &DlgUiSysInOut::OnBtnClickedSendOutXPickMv)
ON_BN_CLICKED(IDC_BTN_SNED_OUT_X_MV, &DlgUiSysInOut::OnBtnClickedSendOutXMv)
ON_BN_CLICKED(IDC_BTN_SEND_OUT_Y_MV, &DlgUiSysInOut::OnBtnClickedSendOutYMv)
ON_BN_CLICKED(IDC_BTN_SEND_OUT_Z_MV, &DlgUiSysInOut::OnBtnClickedSendOUtZMv)

ON_BN_CLICKED(IDC_BTN_X1_TOZERO, &DlgUiSysInOut::OnBtnClickedX1ToZero)
ON_BN_CLICKED(IDC_BTN_X2_TOZERO, &DlgUiSysInOut::OnBtnClickedX2ToZero)
ON_BN_CLICKED(IDC_BTN_X3_TOZERO, &DlgUiSysInOut::OnBtnClickedX3ToZero)
ON_BN_CLICKED(IDC_BTN_X4_TOZERO, &DlgUiSysInOut::OnBtnClickedX4ToZero)
ON_BN_CLICKED(IDC_BTN_Z_TOZERO, &DlgUiSysInOut::OnBtnClickedZToZero)
ON_BN_CLICKED(IDC_BTN_OUTX_TOZERO, &DlgUiSysInOut::OnBtnClickedOutXToZero)
ON_BN_CLICKED(IDC_BTN_OUTY_TOZERO, &DlgUiSysInOut::OnBtnClickedOutYToZero)
ON_BN_CLICKED(IDC_BTN_OUTZ_TOZERO, &DlgUiSysInOut::OnBtnClickedOutZToZero)
ON_WM_SHOWWINDOW()
ON_BN_CLICKED(IDC_BTN_SENDIN_INX, &DlgUiSysInOut::OnBnClickedBtnSendinInx)
ON_BN_CLICKED(IDC_BTN_SENDIN_OUTX, &DlgUiSysInOut::OnBnClickedBtnSendinOutx)
ON_BN_CLICKED(IDC_BTN_INX_TOZERO, &DlgUiSysInOut::OnBnClickedBtnInxTozero)
ON_BN_CLICKED(IDC_BTN_MV_Z_TO_TOP, &DlgUiSysInOut::OnBnClickedBtnMvZToTop)
END_MESSAGE_MAP()


// DlgUiSysInOut 消息处理程序
void DlgUiSysInOut::OnBtnClickedMvTopLayer()
{
	if (m_pMtrZ)
	{
		m_nVal_TOP_LAYER = m_EditTopLayer.GetNval();

		m_pMtrZ->MoveAbs(m_nVal_TOP_LAYER);
		m_pMtrZ->WaitStop();
	}
}

void DlgUiSysInOut::OnBtnClickedmvBottomLayer()
{
	if (m_pMtrZ)
	{
		m_nVal_BOTTOM_LAYER = m_EditBottomLayer.GetNval();

		m_pMtrZ->MoveAbs(m_nVal_BOTTOM_LAYER);
		m_pMtrZ->WaitStop();
	}
}

void DlgUiSysInOut::OnBtnClickedLayerNum()
{
	m_nVal_LAYER_NUM = m_EditLayerNum.GetNval();
	m_nVal_LAYER_DIST = m_EditLayerDist.GetNval();
}

void DlgUiSysInOut::OnBtnClickedPrepLayer()
{
	if (m_nVal_CUR_LAYER <= 1)
	{
		return ;
	}
	m_nVal_CUR_LAYER -= 1;
	if (m_pMtrZ)
	{
		int pos = m_nVal_BOTTOM_LAYER + m_nVal_LAYER_DIST*(m_nVal_CUR_LAYER-1);
		m_pMtrZ->MoveAbs(pos);
		m_pMtrZ->WaitStop();
	}
	m_EditCurLayer.InitVal(m_nVal_CUR_LAYER);
}

void DlgUiSysInOut::OnBtnClickedNextLayer()
{
	if (m_nVal_CUR_LAYER >= m_nVal_LAYER_NUM)
	{
		return;
	}
	m_nVal_CUR_LAYER += 1;
	if (m_pMtrZ)
	{
		int pos = m_nVal_BOTTOM_LAYER + m_nVal_LAYER_DIST*(m_nVal_CUR_LAYER-1);
		m_pMtrZ->MoveAbs(pos);
		m_pMtrZ->WaitStop();
	}
	m_EditCurLayer.InitVal(m_nVal_CUR_LAYER);
}

void DlgUiSysInOut::OnBtnClickedMvSendinX1()
{
	if (m_pMtrX1)
	{
		m_nVal_SendInX1 = m_EditSendInX1.GetNval();
		m_pMtrX1->MoveAbs(m_nVal_SendInX1);
		m_pMtrX1->WaitStop();
	}
}

void DlgUiSysInOut::OnBtnClickedMvSendinX1Out()
{
	if (m_pMtrX1)
	{
		m_nVal_SendInX1Out = m_EditSendInX1Out.GetNval();
		m_pMtrX1->MoveAbs(m_nVal_SendInX1Out);
		m_pMtrX1->WaitStop();
	}
}

void DlgUiSysInOut::OnBtnClickedMvSendinX2()
{
	if (m_pMtrX2)
	{
		m_nVal_SendInX2 = m_EditSendInX2.GetNval();
		m_pMtrX2->MoveAbs(m_nVal_SendInX2);
		m_pMtrX2->WaitStop();
	}
}

void DlgUiSysInOut::OnBtnClickedMvSendinX2Out()
{
	if (m_pMtrX2)
	{
		m_nVal_SendInX2Out = m_EditSendInX2Out.GetNval();
		m_pMtrX2->MoveAbs(m_nVal_SendInX2Out);
		m_pMtrX2->WaitStop();
	}
}

void DlgUiSysInOut::OnBtnClickedMvSendinX3()
{
	if (m_pMtrX3)
	{
		m_nVal_SendInX3 = m_EditSendInX3.GetNval();
		m_pMtrX3->MoveAbs(m_nVal_SendInX3);
		m_pMtrX3->WaitStop();
	}
}

void DlgUiSysInOut::OnBtnClickedMvSendinX3Out()
{
	if (m_pMtrX3)
	{
		m_nVal_SendInX3Out = m_EditSendInX3Out.GetNval();
		m_pMtrX3->MoveAbs(m_nVal_SendInX3Out);
		m_pMtrX3->WaitStop();
	}
}

void DlgUiSysInOut::OnBtnClickedMvSendinX4()
{
	if (m_pMtrX4)
	{
		m_nVal_SendInX4 = m_EditSendInX4.GetNval();
		m_pMtrX4->MoveAbs(m_nVal_SendInX4);
		m_pMtrX4->WaitStop();
	}
}

void DlgUiSysInOut::OnBtnClickedMvSendinX4Out()
{
	if (m_pMtrX4)
	{
		m_nVal_SendInX4Out = m_EditSendInX4Out.GetNval();
		m_pMtrX4->MoveAbs(m_nVal_SendInX4Out);
		m_pMtrX4->WaitStop();
	}
}

void DlgUiSysInOut::OnBtnClickedSendOutXPickMv()
{
	if (m_pMtrOutX)
	{
		m_nVal_SendOutXPick = m_EditSendOutXPick.GetNval();
		m_pMtrOutX->MoveAbs(m_nVal_SendOutXPick);
		m_pMtrOutX->WaitStop();
	}
}


void DlgUiSysInOut::OnBtnClickedSendOutXMv()
{
	if (m_pMtrOutX)
	{
		m_nVal_SendOutX = m_EditSendOutX.GetNval();
		m_pMtrOutX->MoveAbs(m_nVal_SendOutX);
		m_pMtrOutX->WaitStop();
	}
}

void DlgUiSysInOut::OnBtnClickedSendOutYMv()
{
	if (m_pMtrOutY)
	{
		m_nVal_SendOutY = m_EditSendOutY.GetNval();
		m_pMtrOutY->MoveAbs(m_nVal_SendOutY);
		m_pMtrOutY->WaitStop();
	}
}

void DlgUiSysInOut::OnBtnClickedSendOUtZMv()
{
	if (m_pMtrOutZ)
	{
		m_nVal_SendOutZ = m_EditSendOutZ.GetNval();
		m_pMtrOutZ->MoveAbs(m_nVal_SendOutZ);
		m_pMtrOutZ->WaitStop();
	}
}

void DlgUiSysInOut::OnBtnClickedX1ToZero()
{
	if (m_pMtrX1)
	{
		m_pMtrX1->MoveAbs(0);
		m_pMtrX1->WaitStop();
	}
}

void DlgUiSysInOut::OnBtnClickedX2ToZero()
{
	if (m_pMtrX2)
	{
		m_pMtrX2->MoveAbs(0);
		m_pMtrX2->WaitStop();
	}
}

void DlgUiSysInOut::OnBtnClickedX3ToZero()
{
	if (m_pMtrX3)
	{
		m_pMtrX3->MoveAbs(0);
		m_pMtrX3->WaitStop();
	}
}

void DlgUiSysInOut::OnBtnClickedX4ToZero()
{
	if (m_pMtrX4)
	{
		m_pMtrX4->MoveAbs(0);
		m_pMtrX4->WaitStop();
	}
}

void DlgUiSysInOut::OnBtnClickedZToZero()
{
	if (m_pMtrZ)
	{
		m_pMtrZ->MoveAbs(0);
		m_pMtrZ->WaitStop();
	}
}

void DlgUiSysInOut::OnBtnClickedOutXToZero()
{
	if (m_pMtrOutX)
	{
		m_pMtrOutX->MoveAbs(0);
		m_pMtrOutX->WaitStop();
	}
}

void DlgUiSysInOut::OnBtnClickedOutYToZero()
{
	if (m_pMtrOutY)
	{
		m_pMtrOutY->MoveAbs(0);
		m_pMtrOutY->WaitStop();
	}
}

void DlgUiSysInOut::OnBtnClickedOutZToZero()
{
	if (m_pMtrOutZ)
	{
		m_pMtrOutZ->MoveAbs(0);
		m_pMtrOutZ->WaitStop();
	}
}



void DlgUiSysInOut::OnShowWindow(BOOL bShow, UINT nStatus)
{
	CDialogBasEx::OnShowWindow(bShow, nStatus);

	// TODO: 在此处添加消息处理程序代码
	if (bShow)
	{
		m_nVal_TOP_LAYER = g_MachDat.GetPara(ID_MACH_INPUT_TOP_LAYER_POS);
		m_nVal_BOTTOM_LAYER = g_MachDat.GetPara(ID_MACH_INPUT_BOTTOM_LAYER_POS);
		m_nVal_ToTopZ = g_MachDat.GetPara(ID_MACH_INPUT_TO_TOP_POS);
		m_nVal_LAYER_DIST = g_MachDat.GetPara(ID_MACH_INPUT_LAYER_DIST);
		m_nVal_CUR_LAYER = g_MachDat.GetPara(ID_MACH_INPUT_CUR_LAYER);
		m_nVal_SendInInX = g_MachDat.GetPara(ID_MACH_SENDIN_X);
		m_nVal_SendInOutX = g_MachDat.GetPara(ID_MACH_SENDIN_X_OUT);

		m_nVal_SendInX1 = g_MachDat.GetPara(ID_MACH_SENDIN_X1);
		m_nVal_SendInX1Out = g_MachDat.GetPara(ID_MACH_SENDIN_X1_OUT);
		m_nVal_SendInX2 = g_MachDat.GetPara(ID_MACH_SENDIN_X2);
		m_nVal_SendInX2Out = g_MachDat.GetPara(ID_MACH_SENDIN_X2_OUT);
		m_nVal_SendInX3 = g_MachDat.GetPara(ID_MACH_SENDIN_X3);
		m_nVal_SendInX3Out = g_MachDat.GetPara(ID_MACH_SENDIN_X3_OUT);
		m_nVal_SendInX4 = g_MachDat.GetPara(ID_MACH_SENDIN_X4);
		m_nVal_SendInX4Out = g_MachDat.GetPara(ID_MACH_SENDIN_X4_OUT);

		m_nVal_SendOutXPick = g_MachDat.GetPara(ID_MACH_SEND_OUT_X_PICK);
		m_nVal_SendOutX = g_MachDat.GetPara(ID_MACH_SEND_OUT_X);
		m_nVal_SendOutY = g_MachDat.GetPara(ID_MACH_SEND_OUT_Y);
		m_nVal_SendOutZ = g_MachDat.GetPara(ID_MACH_SEND_OUT_Z);

		m_EditZToTop.InitVal(m_nVal_ToTopZ);
		m_EditTopLayer.InitVal(m_nVal_TOP_LAYER);
		m_EditBottomLayer.InitVal(m_nVal_BOTTOM_LAYER);
		m_EditLayerNum.InitVal(m_nVal_LAYER_NUM);
		m_EditLayerDist.InitVal(m_nVal_LAYER_DIST);
		m_EditCurLayer.InitVal(m_nVal_CUR_LAYER);
		m_EditSendInInX.InitVal(m_nVal_SendInInX);
		m_EditSendInOutX.InitVal(m_nVal_SendInOutX);

		m_EditSendInX1.InitVal(m_nVal_SendInX1);
		m_EditSendInX1Out.InitVal(m_nVal_SendInX1Out);
		m_EditSendInX2.InitVal(m_nVal_SendInX2);
		m_EditSendInX2Out.InitVal(m_nVal_SendInX2Out);
		m_EditSendInX3.InitVal(m_nVal_SendInX3);
		m_EditSendInX3Out.InitVal(m_nVal_SendInX3Out);
		m_EditSendInX4.InitVal(m_nVal_SendInX4);
		m_EditSendInX4Out.InitVal(m_nVal_SendInX4Out);

		m_EditSendOutXPick.InitVal(m_nVal_SendOutXPick);
		m_EditSendOutX.InitVal(m_nVal_SendOutX);
		m_EditSendOutY.InitVal(m_nVal_SendOutY);
		m_EditSendOutZ.InitVal(m_nVal_SendOutZ);

		
	}
	else
	{
		m_nVal_TOP_LAYER = m_EditTopLayer.GetNval();
		m_nVal_BOTTOM_LAYER = m_EditBottomLayer.GetNval();
		m_nVal_ToTopZ = m_EditZToTop.GetNval();
		m_nVal_LAYER_DIST = m_EditLayerDist.GetNval();
		m_nVal_CUR_LAYER = m_EditCurLayer.GetNval();
		m_nVal_SendInInX = m_EditSendInInX.GetNval();
		m_nVal_SendInOutX = m_EditSendInOutX.GetNval();

		m_nVal_SendInX1	 = m_EditSendInX1.GetNval();
		m_nVal_SendInX1Out = m_EditSendInX1Out.GetNval();
		m_nVal_SendInX2 = m_EditSendInX2.GetNval();
		m_nVal_SendInX2Out  = m_EditSendInX2Out.GetNval();
		m_nVal_SendInX3 = m_EditSendInX3.GetNval();
		m_nVal_SendInX3Out = m_EditSendInX3Out.GetNval();
		m_nVal_SendInX4 = m_EditSendInX4.GetNval();
		m_nVal_SendInX4Out= m_EditSendInX4Out.GetNval();

		m_nVal_SendOutXPick = m_EditSendOutXPick.GetNval();
		m_nVal_SendOutX= m_EditSendOutX.GetNval();
		m_nVal_SendOutY = m_EditSendOutY.GetNval();
		m_nVal_SendOutZ  = m_EditSendOutZ.GetNval();


		g_MachDat.SetPara(ID_MACH_INPUT_TOP_LAYER_POS,m_nVal_TOP_LAYER);
		g_MachDat.SetPara(ID_MACH_INPUT_BOTTOM_LAYER_POS,m_nVal_BOTTOM_LAYER);
		g_MachDat.SetPara(ID_MACH_INPUT_TO_TOP_POS,m_nVal_ToTopZ);
		g_MachDat.SetPara(ID_MACH_INPUT_LAYER_DIST,m_nVal_LAYER_DIST);
		g_MachDat.SetPara(ID_MACH_INPUT_CUR_LAYER,m_nVal_CUR_LAYER);
		g_MachDat.SetPara(ID_MACH_SENDIN_X,m_nVal_SendInInX);
		g_MachDat.SetPara(ID_MACH_SENDIN_X_OUT,m_nVal_SendInOutX);

		g_MachDat.SetPara(ID_MACH_SENDIN_X1,m_nVal_SendInX1);
		g_MachDat.SetPara(ID_MACH_SENDIN_X1_OUT,m_nVal_SendInX1Out);
		g_MachDat.SetPara(ID_MACH_SENDIN_X2,m_nVal_SendInX2);
		g_MachDat.SetPara(ID_MACH_SENDIN_X2_OUT,m_nVal_SendInX2Out);
		g_MachDat.SetPara(ID_MACH_SENDIN_X3,m_nVal_SendInX3);
		g_MachDat.SetPara(ID_MACH_SENDIN_X3_OUT,m_nVal_SendInX3Out);
		g_MachDat.SetPara(ID_MACH_SENDIN_X4,m_nVal_SendInX4);
		g_MachDat.SetPara(ID_MACH_SENDIN_X4_OUT,m_nVal_SendInX4Out);

		g_MachDat.SetPara(ID_MACH_SEND_OUT_X_PICK,m_nVal_SendOutXPick);
		g_MachDat.SetPara(ID_MACH_SEND_OUT_X,m_nVal_SendOutX);
		g_MachDat.SetPara(ID_MACH_SEND_OUT_Y,m_nVal_SendOutY);
		g_MachDat.SetPara(ID_MACH_SEND_OUT_Z,m_nVal_SendOutZ);
	}
}


BOOL DlgUiSysInOut::OnInitDialog()
{
	CDialogBasEx::OnInitDialog();

	// TODO:  在此添加额外的初始化
	m_EditZToTop.SubclassDlgItem(IDC_EDIT_Z_TO_TOP,this);
	m_EditTopLayer.SubclassDlgItem(IDC_EDIT_TOP_LAYER,this);
	m_EditBottomLayer.SubclassDlgItem(IDC_EDIT_BOTTOM_LAYER,this);
	m_EditLayerNum.SubclassDlgItem(IDC_EDIT_LAYER_NUM,this);
	m_EditLayerDist.SubclassDlgItem(IDC_EDIT_LAYER_DIST,this);
	m_EditCurLayer.SubclassDlgItem(IDC_EDIT_CUR_LAYER,this);
	m_EditSendInInX.SubclassDlgItem(IDC_EDIT_SENDIN_INX,this);
	m_EditSendInOutX.SubclassDlgItem(IDC_EDIT_SENDIN_OUTX,this);

	m_EditSendInX1.SubclassDlgItem(IDC_EDIT_SENDIN_X1,this);
	m_EditSendInX1Out.SubclassDlgItem(IDC_EDIT_SENDIN_X1_OUT,this);
	m_EditSendInX2.SubclassDlgItem(IDC_EDIT_SENDIN_X2,this);
	m_EditSendInX2Out.SubclassDlgItem(IDC_EDIT_SENDIN_X2_OUT,this);
	m_EditSendInX3.SubclassDlgItem(IDC_EDIT_SENDIN_X3,this);
	m_EditSendInX3Out.SubclassDlgItem(IDC_EDIT_SENDIN_X3_OUT,this);
	m_EditSendInX4.SubclassDlgItem(IDC_EDIT_SENDIN_X4,this);
	m_EditSendInX4Out.SubclassDlgItem(IDC_EDIT_SENDIN_X4_OUT,this);

	m_EditSendOutXPick.SubclassDlgItem(IDC_EDIT_SNED_OUT_X_PICK,this);
	m_EditSendOutX.SubclassDlgItem(IDC_EDIT_SNED_OUT_X,this);
	m_EditSendOutY.SubclassDlgItem(IDC_EDIT_SNED_OUT_Y,this);
	m_EditSendOutZ.SubclassDlgItem(IDC_EDIT_SNED_OUT_Z,this);	

	m_BtnMvZToTop.SubclassDlgItem(IDC_BTN_MV_Z_TO_TOP,this);
	m_BtnMvTopLayer.SubclassDlgItem(IDC_BTN_MV_TOP_LAYER,this);
	m_BtnMvBottomLayer.SubclassDlgItem(IDC_BTN_MV_BOTTOM_LAYER,this);
	m_BtnLayerNum.SubclassDlgItem(IDC_BTN_LAYER_NUM,this);
	m_BtnPrepLayer.SubclassDlgItem(IDC_BTN_PREP_LAYER,this);
	m_BtnNextLayer.SubclassDlgItem(IDC_BTN_NEXT_LAYER,this);
	m_BtnMvSendInInX.SubclassDlgItem(IDC_BTN_SENDIN_INX,this);;
	m_BtnMvSendInOutX.SubclassDlgItem(IDC_BTN_SENDIN_OUTX,this);;

	m_BtnMvSendInX1.SubclassDlgItem(IDC_BTN_MV_SENDIN_X1,this);
	m_BtnMvSendInX1Out.SubclassDlgItem(IDC_BTN_MV_SENDIN_X1_OUT,this);
	m_BtnMvSendInX2.SubclassDlgItem(IDC_BTN_MV_SENDIN_X2,this);
	m_BtnMvSendInX2Out.SubclassDlgItem(IDC_BTN_MV_SENDIN_X2_OUT,this);
	m_BtnMvSendInX3.SubclassDlgItem(IDC_BTN_MV_SENDIN_X3,this);
	m_BtnMvSendInX3Out.SubclassDlgItem(IDC_BTN_MV_SENDIN_X3_OUT,this);
	m_BtnMvSendInX4.SubclassDlgItem(IDC_BTN_MV_SENDIN_X4,this);
	m_BtnMvSendInX4Out.SubclassDlgItem(IDC_BTN_MV_SENDIN_X4_OUT,this);
	
	m_BtnSendOutXPickmv.SubclassDlgItem(IDC_BTN_SEND_OUT_X_PICK_MV,this);
	m_BtnSendOutXmv.SubclassDlgItem(IDC_BTN_SNED_OUT_X_MV,this);
	m_BtnSenOutYMv.SubclassDlgItem(IDC_BTN_SEND_OUT_Y_MV,this);
	m_BtnSendOutZMv.SubclassDlgItem(IDC_BTN_SEND_OUT_Z_MV,this);

	m_BtnX1ToZero.SubclassDlgItem(IDC_BTN_X1_TOZERO,this);
	m_BtnX2ToZero.SubclassDlgItem(IDC_BTN_X2_TOZERO,this);
	m_BtnX3ToZero.SubclassDlgItem(IDC_BTN_X3_TOZERO,this);
	m_BtnX4ToZero.SubclassDlgItem(IDC_BTN_X4_TOZERO,this);
	m_BtnZToZero.SubclassDlgItem(IDC_BTN_Z_TOZERO,this);
	m_BtnXToZero.SubclassDlgItem(IDC_BTN_INX_TOZERO,this);
	m_BtnOutXToZero.SubclassDlgItem(IDC_BTN_OUTX_TOZERO,this);
	m_BtnOutYToZero.SubclassDlgItem(IDC_BTN_OUTY_TOZERO,this);
	m_BtnOutZToZero.SubclassDlgItem(IDC_BTN_OUTZ_TOZERO,this);

	int nMin=-100000,nVal=0,nMax = 10000000;

	
	m_EditZToTop.InitVal(nVal);
	m_EditZToTop.SetParams(nMax,nMin);
	m_EditTopLayer.InitVal(nVal);
	m_EditTopLayer.SetParams(nMax,nMin);
	m_EditBottomLayer.InitVal(nVal);
	m_EditBottomLayer.SetParams(nMax,nMin);
	m_EditLayerNum.InitVal(nVal);
	m_EditLayerNum.SetParams(nMax,nMin);
	m_EditLayerDist.InitVal(nVal);
	m_EditLayerDist.SetParams(nMax,nMin);
	m_EditCurLayer.InitVal(nVal);
	m_EditCurLayer.SetParams(nMax,nMin);
	


	m_EditSendInInX.InitVal(nVal);
	m_EditSendInInX.SetParams(nMax,nMin);
	m_EditSendInOutX.InitVal(nVal);
	m_EditSendInOutX.SetParams(nMax,nMin);

	m_EditSendInX1.InitVal(nVal);
	m_EditSendInX1.SetParams(nMax,nMin);
	m_EditSendInX1Out.InitVal(nVal);
	m_EditSendInX1Out.SetParams(nMax,nMin);
	m_EditSendInX2.InitVal(nVal);
	m_EditSendInX2.SetParams(nMax,nMin);
	m_EditSendInX2Out.InitVal(nVal);
	m_EditSendInX2Out.SetParams(nMax,nMin);
	m_EditSendInX3.InitVal(nVal);
	m_EditSendInX3.SetParams(nMax,nMin);
	m_EditSendInX3Out.InitVal(nVal);
	m_EditSendInX3Out.SetParams(nMax,nMin);
	m_EditSendInX4.InitVal(nVal);
	m_EditSendInX4.SetParams(nMax,nMin);
	m_EditSendInX4Out.InitVal(nVal);
	m_EditSendInX4Out.SetParams(nMax,nMin);

	m_EditSendOutXPick.InitVal(nVal);
	m_EditSendOutXPick.SetParams(nMax,nMin);
	m_EditSendOutX.InitVal(nVal);
	m_EditSendOutX.SetParams(nMax,nMin);
	m_EditSendOutY.InitVal(nVal);
	m_EditSendOutY.SetParams(nMax,nMin);
	m_EditSendOutZ.InitVal(nVal);
	m_EditSendOutZ.SetParams(nMax,nMin);

	return TRUE;  // return TRUE unless you set the focus to a control
	// 异常: OCX 属性页应返回 FALSE
}


void DlgUiSysInOut::OnBnClickedBtnSendinInx()
{
	// TODO: 在此添加控件通知处理程序代码
	if (m_pMtrX)
	{
		m_nVal_SendInInX = m_EditSendInInX.GetNval();
		m_pMtrX->MoveAbs(m_nVal_SendInInX);
		m_pMtrX->WaitStop();
	}
}


void DlgUiSysInOut::OnBnClickedBtnSendinOutx()
{
	if (m_pMtrX)
	{
		m_nVal_SendInOutX = m_EditSendInOutX.GetNval();
		m_pMtrX->MoveAbs(m_nVal_SendInOutX);
		m_pMtrX->WaitStop();
	}
}


void DlgUiSysInOut::OnBnClickedBtnInxTozero()
{
	// TODO: 在此添加控件通知处理程序代码
	if (m_pMtrX)
	{
		m_pMtrX->MoveAbs(0);
		m_pMtrX->WaitStop();
	}
}


void DlgUiSysInOut::OnBnClickedBtnMvZToTop()
{
	if (m_pMtrZ)
	{
		m_nVal_ToTopZ = m_EditZToTop.GetNval();

		m_pMtrZ->MoveAbs(m_nVal_ToTopZ);
		m_pMtrZ->WaitStop();
	}
}
