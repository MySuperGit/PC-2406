// DlgUiSysSpTx.cpp : 实现文件
//

#include "stdafx.h"
#include "IC_Bond.h"
#include "DlgUiSysSpTx.h"
#include "afxdialogex.h"


// DlgUiSysSpTx 对话框

IMPLEMENT_DYNAMIC(DlgUiSysSpTx, CDialogBasEx)

DlgUiSysSpTx::DlgUiSysSpTx(CWnd* pParent /*=NULL*/)
	: CDialogBasEx(DlgUiSysSpTx::IDD, pParent)
{

}

DlgUiSysSpTx::~DlgUiSysSpTx()
{
}

void DlgUiSysSpTx::DoDataExchange(CDataExchange* pDX)
{
	CDialogBasEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(DlgUiSysSpTx, CDialogBasEx)
	ON_BN_CLICKED(IDC_BTN_MV_TOP_LAYER, &DlgUiSysSpTx::OnBtnClickedMvTopLayer)
	ON_BN_CLICKED(IDC_BTN_MV_BOTTOM_LAYER, &DlgUiSysSpTx::OnBtnClickedmvBottomLayer)
	ON_BN_CLICKED(IDC_BTN_LAYER_NUM, &DlgUiSysSpTx::OnBtnClickedLayerNum)
	ON_BN_CLICKED(IDC_BTN_PREP_LAYER, &DlgUiSysSpTx::OnBtnClickedPrepLayer)
	ON_BN_CLICKED(IDC_BTN_NEXT_LAYER, &DlgUiSysSpTx::OnBtnClickedNextLayer)

	ON_BN_CLICKED(IDC_BTN_PICK_X_MV, &DlgUiSysSpTx::OnBtnClickedPickXMv)
	ON_BN_CLICKED(IDC_BTN_PICK_Y_MV, &DlgUiSysSpTx::OnBtnClickedPickYMv)
	ON_BN_CLICKED(IDC_BTN_SEND_Y1_MV, &DlgUiSysSpTx::OnBtnClickedSendY1Mv)
	ON_BN_CLICKED(IDC_BTN_SEND_Y2_MV, &DlgUiSysSpTx::OnBtnClickedSendY2Mv)

	ON_BN_CLICKED(IDC_BTN_BD_PICK_Y_MV, &DlgUiSysSpTx::OnBtnClickedBdPickYMv)
	ON_BN_CLICKED(IDC_BTN_BD_PICK_Z_MV, &DlgUiSysSpTx::OnBtnClickedBdPickZMv)
	ON_BN_CLICKED(IDC_BTN_BD_Y_MV, &DlgUiSysSpTx::OnBtnClickedBdYMv)
	ON_BN_CLICKED(IDC_BTN_BD_Z_MV, &DlgUiSysSpTx::OnBtnClickedBdZMv)

	ON_BN_CLICKED(IDC_BTN_BAD_Y_MV, &DlgUiSysSpTx::OnBtnClickedBadYMv)
	ON_BN_CLICKED(IDC_BTN_BAD_Z_MV, &DlgUiSysSpTx::OnBtnClickedBadZMv)

	ON_BN_CLICKED(IDC_BTN_SPX_TOZERO, &DlgUiSysSpTx::OnBtnClickedSpXTozero)
	ON_BN_CLICKED(IDC_BTN_SPY_TOZERO, &DlgUiSysSpTx::OnBtnClickedSpYTozero)
	ON_BN_CLICKED(IDC_BTN_SPZ_TOZERO, &DlgUiSysSpTx::OnBtnClickedSpZTozero)
	ON_BN_CLICKED(IDC_BTN_BDY_TOZERO, &DlgUiSysSpTx::OnBtnClickedBdYTozero)
	ON_BN_CLICKED(IDC_BTN_BDZ_TOZERO, &DlgUiSysSpTx::OnBtnClickedBdZTozero)
	ON_BN_CLICKED(IDC_BTN_BADY_TOZERO, &DlgUiSysSpTx::OnBtnClickedBadYTozero)
	ON_BN_CLICKED(IDC_BTN_BADZ_TOZERO, &DlgUiSysSpTx::OnBtnClickedBadZTozero)
	ON_WM_SHOWWINDOW()
END_MESSAGE_MAP()


// DlgUiSysSpTx 消息处理程序

BOOL DlgUiSysSpTx::OnInitDialog()
{
	CDialogBasEx::OnInitDialog();

	m_EditTopLayer.SubclassDlgItem(IDC_EDIT_TOP_LAYER,this);
	m_EditBottomLayer.SubclassDlgItem(IDC_EDIT_BOTTOM_LAYER,this);
	m_EditLayerNum.SubclassDlgItem(IDC_EDIT_LAYER_NUM,this);
	m_EditLayerDist.SubclassDlgItem(IDC_EDIT_LAYER_DIST,this);
	m_EditCurLayer.SubclassDlgItem(IDC_EDIT_CUR_LAYER,this);

	m_EditPickX.SubclassDlgItem(IDC_EDIT_PICK_X,this);
	m_EditPickY.SubclassDlgItem(IDC_EDIT_PICK_Y,this);
	m_EditSendY1.SubclassDlgItem(IDC_EDIT_SNED_Y1,this);
	m_EditSendY2.SubclassDlgItem(IDC_EDIT_SNED_Y2,this);

	m_EditBdPickY.SubclassDlgItem(IDC_EDIT_BD_PICK_Y,this);
	m_EditBdPickZ.SubclassDlgItem(IDC_EDIT_BD_PICK_Z,this);
	m_EditBdY.SubclassDlgItem(IDC_EDIT_BD_Y,this);
	m_EditBdZ.SubclassDlgItem(IDC_EDIT_BD_Z,this);

	m_EditBadY.SubclassDlgItem(IDC_EDIT_BAD_Y,this);
	m_EditBadZ.SubclassDlgItem(IDC_EDIT_BAD_Z,this);

	m_BtnMvTopLayer.SubclassDlgItem(IDC_BTN_MV_TOP_LAYER,this);
	m_BtnMvBottomLayer.SubclassDlgItem(IDC_BTN_MV_BOTTOM_LAYER,this);
	m_BtnLayerNum.SubclassDlgItem(IDC_BTN_LAYER_NUM,this);
	m_BtnPrepLayer.SubclassDlgItem(IDC_BTN_PREP_LAYER,this);
	m_BtnNextLayer.SubclassDlgItem(IDC_BTN_NEXT_LAYER,this);

	m_BtnPickXMv.SubclassDlgItem(IDC_BTN_PICK_X_MV,this);
	m_BtnPickYMv.SubclassDlgItem(IDC_BTN_PICK_Y_MV,this);
	m_BtnSendY1Mv.SubclassDlgItem(IDC_BTN_SEND_Y1_MV,this);
	m_BtnSendY2Mv.SubclassDlgItem(IDC_BTN_SEND_Y2_MV,this);

	m_BtnBdPickYMv.SubclassDlgItem(IDC_BTN_BD_PICK_Y_MV,this);
	m_BtnBdPickZMv.SubclassDlgItem(IDC_BTN_BD_PICK_Z_MV,this);
	m_BtnBdYMv.SubclassDlgItem(IDC_BTN_BD_Y_MV,this);
	m_BtnBdZMv.SubclassDlgItem(IDC_BTN_BD_Z_MV,this);

	m_BtnBadYMv.SubclassDlgItem(IDC_BTN_BAD_Y_MV,this);
	m_BtnBadZMv.SubclassDlgItem(IDC_BTN_BAD_Z_MV,this);

	m_BtnSpXTozero.SubclassDlgItem(IDC_BTN_SPX_TOZERO,this);
	m_BtnSpYTozeor.SubclassDlgItem(IDC_BTN_SPY_TOZERO,this);
	m_BtnSpZTozero.SubclassDlgItem(IDC_BTN_SPZ_TOZERO,this);
	m_BtnBdYTozero.SubclassDlgItem(IDC_BTN_BDY_TOZERO,this);
	m_BtnBdZTozero.SubclassDlgItem(IDC_BTN_BDZ_TOZERO,this);
	m_BtnBadYTozero.SubclassDlgItem(IDC_BTN_BADY_TOZERO,this);
	m_BtnBadZTozero.SubclassDlgItem(IDC_BTN_BADZ_TOZERO,this);

	int nMin=-100000,nVal=0,nMax = 10000000;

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

	m_EditPickX.InitVal(nVal);
	m_EditPickX.SetParams(nMax,nMin);
	m_EditPickY.InitVal(nVal);
	m_EditPickY.SetParams(nMax,nMin);
	m_EditSendY1.InitVal(nVal);
	m_EditSendY1.SetParams(nMax,nMin);
	m_EditSendY2.InitVal(nVal);
	m_EditSendY2.SetParams(nMax,nMin);

	m_EditBdPickY.InitVal(nVal);
	m_EditBdPickY.SetParams(nMax,nMin);
	m_EditBdPickZ.InitVal(nVal);
	m_EditBdPickZ.SetParams(nMax,nMin);
	m_EditBdY.InitVal(nVal);
	m_EditBdY.SetParams(nMax,nMin);
	m_EditBdZ.InitVal(nVal);
	m_EditBdZ.SetParams(nMax,nMin);

	m_EditBadY.InitVal(nVal);
	m_EditBadY.SetParams(nMax,nMin);
	m_EditBadZ.InitVal(nVal);
	m_EditBadZ.SetParams(nMax,nMin);

	return TRUE;  // return TRUE unless you set the focus to a control
	// 异常: OCX 属性页应返回 FALSE
}

void DlgUiSysSpTx::OnShowWindow(BOOL bShow, UINT nStatus)
{
	CDialogBasEx::OnShowWindow(bShow, nStatus);
	if (bShow)
	{
			m_nVal_TOP_LAYER = g_MachDat.GetPara(ID_MACH_SP4_TOP_LARYER);
			m_nVal_BOTTOM_LAYER = g_MachDat.GetPara(ID_MACH_SP4_BOTTOM_LAYER);
			m_nVal_LAYER_NUM = g_MachDat.GetPara(ID_MACH_SP4_LAYER_NUM);
			m_nVal_LAYER_DIST = g_MachDat.GetPara(ID_MACH_SP4_LAYER_DIST); 
			m_nVal_CUR_LAYER = g_MachDat.GetPara(ID_MACH_SP4_CUR_LAYER);

			m_nVal_PICK_X = g_MachDat.GetPara(ID_MACH_SP4_PICK_X);
			m_nVal_PICK_Y = g_MachDat.GetPara(ID_MACH_SP4_PICK_Y);
			m_nVal_SNED_Y1 = g_MachDat.GetPara(ID_MACH_SP4_SEND_Y1);
			m_nVal_SNED_Y2 = g_MachDat.GetPara(ID_MACH_SP4_SEND_Y2);

			m_nVal_BD_PICK_Y = g_MachDat.GetPara(ID_MACH_BD4_PICK_Y);
			m_nVal_BD_PICK_Z = g_MachDat.GetPara(ID_MACH_BD4_PICK_Z);
			m_nVal_BD_Y  = g_MachDat.GetPara(ID_MACH_BD4_BD_Y);
			m_nVal_BD_Z = g_MachDat.GetPara(ID_MACH_BD4_BD_Z);

			m_nVal_BAD_Y = g_MachDat.GetPara(ID_MACH_BAD_Y);
			m_nVal_BAD_Z = g_MachDat.GetPara(ID_MACH_BAD_Z);

			m_EditTopLayer.InitVal(m_nVal_TOP_LAYER);
			m_EditBottomLayer.InitVal(m_nVal_BOTTOM_LAYER);
			m_EditLayerNum.InitVal(m_nVal_LAYER_NUM);
			m_EditLayerDist.InitVal(m_nVal_LAYER_DIST);
			m_EditCurLayer.InitVal(m_nVal_CUR_LAYER);

			m_EditPickX.InitVal(m_nVal_PICK_X);
			m_EditPickY.InitVal(m_nVal_PICK_Y);
			m_EditSendY1.InitVal(m_nVal_SNED_Y1);
			m_EditSendY2.InitVal(m_nVal_SNED_Y2);

			m_EditBdPickY.InitVal(m_nVal_BD_PICK_Y);
			m_EditBdPickZ.InitVal(m_nVal_BD_PICK_Z);
			m_EditBdY.InitVal(m_nVal_BD_Y);
			m_EditBdZ.InitVal(m_nVal_BD_Z);

			m_EditBadY.InitVal(m_nVal_BAD_Y);
			m_EditBadZ.InitVal(m_nVal_BAD_Z);
	}
	else
	{
		m_nVal_TOP_LAYER = m_EditTopLayer.GetNval();
		m_nVal_BOTTOM_LAYER = m_EditBottomLayer.GetNval();
		m_nVal_LAYER_NUM = m_EditLayerNum.GetNval();
		m_nVal_LAYER_DIST = m_EditLayerDist.GetNval(); 
		m_nVal_CUR_LAYER = m_EditCurLayer.GetNval();

		m_nVal_PICK_X = m_EditPickX.GetNval();
		m_nVal_PICK_Y = m_EditPickY.GetNval();
		m_nVal_SNED_Y1 = m_EditSendY1.GetNval();
		m_nVal_SNED_Y2 = m_EditSendY2.GetNval();

		m_nVal_BD_PICK_Y = m_EditBdPickY.GetNval();
		m_nVal_BD_PICK_Z = m_EditBdPickZ.GetNval();
		m_nVal_BD_Y  = m_EditBdY.GetNval();
		m_nVal_BD_Z = m_EditBdZ.GetNval();

		m_nVal_BAD_Y = m_EditBadY.GetNval();
		m_nVal_BAD_Z = m_EditBadZ.GetNval();


		g_MachDat.SetPara(ID_MACH_SP4_TOP_LARYER,m_nVal_TOP_LAYER);
		g_MachDat.SetPara(ID_MACH_SP4_BOTTOM_LAYER,m_nVal_BOTTOM_LAYER);
		g_MachDat.SetPara(ID_MACH_SP4_LAYER_NUM,m_nVal_LAYER_NUM);
		g_MachDat.SetPara(ID_MACH_SP4_LAYER_DIST,m_nVal_LAYER_DIST);
		g_MachDat.SetPara(ID_MACH_SP4_CUR_LAYER,m_nVal_LAYER_DIST);

		g_MachDat.SetPara(ID_MACH_SP4_PICK_X,m_nVal_PICK_X);
		g_MachDat.SetPara(ID_MACH_SP4_PICK_Y,m_nVal_PICK_Y);
		g_MachDat.SetPara(ID_MACH_SP4_SEND_Y1,m_nVal_SNED_Y1);
		g_MachDat.SetPara(ID_MACH_SP4_SEND_Y2,m_nVal_SNED_Y2);

		g_MachDat.SetPara(ID_MACH_BD4_PICK_Y,m_nVal_BD_PICK_Y);
		g_MachDat.SetPara(ID_MACH_BD4_PICK_Z,m_nVal_BD_PICK_Z);
		g_MachDat.SetPara(ID_MACH_BD4_BD_Y,m_nVal_BD_Y);
		g_MachDat.SetPara(ID_MACH_BD4_BD_Z,m_nVal_BD_Z);

		g_MachDat.SetPara(ID_MACH_BAD_Y,m_nVal_BAD_Y);
		g_MachDat.SetPara(ID_MACH_BAD_Z,m_nVal_BAD_Z);
	}
}

void DlgUiSysSpTx::OnBtnClickedMvTopLayer()
{
	if (pmtrSpZ)
	{
		m_nVal_TOP_LAYER = m_EditTopLayer.GetNval();

		pmtrSpZ->MoveAbs(m_nVal_TOP_LAYER);
		pmtrSpZ->WaitStop();
	}
}

void DlgUiSysSpTx::OnBtnClickedmvBottomLayer()
{
	if (pmtrSpZ)
	{
		m_nVal_BOTTOM_LAYER = m_EditBottomLayer.GetNval();

		pmtrSpZ->MoveAbs(m_nVal_BOTTOM_LAYER);
		pmtrSpZ->WaitStop();
	}
}

void DlgUiSysSpTx::OnBtnClickedLayerNum()
{
	m_nVal_LAYER_NUM = m_EditLayerNum.GetNval();
	m_nVal_LAYER_DIST = m_EditLayerDist.GetNval();
}

void DlgUiSysSpTx::OnBtnClickedPrepLayer()
{
	if (m_nVal_CUR_LAYER<=0)
		return;

	m_nVal_CUR_LAYER-=1;
	if (pmtrSpZ)
	{
		int pos = m_nVal_BOTTOM_LAYER + m_nVal_LAYER_DIST*(m_nVal_CUR_LAYER-1);
		pmtrSpZ->MoveAbs(pos);
		pmtrSpZ->WaitStop();
	}

	m_EditCurLayer.InitVal(m_nVal_CUR_LAYER);
}

void DlgUiSysSpTx::OnBtnClickedNextLayer()
{
	if (m_nVal_CUR_LAYER>=m_nVal_LAYER_NUM)
		return;

	m_nVal_CUR_LAYER+=1;
	if (pmtrSpZ)
	{
		int pos = m_nVal_BOTTOM_LAYER + m_nVal_LAYER_DIST*(m_nVal_CUR_LAYER-1);
		pmtrSpZ->MoveAbs(pos);
		pmtrSpZ->WaitStop();
	}

	m_EditCurLayer.InitVal(m_nVal_CUR_LAYER);

}

void DlgUiSysSpTx::OnBtnClickedPickXMv()
{
	if (pmtrSpX)
	{
		m_nVal_PICK_X = m_EditPickX.GetNval();
		pmtrSpX->MoveAbs(m_nVal_PICK_X);
		pmtrSpX->WaitStop();
	}
}


void DlgUiSysSpTx::OnBtnClickedPickYMv()
{
	if (pmtrSpY)
	{
		m_nVal_PICK_Y = m_EditPickY.GetNval();
		pmtrSpY->MoveAbs(m_nVal_PICK_Y);
		pmtrSpY->WaitStop();
	}
}

void DlgUiSysSpTx::OnBtnClickedSendY1Mv()
{
	if (pmtrSpY)
	{
		m_nVal_SNED_Y1 = m_EditSendY1.GetNval();
		pmtrSpY->MoveAbs(m_nVal_SNED_Y1);
		pmtrSpY->WaitStop();
	}

}

void DlgUiSysSpTx::OnBtnClickedSendY2Mv()
{
	if (pmtrSpY)
	{
		m_nVal_SNED_Y2 = m_EditSendY2.GetNval();
		pmtrSpY->MoveAbs(m_nVal_SNED_Y2);
		pmtrSpY->WaitStop();
	}
}

void DlgUiSysSpTx::OnBtnClickedBdPickYMv()
{
	if (pmtrBdPKY)
	{
		m_nVal_BD_PICK_Y = m_EditBdPickY.GetNval();
		pmtrBdPKY->MoveAbs(m_nVal_BD_PICK_Y);
		pmtrBdPKY->WaitStop();
	}
}

void DlgUiSysSpTx::OnBtnClickedBdPickZMv()
{
	if (pmtrBdPKZ)
	{
		m_nVal_BD_PICK_Z = m_EditBdPickZ.GetNval();
		pmtrBdPKZ->MoveAbs(m_nVal_BD_PICK_Z);
		pmtrBdPKZ->WaitStop();
	}
}

void DlgUiSysSpTx::OnBtnClickedBdYMv()
{
	if (pmtrBdPKY)
	{
		m_nVal_BD_Y = m_EditBdY.GetNval();
		pmtrBdPKY->MoveAbs(m_nVal_BD_Y);
		pmtrBdPKY->WaitStop();
	}
}

void DlgUiSysSpTx::OnBtnClickedBdZMv()
{
	if (pmtrBdPKZ)
	{
		m_nVal_BD_Z = m_EditBdZ.GetNval();
		pmtrBdPKZ->MoveAbs(m_nVal_BD_Z);
		pmtrBdPKZ->WaitStop();
	}
}


void DlgUiSysSpTx::OnBtnClickedBadYMv()
{
	if (pmtrBadY)
	{
		m_nVal_BAD_Y = m_EditBadY.GetNval();
		pmtrBadY->MoveAbs(m_nVal_BAD_Y);
		pmtrBadZ->WaitStop();
	}
}

void DlgUiSysSpTx::OnBtnClickedBadZMv()
{
	if (pmtrBadZ)
	{
		m_nVal_BAD_Z = m_EditBadZ.GetNval();
		pmtrBadZ->MoveAbs(m_nVal_BAD_Z);
		pmtrBadZ->WaitStop();
	}
}


void DlgUiSysSpTx::OnBtnClickedSpXTozero()
{
	if (pmtrSpX)
	{
		pmtrSpX->MoveAbs(0);
		pmtrSpX->WaitStop();
	}
}

void DlgUiSysSpTx::OnBtnClickedSpYTozero()
{
	if (pmtrSpY)
	{
		pmtrSpY->MoveAbs(0);
		pmtrSpY->WaitStop();
	}
}

void DlgUiSysSpTx::OnBtnClickedSpZTozero()
{
	if (pmtrSpZ)
	{
		pmtrSpZ->MoveAbs(0);
		pmtrSpZ->WaitStop();
	}
}

void DlgUiSysSpTx::OnBtnClickedBdYTozero()
{
	if (pmtrBdPKY)
	{
		pmtrBdPKY->MoveAbs(0);
		pmtrBdPKY->WaitStop();
	}
}

void DlgUiSysSpTx::OnBtnClickedBdZTozero()
{
	if (pmtrBdPKZ)
	{
		pmtrBdPKZ->MoveAbs(0);
		pmtrBdPKZ->WaitStop();
	}
}

void DlgUiSysSpTx::OnBtnClickedBadYTozero()
{
	if (pmtrBadY)
	{
		pmtrBadY->MoveAbs(0);
		pmtrBadY->WaitStop();
	}
}

void DlgUiSysSpTx::OnBtnClickedBadZTozero()
{
	if (pmtrBadZ)
	{
		pmtrBadZ->MoveAbs(0);
		pmtrBadZ->WaitStop();
	}
}
