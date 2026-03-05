#include "stdafx.h"
#include "IC_Bond.h"
#include "DlgSysBdTab.h"
#include "afxdialogex.h"


IMPLEMENT_DYNAMIC(DlgSysBdTab, CDialogBasEx)

DlgSysBdTab::DlgSysBdTab(CWnd* pParent /*=NULL*/)
	: CDialogBasEx(DlgSysBdTab::IDD, pParent)
{
	SetPageID(0);
	m_bSetTmpExp = FALSE;
}

DlgSysBdTab::~DlgSysBdTab()
{
	if (m_pAllBtn)
	{
		delete [] m_pAllBtn;
	}
}

void DlgSysBdTab::SetPageID(int id)
{
	m_nPageID = id;
	if (eDbPageA == m_nPageID)
	{
		pMtrSendX = d_run.pMtrSend1X;
		pMtrWFX = d_run.pMtrWFX;
		pMtrWFY = d_run.pMtrWFY;
		pMtrEjpZ = d_run.pMtrEjpZ;
		pMtrWHX = d_run.pMtrWHX;
		pMtrWHY = d_run.pMtrWHY;
		pMtrBdX = d_run.pMtrBdR;
		pMtrBdZ = d_run.pMtrBdZ;
		pMtrWFR = d_run.pMtrWFR;
		m_pInMissDie = d_run.pIn_MissDie;
		pOutColletVac = d_run.pOut_ColletVac;
		pOutEjpVac = d_run.pOut_EjpVac;
	}
	else
	{
		pMtrSendX = d_run.pMtrSend2X;
		pMtrWFX = d_run.pMtrWFX_B;
		pMtrWFY = d_run.pMtrWFY_B;
		pMtrEjpZ = d_run.pMtrEjpZ_B;
		pMtrWHX = d_run.pMtrWHX_B;
		pMtrWHY = d_run.pMtrWHY_B;
		pMtrBdX = d_run.pMtrBdR_B;
		pMtrBdZ = d_run.pMtrBdZ_B;
		pMtrWFR = d_run.pMtrWFR_B;
		m_pInMissDie = d_run.pIn_MissDie_B;
		pOutColletVac = d_run.pOut_ColletVac_B;
		pOutEjpVac = d_run.pOut_EjpVac_B;
	}
}

void DlgSysBdTab::DoDataExchange(CDataExchange* pDX)
{
	CDialogBasEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_CHK_DB_COLLOECT, m_Chk_Db_Collect);
	DDX_Control(pDX, IDC_CHK_DB_LOG, mChk_DbLog);
}


BEGIN_MESSAGE_MAP(DlgSysBdTab, CDialogBasEx)
	ON_WM_SHOWWINDOW()

	ON_BN_CLICKED(IDC_GET_BDTAB_INPUT_X, &DlgSysBdTab::OnBnClickedGetBdtabInputX)
	ON_BN_CLICKED(IDC_MV_BDTAB_INPUT_X, &DlgSysBdTab::OnBnClickedMvBdtabInputX)
	ON_BN_CLICKED(IDC_GET_BDTAB_INPUT_Y, &DlgSysBdTab::OnBnClickedGetBdtabInputY)
	ON_BN_CLICKED(IDC_MV_BDTAB_INPUT_Y, &DlgSysBdTab::OnBnClickedMvBdtabInputY)
	ON_BN_CLICKED(IDC_GET_BDTAB_OUTPUT_X, &DlgSysBdTab::OnBnClickedGetBdtabOutputX)
	ON_BN_CLICKED(IDC_MV_BDTAB_OUTPUT_X, &DlgSysBdTab::OnBnClickedMvBdtabOutputX)
	ON_BN_CLICKED(IDC_GET_BDTAB_OUTPUT_Y, &DlgSysBdTab::OnBnClickedGetBdtabOutputY)
	ON_BN_CLICKED(IDC_MV_BDTAB_OUTPUT_Y, &DlgSysBdTab::OnBnClickedMvBdtabOutputY)
	ON_BN_CLICKED(IDC_GET_SNED_CLAW2_PK_POS, &DlgSysBdTab::OnBnClickedGetSnedClaw2PkPos)
	ON_BN_CLICKED(IDC_MV_SNED_CLAW2_PK_POS, &DlgSysBdTab::OnBnClickedMvSnedClaw2PkPos)
	ON_BN_CLICKED(IDC_GET_SEND_CLAW2_OUT_POS, &DlgSysBdTab::OnBnClickedGetSendClaw2OutPos)
	ON_BN_CLICKED(IDC_MV_SEND_CLAW2_OUT_POS, &DlgSysBdTab::OnBnClickedMvSendClaw2OutPos)
	ON_BN_CLICKED(IDC_GET_BA_PICK_POS, &DlgSysBdTab::OnBnClickedGetBaPickPos)
	ON_BN_CLICKED(IDC_MV_BA_PICK_POS, &DlgSysBdTab::OnBnClickedMvBaPickPos)
	ON_BN_CLICKED(IDC_GET_BA_PICK_PRE, &DlgSysBdTab::OnBnClickedGetBaPickPre)
	ON_BN_CLICKED(IDC_MV_BA_PICK_PRE, &DlgSysBdTab::OnBnClickedMvBaPickPre)
	ON_BN_CLICKED(IDC_GET_BA_BOND_POS, &DlgSysBdTab::OnBnClickedGetBaBondPos)
	ON_BN_CLICKED(IDC_MV_BA_BOND_POS, &DlgSysBdTab::OnBnClickedMvBaBondPos)
	ON_BN_CLICKED(IDC_GET_BA_BOND_PRE, &DlgSysBdTab::OnBnClickedGetBaBondPre)
	ON_BN_CLICKED(IDC_MV_BA_BOND_PRE, &DlgSysBdTab::OnBnClickedMvBaBondPre)
	ON_BN_CLICKED(IDC_GET_BA_CLEAR_PRE, &DlgSysBdTab::OnBnClickedGetBaClearPre)
	ON_BN_CLICKED(IDC_MV_BA_CLEAR_PRE, &DlgSysBdTab::OnBnClickedMvBaClearPre)
	ON_BN_CLICKED(IDC_GET_BZ_PICK_POS, &DlgSysBdTab::OnBnClickedGetBzPickPos)
	ON_BN_CLICKED(IDC_MV_BZ_PICK_POS, &DlgSysBdTab::OnBnClickedMvBzPickPos)
	ON_BN_CLICKED(IDC_GET_BZ_PICK_RESET, &DlgSysBdTab::OnBnClickedGetBzPickReset)
	ON_BN_CLICKED(IDC_MV_BZ_PICK_RESET, &DlgSysBdTab::OnBnClickedMvBzPickReset)
	ON_BN_CLICKED(IDC_GET_BZ_PICK_DIV_STEP, &DlgSysBdTab::OnBnClickedGetBzPickDivStep)
	ON_BN_CLICKED(IDC_MV_BZ_PICK_DIV_STEP, &DlgSysBdTab::OnBnClickedMvBzPickDivStep)
	ON_BN_CLICKED(IDC_GET_BZ_BOND_POS, &DlgSysBdTab::OnBnClickedGetBzBondPos)
	ON_BN_CLICKED(IDC_MV_BZ_BOND_POS, &DlgSysBdTab::OnBnClickedMvBzBondPos)
	ON_BN_CLICKED(IDC_GET_BZ_BOND_RESET, &DlgSysBdTab::OnBnClickedGetBzBondReset)
	ON_BN_CLICKED(IDC_MV_BZ_BOND_RESET, &DlgSysBdTab::OnBnClickedMvBzBondReset)
	ON_BN_CLICKED(IDC_GET_BZ_BOND_DIV_STEP, &DlgSysBdTab::OnBnClickedGetBzBondDivStep)
	ON_BN_CLICKED(IDC_MV_BZ_BOND_DIV_STEP, &DlgSysBdTab::OnBnClickedMvBzBondDivStep)
	ON_BN_CLICKED(IDC_GET_EJP_PICK_POS, &DlgSysBdTab::OnBnClickedGetEjpPickPos)
	ON_BN_CLICKED(IDC_MV_EJP_PICK_POS, &DlgSysBdTab::OnBnClickedMvEjpPickPos)
	ON_BN_CLICKED(IDC_GET_EJP_RESET, &DlgSysBdTab::OnBnClickedGetEjpReset)
	ON_BN_CLICKED(IDC_MV_EJP_RESET, &DlgSysBdTab::OnBnClickedMvEjpReset)
	ON_BN_CLICKED(IDC_CHK_DB_LOG, &DlgSysBdTab::OnBnClickedChkDbLog)
	ON_BN_CLICKED(IDC_CHK_DB_COLLOECT, &DlgSysBdTab::OnBnClickedChkDbColloect)
	ON_BN_CLICKED(IDC_GET_BDTAB_PREP_OUTPUT_X, &DlgSysBdTab::OnBnClickedGetBdtabPrepOutputX)
	ON_BN_CLICKED(IDC_MV_BDTAB_PREP_OUTPUT_X, &DlgSysBdTab::OnBnClickedMvBdtabPrepOutputX)
	ON_BN_CLICKED(IDC_GET_BDTAB_PREP_OUTPUT_Y, &DlgSysBdTab::OnBnClickedGetBdtabPrepOutputY)
	ON_BN_CLICKED(IDC_MV_BDTAB_PREP_OUTPUT_Y, &DlgSysBdTab::OnBnClickedMvBdtabPrepOutputY)
	ON_BN_CLICKED(IDC_GET_WF_CHANGE_X, &DlgSysBdTab::OnBnClickedGetWfChangeX)
	ON_BN_CLICKED(IDC_MV_WF_CHANGE_X, &DlgSysBdTab::OnBnClickedMvWfChangeX)
	ON_BN_CLICKED(IDC_GET_WF_CHANGE_Y, &DlgSysBdTab::OnBnClickedGetWfChangeY)
	ON_BN_CLICKED(IDC_MV_WF_CHANGE_Y, &DlgSysBdTab::OnBnClickedMvWfChangeY)
	ON_BN_CLICKED(IDC_GET_WF_JL_R_POS, &DlgSysBdTab::OnBnClickedGetWfJlRPos)
	ON_BN_CLICKED(IDC_MV_WF_JL_R_POS, &DlgSysBdTab::OnBnClickedMvWfJlRPos)
	ON_BN_CLICKED(IDC_BTN_BD_SP_PK2_POS, &DlgSysBdTab::OnBnClickedBtnBdSpPk2Pos)
	ON_BN_CLICKED(IDC_BTN_BD_SP_PK1_POS, &DlgSysBdTab::OnBnClickedBtnBdSpPk1Pos)
	ON_BN_CLICKED(IDC_GET_BDTAB_PREP_INPUT_X, &DlgSysBdTab::OnBnClickedGetBdtabPrepInputX)
	ON_BN_CLICKED(IDC_MV_BDTAB_PREP_INPUT_X, &DlgSysBdTab::OnBnClickedMvBdtabPrepInputX)
	ON_BN_CLICKED(IDC_GET_BDTAB_PREP_INPUT_Y, &DlgSysBdTab::OnBnClickedGetBdtabPrepInputY)
	ON_BN_CLICKED(IDC_MV_BDTAB_PREP_INPUT_Y, &DlgSysBdTab::OnBnClickedMvBdtabPrepInputY)
	ON_BN_CLICKED(IDC_GET_SEND_CLAW2_SAFE_POS, &DlgSysBdTab::OnBnClickedGetSendClaw2SafePos)
	ON_BN_CLICKED(IDC_MV_SEND_CLAW2_SAFE_POS, &DlgSysBdTab::OnBnClickedMvSendClaw2SafePos)
	ON_BN_CLICKED(IDC_GET_WF_CHANGE_X2, &DlgSysBdTab::OnBnClickedGetWfChangeX2)
	ON_BN_CLICKED(IDC_MV_WF_CHANGE_X2, &DlgSysBdTab::OnBnClickedMvWfChangeX2)
	ON_BN_CLICKED(IDC_GET_WF_CHANGE_Y2, &DlgSysBdTab::OnBnClickedGetWfChangeY2)
	ON_BN_CLICKED(IDC_MV_WF_CHANGE_Y2, &DlgSysBdTab::OnBnClickedMvWfChangeY2)
	ON_BN_CLICKED(IDC_BTN_TEST_EXP, &DlgSysBdTab::OnBnClickedBtnTestExp)
END_MESSAGE_MAP()

BOOL DlgSysBdTab::OnInitDialog()
{
	CDialogBasEx::OnInitDialog();
	m_EditBdTabPrepInputX.SubclassDlgItem(IDC_EDIT_BDTAB_PREP_INPUT_X, this);
	m_EditBdTabPrepInputY.SubclassDlgItem(IDC_EDIT_BDTAB_PREP_INPUT_Y, this);
	m_EditBdTabInputX.SubclassDlgItem(IDC_EDIT_BDTAB_INPUT_X,this);
	m_EditBdTabInputY.SubclassDlgItem(IDC_EDIT_BDTAB_INPUT_Y,this);
	m_EditBdTabOutputX.SubclassDlgItem(IDC_EDIT_BDTAB_OUTPUT_X,this);
	m_EditBdTabOutputY.SubclassDlgItem(IDC_EDIT_BDTAB_OUTPUT_Y,this);

	m_EditSendClaw2PkPos.SubclassDlgItem(IDC_EDIT_SNED_CLAW2_PK_POS,this);
	m_EditSendClaw2OutPos.SubclassDlgItem(IDC_EDIT_SEND_CLAW2_OUT_POS,this);
	m_EditSendClaw2SafePos.SubclassDlgItem(IDC_EDIT_SEND_CLAW2_SAFE_POS, this);
	m_EditDelLastDbNum.SubclassDlgItem(IDC_EDIT_DEL_LAST_WHPT_NUM,this);

	m_EditBaPickPos.SubclassDlgItem(IDC_EDIT_BA_PICK_POS,this);
	m_EditBaPickPre.SubclassDlgItem(IDC_EDIT_BA_PICK_PRE,this);
	m_EditBaBondPos.SubclassDlgItem(IDC_EDIT_BA_BOND_POS,this);
	m_EditBaBondPre.SubclassDlgItem(IDC_EDIT_BA_BOND_PRE,this);
	m_EditBaClearPre.SubclassDlgItem(IDC_EDIT_BA_CLEAR_PRE,this);

	m_EditBzPickPos.SubclassDlgItem(IDC_EDIT_BZ_PICK_POS,this);
	m_EditBzPickReset.SubclassDlgItem(IDC_EDIT_BZ_PICK_RESET,this);
	m_EditBzPickDivStep.SubclassDlgItem(IDC_EDIT_BZ_PICK_DIV_STEP,this);
	m_EditBzBondPos.SubclassDlgItem(IDC_EDIT_BZ_BOND_POS,this);
	m_EditBzBondReset.SubclassDlgItem(IDC_EDIT_BZ_BOND_RESET,this);
	m_EditBzBondDivStep.SubclassDlgItem(IDC_EDIT_BZ_BOND_DIV_STEP,this);

	m_EditEjpPickPos.SubclassDlgItem(IDC_EDIT_EJP_PICK_POS,this);
	m_EditEjpRest.SubclassDlgItem(IDC_EDIT_EJP_RESET,this);

	m_EditNZNumMax.SubclassDlgItem(IDC_EDIT_NZ_NUM_MAX, this);
	m_EditEjpNumMax.SubclassDlgItem(IDC_EDIT_EJP_NUM_MAX, this);

	m_EditBdTabPrepOutputX.SubclassDlgItem(IDC_EDIT_BDTAB_PREP_OUTPUT_X,this);
	m_EditBdTabPrepOutputY.SubclassDlgItem(IDC_EDIT_BDTAB_PREP_OUTPUT_Y,this);

	m_EditBdTabInOutVelX.SubclassDlgItem(IDC_EDIT_BDTAB_INOUT_VEL,this);
	m_EditBdTabInOutVelY.SubclassDlgItem(IDC_EDIT_BDTAB_INOUT_VEL_Y,this);

	m_EditWfXChangePos.SubclassDlgItem(IDC_EDIT_WF_CHANGE_X,this);
	m_EditWfYChangePos.SubclassDlgItem(IDC_EDIT_WF_CHANGE_Y,this);
	m_EditWfXChangePos2.SubclassDlgItem(IDC_EDIT_WF_CHANGE_X2, this);
	m_EditWfYChangePos2.SubclassDlgItem(IDC_EDIT_WF_CHANGE_Y2, this);

	m_EditWfJlRPos.SubclassDlgItem(IDC_EDIT_WF_JL_R_POS, this);

	int		 nVal = 0,nMax = 10000000,nMin = -10000000;
	double dVal = 0.0,dMax = 1000000.00,dMin = -1000000.00;
	m_EditBdTabInputX.SetParams(nMax,nMin);
	m_EditBdTabInputY.SetParams(nMax,nMin);
	m_EditBdTabPrepInputX.SetParams(nMax, nMin);
	m_EditBdTabPrepInputY.SetParams(nMax, nMin);
	m_EditBdTabOutputX.SetParams(nMax,nMin);
	m_EditBdTabOutputY.SetParams(nMax,nMin);

	m_EditSendClaw2PkPos.SetParams(nMax,nMin);
	m_EditSendClaw2OutPos.SetParams(nMax,nMin);
	m_EditSendClaw2SafePos.SetParams(nMax, nMin);
	m_EditDelLastDbNum.SetParams(nMax,0);

	m_EditBaPickPos.SetParams(nMax,nMin);
	m_EditBaPickPre.SetParams(nMax,nMin);
	m_EditBaBondPos.SetParams(nMax,nMin);
	m_EditBaBondPre.SetParams(nMax,nMin);
	m_EditBaClearPre.SetParams(nMax,nMin);

	m_EditBzPickPos.SetParams(nMax,nMin);
	m_EditBzPickReset.SetParams(nMax,nMin);
	m_EditBzPickDivStep.SetParams(nMax,nMin);
	m_EditBzBondPos.SetParams(nMax,nMin);
	m_EditBzBondReset.SetParams(nMax,nMin);
	m_EditBzBondDivStep.SetParams(nMax,nMin);

	m_EditEjpPickPos.SetParams(nMax,nMin);
	m_EditEjpRest.SetParams(nMax,nMin);
	m_EditNZNumMax.SetParams(10000000, 0);
	m_EditEjpNumMax.SetParams(10000000, 0);

	m_EditBdTabPrepOutputX.SetParams(nMax,nMin);
	m_EditBdTabPrepOutputY.SetParams(nMax,nMin);

	m_EditBdTabInOutVelX.SetParams(2000,1);
	m_EditBdTabInOutVelY.SetParams(2000,1);

	m_EditWfXChangePos.SetParams(nMax,nMin);
	m_EditWfYChangePos.SetParams(nMax,nMin);
	m_EditWfXChangePos2.SetParams(nMax, nMin);
	m_EditWfYChangePos2.SetParams(nMax, nMin);

	m_EditWfJlRPos.SetParams(nMax, nMin);

	m_VecBtnID.push_back(IDC_GET_BDTAB_PREP_INPUT_X);
	m_VecBtnID.push_back(IDC_GET_BDTAB_PREP_INPUT_Y);
	m_VecBtnID.push_back(IDC_GET_BDTAB_INPUT_X);
	m_VecBtnID.push_back(IDC_GET_BDTAB_INPUT_Y);
	m_VecBtnID.push_back(IDC_GET_BDTAB_OUTPUT_X);
	m_VecBtnID.push_back(IDC_GET_BDTAB_OUTPUT_Y);

	m_VecBtnID.push_back(IDC_MV_BDTAB_PREP_INPUT_X);
	m_VecBtnID.push_back(IDC_MV_BDTAB_PREP_INPUT_Y);
	m_VecBtnID.push_back(IDC_MV_BDTAB_INPUT_X);
	m_VecBtnID.push_back(IDC_MV_BDTAB_INPUT_Y);
	m_VecBtnID.push_back(IDC_MV_BDTAB_OUTPUT_X);
	m_VecBtnID.push_back(IDC_MV_BDTAB_OUTPUT_Y);

	m_VecBtnID.push_back(IDC_GET_SNED_CLAW2_PK_POS);
	m_VecBtnID.push_back(IDC_GET_SEND_CLAW2_OUT_POS);
	m_VecBtnID.push_back(IDC_GET_SEND_CLAW2_SAFE_POS);
	m_VecBtnID.push_back(IDC_MV_SNED_CLAW2_PK_POS);
	m_VecBtnID.push_back(IDC_MV_SEND_CLAW2_OUT_POS);
	m_VecBtnID.push_back(IDC_MV_SEND_CLAW2_SAFE_POS); 
		
	m_VecBtnID.push_back(IDC_GET_BA_PICK_POS);
	m_VecBtnID.push_back(IDC_GET_BA_PICK_PRE);
	m_VecBtnID.push_back(IDC_GET_BA_BOND_POS);
	m_VecBtnID.push_back(IDC_GET_BA_BOND_PRE);
	m_VecBtnID.push_back(IDC_GET_BA_CLEAR_PRE);

	m_VecBtnID.push_back(IDC_MV_BA_PICK_POS);
	m_VecBtnID.push_back(IDC_MV_BA_PICK_PRE);
	m_VecBtnID.push_back(IDC_MV_BA_BOND_POS);
	m_VecBtnID.push_back(IDC_MV_BA_BOND_PRE);
	m_VecBtnID.push_back(IDC_MV_BA_CLEAR_PRE);

	m_VecBtnID.push_back(IDC_GET_BZ_PICK_POS);
	m_VecBtnID.push_back(IDC_GET_BZ_PICK_RESET);
	m_VecBtnID.push_back(IDC_GET_BZ_PICK_DIV_STEP);
	m_VecBtnID.push_back(IDC_GET_BZ_BOND_POS);
	m_VecBtnID.push_back(IDC_GET_BZ_BOND_RESET);
	m_VecBtnID.push_back(IDC_GET_BZ_BOND_DIV_STEP);

	m_VecBtnID.push_back(IDC_MV_BZ_PICK_POS);
	m_VecBtnID.push_back(IDC_MV_BZ_PICK_RESET);
	m_VecBtnID.push_back(IDC_MV_BZ_PICK_DIV_STEP);
	m_VecBtnID.push_back(IDC_MV_BZ_BOND_POS);
	m_VecBtnID.push_back(IDC_MV_BZ_BOND_RESET);
	m_VecBtnID.push_back(IDC_MV_BZ_BOND_DIV_STEP);
	m_VecBtnID.push_back(IDC_BTN_BD_SP_PK1_POS);
	m_VecBtnID.push_back(IDC_BTN_BD_SP_PK2_POS);

	m_VecBtnID.push_back(IDC_GET_EJP_PICK_POS);
	m_VecBtnID.push_back(IDC_GET_EJP_RESET);

	m_VecBtnID.push_back(IDC_MV_EJP_PICK_POS);
	m_VecBtnID.push_back(IDC_MV_EJP_RESET);

	m_VecBtnID.push_back(IDC_GET_BDTAB_PREP_OUTPUT_X);
	m_VecBtnID.push_back(IDC_GET_BDTAB_PREP_OUTPUT_Y);
	m_VecBtnID.push_back(IDC_MV_BDTAB_PREP_OUTPUT_X);
	m_VecBtnID.push_back(IDC_MV_BDTAB_PREP_OUTPUT_Y);

	m_VecBtnID.push_back(IDC_GET_WF_CHANGE_X);
	m_VecBtnID.push_back(IDC_GET_WF_CHANGE_Y);
	m_VecBtnID.push_back(IDC_MV_WF_CHANGE_X);
	m_VecBtnID.push_back(IDC_MV_WF_CHANGE_Y);
	m_VecBtnID.push_back(IDC_GET_WF_CHANGE_X2);
	m_VecBtnID.push_back(IDC_GET_WF_CHANGE_Y2);
	m_VecBtnID.push_back(IDC_MV_WF_CHANGE_X2);
	m_VecBtnID.push_back(IDC_MV_WF_CHANGE_Y2);

	m_VecBtnID.push_back(IDC_GET_WF_JL_R_POS);
	m_VecBtnID.push_back(IDC_MV_WF_JL_R_POS);

	m_VecBtnID.push_back(IDC_BTN_TEST_EXP);

	m_iMaxBtn = m_VecBtnID.size();
	m_pAllBtn= new CButtonEx[m_iMaxBtn];
	for (int i=0;i<m_iMaxBtn;i++)
	{
		m_pAllBtn[i].SubclassDlgItem(m_VecBtnID[i],this);
	}

	m_ChkSendSyn.SubclassDlgItem(IDC_CHK_SEND_SYN,this);
	m_ChkSendVac.SubclassDlgItem(IDC_CHK_SEND_VAC, this);
	m_ChkSend2Syn.SubclassDlgItem(IDC_CHK_SEND_SYN2, this);
	m_ChkSend2Vac.SubclassDlgItem(IDC_CHK_SEND_VAC2, this);

	/*d_DlgUiJogMvTo.Create(DlgUiJogMvTo::IDD,this);
	d_DlgUiJogMvTo.MoveWindow(738,405,245,105);
	d_DlgUiJogMvTo.InitMtrBase(d_run.pMtrSendX2,0,1);*/

	if (0 == m_nPageID)
	{
		GetDlgItem(IDC_STA_GIVE_PAWL)->SetWindowText(_T("1#送料爪位置"));
		//GetDlgItem(IDC_STA_GIVE_PAWL)->ShowWindow(FALSE);

		//GetDlgItem(IDC_STA_SNED_CLAW2_PK_POS)->ShowWindow(FALSE);
		//GetDlgItem(IDC_STA_SEND_CLAW2_OUT_POS)->ShowWindow(FALSE);
		//GetDlgItem(IDC_STA_SEND_CLAW2_SAFE_POS)->ShowWindow(FALSE);

		//GetDlgItem(IDC_EDIT_SNED_CLAW2_PK_POS)->ShowWindow(FALSE);
		//GetDlgItem(IDC_EDIT_SEND_CLAW2_OUT_POS)->ShowWindow(FALSE);
		//GetDlgItem(IDC_EDIT_SEND_CLAW2_SAFE_POS)->ShowWindow(FALSE);

		//GetDlgItem(IDC_GET_SNED_CLAW2_PK_POS)->ShowWindow(FALSE);
		//GetDlgItem(IDC_GET_SEND_CLAW2_OUT_POS)->ShowWindow(FALSE);
		//GetDlgItem(IDC_GET_SEND_CLAW2_SAFE_POS)->ShowWindow(FALSE);

		//GetDlgItem(IDC_MV_SNED_CLAW2_PK_POS)->ShowWindow(FALSE);
		//GetDlgItem(IDC_MV_SEND_CLAW2_OUT_POS)->ShowWindow(FALSE);
		//GetDlgItem(IDC_MV_SEND_CLAW2_SAFE_POS)->ShowWindow(FALSE);
	}

	return TRUE;
}

int DlgSysBdTab::GetWhPara(MachID id)
{
	return g_MachDat.GetPageXPara(id, m_nPageID);
}

void DlgSysBdTab::SetWhPara(MachID id, int val)
{
	g_MachDat.SetPageXPara(id, val, m_nPageID);
}

void DlgSysBdTab::OnShowWindow(BOOL bShow, UINT nStatus)
{
	CDialogBasEx::OnShowWindow(bShow, nStatus);
	if (bShow)
	{
		Update_UI();
		m_EditBdTabPrepInputX.InitVal(GetWhPara(MACH_BDTAB_PREP_INPUT_X));
		m_EditBdTabPrepInputY.InitVal(GetWhPara(MACH_BDTAB_PREP_INPUT_Y));
		m_EditBdTabInputX.InitVal(GetWhPara(MACH_BDTAB_INPUT_X));
		m_EditBdTabInputY.InitVal(GetWhPara(MACH_BDTAB_INPUT_Y));
		m_EditBdTabOutputX.InitVal(GetWhPara(MACH_BDTAB_OUTPUT_X));
		m_EditBdTabOutputY.InitVal(GetWhPara(MACH_BDTAB_OUTPUT_Y));		
		
		m_EditDelLastDbNum.InitVal(GetWhPara(MACH_DEL_LAST_BD_NUM));

		m_EditBaPickPos.InitVal(GetWhPara(MACH_BA_PICK_POS));
		m_EditBaPickPre.InitVal(GetWhPara(MACH_BA_PICK_PRE));
		m_EditBaBondPos.InitVal(GetWhPara(MACH_BA_BOND_POS));
		m_EditBaBondPre.InitVal(GetWhPara(MACH_BA_BOND_PRE));
		m_EditBaClearPre.InitVal(GetWhPara(MACH_BA_CLEAR_POS));

		m_EditBzPickPos.InitVal(GetWhPara(MACH_BZ_PICK_POS));
		m_EditBzPickReset.InitVal(GetWhPara(MACH_BZ_PICK_RESET));
		m_EditBzPickDivStep.InitVal(GetWhPara(MACH_BZ_PICK_DIV_STEP));
		m_EditBzBondPos.InitVal(GetWhPara(MACH_BZ_BOND_POS));
		m_EditBzBondReset.InitVal(GetWhPara(MACH_BZ_BOND_RESET));
		m_EditBzBondDivStep.InitVal(GetWhPara(MACH_BZ_BOND_DIV_STEP));

		m_EditEjpPickPos.InitVal(GetWhPara(MACH_EJP_PICK_POS));
		m_EditEjpRest.InitVal(GetWhPara(MACH_EJP_RESET));

		m_EditNZNumMax.InitVal(GetWhPara(MACH_NZ_NUM_MAX));
		m_EditEjpNumMax.InitVal(GetWhPara(MACH_EJP_NUM_MAX));
		m_EditBdTabPrepOutputX.InitVal(GetWhPara(MACH_BDTAB_PREP_OUTPUT_X));
		m_EditBdTabPrepOutputY.InitVal(GetWhPara(MACH_BDTAB_PREP_OUTPUT_Y));	

		m_EditBdTabInOutVelX.InitVal(GetWhPara(MACH_BDTAB_INOUT_X_VEL));
		m_EditBdTabInOutVelY.InitVal(GetWhPara(MACH_BDTAB_INOUT_Y_VEL));

		CheckDlgButton(IDC_CHK_ENABLE_BD,GetWhPara(MACH_JUMP_BD));

		m_EditWfXChangePos.InitVal(GetWhPara(MACH_WF_CHANGE_X));
		m_EditWfYChangePos.InitVal(GetWhPara(MACH_WF_CHANGE_Y));
		m_EditWfXChangePos2.InitVal(GetWhPara(MACH_WF_CHANGE_X2));
		m_EditWfYChangePos2.InitVal(GetWhPara(MACH_WF_CHANGE_Y2));

		m_ChkSendSyn.Init(d_run.pOutBit[OUT_SEND1_UD_SYN]);
		m_ChkSendVac.Init(d_run.pOutBit[OUT_SEND_CLAW1_VAC]);
		m_ChkSend2Syn.Init(d_run.pOutBit[OUT_SEND2_UD_SYN]);
		m_ChkSend2Vac.Init(d_run.pOutBit[OUT_SEND_CLAW2_VAC]);

		if (0 == m_nPageID)
		{
			m_EditSendClaw2PkPos.InitVal(g_MachDat.GetPara(MACH_F_SEND_CLAW1_PK_POS));
			m_EditSendClaw2OutPos.InitVal(g_MachDat.GetPara(MACH_F_SEND_CLAW1_OUT_POS));
			m_EditSendClaw2SafePos.InitVal(g_MachDat.GetPara(MACH_F_SEND_CLAW1_SATE_POS));
		}
		else
		{
			//m_EditWfJlRPos.InitVal(GetWhPara(MACH_WF_JL_R_POS));
			m_EditSendClaw2PkPos.InitVal(g_MachDat.GetPara(MACH_F_SEND_CLAW2_PK_POS));
			m_EditSendClaw2OutPos.InitVal(g_MachDat.GetPara(MACH_F_SEND_CLAW2_OUT_POS));
			m_EditSendClaw2SafePos.InitVal(g_MachDat.GetPara(MACH_F_SEND_CLAW2_SATE_POS));
		}
	}
	else
	{
		SetWhPara(MACH_BDTAB_PREP_INPUT_X, m_EditBdTabPrepInputX.GetNval());
		SetWhPara(MACH_BDTAB_PREP_INPUT_Y, m_EditBdTabPrepInputY.GetNval());
		SetWhPara(MACH_BDTAB_INPUT_X, m_EditBdTabInputX.GetNval());
		SetWhPara(MACH_BDTAB_INPUT_Y, m_EditBdTabInputY.GetNval());
		SetWhPara(MACH_BDTAB_OUTPUT_X, m_EditBdTabOutputX.GetNval());	
		SetWhPara(MACH_BDTAB_OUTPUT_Y, m_EditBdTabOutputY.GetNval());

		
		SetWhPara(MACH_DEL_LAST_BD_NUM,m_EditDelLastDbNum.GetNval());
	
		SetWhPara(MACH_BA_PICK_POS,m_EditBaPickPos.GetNval());
		SetWhPara(MACH_BA_PICK_PRE,m_EditBaPickPre.GetNval());
		SetWhPara(MACH_BA_BOND_POS,m_EditBaBondPos.GetNval());
		SetWhPara(MACH_BA_BOND_PRE,m_EditBaBondPre.GetNval());
		SetWhPara(MACH_BA_CLEAR_POS,m_EditBaClearPre.GetNval());

		SetWhPara(MACH_BZ_PICK_POS,m_EditBzPickPos.GetNval());
		SetWhPara(MACH_BZ_PICK_RESET,m_EditBzPickReset.GetNval());
		SetWhPara(MACH_BZ_PICK_DIV_STEP,m_EditBzPickDivStep.GetNval());
		SetWhPara(MACH_BZ_BOND_POS,m_EditBzBondPos.GetNval());
		SetWhPara(MACH_BZ_BOND_RESET,m_EditBzBondReset.GetNval());
		SetWhPara(MACH_BZ_BOND_DIV_STEP,m_EditBzBondDivStep.GetNval());

		SetWhPara(MACH_EJP_PICK_POS,m_EditEjpPickPos.GetNval());
		SetWhPara(MACH_EJP_RESET,m_EditEjpRest.GetNval());

		SetWhPara(MACH_NZ_NUM_MAX, m_EditNZNumMax.GetNval());
		SetWhPara(MACH_EJP_NUM_MAX, m_EditEjpNumMax.GetNval());

		SetWhPara(MACH_BDTAB_PREP_OUTPUT_X,m_EditBdTabPrepOutputX.GetNval());
		SetWhPara(MACH_BDTAB_PREP_OUTPUT_Y,m_EditBdTabPrepOutputY.GetNval());

		SetWhPara(MACH_BDTAB_INOUT_X_VEL,m_EditBdTabInOutVelX.GetNval());
		SetWhPara(MACH_BDTAB_INOUT_Y_VEL,m_EditBdTabInOutVelY.GetNval());

		SetWhPara(MACH_JUMP_BD,IsDlgButtonChecked(IDC_CHK_ENABLE_BD));

		SetWhPara(MACH_WF_CHANGE_X,m_EditWfXChangePos.GetNval());
		SetWhPara(MACH_WF_CHANGE_Y,m_EditWfYChangePos.GetNval());
		SetWhPara(MACH_WF_CHANGE_X2, m_EditWfXChangePos2.GetNval());
		SetWhPara(MACH_WF_CHANGE_Y2, m_EditWfYChangePos2.GetNval());


	
		if (0 == m_nPageID)
		{
			g_MachDat.SetPara(MACH_F_SEND_CLAW1_PK_POS, m_EditSendClaw2PkPos.GetNval());
			g_MachDat.SetPara(MACH_F_SEND_CLAW1_OUT_POS, m_EditSendClaw2OutPos.GetNval());
			g_MachDat.SetPara(MACH_F_SEND_CLAW1_SATE_POS, m_EditSendClaw2SafePos.GetNval());
		}
		else
		{
			//	SetWhPara(MACH_WF_JL_R_POS, m_EditWfJlRPos.GetNval());
			g_MachDat.SetPara(MACH_F_SEND_CLAW2_PK_POS, m_EditSendClaw2PkPos.GetNval());
			g_MachDat.SetPara(MACH_F_SEND_CLAW2_OUT_POS, m_EditSendClaw2OutPos.GetNval());
			g_MachDat.SetPara(MACH_F_SEND_CLAW2_SATE_POS, m_EditSendClaw2SafePos.GetNval());
		}

		pMtrBdZ->MoveAbs(0);
		pMtrBdZ->WaitStop();

		pMtrBdX->MoveAbs(GetWhPara(MACH_BA_CLEAR_POS));
		pMtrEjpZ->MoveAbs(GetWhPara(MACH_EJP_RESET));

		g_MachDat.Save();

		pMtrBdX->WaitStop();
		pMtrEjpZ->WaitStop();

		if (m_bSetTmpExp)
		{
			OnBnClickedBtnTestExp();
		}
	}
}

void DlgSysBdTab::OnBnClickedGetBdtabInputX()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditBdTabInputX.InitVal(pMtrWHX->GetPos());
}


void DlgSysBdTab::OnBnClickedMvBdtabInputX()
{
	if (!d_run.Get_AllReadOk()) return;
	pMtrWHX->MoveAbs(m_EditBdTabInputX.GetNval());
	pMtrWHX->WaitStop();
}


void DlgSysBdTab::OnBnClickedGetBdtabInputY()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditBdTabInputY.InitVal(pMtrWHY->GetPos());
}


void DlgSysBdTab::OnBnClickedMvBdtabInputY()
{
	if (!d_run.Get_AllReadOk()) return;
	pMtrWHY->MoveAbs(m_EditBdTabInputY.GetNval());
	pMtrWHY->WaitStop();
}


void DlgSysBdTab::OnBnClickedGetBdtabOutputX()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditBdTabOutputX.InitVal(pMtrWHX->GetPos());
}


void DlgSysBdTab::OnBnClickedMvBdtabOutputX()
{
	if (!d_run.Get_AllReadOk()) return;
	/*if (g_AllFlag.m_bBdTab2RunFlag)
	{
		g_UserMsgBox.ShowUserMsgBox("MSG_Program_2_Running", OK_YEW);
		return;
	}*/
	if (!d_run.BdTabOutIsSafe()/*g_AllFlag.m_bBdTab2InSafePos*/)
	{
		g_UserMsgBox.ShowUserMsgBox(MSG_EPSafePosNot, OK_YEW);
		return;
	}
	pMtrWHX->MoveAbs(m_EditBdTabOutputX.GetNval());
	pMtrWHX->WaitStop();
}


void DlgSysBdTab::OnBnClickedGetBdtabOutputY()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditBdTabOutputY.InitVal(pMtrWHY->GetPos());
}


void DlgSysBdTab::OnBnClickedMvBdtabOutputY()
{
	if (!d_run.Get_AllReadOk()) return;
	pMtrWHY->MoveAbs(m_EditBdTabOutputY.GetNval());
	pMtrWHY->WaitStop();
}

void DlgSysBdTab::OnBnClickedGetBdtabPrepOutputX()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditBdTabPrepOutputX.InitVal(pMtrWHX->GetPos());
}


void DlgSysBdTab::OnBnClickedMvBdtabPrepOutputX()
{
	if (!d_run.Get_AllReadOk()) return;
	pMtrWHX->MoveAbs(m_EditBdTabPrepOutputX.GetNval());
	pMtrWHX->WaitStop();
}


void DlgSysBdTab::OnBnClickedGetBdtabPrepOutputY()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditBdTabPrepOutputY.InitVal(pMtrWHY->GetPos());
}


void DlgSysBdTab::OnBnClickedMvBdtabPrepOutputY()
{
	if (!d_run.Get_AllReadOk()) return;
	pMtrWHY->MoveAbs(m_EditBdTabPrepOutputY.GetNval());
	pMtrWHY->WaitStop();
}


void DlgSysBdTab::OnBnClickedGetSnedClaw2PkPos()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	if (0 == m_nPageID)
	{
		m_EditSendClaw2PkPos.InitVal(d_run.pMtrSend1X->GetPos());
	}
	else {
		m_EditSendClaw2PkPos.InitVal(d_run.pMtrSend2X->GetPos());
	}
}


void DlgSysBdTab::OnBnClickedMvSnedClaw2PkPos()
{
	if (!d_run.Get_AllReadOk()) return;


	if (0 == m_nPageID)
	{
		d_run.pMtrSend1X->MoveAbs(m_EditSendClaw2PkPos.GetNval());
		d_run.pMtrSend1X->WaitStop();
	}
	else {
		d_run.pMtrSend2X->MoveAbs(m_EditSendClaw2PkPos.GetNval());
		d_run.pMtrSend2X->WaitStop();
	}
}


void DlgSysBdTab::OnBnClickedGetSendClaw2OutPos()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	if (0 == m_nPageID)
	{
		m_EditSendClaw2OutPos.InitVal(d_run.pMtrSend1X->GetPos());
	}
	else {
		m_EditSendClaw2OutPos.InitVal(d_run.pMtrSend2X->GetPos());
	}
}


void DlgSysBdTab::OnBnClickedMvSendClaw2OutPos()
{
	if (!d_run.Get_AllReadOk()) return;
	if (0 == m_nPageID)
	{
		d_run.pMtrSend1X->MoveAbs(m_EditSendClaw2OutPos.GetNval());
		d_run.pMtrSend1X->WaitStop();
	}
	else {
		d_run.pMtrSend2X->MoveAbs(m_EditSendClaw2OutPos.GetNval());
		d_run.pMtrSend2X->WaitStop();
	}

}


void DlgSysBdTab::OnBnClickedGetBaPickPos()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditBaPickPos.InitVal(pMtrBdX->GetPos());
}

void DlgSysBdTab::DoBdZReset()
{
	pMtrBdZ->MoveAbs(0);
	pMtrBdZ->WaitStop();
}


void DlgSysBdTab::OnBnClickedMvBaPickPos()
{
	if (!d_run.Get_AllReadOk()) return;
	DoBdZReset();
	pMtrBdX->ConstMove(m_EditBaPickPos.GetNval(), 5);
	pMtrBdX->WaitStop();
}


void DlgSysBdTab::OnBnClickedGetBaPickPre()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditBaPickPre.InitVal(pMtrBdX->GetPos());
}


void DlgSysBdTab::OnBnClickedMvBaPickPre()
{
	if (!d_run.Get_AllReadOk()) return;
	DoBdZReset();
	pMtrBdX->ConstMove(m_EditBaPickPre.GetNval(), 5);
	pMtrBdX->WaitStop();
}


void DlgSysBdTab::OnBnClickedGetBaBondPos()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditBaBondPos.InitVal(pMtrBdX->GetPos());
}


void DlgSysBdTab::OnBnClickedMvBaBondPos()
{
	if (!d_run.Get_AllReadOk()) return;
	DoBdZReset();
	pMtrBdX->ConstMove(m_EditBaBondPos.GetNval(),5);
	pMtrBdX->WaitStop();
}


void DlgSysBdTab::OnBnClickedGetBaBondPre()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditBaBondPre.InitVal(pMtrBdX->GetPos());
}


void DlgSysBdTab::OnBnClickedMvBaBondPre()
{
	if (!d_run.Get_AllReadOk()) return;
	DoBdZReset();
	pMtrBdX->ConstMove(m_EditBaBondPre.GetNval(),5);
	pMtrBdX->WaitStop();
}


void DlgSysBdTab::OnBnClickedGetBaClearPre()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditBaClearPre.InitVal(pMtrBdX->GetPos());
}


void DlgSysBdTab::OnBnClickedMvBaClearPre()
{
	if (!d_run.Get_AllReadOk()) return;
	DoBdZReset();
	pMtrBdX->ConstMove(m_EditBaClearPre.GetNval(),5);
	pMtrBdX->WaitStop();
}


void DlgSysBdTab::OnBnClickedGetBzPickPos()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditBzPickPos.InitVal(pMtrBdZ->GetPos());
}


void DlgSysBdTab::OnBnClickedMvBzPickPos()
{
	if (!d_run.Get_AllReadOk()) return;

	pOutEjpVac->On();
	pMtrBdZ->ConstMove(0, 5);
	while (pMtrBdZ->IsMoving());

	pMtrBdX->MoveAbs(GetWhPara(MACH_BA_CLEAR_POS));
	pMtrBdX->WaitStop();

	if (0 == m_nPageID)
	{
		d_run.pOut_ColletBlow->On();
		Sleep(1000);
		d_run.pOut_ColletBlow->Off();
	}
	else
	{
		d_run.pOut_ColletBlow_B->On();
		Sleep(1000);
		d_run.pOut_ColletBlow_B->Off();
	}

	pOutColletVac->On();
	int pos = GetWhPara(MACH_BA_PICK_POS);
	pMtrBdX->MoveAbs(pos);
	while (pMtrBdX->IsMoving());

	Sleep(100);

	//pos=g_ProgDataEpB.GetPara(PROG_POS_DBZ_PICK);
	//pos = pMtrBdZ->GetPara(MOTOR_MAX_POS);
	pos = m_EditBzPickPos.GetNval();
	//slow move down to pick pos
	pMtrBdZ->ConstMove(pos + 500, 1);
	TRACE("pMtrBdZ.ConstMove(%d + 500)", pos);

	CCpuTimer tm11;
	tm11.Start();
	int moving = 0;
	int loop = 1;
	while (loop == 1)
	{
		TRACE("contact 1: %d \n", tm11.Getus());
		pos = pMtrBdZ->GetPos();
		TRACE("pMtrBdZ.GetPos() = %d", pos);
		if (m_pInMissDie->Get() == 1) //contact ok
		{
			TRACE("contact 3: %d \n", tm11.Getus());
			pMtrBdZ->StopMove();
			loop = 2;
			break;
		}
		TRACE("contact 2: %d \n", tm11.Getus());

		if (pMtrBdZ->IsMoving() == 0)
		{

			loop = -1; //time out
			break;
		}

	}

	CString str;
	m_pInMissDie->Get();
	if (loop == 2)
	{
		str.Format(_T("抓晶自动探测高度为： % d(set: % d), 确认该高度值吗"), pos, m_EditBzPickPos.GetNval());
		int rtn = 0;
		rtn = g_UserMsgBox.ShowUserMsgBox(str, OK_CAN_YEW);

		if (rtn == 1)
		{
			pos += 0;

			m_EditBzPickPos.InitVal(pos);
		}

	}
	else
	{
		str.Format(_T("抓晶自动探测失败！当前值为：%d,确认该高度值吗？"), pos);
		int rtn = 0;
		rtn = g_UserMsgBox.ShowUserMsgBox(str, OK_CAN_YEW);
		if (rtn == 1)
		{
			m_EditBzPickPos.InitVal(pos);
		}
	}
	pOutColletVac->Off();


	pMtrBdZ->ConstMove(0, 2);
	while (pMtrBdZ->IsMoving());

	Sleep(100);

	pMtrBdZ->Home();
	pMtrBdZ->WaitHome();
	pMtrBdZ->IsHomeOk();

	pos = GetWhPara(MACH_BA_CLEAR_POS);
	pMtrBdX->MoveAbs(pos);
	while (pMtrBdX->IsMoving());

	pOutEjpVac->Off();
}


void DlgSysBdTab::OnBnClickedGetBzPickReset()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditBzPickReset.InitVal(pMtrBdZ->GetPos());
}


void DlgSysBdTab::OnBnClickedMvBzPickReset()
{
	if (!d_run.Get_AllReadOk()) return;
	pMtrBdZ->MoveAbs(m_EditBzPickReset.GetNval());
	pMtrBdZ->WaitStop();
}


void DlgSysBdTab::OnBnClickedGetBzPickDivStep()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditBzPickDivStep.InitVal(pMtrBdZ->GetPos());
}


void DlgSysBdTab::OnBnClickedMvBzPickDivStep()
{
	if (!d_run.Get_AllReadOk()) return;
	pMtrBdZ->MoveAbs(m_EditBzPickDivStep.GetNval());
	pMtrBdZ->WaitStop();
}


void DlgSysBdTab::OnBnClickedGetBzBondPos()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditBzBondPos.InitVal(pMtrBdZ->GetPos());
}


void DlgSysBdTab::OnBnClickedMvBzBondPos()
{
	if (!d_run.Get_AllReadOk()) return;
	pOutColletVac->On();



	Sleep(100);
	int pos = GetWhPara(MACH_BA_BOND_POS);
	pMtrBdX->MoveAbs(pos);
	while (pMtrBdX->IsMoving());

	Sleep(100);

	//	pos=g_ProgDataEpB.GetPara(PROG_POS_DBZ_BOND);
	//	pos = pMtrBdZ->GetPara(MOTOR_MAX_POS);
	pos = m_EditBzBondPos.GetNval();
	//slow move down to pick pos
	pMtrBdZ->ConstMove(pos + 1000, 1);

	int loop = 1;
	CCpuTimer tm11;
	tm11.Start();
	while (loop == 1)
	{

		tm11.Start();

		pos = pMtrBdZ->GetPos();

		TRACE("contact 1: %d \n", tm11.Getus());

		if (m_pInMissDie->Get() == 1) //contact ok
		{

			TRACE("contact 3: %d \n", tm11.Getus());

			pMtrBdZ->StopMove();
			loop = 2;
			break;
		}

		TRACE("contact 2: %d \n", tm11.Getus());
		if (pMtrBdZ->IsMoving() == 0)
		{
			loop = -1; //time out
			break;
		}

	}

	CString str;


	if (loop == 2)
	{
		str.Format(_T("固晶自动探测高度为：%d  设置高度为: %d,确认该高度吗?"), pos, m_EditBzBondPos.GetNval());	// 固晶自动探测高度为：%d  (set: %d),确认该高度吗?
		int rtn = 0;
		rtn = g_UserMsgBox.ShowUserMsgBox(str, OK_CAN_YEW);

		if (rtn == 1)
		{
			m_EditBzBondPos.InitVal(pos);
		}


	}
	else
	{
		str.Format(_T("固晶自动探测失败！当前值为：%d,确认该高度值吗"), pos);//固晶自动探测失败！当前值为：%d,确认该高度值吗
		int rtn = 0;
		rtn = g_UserMsgBox.ShowUserMsgBox(str, OK_CAN_YEW);
		if (rtn == 1)
		{
			m_EditBzBondPos.InitVal(pos);
		}
	}

	pOutColletVac->Off();

	pMtrBdZ->ConstMove(0, 1);
	while (pMtrBdZ->IsMoving());

	Sleep(100);
	pMtrBdZ->Home();
	pMtrBdZ->WaitHome();
	pMtrBdZ->IsHomeOk();

	pos = GetWhPara(MACH_BA_CLEAR_POS);
	pMtrBdX->MoveAbs(pos);
	while (pMtrBdX->IsMoving());
}


void DlgSysBdTab::OnBnClickedGetBzBondReset()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditBzBondReset.InitVal(pMtrBdZ->GetPos());
}


void DlgSysBdTab::OnBnClickedMvBzBondReset()
{
	if (!d_run.Get_AllReadOk()) return;
	pMtrBdZ->MoveAbs(m_EditBzBondReset.GetNval());
	pMtrBdZ->WaitStop();
}


void DlgSysBdTab::OnBnClickedGetBzBondDivStep()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditBzBondDivStep.InitVal(pMtrBdZ->GetPos());
}


void DlgSysBdTab::OnBnClickedMvBzBondDivStep()
{
	if (!d_run.Get_AllReadOk()) return;
	pMtrBdZ->MoveAbs(m_EditBzBondDivStep.GetNval());
	pMtrBdZ->WaitStop();
}


void DlgSysBdTab::OnBnClickedGetEjpPickPos()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditEjpPickPos.InitVal(pMtrEjpZ->GetPos());
}


void DlgSysBdTab::OnBnClickedMvEjpPickPos()
{
	if (!d_run.Get_AllReadOk()) return;
	pMtrEjpZ->MoveAbs(m_EditEjpPickPos.GetNval());
	pMtrEjpZ->WaitStop();
}


void DlgSysBdTab::OnBnClickedGetEjpReset()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditEjpRest.InitVal(pMtrEjpZ->GetPos());
}


void DlgSysBdTab::OnBnClickedMvEjpReset()
{
	if (!d_run.Get_AllReadOk()) return;
	pMtrEjpZ->MoveAbs(m_EditEjpRest.GetNval());
	pMtrEjpZ->WaitStop();
}

void DlgSysBdTab::OnBnClickedChkDbLog()
{
	int rt1 = this->mChk_DbLog.GetCheck();

}


void DlgSysBdTab::OnBnClickedChkDbColloect()
{
	
}


void DlgSysBdTab::Update_UI(void)
{
	int rt = g_LogIn.GetCurLogLevel();
	BOOL rt1 = FALSE;
	if (rt <= 0)
	{
		rt1 = TRUE;
	}

	m_EditBdTabPrepInputX.SetReadOnly(rt1);
	m_EditBdTabPrepInputY.SetReadOnly(rt1);
	m_EditBdTabInputX.SetReadOnly(rt1);
	m_EditBdTabInputY.SetReadOnly(rt1);
	m_EditBdTabOutputX.SetReadOnly(rt1);
	m_EditBdTabOutputY.SetReadOnly(rt1);

	m_EditSendClaw2PkPos.SetReadOnly(rt1);
	m_EditSendClaw2OutPos.SetReadOnly(rt1);
	m_EditSendClaw2SafePos.SetReadOnly(rt1);

	m_EditBaPickPos.SetReadOnly(rt1);
	m_EditBaPickPre.SetReadOnly(rt1);
	m_EditBaBondPos.SetReadOnly(rt1);
	m_EditBaBondPre.SetReadOnly(rt1);
	m_EditBaClearPre.SetReadOnly(rt1);

	m_EditBzPickPos.SetReadOnly(rt1);
	m_EditBzPickReset.SetReadOnly(rt1);
	m_EditBzPickDivStep.SetReadOnly(rt1);
	m_EditBzBondPos.SetReadOnly(rt1);
	m_EditBzBondReset.SetReadOnly(rt1);
	m_EditBzBondDivStep.SetReadOnly(rt1);

	m_EditEjpPickPos.SetReadOnly(rt1);
	m_EditEjpRest.SetReadOnly(rt1);

	m_EditNZNumMax.SetReadOnly(rt1);
	m_EditEjpNumMax.SetReadOnly(rt1);

	m_EditBdTabPrepOutputX.SetReadOnly(rt1);
	m_EditBdTabPrepOutputY.SetReadOnly(rt1);

	m_EditBdTabInOutVelX.SetReadOnly(rt1);
	m_EditBdTabInOutVelY.SetReadOnly(rt1);

	rt1=!rt1;
	GetDlgItem(IDC_EDIT_WF_CHANGE_X2)->EnableWindow(rt1);
	GetDlgItem(IDC_EDIT_WF_CHANGE_Y2)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_WF_CHANGE_X2)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_WF_CHANGE_Y2)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_WF_CHANGE_X)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_WF_CHANGE_Y)->EnableWindow(rt1);

	GetDlgItem(IDC_GET_BDTAB_PREP_INPUT_X)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_BDTAB_PREP_INPUT_Y)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_BDTAB_INPUT_X)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_BDTAB_INPUT_Y)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_BDTAB_OUTPUT_X)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_BDTAB_OUTPUT_Y)->EnableWindow(rt1);

	GetDlgItem(IDC_GET_BDTAB_PREP_OUTPUT_X)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_BDTAB_PREP_OUTPUT_Y)->EnableWindow(rt1);


	GetDlgItem(IDC_GET_SNED_CLAW2_PK_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_SEND_CLAW2_OUT_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_SEND_CLAW2_SAFE_POS)->EnableWindow(rt1);

	GetDlgItem(IDC_GET_BA_PICK_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_BA_PICK_PRE)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_BA_BOND_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_BA_BOND_PRE)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_BA_CLEAR_PRE)->EnableWindow(rt1);


	GetDlgItem(IDC_GET_BZ_PICK_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_BZ_PICK_RESET)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_BZ_PICK_DIV_STEP)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_BZ_BOND_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_BZ_BOND_RESET)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_BZ_BOND_DIV_STEP)->EnableWindow(rt1);


	GetDlgItem(IDC_GET_EJP_PICK_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_EJP_RESET)->EnableWindow(rt1);

	GetDlgItem(IDC_CHK_DB_LOG)->EnableWindow(rt1);

	GetDlgItem(IDC_CHK_ENABLE_BD)->EnableWindow(rt1);
	
	GetDlgItem(IDC_EDIT_WF_CHANGE_X)->EnableWindow(rt1);
	GetDlgItem(IDC_EDIT_WF_CHANGE_Y)->EnableWindow(rt1);

}



void DlgSysBdTab::OnBnClickedGetWfChangeX()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditWfXChangePos.InitVal(pMtrWFX->GetPos());
}


void DlgSysBdTab::OnBnClickedMvWfChangeX()
{
	if (!d_run.Get_AllReadOk()) return;
	pMtrEjpZ->MoveAbs(m_EditEjpRest.GetNval());
	pMtrEjpZ->WaitStop();
	pMtrBdZ->MoveAbs(m_EditBzPickReset.GetNval());
	pMtrBdZ->WaitStop();
	pMtrWFX->MoveAbs(m_EditWfXChangePos.GetNval());
	pMtrWFX->WaitStop();
}


void DlgSysBdTab::OnBnClickedGetWfChangeY()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditWfYChangePos.InitVal(pMtrWFY->GetPos());
}


void DlgSysBdTab::OnBnClickedMvWfChangeY()
{
	if (!d_run.Get_AllReadOk()) return;
	pMtrEjpZ->MoveAbs(m_EditEjpRest.GetNval());
	pMtrEjpZ->WaitStop();
	pMtrBdZ->MoveAbs(m_EditBzPickReset.GetNval());
	pMtrBdZ->WaitStop();
	pMtrWFY->MoveAbs(m_EditWfYChangePos.GetNval());
	pMtrWFY->WaitStop();
}


void DlgSysBdTab::OnBnClickedGetWfJlRPos()
{
	//m_EditWfJlRPos.InitVal(pMtrWFR->GetPos());
}


void DlgSysBdTab::OnBnClickedMvWfJlRPos()
{
	//if (!d_run.Get_AllReadOk()) return;
	//if (d_run.pOutBit[OUT_WF_KJ_SYN]->Get())
	//{
	//	d_run.pOutBit[OUT_WF_KJ_SYN]->Off();
	//	Sleep(GetWhPara(MACH_WF_KJ_SYN_DELAY));
	//}
	//pMtrWFR->MoveAbs(m_EditWfJlRPos.GetNval());
	//pMtrWFR->WaitStop();
}

void DlgSysBdTab::OnBnClickedBtnBdSpPk2Pos()
{
	if (!d_run.Get_AllReadOk()) return;
	pMtrBdZ->MoveAbs(m_EditBzBondPos.GetNval());
	pMtrBdZ->WaitStop();
}


void DlgSysBdTab::OnBnClickedBtnBdSpPk1Pos()
{
	if (!d_run.Get_AllReadOk()) return;
	pMtrBdZ->MoveAbs(m_EditBzPickPos.GetNval());
	pMtrBdZ->WaitStop();
}


void DlgSysBdTab::OnBnClickedGetBdtabPrepInputX()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditBdTabPrepInputX.InitVal(pMtrWHX->GetPos());
}


void DlgSysBdTab::OnBnClickedMvBdtabPrepInputX()
{
	if (!d_run.Get_AllReadOk()) return;
	pMtrWHX->MoveAbs(m_EditBdTabPrepInputX.GetNval());
	pMtrWHX->WaitStop();
}


void DlgSysBdTab::OnBnClickedGetBdtabPrepInputY()
{
	// TODO: 在此添加控件通知处理程序代码
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditBdTabPrepInputY.InitVal(pMtrWHY->GetPos());
}


void DlgSysBdTab::OnBnClickedMvBdtabPrepInputY()
{
	if (!d_run.Get_AllReadOk()) return;
	pMtrWHY->MoveAbs(m_EditBdTabPrepInputY.GetNval());
	pMtrWHY->WaitStop();
}


void DlgSysBdTab::OnBnClickedGetSendClaw2SafePos()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	if (0 == m_nPageID)
	{
		m_EditSendClaw2SafePos.InitVal(d_run.pMtrSend1X->GetPos());
	}
	else {
		m_EditSendClaw2SafePos.InitVal(d_run.pMtrSend2X->GetPos());
	}
}


void DlgSysBdTab::OnBnClickedMvSendClaw2SafePos()
{
	if (!d_run.Get_AllReadOk()) return;
	if (0 == m_nPageID)
	{
		d_run.pMtrSend1X->MoveAbs(m_EditSendClaw2SafePos.GetNval());
		d_run.pMtrSend1X->WaitStop();
	}
	else {
		d_run.pMtrSend2X->MoveAbs(m_EditSendClaw2SafePos.GetNval());
		d_run.pMtrSend2X->WaitStop();
	}
}


void DlgSysBdTab::OnBnClickedGetWfChangeX2()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditWfXChangePos2.InitVal(pMtrWFX->GetPos());
}


void DlgSysBdTab::OnBnClickedMvWfChangeX2()
{
	if (!d_run.Get_AllReadOk()) return;
	pMtrEjpZ->MoveAbs(m_EditEjpRest.GetNval());
	pMtrEjpZ->WaitStop();
	pMtrBdZ->MoveAbs(m_EditBzPickReset.GetNval());
	pMtrBdZ->WaitStop();
	pMtrWFX->MoveAbs(m_EditWfXChangePos2.GetNval());
	pMtrWFX->WaitStop();
}


void DlgSysBdTab::OnBnClickedGetWfChangeY2()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditWfYChangePos2.InitVal(pMtrWFY->GetPos());
}


void DlgSysBdTab::OnBnClickedMvWfChangeY2()
{
	if (!d_run.Get_AllReadOk()) return;
	pMtrEjpZ->MoveAbs(m_EditEjpRest.GetNval());
	pMtrEjpZ->WaitStop();
	pMtrBdZ->MoveAbs(m_EditBzPickReset.GetNval());
	pMtrBdZ->WaitStop();
	pMtrWFY->MoveAbs(m_EditWfYChangePos2.GetNval());
	pMtrWFY->WaitStop();
}


void DlgSysBdTab::OnBnClickedBtnTestExp()
{
	CString str;
	if (!m_bSetTmpExp)
	{
		eCCDName eCcdid = eCCD_WH1;
		int nSave = 300;
		if (eDbPageA == m_nPageID)
		{
			eCcdid = eCCD_WH1;
			nSave = g_Ins.GetPara(eCcdid, eEXPOUSRE);
			g_Ins.SetPara(eCcdid, eEXPOUSRE, 5000);
			g_Ins.SetCCDPara(eCcdid);// 设置临时曝光
			g_Ins.SetPara(eCcdid, eEXPOUSRE, nSave);// 还原曝光参数

			eCcdid = eCCD_WF1;
			nSave = g_Ins.GetPara(eCcdid, eEXPOUSRE);
			g_Ins.SetPara(eCcdid, eEXPOUSRE, 5000);
			g_Ins.SetCCDPara(eCcdid);// 设置临时曝光
			g_Ins.SetPara(eCcdid, eEXPOUSRE, nSave);// 还原曝光参数
		}
		else
		{
			eCcdid = eCCD_WH2;
			nSave = g_Ins.GetPara(eCcdid, eEXPOUSRE);
			g_Ins.SetPara(eCcdid, eEXPOUSRE, 5000);
			g_Ins.SetCCDPara(eCcdid);// 设置临时曝光
			g_Ins.SetPara(eCcdid, eEXPOUSRE, nSave);// 还原曝光参数

			eCcdid = eCCD_WF2;
			nSave = g_Ins.GetPara(eCcdid, eEXPOUSRE);
			g_Ins.SetPara(eCcdid, eEXPOUSRE, 5000);
			g_Ins.SetCCDPara(eCcdid);// 设置临时曝光
			g_Ins.SetPara(eCcdid, eEXPOUSRE, nSave);// 还原曝光参数
		}
		str = "还原曝光";
	}
	else
	{
		g_Ins.SetCCDPara(eCCD_WH1);// 还原曝光
		g_Ins.SetCCDPara(eCCD_WF1);// 还原曝光
		g_Ins.SetCCDPara(eCCD_WH2);// 还原曝光
		g_Ins.SetCCDPara(eCCD_WF2);// 还原曝光
		str = "临时曝光";
	}
	m_bSetTmpExp = !m_bSetTmpExp;
	SetDlgItemText(IDC_BTN_TEST_EXP, str);
}
