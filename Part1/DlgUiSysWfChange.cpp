// DlgUiSysWfChange.cpp: 实现文件
//

#include "stdafx.h"
#include "IC_Bond.h"
#include "DlgUiSysWfChange.h"
#include "afxdialogex.h"


// DlgUiSysWfChange 对话框

IMPLEMENT_DYNAMIC(DlgUiSysWfChange, CDialogBasEx)

void DlgUiSysWfChange::RefreshEdit()
{
	
	m_iTotalPos_A = g_InsDataWf_A.GetPosTotal();
	m_iTotalPos_B = g_InsDataWf_B.GetPosTotal();
	
	m_editTotalPos_A.InitVal(m_iTotalPos_A);
	m_editCurPos_A.InitVal(m_iCurPos_A);
	m_editTotalPos_B.InitVal(m_iTotalPos_B);
	m_editCurPos_B.InitVal(m_iCurPos_B);
}

DlgUiSysWfChange::DlgUiSysWfChange(CWnd* pParent /*=nullptr*/)
	: CDialogBasEx(IDD_UIDLG_PRG_WF_R_CHANGE, pParent)
{
	m_iCurPos_A = 0;
	m_iTotalPos_A = 0;
	m_iCurPos_B = 0;
	m_iTotalPos_B = 0;
	m_nPageId = 0;
}

DlgUiSysWfChange::~DlgUiSysWfChange()
{
}

void DlgUiSysWfChange::DoDataExchange(CDataExchange* pDX)
{
	CDialogBasEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(DlgUiSysWfChange, CDialogBasEx)
	ON_BN_CLICKED(IDC_GET_WF_CHANGE_X, &DlgUiSysWfChange::OnBnClickedGetWfChangeX)
	ON_WM_SHOWWINDOW()
	ON_BN_CLICKED(IDC_MV_WF_CHANGE_X, &DlgUiSysWfChange::OnBnClickedMvWfChangeX)
	ON_BN_CLICKED(IDC_GET_WF_CHANGE_Y, &DlgUiSysWfChange::OnBnClickedGetWfChangeY)
	ON_BN_CLICKED(IDC_MV_WF_CHANGE_Y, &DlgUiSysWfChange::OnBnClickedMvWfChangeY)
	ON_BN_CLICKED(IDC_GET_WF_CHANGE_R_READY_POS, &DlgUiSysWfChange::OnBnClickedGetWfChangeRReadyPos)
	ON_BN_CLICKED(IDC_MV_WF_CHANGE_R_READY_POS, &DlgUiSysWfChange::OnBnClickedMvWfChangeRReadyPos)
	ON_BN_CLICKED(IDC_GET_WF_CHANGE_R_PK_POS, &DlgUiSysWfChange::OnBnClickedGetWfChangeRPkPos)
	ON_BN_CLICKED(IDC_MV_WF_CHANGE_R_PK_POS, &DlgUiSysWfChange::OnBnClickedMvWfChangeRPkPos)
	ON_BN_CLICKED(IDC_GET_WF_CHANGE_R_PUT1_POS, &DlgUiSysWfChange::OnBnClickedGetWfChangeRPut1Pos)
	ON_BN_CLICKED(IDC_MV_WF_CHANGE_R_PUT1_POS, &DlgUiSysWfChange::OnBnClickedMvWfChangeRPut1Pos)
	ON_BN_CLICKED(IDC_GET_WF_CHANGE_R_PUT2_POS, &DlgUiSysWfChange::OnBnClickedGetWfChangeRPut2Pos)
	ON_BN_CLICKED(IDC_MV_WF_CHANGE_R_PUT2_POS, &DlgUiSysWfChange::OnBnClickedMvWfChangeRPut2Pos)
	ON_BN_CLICKED(IDC_GET_WF_CHANGE_R_RECYCLE_POS, &DlgUiSysWfChange::OnBnClickedGetWfChangeRRecyclePos)
	ON_BN_CLICKED(IDC_MV_WF_CHANGE_R_RECYCLE_POS, &DlgUiSysWfChange::OnBnClickedMvWfChangeRRecyclePos)
	ON_BN_CLICKED(IDC_GET_WF_CHANGE_Z_READY_POS, &DlgUiSysWfChange::OnBnClickedGetWfChangeZReadyPos)
	ON_BN_CLICKED(IDC_MV_WF_CHANGE_Z_READY_POS, &DlgUiSysWfChange::OnBnClickedMvWfChangeZReadyPos)
	ON_BN_CLICKED(IDC_GET_WF_CHANGE_Z_PUT_POS, &DlgUiSysWfChange::OnBnClickedGetWfChangeZPutPos)
	ON_BN_CLICKED(IDC_GET_WF_CHANGE_Z_PK_POS, &DlgUiSysWfChange::OnBnClickedGetWfChangeZPkPos)
	ON_BN_CLICKED(IDC_MV_WF_CHANGE_Z_PK_POS, &DlgUiSysWfChange::OnBnClickedMvWfChangeZPkPos)
	ON_BN_CLICKED(IDC_MV_WF_CHANGE_Z_PUT_POS, &DlgUiSysWfChange::OnBnClickedMvWfChangeZPutPos)
	ON_BN_CLICKED(IDC_BTN_ADD_POS, &DlgUiSysWfChange::OnBnClickedBtnAddPos)
	ON_BN_CLICKED(IDC_BTN_CHANGE_POS, &DlgUiSysWfChange::OnBnClickedBtnChangePos)
	ON_BN_CLICKED(IDC_BTN_DEL_POS, &DlgUiSysWfChange::OnBnClickedBtnDelPos)
	ON_BN_CLICKED(IDC_BTN_PREP_POS, &DlgUiSysWfChange::OnBnClickedBtnPrepPos)
	ON_BN_CLICKED(IDC_BTN_NEXT_POS, &DlgUiSysWfChange::OnBnClickedBtnNextPos)
	ON_BN_CLICKED(IDC_BTN_ADD_POS_B, &DlgUiSysWfChange::OnBnClickedBtnAddPosB)
	ON_BN_CLICKED(IDC_BTN_CHANGE_POS_B, &DlgUiSysWfChange::OnBnClickedBtnChangePosB)
	ON_BN_CLICKED(IDC_BTN_DEL_POS_B, &DlgUiSysWfChange::OnBnClickedBtnDelPosB)
	ON_BN_CLICKED(IDC_BTN_NEXT_POS_B, &DlgUiSysWfChange::OnBnClickedBtnNextPosB)
	ON_BN_CLICKED(IDC_BTN_PREP_POS_B, &DlgUiSysWfChange::OnBnClickedBtnPrepPosB)
	ON_BN_CLICKED(IDC_GET_WF_CHANGE_X_B, &DlgUiSysWfChange::OnBnClickedGetWfChangeXB)
	ON_BN_CLICKED(IDC_MV_WF_CHANGE_X_B, &DlgUiSysWfChange::OnBnClickedMvWfChangeXB)
	ON_BN_CLICKED(IDC_GET_WF_CHANGE_Y_B, &DlgUiSysWfChange::OnBnClickedGetWfChangeYB)
	ON_BN_CLICKED(IDC_MV_WF_CHANGE_Y_B, &DlgUiSysWfChange::OnBnClickedMvWfChangeYB)
END_MESSAGE_MAP()

BOOL DlgUiSysWfChange::OnInitDialog()
{
	CDialogBasEx::OnInitDialog();
	m_EditWfChangeX.SubclassDlgItem(IDC_EDIT_WF_CHANGE_X, this);
	m_EditWfChangeY.SubclassDlgItem(IDC_EDIT_WF_CHANGE_Y, this);
	m_EditWfChangeX_B.SubclassDlgItem(IDC_EDIT_WF_CHANGE_X_B, this);
	m_EditWfChangeY_B.SubclassDlgItem(IDC_EDIT_WF_CHANGE_Y_B, this);

	m_EditWfChangeRReadyPos.SubclassDlgItem(IDC_EDIT_WF_CHANGE_R_READY_POS, this);
	m_EditWfChangeRPkPos.SubclassDlgItem(IDC_EDIT_WF_CHANGE_R_PK_POS, this);
	m_EditWfChangeRPut1Pos.SubclassDlgItem(IDC_EDIT_WF_CHANGE_R_PUT1_POS, this);
	m_EditWfChangeRPut2Pos.SubclassDlgItem(IDC_EDIT_WF_CHANGE_R_PUT2_POS, this);
	m_EditWfChangeRRecyclePos.SubclassDlgItem(IDC_EDIT_WF_CHANGE_R_RECYCLE_POS, this);

	m_EditWfChangeZReadyPos.SubclassDlgItem(IDC_EDIT_WF_CHANGE_Z_READY_POS, this);
	m_EditWfChangeZDectOffPos.SubclassDlgItem(IDC_EDIT_WF_CHANGE_Z_DECT_OFF_POS, this);
	m_EditWfChangeZPkPos.SubclassDlgItem(IDC_EDIT_WF_CHANGE_Z_PK_POS, this);
	m_EditWfChangeZPutPos.SubclassDlgItem(IDC_EDIT_WF_CHANGE_Z_PUT_POS, this);

	m_editTotalPos_A.SubclassDlgItem(IDC_EDIT_TOTAL_POS, this);
	m_editCurPos_A.SubclassDlgItem(IDC_EDIT_CUR_POS, this);
	m_editTotalPos_B.SubclassDlgItem(IDC_EDIT_TOTAL_POS_B, this);
	m_editCurPos_B.SubclassDlgItem(IDC_EDIT_CUR_POS_B, this);

	int		 nVal = 0, nMax = 10000000, nMin = -10000000;

	m_EditWfChangeX.SetParams(nMax,nMin);
	m_EditWfChangeY.SetParams(nMax,nMin);
	m_EditWfChangeX_B.SetParams(nMax, nMin);
	m_EditWfChangeY_B.SetParams(nMax, nMin);

	m_EditWfChangeRReadyPos.SetParams(nMax,nMin);
	m_EditWfChangeRPkPos.SetParams(nMax,nMin);
	m_EditWfChangeRPut1Pos.SetParams(nMax,nMin);
	m_EditWfChangeRPut2Pos.SetParams(nMax,nMin);
	m_EditWfChangeRRecyclePos.SetParams(nMax,nMin);

	m_EditWfChangeZReadyPos.SetParams(nMax,nMin);
	m_EditWfChangeZDectOffPos.SetParams(nMax, nMin);
	m_EditWfChangeZPkPos.SetParams(nMax, nMin);
	m_EditWfChangeZPutPos.SetParams(nMax, nMin);

	m_editTotalPos_A.SetParams(nMax, nMin);
	m_editCurPos_A.SetParams(nMax, nMin);
	m_editTotalPos_B.SetParams(nMax, nMin);
	m_editCurPos_B.SetParams(nMax, nMin);

	m_VecBtnID.push_back(IDC_GET_WF_CHANGE_X);
	m_VecBtnID.push_back(IDC_GET_WF_CHANGE_Y);
	m_VecBtnID.push_back(IDC_MV_WF_CHANGE_X);
	m_VecBtnID.push_back(IDC_MV_WF_CHANGE_Y);

	m_VecBtnID.push_back(IDC_GET_WF_CHANGE_X_B);
	m_VecBtnID.push_back(IDC_GET_WF_CHANGE_Y_B);
	m_VecBtnID.push_back(IDC_MV_WF_CHANGE_X_B);
	m_VecBtnID.push_back(IDC_MV_WF_CHANGE_Y_B);


	m_VecBtnID.push_back(IDC_GET_WF_CHANGE_R_READY_POS);
	m_VecBtnID.push_back(IDC_GET_WF_CHANGE_R_PK_POS);
	m_VecBtnID.push_back(IDC_GET_WF_CHANGE_R_PUT1_POS);
	m_VecBtnID.push_back(IDC_GET_WF_CHANGE_R_PUT2_POS);
	m_VecBtnID.push_back(IDC_GET_WF_CHANGE_R_RECYCLE_POS);

	m_VecBtnID.push_back(IDC_MV_WF_CHANGE_R_READY_POS);
	m_VecBtnID.push_back(IDC_MV_WF_CHANGE_R_PK_POS);
	m_VecBtnID.push_back(IDC_MV_WF_CHANGE_R_PUT1_POS);
	m_VecBtnID.push_back(IDC_MV_WF_CHANGE_R_PUT2_POS);
	m_VecBtnID.push_back(IDC_MV_WF_CHANGE_R_RECYCLE_POS);

	m_VecBtnID.push_back(IDC_GET_WF_CHANGE_Z_READY_POS);
	m_VecBtnID.push_back(IDC_MV_WF_CHANGE_Z_READY_POS);

	m_VecBtnID.push_back(IDC_GET_WF_CHANGE_Z_DECT_OFF_POS);
	m_VecBtnID.push_back(IDC_MV_WF_CHANGE_Z_DECT_OFF_POS);

	m_VecBtnID.push_back(IDC_GET_WF_CHANGE_Z_PK_POS);
	m_VecBtnID.push_back(IDC_MV_WF_CHANGE_Z_PK_POS);

	m_VecBtnID.push_back(IDC_GET_WF_CHANGE_Z_PUT_POS);
	m_VecBtnID.push_back(IDC_MV_WF_CHANGE_Z_PUT_POS);

	m_VecBtnID.push_back(IDC_BTN_ADD_POS);
	m_VecBtnID.push_back(IDC_BTN_CHANGE_POS);
	m_VecBtnID.push_back(IDC_BTN_DEL_POS);
	m_VecBtnID.push_back(IDC_BTN_PREP_POS);
	m_VecBtnID.push_back(IDC_BTN_NEXT_POS);

	m_VecBtnID.push_back(IDC_BTN_ADD_POS_B);
	m_VecBtnID.push_back(IDC_BTN_CHANGE_POS_B);
	m_VecBtnID.push_back(IDC_BTN_DEL_POS_B);
	m_VecBtnID.push_back(IDC_BTN_PREP_POS_B);
	m_VecBtnID.push_back(IDC_BTN_NEXT_POS_B);

	m_iMaxBtn = m_VecBtnID.size();
	m_pAllBtn = new CButtonEx[m_iMaxBtn];
	for (int i = 0; i < m_iMaxBtn; i++)
	{
		m_pAllBtn[i].SubclassDlgItem(m_VecBtnID[i], this);
	}

	m_ChkWfChangeSyn.SubclassDlgItem(IDC_CHK_WF_CHANGE_SYN,this);
	m_ChkWfChangeVac.SubclassDlgItem(IDC_CHK_WF_CHANGE_VAC, this);
	m_ChkWfTabSyn.SubclassDlgItem(IDC_CHK_WFTAB_SYN, this);
	m_ChkWfTabSyn_B.SubclassDlgItem(IDC_CHK_WFTAB_SYN_B, this);

	return TRUE;
}


void DlgUiSysWfChange::Update_UI()
{
	int rt = g_LogIn.GetCurLogLevel();
	BOOL rt1 = TRUE;
	if (rt < 1)
	{
		rt1 = FALSE;
	}

	SetWndEnable(IDC_EDIT_WF_CHANGE_Z_READY_POS, rt1);
	SetWndEnable(IDC_GET_WF_CHANGE_Z_READY_POS, rt1);
	SetWndEnable(IDC_EDIT_WF_CHANGE_Z_DECT_OFF_POS, rt1);
	SetWndEnable(IDC_EDIT_WF_CHANGE_R_READY_POS, rt1);
	SetWndEnable(IDC_GET_WF_CHANGE_R_READY_POS, rt1);

	SetWndEnable(IDC_EDIT_WF_CHANGE_R_PK_POS, rt1);
	SetWndEnable(IDC_GET_WF_CHANGE_R_PK_POS, rt1);
	SetWndEnable(IDC_EDIT_WF_CHANGE_R_PUT1_POS, rt1);
	SetWndEnable(IDC_GET_WF_CHANGE_R_PUT1_POS, rt1);
	SetWndEnable(IDC_EDIT_WF_CHANGE_R_PUT2_POS, rt1);
	SetWndEnable(IDC_GET_WF_CHANGE_R_PUT2_POS, rt1);
	SetWndEnable(IDC_EDIT_WF_CHANGE_R_RECYCLE_POS, rt1);
	SetWndEnable(IDC_GET_WF_CHANGE_R_RECYCLE_POS, rt1);
	SetWndEnable(IDC_EDIT_WF_CHANGE_X, rt1);
	SetWndEnable(IDC_GET_WF_CHANGE_X, rt1);
	SetWndEnable(IDC_EDIT_WF_CHANGE_Y, rt1);
	SetWndEnable(IDC_GET_WF_CHANGE_Y, rt1);
	SetWndEnable(IDC_EDIT_WF_CHANGE_X_B, rt1);
	SetWndEnable(IDC_GET_WF_CHANGE_X_B, rt1);
	SetWndEnable(IDC_EDIT_WF_CHANGE_Y_B, rt1);
	SetWndEnable(IDC_GET_WF_CHANGE_Y_B, rt1);

	SetWndEnable(IDC_BTN_ADD_POS, rt1);
	SetWndEnable(IDC_BTN_CHANGE_POS, rt1);
	SetWndEnable(IDC_BTN_DEL_POS, rt1);
	SetWndEnable(IDC_BTN_ADD_POS_B, rt1);
	SetWndEnable(IDC_BTN_CHANGE_POS_B, rt1);
	SetWndEnable(IDC_BTN_DEL_POS_B, rt1);
	SetWndEnable(IDC_CHK_ENABLE_WF_INOUT, rt1);
}


void DlgUiSysWfChange::OnShowWindow(BOOL bShow, UINT nStatus)
{
	CDialogBasEx::OnShowWindow(bShow, nStatus);
	if (bShow)
	{
		Update_UI();
		m_EditWfChangeX.InitVal(g_MachDat.GetPara(MACH_WF_CHANGE_X));
		m_EditWfChangeY.InitVal(g_MachDat.GetPara(MACH_WF_CHANGE_Y));
		m_EditWfChangeX_B.InitVal(g_MachDat.GetPageXPara(MACH_WF_CHANGE_X,1));
		m_EditWfChangeY_B.InitVal(g_MachDat.GetPageXPara(MACH_WF_CHANGE_Y,1));

		m_EditWfChangeRReadyPos.InitVal(g_MachDat.GetPara(MACH_WF_CHANGE_R_READY_POS));
		m_EditWfChangeRPkPos.InitVal(g_MachDat.GetPara(MACH_WF_CHANGE_R_PK_POS));
		m_EditWfChangeRPut1Pos.InitVal(g_MachDat.GetPara(MACH_WF_CHANGE_R_PUT1_POS));
		m_EditWfChangeRPut2Pos.InitVal(g_MachDat.GetPara(MACH_WF_CHANGE_R_PUT2_POS));
		m_EditWfChangeRRecyclePos.InitVal(g_MachDat.GetPara(MACH_WF_CHANGE_R_RECYCLE_POS));

		m_EditWfChangeZReadyPos.InitVal(g_MachDat.GetPara(MACH_WF_CHANGE_Z_READY_POS));
		m_EditWfChangeZDectOffPos.InitVal(g_MachDat.GetPara(MACH_WF_CHANGE_Z_DECT_OFF_POS));
		m_EditWfChangeZPkPos.InitVal(g_MachDat.GetPara(MACH_WF_CHANGE_Z_PK_POS));
		m_EditWfChangeZPutPos.InitVal(g_MachDat.GetPara(MACH_WF_CHANGE_Z_PUT_POS));

		m_ChkWfChangeSyn.Init(d_run.pOutBit[OUT_BLUERAPE_CLAW_UD_SYN]);
		m_ChkWfChangeVac.Init(d_run.pOutBit[OUT_BLUERAPE_CLAW_VAC]);
		m_ChkWfTabSyn.Init(d_run.pOutBit[OUT_WFTAB_A_LOCK_SYN]);
		m_ChkWfTabSyn_B.Init(d_run.pOutBit[OUT_WFTAB_B_LOCK_SYN]);

		CheckDlgButton(IDC_CHK_ENABLE_WF_INOUT, g_MachDat.GetPara(MACH_ENABLE_AUTO_WF_INOUT));

	
		m_iTotalPos_A = g_InsDataWf_A.GetPosTotal();
		if (m_iTotalPos_A >= 1)
		{
			m_iCurPos_A = 1;
		}
		else
		{
			m_iCurPos_A = 0;
		}
	
		m_editTotalPos_A.InitVal(m_iTotalPos_A);
		m_editCurPos_A.InitVal(m_iCurPos_A);

		m_iTotalPos_B = g_InsDataWf_B.GetPosTotal();
		if (m_iTotalPos_B >= 1)
		{
			m_iCurPos_B = 1;
		}
		else
		{
			m_iCurPos_B = 0;
		}

		m_editTotalPos_B.InitVal(m_iTotalPos_B);
		m_editCurPos_B.InitVal(m_iCurPos_B);
	}
	else
	{
		g_MachDat.SetPara(MACH_WF_CHANGE_X, m_EditWfChangeX.GetNval());
		g_MachDat.SetPara(MACH_WF_CHANGE_Y, m_EditWfChangeY.GetNval());
		g_MachDat.SetPageXPara(MACH_WF_CHANGE_X, m_EditWfChangeX_B.GetNval(),1);
		g_MachDat.SetPageXPara(MACH_WF_CHANGE_Y, m_EditWfChangeY_B.GetNval(),1);

		g_MachDat.SetPara(MACH_WF_CHANGE_R_READY_POS, m_EditWfChangeRReadyPos.GetNval());
		g_MachDat.SetPara(MACH_WF_CHANGE_R_PK_POS, m_EditWfChangeRPkPos.GetNval());
		g_MachDat.SetPara(MACH_WF_CHANGE_R_PUT1_POS, m_EditWfChangeRPut1Pos.GetNval());
		g_MachDat.SetPara(MACH_WF_CHANGE_R_PUT2_POS, m_EditWfChangeRPut2Pos.GetNval());
		g_MachDat.SetPara(MACH_WF_CHANGE_R_RECYCLE_POS, m_EditWfChangeRRecyclePos.GetNval());

		g_MachDat.SetPara(MACH_WF_CHANGE_Z_READY_POS, m_EditWfChangeZReadyPos.GetNval());
		g_MachDat.SetPara(MACH_WF_CHANGE_Z_DECT_OFF_POS, m_EditWfChangeZDectOffPos.GetNval());
		g_MachDat.SetPara(MACH_WF_CHANGE_Z_PK_POS, m_EditWfChangeZPkPos.GetNval());
		g_MachDat.SetPara(MACH_WF_CHANGE_Z_PUT_POS, m_EditWfChangeZPutPos.GetNval());

		g_MachDat.SetPara(MACH_ENABLE_AUTO_WF_INOUT, IsDlgButtonChecked(IDC_CHK_ENABLE_WF_INOUT));

		PrepMove();

		d_run.pMtrBLueTapePkR->MoveAbs(m_EditWfChangeRReadyPos.GetNval());
		d_run.pMtrBLueTapePkR->WaitStop();

		g_MachDat.Save();
		g_InsDataWf_A.Save();
		g_InsDataWf_B.Save();
	}
}

void DlgUiSysWfChange::PrepMove()
{
	if (d_run.pOutBit[OUT_WFTAB_A_LOCK_SYN]->Get())
	{
		d_run.pOutBit[OUT_WFTAB_A_LOCK_SYN]->Off();
		Sleep(g_MachDat.GetPara(MACH_WF_KJ_SYN_DELAY));
	}

	if (d_run.pOutBit[OUT_WFTAB_B_LOCK_SYN]->Get())
	{
		d_run.pOutBit[OUT_WFTAB_B_LOCK_SYN]->Off();
		Sleep(g_MachDat.GetPara(MACH_WF_KJ_SYN_DELAY));
	}
	 
	//d_run.pMtrBLueTapeLcZ->MoveAbs(m_EditWfChangeZReadyPos.GetNval());
	//d_run.pMtrBLueTapeLcZ->WaitStop();
}


int DlgUiSysWfChange::GetPos_X()
{
	return d_run.pMtrWFX->GetPos();
}

int DlgUiSysWfChange::GetPos_Y()
{
	return d_run.pMtrWFY->GetPos();
}

void DlgUiSysWfChange::WaitStop_X()
{
	d_run.pMtrWFX->WaitStop();
}

void DlgUiSysWfChange::WaitStop_Y()
{
	d_run.pMtrWFY->WaitStop();
}

void DlgUiSysWfChange::MoveAbs_X(int x)
{
	d_run.pMtrWFX->MoveAbs(x);
}

void DlgUiSysWfChange::MoveAbs_Y(int y)
{
	d_run.pMtrWFY->MoveAbs(y);
}

void DlgUiSysWfChange::TabMove()
{
	if (m_iCurPos_A > g_InsDataWf_A.GetPosTotal())
	{
		return;
	}
	if (m_iCurPos_A == 0)
	{
		return;
	}
	int posx, posy;
	g_InsDataWf_A.GetPos(m_iCurPos_A, posx, posy);

	MoveAbs_X(posx);
	MoveAbs_Y(posy);
	WaitStop_X();
	WaitStop_Y();

	RefreshEdit();
}


int DlgUiSysWfChange::GetPos_X_B()
{
	return d_run.pMtrWFX_B->GetPos();
}

int DlgUiSysWfChange::GetPos_Y_B()
{
	return d_run.pMtrWFY_B->GetPos();
}

void DlgUiSysWfChange::WaitStop_X_B()
{
	d_run.pMtrWFX_B->WaitStop();
}

void DlgUiSysWfChange::WaitStop_Y_B()
{
	d_run.pMtrWFY_B->WaitStop();
}

void DlgUiSysWfChange::MoveAbs_X_B(int x)
{
	d_run.pMtrWFX_B->MoveAbs(x);
}

void DlgUiSysWfChange::MoveAbs_Y_B(int y)
{
	d_run.pMtrWFY_B->MoveAbs(y);
}

void DlgUiSysWfChange::TabMove_B()
{
	if (m_iCurPos_B > g_InsDataWf_B.GetPosTotal())
	{
		return;
	}
	if (m_iCurPos_B == 0)
	{
		return;
	}
	int posx, posy;
	g_InsDataWf_B.GetPos(m_iCurPos_B, posx, posy);

	MoveAbs_X_B(posx);
	MoveAbs_Y_B(posy);
	WaitStop_X_B();
	WaitStop_Y_B();

	RefreshEdit();
}

void DlgUiSysWfChange::OnBnClickedGetWfChangeX()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox("确认获取吗？", OK_CAN_YEW)) return;
	m_EditWfChangeX.InitVal(d_run.pMtrWFX->GetEncPos());
}


void DlgUiSysWfChange::OnBnClickedMvWfChangeX()
{
	if (!d_run.Get_AllReadOk()) return;
	PrepMove();
	d_run.pMtrWFX->MoveAbs(m_EditWfChangeX.GetNval());
	d_run.pMtrWFX->WaitStop();
}


void DlgUiSysWfChange::OnBnClickedGetWfChangeY()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox("确认获取吗？", OK_CAN_YEW)) return;
	m_EditWfChangeY.InitVal(d_run.pMtrWFY->GetEncPos());
}


void DlgUiSysWfChange::OnBnClickedMvWfChangeY()
{
	if (!d_run.Get_AllReadOk()) return;
	PrepMove();
	d_run.pMtrWFY->MoveAbs(m_EditWfChangeY.GetNval());
	d_run.pMtrWFY->WaitStop();
}


void DlgUiSysWfChange::OnBnClickedGetWfChangeRReadyPos()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox("确认获取吗？", OK_CAN_YEW)) return;
	m_EditWfChangeRReadyPos.InitVal(d_run.pMtrBLueTapePkR->GetPos());
}


void DlgUiSysWfChange::OnBnClickedMvWfChangeRReadyPos()
{
	if (!d_run.Get_AllReadOk()) return;
	if (!g_AutoWfInOut.BluerapeClawUpDwon(FALSE))
	{
		g_AllFlag.m_bStop = TRUE;
		g_UserMsgBox.ShowUserMsgBox("蓝膜料爪气缸上到位信号未感应到位！", OK_YEW);
		return;
	}
	PrepMove();
	d_run.pMtrBLueTapePkR->MoveAbs(m_EditWfChangeRReadyPos.GetNval());
	d_run.pMtrBLueTapePkR->WaitStop();
}


void DlgUiSysWfChange::OnBnClickedGetWfChangeRPkPos()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox("确认获取吗？", OK_CAN_YEW)) return;
	m_EditWfChangeRPkPos.InitVal(d_run.pMtrBLueTapePkR->GetPos());
}


void DlgUiSysWfChange::OnBnClickedMvWfChangeRPkPos()
{
	if (!d_run.Get_AllReadOk()) return;
	if (!g_AutoWfInOut.BluerapeClawUpDwon(FALSE))
	{
		g_AllFlag.m_bStop = TRUE;
		g_UserMsgBox.ShowUserMsgBox("蓝膜料爪气缸上到位信号未感应到位！", OK_YEW);
		return;
	}
	PrepMove();
	d_run.pMtrBLueTapePkR->MoveAbs(m_EditWfChangeRPkPos.GetNval());
	d_run.pMtrBLueTapePkR->WaitStop();
}


void DlgUiSysWfChange::OnBnClickedGetWfChangeRPut1Pos()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox("确认获取吗？", OK_CAN_YEW)) return;
	m_EditWfChangeRPut1Pos.InitVal(d_run.pMtrBLueTapePkR->GetPos());
}


void DlgUiSysWfChange::OnBnClickedMvWfChangeRPut1Pos()
{
	if (!d_run.Get_AllReadOk()) return;
	if (!g_AutoWfInOut.BluerapeClawUpDwon(FALSE))
	{
		g_AllFlag.m_bStop = TRUE;
		g_UserMsgBox.ShowUserMsgBox("蓝膜料爪气缸上到位信号未感应到位！", OK_YEW);
		return;
	}
	PrepMove();
	d_run.pMtrBLueTapePkR->MoveAbs(m_EditWfChangeRPut1Pos.GetNval());
	d_run.pMtrBLueTapePkR->WaitStop();
}


void DlgUiSysWfChange::OnBnClickedGetWfChangeRPut2Pos()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox("确认获取吗？", OK_CAN_YEW)) return;
	m_EditWfChangeRPut2Pos.InitVal(d_run.pMtrBLueTapePkR->GetPos());
}


void DlgUiSysWfChange::OnBnClickedMvWfChangeRPut2Pos()
{
	if (!d_run.Get_AllReadOk()) return;
	if (!g_AutoWfInOut.BluerapeClawUpDwon(FALSE))
	{
		g_AllFlag.m_bStop = TRUE;
		g_UserMsgBox.ShowUserMsgBox("蓝膜料爪气缸上到位信号未感应到位！", OK_YEW);
		return;
	}
	PrepMove();
	d_run.pMtrBLueTapePkR->MoveAbs(m_EditWfChangeRPut2Pos.GetNval());
	d_run.pMtrBLueTapePkR->WaitStop();
}


void DlgUiSysWfChange::OnBnClickedGetWfChangeRRecyclePos()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox("确认获取吗？", OK_CAN_YEW)) return;
	m_EditWfChangeRRecyclePos.InitVal(d_run.pMtrBLueTapePkR->GetPos());
}


void DlgUiSysWfChange::OnBnClickedMvWfChangeRRecyclePos()
{
	if (!d_run.Get_AllReadOk()) return;
	if (!g_AutoWfInOut.BluerapeClawUpDwon(FALSE))
	{
		g_AllFlag.m_bStop = TRUE;
		g_UserMsgBox.ShowUserMsgBox("蓝膜料爪气缸上到位信号未感应到位！", OK_YEW);
		return;
	}
	PrepMove();
	d_run.pMtrBLueTapePkR->MoveAbs(m_EditWfChangeRRecyclePos.GetNval());
	d_run.pMtrBLueTapePkR->WaitStop();
}


void DlgUiSysWfChange::OnBnClickedGetWfChangeZReadyPos()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox("确认获取吗？", OK_CAN_YEW)) return;
	//m_EditWfChangeZReadyPos.InitVal(d_run.pMtrBLueTapeLcZ->GetPos());
}


void DlgUiSysWfChange::OnBnClickedMvWfChangeZReadyPos()
{
	if (!d_run.Get_AllReadOk()) return;
	//d_run.pMtrBLueTapeLcZ->MoveAbs(m_EditWfChangeZReadyPos.GetNval());
	//d_run.pMtrBLueTapeLcZ->WaitStop();
}

void DlgUiSysWfChange::OnBnClickedGetWfChangeZPkPos()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox("确认获取吗？", OK_CAN_YEW)) return;
	//m_EditWfChangeZPkPos.InitVal(d_run.pMtrBLueTapeLcZ->GetPos());
}


void DlgUiSysWfChange::OnBnClickedMvWfChangeZPkPos()
{
	if (!d_run.Get_AllReadOk()) return;
	//d_run.pMtrBLueTapeLcZ->MoveAbs(m_EditWfChangeZPkPos.GetNval());
	//d_run.pMtrBLueTapeLcZ->WaitStop();
}


void DlgUiSysWfChange::OnBnClickedGetWfChangeZPutPos()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox("确认获取吗？", OK_CAN_YEW)) return;
	//m_EditWfChangeZPutPos.InitVal(d_run.pMtrBLueTapeLcZ->GetPos());
}




void DlgUiSysWfChange::OnBnClickedMvWfChangeZPutPos()
{
	if (!d_run.Get_AllReadOk()) return;
	//d_run.pMtrBLueTapeLcZ->MoveAbs(m_EditWfChangeZPutPos.GetNval());
	//d_run.pMtrBLueTapeLcZ->WaitStop();
}


void DlgUiSysWfChange::OnBnClickedBtnAddPos()
{

	g_InsDataWf_A.AddPos(GetPos_X(), GetPos_Y());
		++m_iCurPos_A;

		if (m_iCurPos_A > g_InsDataWf_A.GetPosTotal())
		{
			m_iCurPos_A = g_InsDataWf_A.GetPosTotal();
		}
		RefreshEdit();
}


void DlgUiSysWfChange::OnBnClickedBtnChangePos()
{
		if (g_InsDataWf_A.GetPosTotal() <= 0)
		{
			return;
		}
		if (m_iCurPos_A > g_InsDataWf_A.GetPosTotal() || m_iCurPos_A < 0)
		{
			return;
		}

		WaitStop_X();
		WaitStop_Y();

		int posx = GetPos_X();
		int posy = GetPos_Y();
		if (m_iCurPos_A == 0)
		{
			return;
		}
		g_InsDataWf_A.ChangePos(m_iCurPos_A, posx, posy);
		RefreshEdit();
}


void DlgUiSysWfChange::OnBnClickedBtnDelPos()
{
	
		if (g_InsDataWf_A.GetPosTotal() <= 0)
		{
			return;
		}

		if (m_iCurPos_A > g_InsDataWf_A.GetPosTotal())
		{
			return;
		}
		if (m_iCurPos_A < 1)
		{
			m_iCurPos_A = 1;
		}
		g_InsDataWf_A.DelPos(m_iCurPos_A);
		--m_iCurPos_A;
		if (m_iCurPos_A < 1)
		{
			m_iCurPos_A = 1;
		}
		RefreshEdit();
	
}


void DlgUiSysWfChange::OnBnClickedBtnPrepPos()
{
	if (!d_run.Get_AllReadOk())
		return;
	
		if (g_InsDataWf_A.GetPosTotal() <= 0)
		{
			return;
		}
		--m_iCurPos_A;
		if (m_iCurPos_A < 0)
		{
			m_iCurPos_A = 0;
		}
		TabMove();
	
}


void DlgUiSysWfChange::OnBnClickedBtnNextPos()
{
	if (!d_run.Get_AllReadOk())
		return;

		if (g_InsDataWf_A.GetPosTotal() == 0)
		{
			return;
		}

		++m_iCurPos_A;

		if (m_iCurPos_A > g_InsDataWf_A.GetPosTotal())
		{
			m_iCurPos_A = g_InsDataWf_A.GetPosTotal();
		}
		TabMove();
	
}


void DlgUiSysWfChange::OnBnClickedBtnAddPosB()
{
	g_InsDataWf_B.AddPos(GetPos_X_B(), GetPos_Y_B());
	++m_iCurPos_B;

	if (m_iCurPos_B > g_InsDataWf_B.GetPosTotal())
	{
		m_iCurPos_B = g_InsDataWf_B.GetPosTotal();
	}
	RefreshEdit();
}


void DlgUiSysWfChange::OnBnClickedBtnChangePosB()
{
	if (g_InsDataWf_B.GetPosTotal() <= 0)
	{
		return;
	}
	if (m_iCurPos_B > g_InsDataWf_B.GetPosTotal() || m_iCurPos_B < 0)
	{
		return;
	}

	WaitStop_X_B();
	WaitStop_Y_B();

	int posx = GetPos_X_B();
	int posy = GetPos_Y_B();
	if (m_iCurPos_B == 0)
	{
		return;
	}
	g_InsDataWf_B.ChangePos(m_iCurPos_B, posx, posy);
	RefreshEdit();
}


void DlgUiSysWfChange::OnBnClickedBtnDelPosB()
{
	if (g_InsDataWf_B.GetPosTotal() <= 0)
	{
		return;
	}

	if (m_iCurPos_B > g_InsDataWf_B.GetPosTotal())
	{
		return;
	}
	if (m_iCurPos_B < 1)
	{
		m_iCurPos_B = 1;
	}
	g_InsDataWf_B.DelPos(m_iCurPos_B);
	--m_iCurPos_B;
	if (m_iCurPos_B < 1)
	{
		m_iCurPos_B = 1;
	}
	RefreshEdit();
}


void DlgUiSysWfChange::OnBnClickedBtnNextPosB()
{
	if (!d_run.Get_AllReadOk())
		return;

	if (g_InsDataWf_B.GetPosTotal() == 0)
	{
		return;
	}

	++m_iCurPos_B;

	if (m_iCurPos_B > g_InsDataWf_B.GetPosTotal())
	{
		m_iCurPos_B = g_InsDataWf_B.GetPosTotal();
	}
	TabMove_B();
}


void DlgUiSysWfChange::OnBnClickedBtnPrepPosB()
{
	if (!d_run.Get_AllReadOk())
		return;

	if (g_InsDataWf_B.GetPosTotal() <= 0)
	{
		return;
	}
	--m_iCurPos_B;
	if (m_iCurPos_B < 0)
	{
		m_iCurPos_B = 0;
	}
	TabMove_B();
}


void DlgUiSysWfChange::OnBnClickedGetWfChangeXB()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox("确认获取吗？", OK_CAN_YEW)) return;
	m_EditWfChangeX_B.InitVal(d_run.pMtrWFX_B->GetEncPos());
}


void DlgUiSysWfChange::OnBnClickedMvWfChangeXB()
{
	if (!d_run.Get_AllReadOk()) return;
	PrepMove();
	d_run.pMtrWFX_B->MoveAbs(m_EditWfChangeX_B.GetNval());
	d_run.pMtrWFX_B->WaitStop();
}


void DlgUiSysWfChange::OnBnClickedGetWfChangeYB()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox("确认获取吗？", OK_CAN_YEW)) return;
	m_EditWfChangeY_B.InitVal(d_run.pMtrWFY_B->GetEncPos());
}


void DlgUiSysWfChange::OnBnClickedMvWfChangeYB()
{
	if (!d_run.Get_AllReadOk()) return;
	PrepMove();
	d_run.pMtrWFY_B->MoveAbs(m_EditWfChangeY_B.GetNval());
	d_run.pMtrWFY_B->WaitStop();
}
