// DlgUiSysSpBd.cpp : 实现文件
//

#include "stdafx.h"
#include "IC_Bond.h"
#include "DlgUiSysSpBd.h"
#include "afxdialogex.h"


// DlgUiSysSpBd 对话框

IMPLEMENT_DYNAMIC(DlgUiSysSpBd, CDialogBasEx)

DlgUiSysSpBd::DlgUiSysSpBd(CWnd* pParent /*=NULL*/)
	: CDialogBasEx(DlgUiSysSpBd::IDD, pParent)
{
	m_curPage = 0;

	m_nVal_TOP_LAYER=0,
		m_nVal_BOTTOM_LAYER=0,
		m_nVal_LAYER_NUM=0, 
		m_nVal_LAYER_DIST=0, 
		m_nVal_CUR_LAYER=0,

		m_nVal_BD_PICK_Y=0,
		m_nVal_BD_PICK_Z=0,
		m_nVal_BD_Y =0,
		m_nVal_BD_Z=0,
		m_nVal_BD_READY_Z = 0;

		//取料位置 点胶
		m_nVal_EP_Y=0,
		m_nVal_EP_Z=0 ,

		m_nVal_GJ_START_X=0,
		m_nVal_GJ_END_X=0 ,
		m_nVal_GJ_READY_X = 0;
		m_nVal_GJ_Y=0 ,
		m_nVal_GJ_START_Z=0,
		m_nVal_GJ_Z=0 ,

		m_nVal_PICK_X=0,
		m_nVal_PICK_Y=0,
		m_nVal_SNED_Y1=0 ,
		m_nVal_SNED_Y2=0; 



	pmtrBdPKY=NULL;
	pmtrBdPKZ=NULL;

	pmtrGjX=NULL;
	pmtrGjY=NULL;
	pmtrGjZ=NULL;

	pmtrSpX=NULL;
	pmtrSpY=NULL;
	pmtrSpZ=NULL;

}

DlgUiSysSpBd::~DlgUiSysSpBd()
{
}

void DlgUiSysSpBd::DoDataExchange(CDataExchange* pDX)
{
	CDialogBasEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(DlgUiSysSpBd, CDialogBasEx)
	ON_BN_CLICKED(IDC_BTN_MV_TOP_LAYER, &DlgUiSysSpBd::OnBtnClickedMvTopLayer)
	ON_BN_CLICKED(IDC_BTN_MV_BOTTOM_LAYER, &DlgUiSysSpBd::OnBtnClickedmvBottomLayer)
	ON_BN_CLICKED(IDC_BTN_LAYER_NUM, &DlgUiSysSpBd::OnBtnClickedLayerNum)
	ON_BN_CLICKED(IDC_BTN_PREP_LAYER, &DlgUiSysSpBd::OnBtnClickedPrepLayer)
	ON_BN_CLICKED(IDC_BTN_NEXT_LAYER, &DlgUiSysSpBd::OnBtnClickedNextLayer)

	ON_BN_CLICKED(IDC_BTN_PICK_X_MV, &DlgUiSysSpBd::OnBtnClickedPickXMv)
	ON_BN_CLICKED(IDC_BTN_PICK_Y_MV, &DlgUiSysSpBd::OnBtnClickedPickYMv)
	ON_BN_CLICKED(IDC_BTN_SEND_Y1_MV, &DlgUiSysSpBd::OnBtnClickedSendY1Mv)
	ON_BN_CLICKED(IDC_BTN_SEND_Y2_MV, &DlgUiSysSpBd::OnBtnClickedSendY2Mv)

	ON_BN_CLICKED(IDC_BTN_BD_PICK_Y_MV, &DlgUiSysSpBd::OnBtnClickedBdPickYMv)
	ON_BN_CLICKED(IDC_BTN_BD_PICK_Z_MV, &DlgUiSysSpBd::OnBtnClickedBdPickZMv)
	ON_BN_CLICKED(IDC_BTN_BD_Y_MV, &DlgUiSysSpBd::OnBtnClickedBdYMv)
	ON_BN_CLICKED(IDC_BTN_BD_Z_MV, &DlgUiSysSpBd::OnBtnClickedBdZMv)
	ON_BN_CLICKED(IDC_BTN_READY_Z_MV, &DlgUiSysSpBd::OnBtnClickedBdReadyZMv)

	ON_BN_CLICKED(IDC_BTN_GJ_START_X_MV, &DlgUiSysSpBd::OnBtnClickedGjStartXMv)
	ON_BN_CLICKED(IDC_BTN_GJ_END_X_MV, &DlgUiSysSpBd::OnBtnClickedGjEndXMv)
	ON_BN_CLICKED(IDC_BTN_GJ_READY_X_MV, &DlgUiSysSpBd::OnBtnClickedGjReadyXMv)
	ON_BN_CLICKED(IDC_BTN_GJ_Y_MV, &DlgUiSysSpBd::OnBtnClickedGjYMv)
	ON_BN_CLICKED(IDC_BTN_GJ_START_Z_MV, &DlgUiSysSpBd::OnBtnClickedGjStartZMv)
	ON_BN_CLICKED(IDC_BTN_GJ_Z_MV, &DlgUiSysSpBd::OnBtnClickedGjZMv)

	ON_BN_CLICKED(IDC_BTN_EP_Y_MV, &DlgUiSysSpBd::OnBtnClickedEpYMv)
	ON_BN_CLICKED(IDC_BTN_EP_Z_MV, &DlgUiSysSpBd::OnBtnClickedEpZMv)

	ON_BN_CLICKED(IDC_BTN_SPX_TOZERO, &DlgUiSysSpBd::OnBtnClickedSpXTozero)
	ON_BN_CLICKED(IDC_BTN_SPY_TOZERO, &DlgUiSysSpBd::OnBtnClickedSpYTozero)
	ON_BN_CLICKED(IDC_BTN_SPZ_TOZERO, &DlgUiSysSpBd::OnBtnClickedSpZTozero)
	ON_BN_CLICKED(IDC_BTN_BDY_TOZERO, &DlgUiSysSpBd::OnBtnClickedBdYTozero)
	ON_BN_CLICKED(IDC_BTN_BDZ_TOZERO, &DlgUiSysSpBd::OnBtnClickedBdZTozero)
	ON_BN_CLICKED(IDC_BTN_GJX_TOZERO, &DlgUiSysSpBd::OnBtnClickedGjXTozero)
	ON_BN_CLICKED(IDC_BTN_GJY_TOZERO, &DlgUiSysSpBd::OnBtnClickedGjYTozero)
	ON_BN_CLICKED(IDC_BTN_GJZ_TOZERO, &DlgUiSysSpBd::OnBtnClickedGjZTozero)

	ON_WM_SHOWWINDOW()

END_MESSAGE_MAP()


// DlgUiSysSpBd 消息处理程序
BOOL DlgUiSysSpBd::OnInitDialog()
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
	m_EditBdReadyZ.SubclassDlgItem(IDC_EDIT_READY_Z,this);

	m_EditGjStartX.SubclassDlgItem(IDC_EDIT_GJ_START_X,this);
	m_EditGjEndX.SubclassDlgItem(IDC_EDIT_GJ_END_X,this);
	m_EditGjReadyX.SubclassDlgItem(IDC_EDIT_GJ_READY_X,this);
	m_EditGjY.SubclassDlgItem(IDC_EDIT_GJ_Y,this);
	m_EditGjStartZ.SubclassDlgItem(IDC_EDIT_GJ_START_Z,this);
	m_EditGjZ.SubclassDlgItem(IDC_EDIT_GJ_Z,this);

	m_EditEpY.SubclassDlgItem(IDC_EDIT_EP_Y,this);
	m_EditEpZ.SubclassDlgItem(IDC_EDIT_EP_Z,this);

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
	m_BtnBdReadyZMv.SubclassDlgItem(IDC_BTN_READY_Z_MV,this);

	m_BtnGjStartXMv.SubclassDlgItem(IDC_BTN_GJ_START_X_MV,this);
	m_BtnGjEndXMv.SubclassDlgItem(IDC_BTN_GJ_END_X_MV,this);
	m_BtnGjReadyXMv.SubclassDlgItem(IDC_BTN_GJ_READY_X_MV,this);
	m_BtnGjYMv.SubclassDlgItem(IDC_BTN_GJ_Y_MV,this);
	m_BtnGjStartZMv.SubclassDlgItem(IDC_BTN_GJ_START_Z_MV,this);
	m_BtnGjZMv.SubclassDlgItem(IDC_BTN_GJ_Z_MV,this);

	m_BtnEpYMv.SubclassDlgItem(IDC_BTN_EP_Y_MV,this);
	m_BtnEpZMv.SubclassDlgItem(IDC_BTN_EP_Z_MV,this);

	m_BtnSpXTozero.SubclassDlgItem(IDC_BTN_SPX_TOZERO,this);
	m_BtnSpYTozeor.SubclassDlgItem(IDC_BTN_SPY_TOZERO,this);
	m_BtnSpZTozero.SubclassDlgItem(IDC_BTN_SPZ_TOZERO,this);
	m_BtnBdYTozero.SubclassDlgItem(IDC_BTN_BDY_TOZERO,this);
	m_BtnBdZTozero.SubclassDlgItem(IDC_BTN_BDZ_TOZERO,this);
	m_BtnGjXTozero.SubclassDlgItem(IDC_BTN_GJX_TOZERO,this);
	m_BtnGjYTozero.SubclassDlgItem(IDC_BTN_GJY_TOZERO,this);
	m_BtnGjZTozero.SubclassDlgItem(IDC_BTN_GJZ_TOZERO,this);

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
	m_EditBdReadyZ.InitVal(nVal);
	m_EditBdReadyZ.SetParams(nMax,nMin);

	m_EditGjStartX.InitVal(nVal);
	m_EditGjStartX.SetParams(nMax,nMin);
	m_EditGjEndX.InitVal(nVal);
	m_EditGjEndX.SetParams(nMax,nMin);
	m_EditGjReadyX.InitVal(nVal);
	m_EditGjReadyX.SetParams(nMax,nMin);
	m_EditGjY.InitVal(nVal);
	m_EditGjY.SetParams(nMax,nMin);
	m_EditGjStartZ.InitVal(nVal);
	m_EditGjStartZ.SetParams(nMax,nMin);
	m_EditGjZ.InitVal(nVal);
	m_EditGjZ.SetParams(nMax,nMin);

	m_EditEpY.InitVal(nVal);
	m_EditEpY.SetParams(nMax,nMin);
	m_EditEpZ.InitVal(nVal);
	m_EditEpZ.SetParams(nMax,nMin);

	return TRUE;  // return TRUE unless you set the focus to a control
	// 异常: OCX 属性页应返回 FALSE
}

void DlgUiSysSpBd::OnShowWindow(BOOL bShow, UINT nStatus)
{
	CDialogBasEx::OnShowWindow(bShow, nStatus);
	if (bShow)
	{
		m_nVal_TOP_LAYER = g_MachDat.GetPara(ID_MACH_SP1_TOP_LARYER + m_curPage*100);
		m_nVal_BOTTOM_LAYER = g_MachDat.GetPara(ID_MACH_SP1_BOTTOM_LAYER + m_curPage*100);
		m_nVal_LAYER_NUM = g_MachDat.GetPara(ID_MACH_SP1_LAYER_NUM + m_curPage*100);
		m_nVal_LAYER_DIST = g_MachDat.GetPara(ID_MACH_SP1_LAYER_DIST + m_curPage*100);
		m_nVal_CUR_LAYER = g_MachDat.GetPara(ID_MACH_SP1_CUR_LAYER + m_curPage*100);

		m_nVal_PICK_X = g_MachDat.GetPara(ID_MACH_SP1_PICK_X + m_curPage*100);
		m_nVal_PICK_Y= g_MachDat.GetPara(ID_MACH_SP1_PICK_Y + m_curPage*100);
		m_nVal_SNED_Y1= g_MachDat.GetPara(ID_MACH_SP1_SEND_Y1 + m_curPage*100);
		m_nVal_SNED_Y2= g_MachDat.GetPara(ID_MACH_SP1_SEND_Y2 + m_curPage*100);

		m_nVal_BD_PICK_Y = g_MachDat.GetPara(ID_MACH_BD1_PICK_Y + m_curPage*100);
		m_nVal_BD_PICK_Z = g_MachDat.GetPara(ID_MACH_BD1_PICK_Z + m_curPage*100);
		m_nVal_BD_Y = g_MachDat.GetPara(ID_MACH_BD1_BD_Y + m_curPage*100);
		m_nVal_BD_Z = g_MachDat.GetPara(ID_MACH_BD1_BD_Z + m_curPage*100);
		m_nVal_BD_READY_Z = g_MachDat.GetPara(ID_MACH_BD1_BD_READY_Z + m_curPage*100);

		m_nVal_GJ_START_X = g_MachDat.GetPara(ID_MACH_GJ1_START_X + m_curPage*100);
		m_nVal_GJ_END_X = g_MachDat.GetPara(ID_MACH_GJ1_END_X + m_curPage*100);
		m_nVal_GJ_READY_X = g_MachDat.GetPara(ID_MACH_GJ1_READY_X + m_curPage*100);
		m_nVal_GJ_Y = g_MachDat.GetPara(ID_MACH_GJ1_Y + m_curPage*100);
		m_nVal_GJ_START_Z = g_MachDat.GetPara(ID_MACH_GJ1_START_Z + m_curPage*100);
		m_nVal_GJ_Z = g_MachDat.GetPara(ID_MACH_GJ1_Z + m_curPage*100);

		//取料位置 点胶
		m_nVal_EP_Y = g_MachDat.GetPara(ID_MACH_EP1_Y + m_curPage*100);
		m_nVal_EP_Z = g_MachDat.GetPara(ID_MACH_EP1_Z + m_curPage*100);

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
		m_EditBdReadyZ.InitVal(m_nVal_BD_READY_Z);		

		m_EditGjStartX.InitVal(m_nVal_GJ_START_X);
		m_EditGjEndX.InitVal(m_nVal_GJ_END_X);
		m_EditGjReadyX.InitVal(m_nVal_GJ_READY_X);
		m_EditGjY.InitVal(m_nVal_GJ_Y);
		m_EditGjStartZ.InitVal(m_nVal_GJ_START_Z);
		m_EditGjZ.InitVal(m_nVal_GJ_Z);

		m_EditEpY.InitVal(m_nVal_EP_Y);
		m_EditEpZ.InitVal(m_nVal_EP_Z);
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
			m_nVal_BD_READY_Z = m_EditBdReadyZ.GetNval();

			m_nVal_GJ_START_X = m_EditGjStartX.GetNval();
			m_nVal_GJ_END_X  = m_EditGjEndX.GetNval();
			m_nVal_GJ_READY_X = m_EditGjReadyX.GetNval();
			m_nVal_GJ_Y  = m_EditGjY.GetNval();
			m_nVal_GJ_START_Z  = m_EditGjStartZ.GetNval();
			m_nVal_GJ_Z   = m_EditGjZ.GetNval();

			//取料位置 点胶
			m_nVal_EP_Y  = m_EditEpY.GetNval();
			m_nVal_EP_Z  =m_EditEpZ.GetNval();


			g_MachDat.SetPara(ID_MACH_SP1_TOP_LARYER + m_curPage*100,m_nVal_TOP_LAYER);
			g_MachDat.SetPara(ID_MACH_SP1_BOTTOM_LAYER + m_curPage*100,m_nVal_BOTTOM_LAYER);
			g_MachDat.SetPara(ID_MACH_SP1_LAYER_NUM + m_curPage*100,m_nVal_LAYER_NUM);
			g_MachDat.SetPara(ID_MACH_SP1_LAYER_DIST + m_curPage*100,m_nVal_LAYER_DIST);
			g_MachDat.SetPara(ID_MACH_SP1_CUR_LAYER + m_curPage*100,m_nVal_CUR_LAYER);

			g_MachDat.SetPara(ID_MACH_SP1_PICK_X + m_curPage*100,m_nVal_PICK_X);
			g_MachDat.SetPara(ID_MACH_SP1_PICK_Y + m_curPage*100,m_nVal_PICK_Y);
			g_MachDat.SetPara(ID_MACH_SP1_SEND_Y1 + m_curPage*100,m_nVal_SNED_Y1);
			g_MachDat.SetPara(ID_MACH_SP1_SEND_Y2 + m_curPage*100,m_nVal_SNED_Y2);

			g_MachDat.SetPara(ID_MACH_BD1_PICK_Y + m_curPage*100,m_nVal_BD_PICK_Y);
			g_MachDat.SetPara(ID_MACH_BD1_PICK_Z + m_curPage*100,m_nVal_BD_PICK_Z);
			g_MachDat.SetPara(ID_MACH_BD1_BD_Y + m_curPage*100,m_nVal_BD_Y);
			g_MachDat.SetPara(ID_MACH_BD1_BD_Z + m_curPage*100,m_nVal_BD_Z);
			g_MachDat.SetPara(ID_MACH_BD1_BD_READY_Z+ m_curPage*100,m_nVal_BD_READY_Z);

			g_MachDat.SetPara(ID_MACH_GJ1_START_X + m_curPage*100,m_nVal_GJ_START_X);
			g_MachDat.SetPara(ID_MACH_GJ1_END_X + m_curPage*100,m_nVal_GJ_END_X);
			g_MachDat.SetPara(ID_MACH_GJ1_READY_X + m_curPage*100,m_nVal_GJ_READY_X);
			g_MachDat.SetPara(ID_MACH_GJ1_Y + m_curPage*100,m_nVal_GJ_Y);
			g_MachDat.SetPara(ID_MACH_GJ1_START_Z + m_curPage*100,m_nVal_GJ_START_Z);
			g_MachDat.SetPara(ID_MACH_GJ1_Z + m_curPage*100,m_nVal_GJ_Z);

			g_MachDat.SetPara(ID_MACH_EP1_Y + m_curPage*100,m_nVal_EP_Y);
			g_MachDat.SetPara(ID_MACH_EP1_Z + m_curPage*100,m_nVal_EP_Z);
	}
}

void DlgUiSysSpBd::OnBtnClickedMvTopLayer()
{
	if (pmtrSpZ)
	{
		m_nVal_TOP_LAYER = m_EditTopLayer.GetNval();

		pmtrSpZ->MoveAbs(m_nVal_TOP_LAYER);
		pmtrSpZ->WaitStop();
	}

}

void DlgUiSysSpBd::OnBtnClickedmvBottomLayer()
{
	if (pmtrSpZ)
	{
		m_nVal_BOTTOM_LAYER = m_EditBottomLayer.GetNval();

		pmtrSpZ->MoveAbs(m_nVal_BOTTOM_LAYER);
		pmtrSpZ->WaitStop();
	}
}

void DlgUiSysSpBd::OnBtnClickedLayerNum()
{
	m_nVal_LAYER_NUM = m_EditLayerNum.GetNval();
	m_nVal_TOP_LAYER = m_EditTopLayer.GetNval();
	m_nVal_BOTTOM_LAYER = m_EditBottomLayer.GetNval();

	m_nVal_LAYER_DIST =(m_nVal_TOP_LAYER - m_nVal_BOTTOM_LAYER)/(m_nVal_LAYER_NUM-1);
	m_EditLayerDist.InitVal(m_nVal_LAYER_DIST);
}

void DlgUiSysSpBd::OnBtnClickedPrepLayer()
{
	if (m_nVal_CUR_LAYER<=1)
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

void DlgUiSysSpBd::OnBtnClickedNextLayer()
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

void DlgUiSysSpBd::OnBtnClickedPickXMv()
{
	if (pmtrSpX)
	{
		m_nVal_PICK_X = m_EditPickX.GetNval();
		pmtrSpX->MoveAbs(m_nVal_PICK_X);
		pmtrSpX->WaitStop();
	}
		
}


void DlgUiSysSpBd::OnBtnClickedPickYMv()
{
	if (pmtrSpY)
	{
		m_nVal_PICK_Y = m_EditPickY.GetNval();
		pmtrSpY->MoveAbs(m_nVal_PICK_Y);
		pmtrSpY->WaitStop();
	}

}

void DlgUiSysSpBd::OnBtnClickedSendY1Mv()
{
	if (pmtrSpY)
	{
		m_nVal_SNED_Y1 = m_EditSendY1.GetNval();
		pmtrSpY->MoveAbs(m_nVal_SNED_Y1);
		pmtrSpY->WaitStop();
	}

}

void DlgUiSysSpBd::OnBtnClickedSendY2Mv()
{
	if (pmtrSpY)
	{
		m_nVal_SNED_Y2 = m_EditSendY2.GetNval();
		pmtrSpY->MoveAbs(m_nVal_SNED_Y2);
		pmtrSpY->WaitStop();
	}
}

void DlgUiSysSpBd::OnBtnClickedBdPickYMv()
{
	if (pmtrBdPKY)
	{
		m_nVal_BD_PICK_Y = m_EditBdPickY.GetNval();
		pmtrBdPKY->MoveAbs(m_nVal_BD_PICK_Y);
		pmtrBdPKY->WaitStop();

	}

}

void DlgUiSysSpBd::OnBtnClickedBdPickZMv()
{
	if (pmtrBdPKZ)
	{
		m_nVal_BD_PICK_Z = m_EditBdPickZ.GetNval();
		pmtrBdPKZ->MoveAbs(m_nVal_BD_PICK_Z);
		pmtrBdPKZ->WaitStop();

	}



}

void DlgUiSysSpBd::OnBtnClickedBdYMv()
{
	if (pmtrBdPKY)
	{
		m_nVal_BD_Y = m_EditBdY.GetNval();
		pmtrBdPKY->MoveAbs(m_nVal_BD_Y);
		pmtrBdPKY->WaitStop();

	}
		
		

}

void DlgUiSysSpBd::OnBtnClickedBdZMv()
{
	if (pmtrBdPKZ)
	{
		m_nVal_BD_Z = m_EditBdZ.GetNval();
		pmtrBdPKZ->MoveAbs(m_nVal_BD_Z);
		pmtrBdPKZ->WaitStop();

	}
}


void DlgUiSysSpBd::OnBtnClickedBdReadyZMv()
{
	if (pmtrBdPKZ)
	{
		m_nVal_BD_READY_Z = m_EditBdReadyZ.GetNval();
		pmtrBdPKZ->MoveAbs(m_nVal_BD_READY_Z);
		pmtrBdPKZ->WaitStop();

	}
}



void DlgUiSysSpBd::OnBtnClickedGjStartXMv()
{

	if (pmtrGjX)
	{
		m_nVal_GJ_START_X = m_EditGjStartX.GetNval();
		pmtrGjX->MoveAbs(m_nVal_GJ_START_X);
		pmtrGjX->WaitStop();

	}
}

void DlgUiSysSpBd::OnBtnClickedGjEndXMv()
{
	if (pmtrGjX)
	{
		m_nVal_GJ_END_X = m_EditGjEndX.GetNval();
		pmtrGjX->MoveAbs(m_nVal_GJ_END_X);
		pmtrGjX->WaitStop();
	}
}

void DlgUiSysSpBd::OnBtnClickedGjReadyXMv()
{
	if (pmtrGjX)
	{
		m_nVal_GJ_READY_X = m_EditGjReadyX.GetNval();
		pmtrGjX->MoveAbs(m_nVal_GJ_READY_X);
		pmtrGjX->WaitStop();
	}
}

void DlgUiSysSpBd::OnBtnClickedGjYMv()
{
	if (pmtrGjY)
	{
		m_nVal_GJ_Y = m_EditGjY.GetNval();
		pmtrGjY->MoveAbs(m_nVal_GJ_Y);
		pmtrGjY->WaitStop();

	}

}

void DlgUiSysSpBd::OnBtnClickedGjStartZMv()
{
	if (pmtrGjZ)
	{
		m_nVal_GJ_START_Z = m_EditGjStartZ.GetNval();
		pmtrGjZ->MoveAbs(m_nVal_GJ_START_Z);
		pmtrGjZ->WaitStop();
	}

}

void DlgUiSysSpBd::OnBtnClickedGjZMv()
{
	if (pmtrGjZ)
	{
		m_nVal_GJ_Z = m_EditGjZ.GetNval();
		pmtrGjZ->MoveAbs(m_nVal_GJ_Z);
		pmtrGjZ->WaitStop();
	}
}

void DlgUiSysSpBd::OnBtnClickedEpYMv()
{
	if (pmtrGjY)
	{
		m_nVal_EP_Y = m_EditEpY.GetNval();
		pmtrGjY->MoveAbs(m_nVal_EP_Y);
		pmtrGjY->WaitStop();
	}

}

void DlgUiSysSpBd::OnBtnClickedEpZMv()
{

	if (pmtrGjZ)
	{
		m_nVal_EP_Z = m_EditEpZ.GetNval();
		pmtrGjZ->MoveAbs(m_nVal_EP_Z);
		//pmtrGjZ->WaitStop();
	}
}


void DlgUiSysSpBd::OnBtnClickedSpXTozero()
{
	if (pmtrSpX)
	{
		pmtrSpX->MoveAbs(0);
		pmtrSpX->WaitStop();
	}

}

void DlgUiSysSpBd::OnBtnClickedSpYTozero()
{
	if (pmtrSpY)
	{
		pmtrSpY->MoveAbs(0);
		pmtrSpY->WaitStop();
		
	}
}

void DlgUiSysSpBd::OnBtnClickedSpZTozero()
{
	if (pmtrSpZ)
	{
		pmtrSpZ->MoveAbs(0);
		pmtrSpZ->WaitStop();
		
	}
}

void DlgUiSysSpBd::OnBtnClickedBdYTozero()
{
	if (pmtrBdPKY)
	{
		pmtrBdPKY->MoveAbs(0);
		pmtrBdPKY->WaitStop();
	
	}

}

void DlgUiSysSpBd::OnBtnClickedBdZTozero()
{
	if (pmtrBdPKZ)
	{
		pmtrBdPKZ->MoveAbs(0);
		pmtrBdPKZ->WaitStop();

	}
}

void DlgUiSysSpBd::OnBtnClickedGjXTozero()
{
	if (pmtrGjX)
	{
		pmtrGjX->MoveAbs(0);
		pmtrGjX->WaitStop();

	}
}

void DlgUiSysSpBd::OnBtnClickedGjYTozero()
{
	if (pmtrGjY)
	{
		pmtrGjY->MoveAbs(0);
		pmtrGjY->WaitStop();
	}

}


void DlgUiSysSpBd::OnBtnClickedGjZTozero()
{
	if (pmtrGjZ)
	{
		theApp.LogText("马达名字：%s",pmtrGjZ->GetName1());
		pmtrGjZ->MoveAbs(0);
		pmtrGjZ->WaitStop();
	}
	else
	{
		theApp.LogText("马达为空");
	}
}

int DlgUiSysSpBd::SetData(int nVal_TOP_LAYER,
	int nVal_BOTTOM_LAYER,
	int nVal_LAYER_NUM, 
	int nVal_LAYER_DIST, 
	int nVal_CUR_LAYER,
	int nVal_BD_PICK_Y,
	int nVal_BD_PICK_Z,
	int nVal_BD_Y ,
	int nVal_BD_Z,
	int nVal_EP_Y,
	int nVal_EP_Z ,
	int nVal_GJ_START_X,
	int nVal_GJ_END_X ,
	int nVal_GJ_Y ,
	int nVal_GJ_START_Z,
	int nVal_GJ_Z ,
	int nVal_PICK_X,
	int nVal_PICK_Y,
	int nVal_SNED_Y1,
	int nVal_SNED_Y2)
{
	 m_nVal_TOP_LAYER	= nVal_TOP_LAYER,
	 m_nVal_BOTTOM_LAYER	= nVal_BOTTOM_LAYER,
	 m_nVal_LAYER_NUM	= nVal_LAYER_NUM, 
	 m_nVal_LAYER_DIST=  nVal_LAYER_DIST, 
	 m_nVal_CUR_LAYER	= nVal_CUR_LAYER,
	 m_nVal_BD_PICK_Y	= nVal_BD_PICK_Y,
	 m_nVal_BD_PICK_Z	= nVal_BD_PICK_Z,
	 m_nVal_BD_Y		= nVal_BD_Y ,
	 m_nVal_BD_Z		= nVal_BD_Z,
	 m_nVal_EP_Y		= nVal_EP_Y,
	 m_nVal_EP_Z		= nVal_EP_Z ,
	 m_nVal_GJ_START_X= nVal_GJ_START_X,
	 m_nVal_GJ_END_X	= nVal_GJ_END_X ,
	 m_nVal_GJ_Y		= nVal_GJ_Y ,
	 m_nVal_GJ_START_Z= nVal_GJ_START_Z,
	 m_nVal_GJ_Z		= nVal_GJ_Z ,
	 m_nVal_PICK_X	=nVal_PICK_X,
	 m_nVal_PICK_Y	= nVal_PICK_Y,
	 m_nVal_SNED_Y1	= nVal_SNED_Y1,
	 m_nVal_SNED_Y2	= nVal_SNED_Y2;

	return 0;
}

