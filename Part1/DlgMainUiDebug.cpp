// DlgMainUiDebug.cpp: 实现文件
//

#include "StdAfx.h"
#include "afxdialogex.h"
#include "DlgMainUiDebug.h"

IMPLEMENT_DYNAMIC(DlgMainUiDebug, CDialogBasEx)

DlgMainUiDebug::DlgMainUiDebug(CWnd* pParent /*=nullptr*/)
	: CDialogBasEx(IDD_MAIN_UI_DEBUG, pParent){}

DlgMainUiDebug::~DlgMainUiDebug()
{
	if (m_pAllBtn)
	{
		delete[] m_pAllBtn;
		m_pAllBtn = NULL;
	}
	if (m_pAllChkSns)
	{
		delete[] m_pAllChkSns;
		m_pAllChkSns = NULL;
	}
	if (m_pAllChk)
	{
		delete[] m_pAllChk;
		m_pAllChk = NULL;
	}
}

void DlgMainUiDebug::DoDataExchange(CDataExchange* pDX)
{
	CDialogBasEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(DlgMainUiDebug, CDialogBasEx)
    ON_WM_SIZE()
    ON_WM_SHOWWINDOW()
    ON_WM_TIMER()
	ON_BN_CLICKED(IDC_CHK_DN_PK_CLAW_READY, &DlgMainUiDebug::OnBnClickedChkDnPkClawReady)
	ON_BN_CLICKED(IDC_CHK_DN_SJ_OK, &DlgMainUiDebug::OnBnClickedChkDnSjOk)
	ON_BN_CLICKED(IDC_CHK_SJTAB_READY, &DlgMainUiDebug::OnBnClickedChkSjtabReady)
	ON_BN_CLICKED(IDC_CHK_DN_SJ_INS_OK, &DlgMainUiDebug::OnBnClickedChkDnSjInsOk)
	ON_BN_CLICKED(IDC_CHK_BDTAB_READY, &DlgMainUiDebug::OnBnClickedChkBdtabReady)
	ON_BN_CLICKED(IDC_CHK_BD_OK, &DlgMainUiDebug::OnBnClickedChkBdOk)
	ON_BN_CLICKED(IDC_CHK_BDTAB_READY_B, &DlgMainUiDebug::OnBnClickedChkBdtabReadyB)
	ON_BN_CLICKED(IDC_CHK_BD_OK_B, &DlgMainUiDebug::OnBnClickedChkBdOkB)
	ON_BN_CLICKED(IDC_CHK_SEND_CLAW_READY, &DlgMainUiDebug::OnBnClickedChkSendClawReady)
	ON_BN_CLICKED(IDC_CHK_WFTAB_READY_A, &DlgMainUiDebug::OnBnClickedChkWftabReadyA)
	ON_BN_CLICKED(IDC_CHK_SEND_CLAW2_READY, &DlgMainUiDebug::OnBnClickedChkSendClaw2Ready)
	ON_BN_CLICKED(IDC_CHK_WFTAB_READY_B, &DlgMainUiDebug::OnBnClickedChkWftabReadyB)
	ON_BN_CLICKED(IDC_CHK_DN_CUR_FOR_SJ, &DlgMainUiDebug::OnBnClickedChkDnCurForSj)
	ON_BN_CLICKED(IDC_CHK_PART2TAB_IN_POS, &DlgMainUiDebug::OnBnClickedChkPart2tabInPos)
	ON_BN_CLICKED(IDC_BTN_SINGLE_DN_PK, &DlgMainUiDebug::OnBnClickedBtnSingleDnPk)
	ON_BN_CLICKED(IDC_BTN_SGINLE_SJTAB_OUT, &DlgMainUiDebug::OnBnClickedBtnSginleSjtabOut)
	ON_BN_CLICKED(IDC_BTN_SINGLE_DN_SJ, &DlgMainUiDebug::OnBnClickedBtnSingleDnSj)
	ON_BN_CLICKED(IDC_BTN_SINGLE_DN_SJ_INSPECT, &DlgMainUiDebug::OnBnClickedBtnSingleDnSjInspect)
	ON_BN_CLICKED(IDC_BTN_SINGLE_BDTAB_INPUT, &DlgMainUiDebug::OnBnClickedBtnSingleBdtabInput)
	ON_BN_CLICKED(IDC_BTN_SINGLE_BDTAB_OUTPUT, &DlgMainUiDebug::OnBnClickedBtnSingleBdtabOutput)
	ON_BN_CLICKED(IDC_BTN_SINGLE_BDTAB2_INPUT, &DlgMainUiDebug::OnBnClickedBtnSingleBdtab2Input)
	ON_BN_CLICKED(IDC_BTN_SINGLE_BDTAB2_OUTPUT, &DlgMainUiDebug::OnBnClickedBtnSingleBdtab2Output)
	ON_BN_CLICKED(IDC_BTN_SINGLE_PART2_INPUT, &DlgMainUiDebug::OnBnClickedBtnSinglePart2Input)
	ON_BN_CLICKED(IDC_BTN_CHANGE_WB, &DlgMainUiDebug::OnBnClickedBtnChangeWb)
	ON_BN_CLICKED(IDC_BTN_WF_CHANGE_IN_A, &DlgMainUiDebug::OnBnClickedBtnWfChangeInA)
	ON_BN_CLICKED(IDC_BTN_WF_CHANGE_OUT_A, &DlgMainUiDebug::OnBnClickedBtnWfChangeOutA)
	ON_BN_CLICKED(IDC_BTN_WF_CHG, &DlgMainUiDebug::OnBnClickedBtnWfChg)
	ON_BN_CLICKED(IDC_BTN_WF_SRCH_START, &DlgMainUiDebug::OnBnClickedBtnWfSrchStart)
	ON_BN_CLICKED(IDC_BTN_WF_SRCH_TEST, &DlgMainUiDebug::OnBnClickedBtnWfSrchTest)
	ON_BN_CLICKED(IDC_BTN_NEXT_WF, &DlgMainUiDebug::OnBnClickedBtnNextWf)
	ON_BN_CLICKED(IDC_BTN_ANGLE_P, &DlgMainUiDebug::OnBnClickedBtnAngleP)
	ON_BN_CLICKED(IDC_BTN_ANGLE_N, &DlgMainUiDebug::OnBnClickedBtnAngleN)
	ON_BN_CLICKED(IDC_BTN_ANGLE_CAL, &DlgMainUiDebug::OnBnClickedBtnAngleCal)
	ON_BN_CLICKED(IDC_BTN_CLEAR_COLLET, &DlgMainUiDebug::OnBnClickedBtnClearCollet)
	ON_BN_CLICKED(IDC_BTN_DIE_BD_STEP, &DlgMainUiDebug::OnBnClickedBtnDieBdStep)
	ON_BN_CLICKED(IDC_BTN_DIE_BD_SIG, &DlgMainUiDebug::OnBnClickedBtnDieBdSig)
	ON_BN_CLICKED(IDC_BTN_DIE_BD_AUTO, &DlgMainUiDebug::OnBnClickedBtnDieBdAuto)
	ON_BN_CLICKED(IDC_BTN_WF_CHANGE_IN_B, &DlgMainUiDebug::OnBnClickedBtnWfChangeInB)
	ON_BN_CLICKED(IDC_BTN_WF_CHANGE_OUT_B, &DlgMainUiDebug::OnBnClickedBtnWfChangeOutB)
	ON_BN_CLICKED(IDC_BTN_WF_CHG_B, &DlgMainUiDebug::OnBnClickedBtnWfChgB)
	ON_BN_CLICKED(IDC_BTN_WF_SRCH_START_B, &DlgMainUiDebug::OnBnClickedBtnWfSrchStartB)
	ON_BN_CLICKED(IDC_BTN_WF_SRCH_TEST_B, &DlgMainUiDebug::OnBnClickedBtnWfSrchTestB)
	ON_BN_CLICKED(IDC_BTN_NEXT_WF_B, &DlgMainUiDebug::OnBnClickedBtnNextWfB)
	ON_BN_CLICKED(IDC_BTN_ANGLE_P_B, &DlgMainUiDebug::OnBnClickedBtnAnglePB)
	ON_BN_CLICKED(IDC_BTN_ANGLE_N_B, &DlgMainUiDebug::OnBnClickedBtnAngleNB)
	ON_BN_CLICKED(IDC_BTN_ANGLE_CAL_B, &DlgMainUiDebug::OnBnClickedBtnAngleCalB)
	ON_BN_CLICKED(IDC_BTN_CLEAR_COLLET_B, &DlgMainUiDebug::OnBnClickedBtnClearColletB)
	ON_BN_CLICKED(IDC_BTN_DIE_BD_STEP_B, &DlgMainUiDebug::OnBnClickedBtnDieBdStepB)
	ON_BN_CLICKED(IDC_BTN_DIE_BD_SIG_B, &DlgMainUiDebug::OnBnClickedBtnDieBdSigB)
	ON_BN_CLICKED(IDC_BTN_DIE_BD_AUTO_B, &DlgMainUiDebug::OnBnClickedBtnDieBdAutoB)
	ON_BN_CLICKED(IDC_BTN_EP_TAB_OUTPUT, &DlgMainUiDebug::OnBnClickedBtnEpTabOutput)
	ON_BN_CLICKED(IDC_BTN_SINGLE_DN_EP_INSPECT, &DlgMainUiDebug::OnBnClickedBtnSingleDnEpInspect)
	ON_BN_CLICKED(IDC_BTN_EP_TAB_INPUT, &DlgMainUiDebug::OnBnClickedBtnEpTabInput)
	ON_BN_CLICKED(IDC_CHK_REDAY_OUT, &DlgMainUiDebug::OnBnClickedChkRedayOut)
	ON_BN_CLICKED(IDC_CHK_PART3_EP, &DlgMainUiDebug::OnBnClickedChkPart3Ep)
	ON_BN_CLICKED(IDC_CHK_PART1_PUTOUT, &DlgMainUiDebug::OnBnClickedChkPart1Putout)
	ON_BN_CLICKED(IDC_BTN_BD_PRPE_GRP, &DlgMainUiDebug::OnBnClickedBtnBdPrpeGrp)
	ON_BN_CLICKED(IDC_BTN_BD_NEXT_GRP, &DlgMainUiDebug::OnBnClickedBtnBdNextGrp)
	ON_BN_CLICKED(IDC_BTN_BD_PREP_PT, &DlgMainUiDebug::OnBnClickedBtnBdPrepPt)
	ON_BN_CLICKED(IDC_BTN_BD_NEXT_PT, &DlgMainUiDebug::OnBnClickedBtnBdNextPt)
	ON_BN_CLICKED(IDC_BTN_BD_PREP_FD, &DlgMainUiDebug::OnBnClickedBtnBdPrepFd)
	ON_BN_CLICKED(IDC_BTN_BD_NEXT_FD, &DlgMainUiDebug::OnBnClickedBtnBdNextFd)
	ON_BN_CLICKED(IDC_BTN_BD_PRPE_GRP_B, &DlgMainUiDebug::OnBnClickedBtnBdPrpeGrp_B)
	ON_BN_CLICKED(IDC_BTN_BD_NEXT_GRP_B, &DlgMainUiDebug::OnBnClickedBtnBdNextGrp_B)
	ON_BN_CLICKED(IDC_BTN_BD_PREP_PT_B, &DlgMainUiDebug::OnBnClickedBtnBdPrepPt_B)
	ON_BN_CLICKED(IDC_BTN_BD_NEXT_PT_B, &DlgMainUiDebug::OnBnClickedBtnBdNextPt_B)
	ON_BN_CLICKED(IDC_BTN_BD_PREP_FD_B, &DlgMainUiDebug::OnBnClickedBtnBdPrepFd_B)
	ON_BN_CLICKED(IDC_BTN_BD_NEXT_FD_B, &DlgMainUiDebug::OnBnClickedBtnBdNextFd_B)
	ON_BN_CLICKED(IDC_BTN_EP_PRPE_GRP, &DlgMainUiDebug::OnBnClickedBtnEpPrpeGrp)
	ON_BN_CLICKED(IDC_BTN_EP_NEXT_GRP, &DlgMainUiDebug::OnBnClickedBtnEpNextGrp)
	ON_BN_CLICKED(IDC_BTN_EP_PREP_PT, &DlgMainUiDebug::OnBnClickedBtnEpPrepPt)
	ON_BN_CLICKED(IDC_BTN_EP_NEXT_PT, &DlgMainUiDebug::OnBnClickedBtnEpNextPt)
	ON_BN_CLICKED(IDC_BTN_EP_PREP_FD, &DlgMainUiDebug::OnBnClickedBtnEpPrepFd)
	ON_MESSAGE(WM_USER_END_EDIT, &DlgMainUiDebug::OnEndEdit)
	ON_BN_CLICKED(IDC_BTN_EP_NEXT_FD, &DlgMainUiDebug::OnBnClickedBtnEpNextFd)
	ON_BN_CLICKED(IDC_BTN_SINGLE_EP, &DlgMainUiDebug::OnBnClickedBtnSingleEp)
	ON_BN_CLICKED(IDC_CHK_EPTAB_READY, &DlgMainUiDebug::OnBnClickedChkEptabReady)
	ON_BN_CLICKED(IDC_CHK_EP_OK, &DlgMainUiDebug::OnBnClickedChkEpOk)
	ON_BN_CLICKED(IDC_CHK_EP_TRIG, &DlgMainUiDebug::OnBnClickedChkEpTrig)
	ON_BN_CLICKED(IDC_BTN_EP_AUTO, &DlgMainUiDebug::OnBnClickedBtnEpAuto)
	ON_BN_CLICKED(IDC_BTN_EPTAB_TRIGPOS, &DlgMainUiDebug::OnBnClickedBtnEptabTrigpos)
	ON_BN_CLICKED(IDC_BTN_EP_TEST, &DlgMainUiDebug::OnBnClickedBtnEpTest)
	ON_BN_CLICKED(IDC_BTN_WF_SRCH, &DlgMainUiDebug::OnBnClickedBtnWfSrch)
	ON_BN_CLICKED(IDC_BTN_WF_SRCH_B, &DlgMainUiDebug::OnBnClickedBtnWfSrchB)

END_MESSAGE_MAP()


BOOL DlgMainUiDebug::OnInitDialog()
{
	CDialogBasEx::OnInitDialog();
	m_VecBtnID.push_back(IDC_BTN_BD_PRPE_GRP); // 组群与点位
	m_VecBtnID.push_back(IDC_BTN_BD_NEXT_GRP);
	m_VecBtnID.push_back(IDC_BTN_BD_PREP_PT);
	m_VecBtnID.push_back(IDC_BTN_BD_NEXT_PT);
	m_VecBtnID.push_back(IDC_BTN_BD_PREP_FD);
	m_VecBtnID.push_back(IDC_BTN_BD_NEXT_FD);
	m_VecBtnID.push_back(IDC_BTN_BD_PRPE_GRP_B);
	m_VecBtnID.push_back(IDC_BTN_BD_NEXT_GRP_B);
	m_VecBtnID.push_back(IDC_BTN_BD_PREP_PT_B);
	m_VecBtnID.push_back(IDC_BTN_BD_NEXT_PT_B);
	m_VecBtnID.push_back(IDC_BTN_BD_PREP_FD_B);
	m_VecBtnID.push_back(IDC_BTN_BD_NEXT_FD_B);
	m_VecBtnID.push_back(IDC_BTN_EP_PRPE_GRP);
	m_VecBtnID.push_back(IDC_BTN_EP_NEXT_GRP);
	m_VecBtnID.push_back(IDC_BTN_EP_PREP_PT);
	m_VecBtnID.push_back(IDC_BTN_EP_NEXT_PT);
	m_VecBtnID.push_back(IDC_BTN_EP_PREP_FD);
	m_VecBtnID.push_back(IDC_BTN_EP_NEXT_FD);
	m_VecBtnID.push_back(IDC_BTN_WF_CHG); // A#固晶操作
	m_VecBtnID.push_back(IDC_BTN_NEXT_WF);
	m_VecBtnID.push_back(IDC_BTN_WF_CHANGE_IN_A);
	m_VecBtnID.push_back(IDC_BTN_WF_CHANGE_OUT_A);
	m_VecBtnID.push_back(IDC_BTN_WF_SRCH_START);
	m_VecBtnID.push_back(IDC_BTN_WF_SRCH_TEST);
	m_VecBtnID.push_back(IDC_BTN_ANGLE_CAL);
	m_VecBtnID.push_back(IDC_BTN_WF_SRCH);
	m_VecBtnID.push_back(IDC_BTN_CLEAR_COLLET);
	m_VecBtnID.push_back(IDC_BTN_DIE_BD_STEP);
	m_VecBtnID.push_back(IDC_BTN_DIE_BD_SIG);
	m_VecBtnID.push_back(IDC_BTN_DIE_BD_AUTO);
	m_VecBtnID.push_back(IDC_BTN_WF_CHANGE_OUT_B); // B#固晶操作
	m_VecBtnID.push_back(IDC_BTN_WF_CHANGE_IN_B);
	m_VecBtnID.push_back(IDC_BTN_WF_CHG_B);
	m_VecBtnID.push_back(IDC_BTN_WF_SRCH_START_B);
	m_VecBtnID.push_back(IDC_BTN_WF_SRCH_TEST_B);
	m_VecBtnID.push_back(IDC_BTN_NEXT_WF_B);
	m_VecBtnID.push_back(IDC_BTN_ANGLE_CAL_B);
	m_VecBtnID.push_back(IDC_BTN_WF_SRCH_B);
	m_VecBtnID.push_back(IDC_BTN_CLEAR_COLLET_B);
	m_VecBtnID.push_back(IDC_BTN_DIE_BD_STEP_B);
	m_VecBtnID.push_back(IDC_BTN_DIE_BD_SIG_B);
	m_VecBtnID.push_back(IDC_BTN_DIE_BD_AUTO_B);
	m_VecBtnID.push_back(IDC_BTN_SINGLE_DN_PK); // 工作台料爪操作
	m_VecBtnID.push_back(IDC_BTN_SINGLE_DN_SJ);
	m_VecBtnID.push_back(IDC_BTN_SINGLE_DN_SJ_INSPECT);
	m_VecBtnID.push_back(IDC_BTN_SGINLE_SJTAB_OUT);
	m_VecBtnID.push_back(IDC_BTN_SINGLE_BDTAB_INPUT);
	m_VecBtnID.push_back(IDC_BTN_SINGLE_BDTAB_OUTPUT);
	m_VecBtnID.push_back(IDC_BTN_SINGLE_BDTAB2_INPUT);
	m_VecBtnID.push_back(IDC_BTN_SINGLE_BDTAB2_OUTPUT);
	m_VecBtnID.push_back(IDC_BTN_SINGLE_PART2_INPUT);
	m_VecBtnID.push_back(IDC_BTN_CHANGE_WB);
    m_VecBtnID.push_back(IDC_BTN_SINGLE_EP);// 单次点胶
	m_VecBtnID.push_back(IDC_BTN_EP_AUTO);// 连续点胶
	m_VecBtnID.push_back(IDC_BTN_EPTAB_TRIGPOS); // 排胶胶
	m_VecBtnID.push_back(IDC_BTN_EP_TEST);// 点胶测试
	m_VecBtnID.push_back(IDC_BTN_EP_TAB_OUTPUT);// 点胶台出料
	m_VecBtnID.push_back(IDC_BTN_SINGLE_DN_EP_INSPECT);// 点胶检测
	m_VecBtnID.push_back(IDC_BTN_EP_TAB_INPUT);// 点胶台进料
	m_iMaxBtn = m_VecBtnID.size();
	m_pAllBtn = new CButtonEx[m_iMaxBtn];
	for (int i = 0; i < m_iMaxBtn; i++)
	{
		m_pAllBtn[i].SubclassDlgItem(m_VecBtnID[i], this);
	}
	// 角度计算部分
	pMtrContRotateP.SubclassDlgItem(IDC_BTN_ANGLE_P, this);
	pMtrContRotateN.SubclassDlgItem(IDC_BTN_ANGLE_N, this);
    pMtrContRotateP_B.SubclassDlgItem(IDC_BTN_ANGLE_P_B, this);
	pMtrContRotateN_B.SubclassDlgItem(IDC_BTN_ANGLE_N_B, this);
	pMtrContRotateP.Init(d_run.pMtrWFR);
	pMtrContRotateP.SetDir(1);
	pMtrContRotateN.Init(d_run.pMtrWFR);
	pMtrContRotateN.SetDir(-1);
	pMtrContRotateP_B.Init(d_run.pMtrWFR_B);
	pMtrContRotateP_B.SetDir(1);
	pMtrContRotateN_B.Init(d_run.pMtrWFR_B);
	pMtrContRotateN_B.SetDir(-1);

	// 感应信号 与 手动信号(标志)-------------------------------------------------------------
	m_VecChkSnsID.push_back(IDC_CHK_DN_PK_CLAW_READY);	// 取料爪有料感应
	m_VecChkSnsID.push_back(IDC_CHK_SEND_CLAW_READY);	// A#固晶出料爪
	m_VecChkSnsID.push_back(IDC_CHK_SEND_CLAW2_READY);	// B#固晶出料爪-送料2有料感应
	m_VecChkSnsID.push_back(IDC_CHK_REDAY_OUT);			// 点胶站到位
	m_VecChkSnsID.push_back(IDC_CHK_SJTAB_READY);		// 刷胶台有料感应
	m_VecChkSnsID.push_back(IDC_CHK_WFTAB_READY_A);		// A#晶圆台有料感应
	m_VecChkSnsID.push_back(IDC_CHK_BDTAB_READY);		// A#固晶台有料感应
	m_VecChkSnsID.push_back(IDC_CHK_WFTAB_READY_B);		// B#晶圆台有料感应
	m_VecChkSnsID.push_back(IDC_CHK_BDTAB_READY_B);		// B#固晶台有料感应
	m_VecChkSnsID.push_back(IDC_CHK_EPTAB_READY);		// 台胶台有料
	//m_VecChkSnsID.push_back(IDC_CHK_BDTAB2_IN_SAFE_POS);// 第二部分工作台在安全位置
	//m_VecChkSnsID.push_back(IDC_CHK_PART2TAB_IN_POS);// 第二部分工作台在进料位置
	//m_VecChkSnsID.push_back(IDC_CHK_BDTAB2_REDAY);// 第二部分工作台有料感应

	m_iMaxChkSns = m_VecChkSnsID.size();
	m_pAllChkSns = new CButton[m_iMaxChkSns];
	for (int i = 0; i < m_iMaxChkSns; i++) m_pAllChkSns[i].SubclassDlgItem(m_VecChkSnsID[i], this);
	

	m_VecChkID.push_back(IDC_CHK_DN_SJ_OK);		// 刷胶已完成
	m_VecChkID.push_back(IDC_CHK_DN_SJ_INS_OK); // 刷胶检测完成
	m_VecChkID.push_back(IDC_CHK_BD_OK);		// A#固晶已完成
	m_VecChkID.push_back(IDC_CHK_BD_OK_B);		// B#固晶已完成
	m_VecChkID.push_back(IDC_CHK_EP_TRIG);		// 排胶已完成
	m_VecChkID.push_back(IDC_CHK_EP_OK);		// 点胶已完成
	m_iMaxChk = m_VecChkID.size();
	m_pAllChk = new CButton[m_iMaxChk];
	for (int i = 0; i < m_iMaxChk; i++) m_pAllChk[i].SubclassDlgItem(m_VecChkID[i], this);

	m_EditCurBdGrp.SubclassDlgItem(IDC_EDIT_CUR_BD_GRP, this);
	m_EditCurBdPt.SubclassDlgItem(IDC_EDIT_CUR_BD_PT, this);
	m_EditCurBdFd.SubclassDlgItem(IDC_EDIT_CUR_BD_FD, this);
	m_EditCurBdGrp_B.SubclassDlgItem(IDC_EDIT_CUR_BD_GRP2, this);
	m_EditCurBdPt_B.SubclassDlgItem(IDC_EDIT_CUR_BD_PT2, this);
	m_EditCurBdFd_B.SubclassDlgItem(IDC_EDIT_CUR_BD_FD2, this);
	m_EditCurEpGrp.SubclassDlgItem(IDC_EDIT_CUR_EP_GRP, this);
	m_EditCurEpPt.SubclassDlgItem(IDC_EDIT_CUR_EP_PT, this);
	m_EditCurEpFd.SubclassDlgItem(IDC_EDIT_CUR_EP_FD, this);

	LoadCurPtPos(); // 加载组群、显示组群到EDIT
    SetTimer(1001, 100, 0);
    SetTimer(1007, 100, 0);

	return TRUE;
}

void DlgMainUiDebug::OnSize(UINT nType, int cx, int cy)
{
    CDialog::OnSize(nType, cx, cy);
}

void DlgMainUiDebug::OnShowWindow(BOOL bShow, UINT nStatus)
{
	CDialogBasEx::OnShowWindow(bShow, nStatus);
	if (bShow)
	{
		if (gDlgMainBondWnd) gDlgMainBondWnd->m_pImageView[eCCD_WH1].SetID(eCCD_WH1, ePR_PT);
		
		SetEditParams();
		ManualRefresh();
	}
	else SaveCurPtPos(); // 保存组群数据

	if (g_AllFlag.m_bDemoMode)
	{
		for (int i = 0; i < m_iMaxChkSns; i++)
		{
			m_pAllChkSns[i].EnableWindow(TRUE);
		}
	}
	else
	{
		for (int i = 0; i < m_iMaxChkSns; i++)
		{
			m_pAllChkSns[i].EnableWindow(FALSE);
		}
	}
}

void DlgMainUiDebug::OnTimer(UINT nIDEvent)
{
    if (1001 == nIDEvent) AutoRefresh();
    if (1007 == nIDEvent) ReadSns();

	CDialogBasEx::OnTimer(nIDEvent);
}

void DlgMainUiDebug::LoadCurPtPos()
{
	g_AutoDbDb_A.m_nCurGroupBonded = max(g_MachDat.GetPara(MACH_CUR_GROUP), 1);
	g_AutoDbDb_A.m_nCurDieBonded = max(g_MachDat.GetPara(MACH_CUR_PT), 1);
	g_AutoDbDb_A.m_nCurFdBonded = max(g_MachDat.GetPara(MACH_CUR_FD), 1);

	g_AutoDbDb_B.m_nCurGroupBonded = max(g_MachDat.GetPageXPara(MACH_CUR_GROUP, 1), 1);
	g_AutoDbDb_B.m_nCurDieBonded = max(g_MachDat.GetPageXPara(MACH_CUR_PT, 1), 1);
	g_AutoDbDb_B.m_nCurFdBonded = max(g_MachDat.GetPageXPara(MACH_CUR_FD, 1), 1);
}

void DlgMainUiDebug::SetEditParams()
{
	m_EditCurBdGrp.SetParams(g_ProgDataBd.GetGroupTotal(), 1);
	m_EditCurBdPt.SetParams(g_ProgDataBd.GetPosTotal(), 1);
	m_EditCurBdFd.SetParams(g_ProgDataBd.m_iTTFd, 1);
	m_EditCurBdGrp_B.SetParams(g_ProgDataBd_B.GetGroupTotal(), 1);
	m_EditCurBdPt_B.SetParams(g_ProgDataBd_B.GetPosTotal(), 1);
	m_EditCurBdFd_B.SetParams(g_ProgDataBd_B.m_iTTFd, 1);
	m_EditCurEpGrp.SetParams(g_ProgDataEp.GetGroupTotal(), 1);
	m_EditCurEpPt.SetParams(g_ProgDataEp.GetPosTotal(), 1);
	m_EditCurEpFd.SetParams(g_ProgDataEp.m_iTTFd, 0);

	m_EditCurBdGrp.InitVal(g_AutoDbDb_A.m_nCurGroupBonded);
	m_EditCurBdPt.InitVal(g_AutoDbDb_A.m_nCurDieBonded);
	m_EditCurBdFd.InitVal(g_AutoDbDb_A.m_nCurFdBonded);
	m_EditCurBdGrp_B.InitVal(g_AutoDbDb_B.m_nCurGroupBonded);
	m_EditCurBdPt_B.InitVal(g_AutoDbDb_B.m_nCurDieBonded);
	m_EditCurBdFd_B.InitVal(g_AutoDbDb_B.m_nCurFdBonded);
	m_EditCurEpGrp.InitVal(g_AllFlag.m_iEpCurGrp);
	m_EditCurEpPt.InitVal(g_AllFlag.m_iEpCurPt);
	m_EditCurEpFd.InitVal(g_AllFlag.m_iEpCurFd);
}

void DlgMainUiDebug::SaveCurPtPos()
{
	g_MachDat.SetPara(MACH_CUR_GROUP, g_AutoDbDb_A.m_nCurGroupBonded);
	g_MachDat.SetPara(MACH_CUR_PT, g_AutoDbDb_A.m_nCurDieBonded);
	g_MachDat.SetPara(MACH_CUR_FD, g_AutoDbDb_A.m_nCurFdBonded);

	g_MachDat.SetPageXPara(MACH_CUR_GROUP, g_AutoDbDb_B.m_nCurGroupBonded, 1);
	g_MachDat.SetPageXPara(MACH_CUR_PT, g_AutoDbDb_B.m_nCurDieBonded, 1);
	g_MachDat.SetPageXPara(MACH_CUR_FD, g_AutoDbDb_B.m_nCurFdBonded, 1);
}

void DlgMainUiDebug::OnBnClickedChkDnPkClawReady()
{
	if (!g_AllFlag.m_bDemoMode) return;
	d_run.m_pClawList[0]->bClawReady = IsDlgButtonChecked(IDC_CHK_DN_PK_CLAW_READY);
}

void DlgMainUiDebug::OnBnClickedChkDnSjOk()
{
	g_AllFlag.m_bDnSjOk = IsDlgButtonChecked(IDC_CHK_DN_SJ_OK);
}


void DlgMainUiDebug::OnBnClickedChkSjtabReady()
{
	//if (!g_AllFlag.m_bDemoMode) return;
	g_AllFlag.m_bDnSjTabReady = IsDlgButtonChecked(IDC_CHK_SJTAB_READY);

	if (g_AllFlag.m_bDnSjTabReady) d_run.pOutBit[OUT_SJ_TAB_VAC]->On(); 
	else d_run.pOutBit[OUT_SJ_TAB_VAC]->Off();
}


void DlgMainUiDebug::OnBnClickedChkDnSjInsOk()
{
	g_InsData1.m_bInspectOk = IsDlgButtonChecked(IDC_CHK_DN_SJ_INS_OK);
}


void DlgMainUiDebug::OnBnClickedChkBdtabReady()
{
	//	if (!g_AllFlag.m_bDemoMode) return;
	g_AutoDbDb_A.m_bBdStripReady = IsDlgButtonChecked(IDC_CHK_BDTAB_READY);

	if (g_AutoDbDb_A.m_bBdStripReady) d_run.pOutBit[OUT_BD_TAB_VAC]->On();
	else d_run.pOutBit[OUT_BD_TAB_VAC]->Off(); 
}


void DlgMainUiDebug::OnBnClickedChkBdOk()
{
	g_AutoDbDb_A.m_bBdOk = IsDlgButtonChecked(IDC_CHK_BD_OK);
}


void DlgMainUiDebug::OnBnClickedChkBdtabReadyB()
{
	g_AutoDbDb_B.m_bBdStripReady = IsDlgButtonChecked(IDC_CHK_BDTAB_READY_B);
	if (g_AutoDbDb_B.m_bBdStripReady)
	{
		d_run.pOutBit[OUT_BDTAB_B_VAC]->On();
	}
	else
	{
		d_run.pOutBit[OUT_BDTAB_B_VAC]->Off();
	}
}


void DlgMainUiDebug::OnBnClickedChkBdOkB()
{
	g_AutoDbDb_B.m_bBdOk = IsDlgButtonChecked(IDC_CHK_BD_OK_B);
}


void DlgMainUiDebug::OnBnClickedChkSendClawReady()
{
	if (!g_AllFlag.m_bDemoMode) return;

	d_run.m_pClawList[1]->bClawReady = IsDlgButtonChecked(IDC_CHK_SEND_CLAW_READY);
	//DataSwapSys(1, SWAPdATA_BDTAB1_OUT_CLAW_READY, g_AllFlag.m_bSendClawReady);
}


void DlgMainUiDebug::OnBnClickedChkWftabReadyA()
{
	g_AutoDbWf_A.m_bWfTabReady = IsDlgButtonChecked(IDC_CHK_WFTAB_READY_A);
	g_AutoDbWf_A.m_bWfTabOver = FALSE;
}

// 固晶B出料爪有料
void DlgMainUiDebug::OnBnClickedChkSendClaw2Ready()
{
	if (!g_AllFlag.m_bDemoMode) return;
	d_run.m_pClawList[2]->bClawReady = IsDlgButtonChecked(IDC_CHK_SEND_CLAW2_READY);
	g_MySocket.DoSendMsg(SOCKET_DB2_OUT_CLAW, d_run.m_pClawList[2]->bClawReady);
}


void DlgMainUiDebug::OnBnClickedChkWftabReadyB()
{
	g_AutoDbWf_B.m_bWfTabReady = IsDlgButtonChecked(IDC_CHK_WFTAB_READY_B);
	g_AutoDbWf_B.m_bWfTabOver = FALSE;
}


void DlgMainUiDebug::OnBnClickedChkDnCurForSj()
{
	g_AllFlag.m_bDnCurForSj = IsDlgButtonChecked(IDC_CHK_DN_CUR_FOR_SJ);
}



// 出料爪有料 socket
void DlgMainUiDebug::OnBnClickedChkPart2tabInPos()
{
	if (!g_AllFlag.m_bDemoMode) return;
	g_AllFlag.m_bPart1InOutPos = IsDlgButtonChecked(IDC_CHK_PART2TAB_IN_POS);

	g_MySocket.DoSendMsg(SOCKET_DB2_OUT_CLAW, g_AllFlag.m_bPart1InOutPos);
}


enum eDebugStartThrID
{
	BtnStartThrID,
	BtnSingleDnPk_THRID,
	BtnSingleDnSj_THRID,
	BtnSginleSjtabOut_THRID,
	BtnSingleBdtabInput_THRID,
	BtnSingleBdtabOutput_THRID,
	BtnSingleBdtab2Input_THRID,
	BtnSingleDnSjInspect_THRID, // 固晶进料
	BtnWfSrch_THRID_A,// A#查找晶片
	BtnWfSrch_THRID_B,// B#查找晶片
	BtnWfSrchStart_THRID_A,// A#查找起点
	BtnWfSrchStart_THRID_B,// B#查找起点
	BtnNextWf_THRID_A,// A#下一晶片
	BtnNextWf_THRID_B,// B#下一晶片
	BtnWfSrchTest_THRID_A,// A#晶片测试
	BtnWfSrchTest_THRID_B,// B#晶片测试
	BtnDieBdStep_THRID_A,// A#单步固晶
	BtnDieBdStep_THRID_B,// B#单步固晶
	BTN_DBSig_THRID_A,// A#单一固晶
	BTN_DBSig_THRID_B,// B#单一固晶
	BtnDieBdAuto_THRID_A,// A#连续固晶
	BtnDieBdAuto_THRID_B,// B#连续固晶
	BtnEpTabInput_THRID,
	BtnEpTabOutput_THRID,
	BtnSingleEp_THRID,
	BtnEpAuto_THRID,
	BtnSingleDnEpInspect_THRID,
	BtnSinglePart2Input_THRID,
	BtnWfAutoIn_THRID_A,// A#晶圆自动上料
	BtnWfAutoOut_THRID_A,// A#晶圆自动下料
	BtnWfAutoIn_THRID_B,// B#晶圆自动上料
	BtnWfAutoOut_THRID_B,// B#晶圆自动下料

	BtnEndThrID
};

UINT DebugThreadStartSingle(LPVOID para)
{
	DlgMainUiDebug *pDlgMainUiDebug = (DlgMainUiDebug*)para;
	if (pDlgMainUiDebug != NULL)
	{
		switch (pDlgMainUiDebug->m_iSingleDebug)
		{
		case BtnWfAutoIn_THRID_A:// A#晶圆自动上料
			pDlgMainUiDebug->WfChangeIn(eDbPageA);
			break;
		case BtnWfAutoOut_THRID_A:// A#晶圆自动下料
			pDlgMainUiDebug->WfChangeOut(eDbPageA);
			break;
		case BtnWfAutoIn_THRID_B:// B#晶圆自动上料
			pDlgMainUiDebug->WfChangeIn(eDbPageB);
			break;
		case BtnWfAutoOut_THRID_B:// B#晶圆自动下料
			pDlgMainUiDebug->WfChangeOut(eDbPageB);
			break;
		case BtnSinglePart2Input_THRID:
			pDlgMainUiDebug->BtnSinglePart2Input();
			break;
		case BtnSingleDnEpInspect_THRID:
			pDlgMainUiDebug->BtnSingleDnEpInspect();
			break;
		case BtnEpAuto_THRID:
			pDlgMainUiDebug->BtnEpAuto();
			break;
		case BtnSingleEp_THRID:
			pDlgMainUiDebug->BtnSingleEp();
			break;
		case BtnEpTabOutput_THRID:
			pDlgMainUiDebug->BtnEpTabOutput();
			break;
		case BtnEpTabInput_THRID:
			pDlgMainUiDebug->BtnEpTabInput();
			break;
		case BtnDieBdAuto_THRID_A:// A#连续固晶
			pDlgMainUiDebug->BtnDieBdAuto();
			break;
		case BtnDieBdAuto_THRID_B:// B#连续固晶
			pDlgMainUiDebug->BtnDieBdAuto_B();
			break;
		case BtnDieBdStep_THRID_A:// A#单步固晶
			pDlgMainUiDebug->BtnDieBdStep();
			break;
		case BtnDieBdStep_THRID_B:// B#单步固晶
			pDlgMainUiDebug->BtnDieBdStep_B();
			break;
		case BtnWfSrchTest_THRID_A:// A#晶片测试
			pDlgMainUiDebug->BtnWfSrchTest(eDbPageA);
			break;
		case BtnWfSrchTest_THRID_B:// B#晶片测试
			pDlgMainUiDebug->BtnWfSrchTest(eDbPageB);
			break;
		case BtnNextWf_THRID_A:// A#下一晶片
			pDlgMainUiDebug->BtnNextWf(eDbPageA);
			break;
		case BtnNextWf_THRID_B:// B#下一晶片
			pDlgMainUiDebug->BtnNextWf(eDbPageB);
			break;
		case BTN_DBSig_THRID_A:// A#单个固晶
			pDlgMainUiDebug->DieBdSig(eDbPageA);
			break;
		case BTN_DBSig_THRID_B:// B#单个固晶
			pDlgMainUiDebug->DieBdSig(eDbPageB);
			break;
		case BtnSingleDnPk_THRID: // 刷胶台上料
			pDlgMainUiDebug->BtnSingleDnPk();
			break;
		case BtnSingleDnSj_THRID:
			pDlgMainUiDebug->BtnSingleDnSj();
			break;
		case BtnSginleSjtabOut_THRID:
			pDlgMainUiDebug->BtnSginleSjtabOut();
			break;
		case BtnSingleBdtabInput_THRID:
			pDlgMainUiDebug->BtnSingleBdtabInput();
			break;
		case BtnSingleBdtabOutput_THRID: // A#出料
			pDlgMainUiDebug->BtnSingleBdtabOutput();
			break;
		case BtnSingleBdtab2Input_THRID:
			pDlgMainUiDebug->BtnSingleBdtab2Input();
			break;
		case BtnSingleDnSjInspect_THRID: // 固晶进料
			pDlgMainUiDebug->BtnSingleDnSjInspect();
			break;
		case BtnWfSrch_THRID_A:// A#查找晶片
			pDlgMainUiDebug->BtnWfSrch(eDbPageA);
			break;
		case BtnWfSrch_THRID_B:// B#查找晶片
			pDlgMainUiDebug->BtnWfSrch(eDbPageB);
			break;
		case BtnWfSrchStart_THRID_A:// A#查找起点
			pDlgMainUiDebug->BtnWfSrchStart(eDbPageA);
			break;
		case BtnWfSrchStart_THRID_B:// B#查找起点
			pDlgMainUiDebug->BtnWfSrchStart(eDbPageB);
			break;
		default:
			break;
		}
	}
	return 0;
}

void DlgMainUiDebug::OnBnClickedBtnSingleDnPk()
{
	if (!d_run.Get_AllReadOk())	return;

	if (g_AllFlag.m_bDnSjTabReady)
	{
		g_UserMsgBox.ShowUserMsgBox("下片刷胶台有料", OK_YEW);
		return;
	}

	m_iSingleDebug = BtnSingleDnPk_THRID;
	AfxBeginThread(DebugThreadStartSingle, this);
}


void DlgMainUiDebug::OnBnClickedBtnSginleSjtabOut()
{
	if (!d_run.Get_AllReadOk())	return;
	if (!g_AllFlag.m_bDnSjTabReady)
	{
		g_UserMsgBox.ShowUserMsgBox("下片刷胶台没有料", OK_YEW);
		return;
	}
	if (g_AutoPkDn.m_pClaw->bClawReady)
	{
		g_UserMsgBox.ShowUserMsgBox("下片取料爪有料", OK_YEW);
		return;
	}
	if (!g_AllFlag.m_bDnSjOk)
	{
		g_UserMsgBox.ShowUserMsgBox("下片刷胶未完成", OK_YEW);
		return;
	}

	m_iSingleDebug = BtnSginleSjtabOut_THRID;
	AfxBeginThread(DebugThreadStartSingle, this);
}


void DlgMainUiDebug::OnBnClickedBtnSingleDnSj()
{
	if (!d_run.Get_AllReadOk())	return;
	if (!g_AllFlag.m_bDnSjTabReady)
	{
		g_UserMsgBox.ShowUserMsgBox("下片刷胶台没有料", OK_YEW);
		return;
	}
	if (g_AllFlag.m_bDnSjOk)
	{
		g_UserMsgBox.ShowUserMsgBox("下片刷胶已完成", OK_YEW);
		return;
	}

	m_iSingleDebug = BtnSingleDnSj_THRID;
	AfxBeginThread(DebugThreadStartSingle, this);
}


void DlgMainUiDebug::OnBnClickedBtnSingleDnSjInspect()
{
	if (!d_run.Get_AllReadOk())	return;

	if (!g_AllFlag.m_bDnSjTabReady)
	{
		g_UserMsgBox.ShowUserMsgBox("下片刷胶台没料！", OK_YEW);
		return;
	}
	if (!g_AllFlag.m_bDnSjOk)
	{
		g_UserMsgBox.ShowUserMsgBox("下片刷胶未完成！", OK_YEW);
		return;
	}
	if (!g_MachDat.GetPara(MACH_ENABLE_INSPECT))
	{
		g_UserMsgBox.ShowUserMsgBox("刷胶检测未开启！", OK_YEW);
		return;
	}

	m_iSingleDebug = BtnSingleDnSjInspect_THRID;
	AfxBeginThread(DebugThreadStartSingle, this);
}


void DlgMainUiDebug::OnBnClickedBtnSingleBdtabInput()
{

	if (!d_run.Get_AllReadOk())	return;
	if (g_AutoDbDb_A.m_bBdStripReady)
	{
		g_UserMsgBox.ShowUserMsgBox(" 固晶台有料！", OK_YEW);
		return;
	}

	if (!g_AllFlag.m_bDnSjOk)
	{
		g_UserMsgBox.ShowUserMsgBox("下片刷胶未完成", OK_YEW);
		return;
	}

	if (!g_AutoPkDn.m_pClaw->bClawReady)
	{
		g_UserMsgBox.ShowUserMsgBox("下片取料爪没料", OK_YEW);
		return;
	}

	m_iSingleDebug = BtnSingleBdtabInput_THRID;
	AfxBeginThread(DebugThreadStartSingle, this);
}


void DlgMainUiDebug::OnBnClickedBtnSingleBdtabOutput()
{
	if (!d_run.Get_AllReadOk())	return;

	if (!g_AutoDbDb_A.m_bBdStripReady)
	{
		g_UserMsgBox.ShowUserMsgBox("A#固晶台没有料", OK_YEW);
		return;
	}

	if (g_AutoBdTab1Out.m_pClaw->bClawReady)
	{
		g_UserMsgBox.ShowUserMsgBox("A#固晶送料爪有料", OK_YEW);
		return;
	}

	if (!g_AutoDbDb_A.m_bBdOk)
	{
		g_UserMsgBox.ShowUserMsgBox("A#固晶未完成", OK_YEW);
		return;
	}

	// A#固晶出料不安全，把B固晶台移动到预进料位置
	if (!d_run.BdTabOutIsSafe())
	{
		g_AutoBdTab2Out.SendClawUpDown(FALSE);
		d_run.pMtrWHX_B->MoveAbs(g_MachDat.GetPageXPara(MACH_BDTAB_PREP_INPUT_X, 1), g_MachDat.GetPageXPara(MACH_BDTAB_INOUT_X_VEL, 1));
		d_run.pMtrWHY_B->MoveAbs(g_MachDat.GetPageXPara(MACH_BDTAB_PREP_INPUT_Y, 1), g_MachDat.GetPageXPara(MACH_BDTAB_INOUT_Y_VEL, 1));
		d_run.pMtrWHX_B->WaitStop();
		d_run.pMtrWHY_B->WaitStop();
	}

	m_iSingleDebug = BtnSingleBdtabOutput_THRID;
	AfxBeginThread(DebugThreadStartSingle, this);
}


void DlgMainUiDebug::OnBnClickedBtnSingleBdtab2Input()
{
	if (!d_run.Get_AllReadOk())	return;

	if (g_AutoDbDb_B.m_bBdStripReady)
	{
		g_UserMsgBox.ShowUserMsgBox("固晶台2有料", OK_YEW);
		return;
	}

	if (!g_AutoBdTab1Out.m_pClaw->bClawReady)
	{
		g_UserMsgBox.ShowUserMsgBox("1送料爪没料", OK_YEW);
		return;
	}

	// B固晶进料料是否安全，不安全则把A固晶台移动到安全位置 [2022-9-28 Pizhufan]
	if (!g_AutoBdTab2.BdTabInIsSafe())
	{
		g_AutoBdTab1Out.SendClawUpDown(FALSE);
		d_run.pMtrWHX->MoveAbs(g_MachDat.GetPara(MACH_BDTAB_PREP_OUTPUT_X));
		d_run.pMtrWHY->MoveAbs(g_MachDat.GetPara(MACH_BDTAB_PREP_OUTPUT_X));

		d_run.pMtrWHX->WaitStop();
		d_run.pMtrWHY->WaitStop();
	}

	g_AutoBdTab2Out.SendClawUpDown(FALSE);
	d_run.pMtrWHX_B->MoveAbs(g_MachDat.GetPageXPara(MACH_BDTAB_INPUT_X, 1), g_MachDat.GetPageXPara(MACH_BDTAB_INOUT_X_VEL, 1));
	d_run.pMtrWHY_B->MoveAbs(g_MachDat.GetPageXPara(MACH_BDTAB_INPUT_Y, 1), g_MachDat.GetPageXPara(MACH_BDTAB_INOUT_Y_VEL, 1));
	d_run.pMtrWHX_B->WaitStop();
	d_run.pMtrWHY_B->WaitStop();
	g_AutoDbDb_B.m_eBdTabPos = eInPos;


	EnableAllBtn(FALSE);

	m_iSingleDebug = BtnSingleBdtab2Input_THRID;
	AfxBeginThread(DebugThreadStartSingle, this);
}


void DlgMainUiDebug::OnBnClickedBtnSingleBdtab2Output()
{

	if (!d_run.Get_AllReadOk())	return;

	if (!g_AutoDbDb_B.m_bBdStripReady)
	{
		g_UserMsgBox.ShowUserMsgBox("B#固晶台没有料！", OK_YEW);
		return;
	}

	if (g_AutoBdTab2Out.m_pClaw->bClawReady)
	{
		g_UserMsgBox.ShowUserMsgBox("B#固晶送料爪有料！", OK_YEW);
		return;
	}

	if (!g_AutoDbDb_B.m_bBdOk)
	{
		g_UserMsgBox.ShowUserMsgBox("B#固晶未完成！", OK_YEW);
		return;
	}

	/*m_iSingleDebug = BtnSingleBdtabOutput_THRID;
	AfxBeginThread(DebugThreadStartSingle, this);*/

	g_AutoDbDb_B.m_bSingleBdTabOut = TRUE;
	g_AllFlag.m_bRunFlag = TRUE;
	g_AllFlag.m_bAbort = FALSE;
	g_AllFlag.m_bStop = FALSE;
	EnableAllBtn(FALSE);

	AfxBeginThread(ThreadAutoBdTab2Out, NULL);
	AfxBeginThread(ThreadAutoBdTab2, NULL);

	Sleep(100);


	int rt = 1;
	while (rt)
	{
		rt = 0;
		rt += g_AllFlag.m_bBdTabOutIsRuning_B;
		rt += g_AllFlag.m_bBdTabIsRunning_B;
		Sleep(100);
		DoEvent();
	}
	EnableAllBtn(TRUE);

	g_AllFlag.m_bRunFlag = FALSE;
	g_AutoDbDb_B.m_bSingleBdTabOut = FALSE;
}


void DlgMainUiDebug::OnBnClickedBtnSinglePart2Input()
{
	if (!d_run.Get_AllReadOk())	return;

	if (!d_run.pInBit[IN_PART3_READY]->Get()/*g_AllFlag.m_bPart2TabInPosReady*/)
	{
		g_UserMsgBox.ShowUserMsgBox("点胶台未准备好！", OK_YEW);
		return;
	}

	if (!g_AutoBdTab2Out.m_pClaw->bClawReady)
	{
		g_UserMsgBox.ShowUserMsgBox("B#固晶送料爪没有料！", OK_YEW);
		return;
	}

	//if (g_AllFlag.m_bPart2TabReady)
	//{
	//	g_UserMsgBox.ShowUserMsgBox("点胶台有料", OK_YEW);
	//	return;
	//}

	m_iSingleDebug = BtnSinglePart2Input_THRID;
	AfxBeginThread(DebugThreadStartSingle, this);
}


void DlgMainUiDebug::OnBnClickedBtnChangeWb()
{
	d_run.pOutBit[OUT_SJ_SYN1]->Off();
	d_run.pOutBit[OUT_SJ_SYN2]->Off();
}


void DlgMainUiDebug::OnBnClickedBtnWfChangeInA()
{
	if (!d_run.Get_AllReadOk()) return;

	if (!g_MachDat.GetPara(MACH_ENABLE_AUTO_WF_INOUT))
	{
		g_UserMsgBox.ShowUserMsgBox("未开启晶圆自动上下料功能", OK_RED);
		return;
	}

	d_run.pOutBit[OUT_EJP_SYN]->On(); // 升起取晶#A顶针, 如果没有蓝模就放下去
	Sleep(500);
	d_run.WfTabIsReady(0);
	if (g_AutoDbWf_A.m_bWfTabReady)
	{
		g_UserMsgBox.ShowUserMsgBox("A#晶圆台有料", OK_RED);
		return;
	}
	d_run.pOutBit[OUT_EJP_B_SYN]->Off();
	m_iSingleDebug = BtnWfAutoIn_THRID_A;
	AfxBeginThread(DebugThreadStartSingle, this);
}


void DlgMainUiDebug::OnBnClickedBtnWfChangeOutA()
{
	if (!d_run.Get_AllReadOk()) return;

	if (!g_MachDat.GetPara(MACH_ENABLE_AUTO_WF_INOUT))
	{
		g_UserMsgBox.ShowUserMsgBox("未开启晶圆自动上下料功能", OK_RED);
		return;
	}

	if (!g_AutoDbWf_A.m_bWfTabReady)
	{
		g_UserMsgBox.ShowUserMsgBox("A#晶圆台没料", OK_RED);
		return;
	}

	m_iSingleDebug = BtnWfAutoOut_THRID_A;
	AfxBeginThread(DebugThreadStartSingle, this);
}


void DlgMainUiDebug::OnBnClickedBtnWfChg()
{
	if (!d_run.Get_AllReadOk()) return;

	d_run.pMtrEjpZ->MoveAbs(0);
	d_run.pMtrBdZ->MoveAbs(0);
	d_run.pMtrBdZ->WaitStop();
	d_run.pMtrEjpZ->WaitStop();

	if (!d_run.MtrGoHome(d_run.pMtrWFR))
	{
		g_UserMsgBox.ShowUserMsgBox("A晶圆台R轴归位失败", OK_RED);
		return;
	}

	d_run.pMtrWFX->MoveAbs(g_MachDat.GetPara(MACH_WF_CHANGE_X2));
	d_run.pMtrWFY->MoveAbs(g_MachDat.GetPara(MACH_WF_CHANGE_Y2));
	d_run.pMtrWFX->WaitStop();
	d_run.pMtrWFY->WaitStop();

	d_run.pMtrWFR->MoveAbs(g_MachDat.GetPara(MACH_WF_JL_R_POS));
	d_run.pMtrWFR->WaitStop();

	d_run.pOutBit[OUT_WFTAB_A_LOCK_SYN]->On();
	Sleep(g_MachDat.GetPara(MACH_WF_KJ_SYN_DELAY));

	g_UserMsgBox.ShowUserMsgBox("请更换A晶圆盘", OK_YEW);
	g_AutoDbWf_A.m_bWfTabOver = FALSE;
	g_AutoDbWf_A.m_iWfInsTimes = 1;
	g_AutoDbWf_A.Reset();

	d_run.pOutBit[OUT_WFTAB_A_LOCK_SYN]->Off();
	Sleep(g_MachDat.GetPara(MACH_WF_KJ_SYN_DELAY));
}


void DlgMainUiDebug::OnBnClickedBtnWfSrchStart()
{
	if (!d_run.Get_AllReadOk()) return;

	if (g_MachDat.GetPara(MACH_WF_SRH_MODE) == 0)
	{
		g_UserMsgBox.ShowUserMsgBox("A#开启了晶圆不识别模式！", OK_YEW);
		return;
	}
	m_iSingleDebug = BtnWfSrchStart_THRID_A;
	AfxBeginThread(DebugThreadStartSingle, this);
}


void DlgMainUiDebug::OnBnClickedBtnWfSrchTest()
{
	if (!d_run.Get_AllReadOk()) return;

	if (g_MachDat.GetPara(MACH_WF_SRH_MODE) == 0)
	{
		g_UserMsgBox.ShowUserMsgBox("开启了晶圆不识别模式！", OK_YEW);
		return;
	}

	m_iSingleDebug = BtnWfSrchTest_THRID_A;
	AfxBeginThread(DebugThreadStartSingle, this);
}


void DlgMainUiDebug::OnBnClickedBtnNextWf()
{
	if (!d_run.Get_AllReadOk()) return;

	if (g_MachDat.GetPara(MACH_WF_SRH_MODE) == 0)
	{
		g_UserMsgBox.ShowUserMsgBox("A#开启了晶圆不识别模式！", OK_YEW);
		return;
	}

	m_iSingleDebug = BtnNextWf_THRID_A;
	AfxBeginThread(DebugThreadStartSingle, this);
}

// A#角度+
void DlgMainUiDebug::OnBnClickedBtnAngleP(){}

// A#角度-
void DlgMainUiDebug::OnBnClickedBtnAngleN(){}


void DlgMainUiDebug::OnBnClickedBtnAngleCal()
{
	if (!d_run.Get_AllReadOk())	return;

	AngleCal(eDbPageA);

	OnBnClickedBtnWfSrch();
}


void DlgMainUiDebug::OnBnClickedBtnClearCollet()
{
	if (!d_run.Get_AllReadOk()) return;

	d_run.pMtrBdZ->ConstMove(0, 5);
	d_run.pMtrBdZ->WaitStop();

	d_run.pMtrBdR->ConstMove(g_MachDat.GetPara(MACH_BA_CLEAR_POS), 5);
	while (d_run.pMtrBdR->IsMoving());
	Sleep(100);
	//g_AllFlag.SetBAPickFlag(FALSE);
	g_AutoDbDb_A.m_bBdClawPkReady = FALSE;
	g_AutoDbDb_A.Out_ColletBlow_On(TRUE);
	Sleep(100);
	g_AutoDbDb_A.Out_ColletBlow_On(FALSE);
	Sleep(100);
	g_AutoDbDb_A.Out_ColletBlow_On(TRUE);
	Sleep(100);
	g_AutoDbDb_A.Out_ColletBlow_On(FALSE);
	Sleep(100);
	g_AutoDbDb_A.Out_ColletBlow_On(TRUE);

	int rtn = g_UserMsgBox.ShowUserMsgBox("A#吸嘴吹气中......!", OK_YEW);
	g_AutoDbDb_A.Out_ColletBlow_On(FALSE);
}


void DlgMainUiDebug::OnBnClickedBtnDieBdStep()
{
	if (!d_run.Get_AllReadOk()) return;

	d_run.pMtrBLueTapePkR->MoveAbs(g_MachDat.GetPara(MACH_WF_CHANGE_R_READY_POS));
	d_run.pMtrBLueTapePkR->WaitStop();

	if (g_ProgDataBd.GetPosTotal() == 0)
	{
		g_UserMsgBox.ShowUserMsgBox("A#固晶没有编程！", OK_YEW);
		return;
	}
	if (!g_AutoDbDb_A.m_bBdStripReady)
	{
		g_UserMsgBox.ShowUserMsgBox("A#固晶没有料片！", OK_YEW);
		return;
	}
	if (g_AutoDbDb_A.m_bBdOk)
	{
		g_UserMsgBox.ShowUserMsgBox(" A#固晶已完成！");
		return;
	}

	if (!g_AutoDbWf_A.m_bWfTabReady)
	{
		g_UserMsgBox.ShowUserMsgBox(" A#晶圆台没料！");
		return;
	}

	m_iSingleDebug = BtnDieBdStep_THRID_A;
	AfxBeginThread(DebugThreadStartSingle, this);
}


void DlgMainUiDebug::OnBnClickedBtnDieBdSig()
{
	if (!d_run.Get_AllReadOk()) return;

	if (g_ProgDataBd.GetPosTotal() == 0)
	{
		g_UserMsgBox.ShowUserMsgBox("A#固晶没有编程！", OK_YEW);
		return;
	}
	if (!g_AutoDbDb_A.m_bBdStripReady)
	{
		g_UserMsgBox.ShowUserMsgBox("A#固晶没有料片！", OK_YEW);
		return;
	}
	if (g_AutoDbDb_A.m_bBdOk)
	{
		g_UserMsgBox.ShowUserMsgBox(" A#固晶已完成！");
		return;
	}
	if (!g_AutoDbWf_A.m_bWfTabReady)
	{
		g_UserMsgBox.ShowUserMsgBox(" A#晶圆台没料！");
		return;
	}

	d_run.pMtrBLueTapePkR->MoveAbs(g_MachDat.GetPara(MACH_WF_CHANGE_R_READY_POS));
	d_run.pMtrBLueTapePkR->WaitStop();

	m_iSingleDebug = BTN_DBSig_THRID_A;
	AfxBeginThread(DebugThreadStartSingle, this);
	return;
}


void DlgMainUiDebug::OnBnClickedBtnDieBdAuto()
{
	if (!d_run.Get_AllReadOk()) return;

	d_run.pMtrBLueTapePkR->MoveAbs(g_MachDat.GetPara(MACH_WF_CHANGE_R_READY_POS));
	d_run.pMtrBLueTapePkR->WaitStop();

	if (g_ProgDataBd.GetPosTotal() == 0)
	{
		g_UserMsgBox.ShowUserMsgBox("A#固晶没有编程！", OK_YEW);
		return;
	}
	if (!g_AutoDbDb_A.m_bBdStripReady)
	{
		g_UserMsgBox.ShowUserMsgBox("A#固晶没有料片！", OK_YEW);
		return;
	}
	if (g_AutoDbDb_A.m_bBdOk)
	{
		g_UserMsgBox.ShowUserMsgBox(" A#固晶已完成！");
		return;
	}

	if (!g_AutoDbWf_A.m_bWfTabReady)
	{
		g_UserMsgBox.ShowUserMsgBox(" A#晶圆台没料！");
		return;
	}

	m_iSingleDebug = BtnDieBdAuto_THRID_A;
	AfxBeginThread(DebugThreadStartSingle, this);
}


void DlgMainUiDebug::OnBnClickedBtnWfChangeInB()
{
	if (!d_run.Get_AllReadOk()) return;
	if (!g_MachDat.GetPara(MACH_ENABLE_AUTO_WF_INOUT))
	{
		g_UserMsgBox.ShowUserMsgBox("未开启晶圆自动上下料功能", OK_RED);
		return;
	}

	d_run.pOutBit[OUT_EJP_B_SYN]->On(); // 升起取晶#B顶针, 如果没有蓝模就放下去
	Sleep(500);
	d_run.WfTabIsReady(1);
	if (g_AutoDbWf_B.m_bWfTabReady)
	{
		g_UserMsgBox.ShowUserMsgBox("晶圆台有料", OK_RED);
		return;
	}
	d_run.pOutBit[OUT_EJP_B_SYN]->Off();
	m_iSingleDebug = BtnWfAutoIn_THRID_B;
	AfxBeginThread(DebugThreadStartSingle, this);
}


void DlgMainUiDebug::OnBnClickedBtnWfChangeOutB()
{
	if (!d_run.Get_AllReadOk()) return;

	if (!g_MachDat.GetPara(MACH_ENABLE_AUTO_WF_INOUT))
	{
		g_UserMsgBox.ShowUserMsgBox("B#未开启晶圆自动上下料功能", OK_RED);
		return;
	}

	if (!g_AutoDbWf_B.m_bWfTabReady)
	{
		g_UserMsgBox.ShowUserMsgBox("B#晶圆台没料", OK_RED);
		return;
	}

	m_iSingleDebug = BtnWfAutoOut_THRID_B;
	AfxBeginThread(DebugThreadStartSingle, this);
}


void DlgMainUiDebug::OnBnClickedBtnWfChgB()
{

	d_run.pMtrEjpZ_B->MoveAbs(0);
	d_run.pMtrBdZ_B->MoveAbs(0);
	d_run.pMtrBdZ_B->WaitStop();
	d_run.pMtrEjpZ_B->WaitStop();

	if (!d_run.MtrGoHome(d_run.pMtrWFR_B))
	{
		g_UserMsgBox.ShowUserMsgBox("A晶圆台R轴归位失败", OK_RED);
		return;
	}

	d_run.pMtrWFX_B->MoveAbs(g_MachDat.GetPageXPara(MACH_WF_CHANGE_X2, 1));
	d_run.pMtrWFY_B->MoveAbs(g_MachDat.GetPageXPara(MACH_WF_CHANGE_Y2, 1));
	d_run.pMtrWFX_B->WaitStop();
	d_run.pMtrWFY_B->WaitStop();

	d_run.pMtrWFR_B->MoveAbs(g_MachDat.GetPageXPara(MACH_WF_JL_R_POS, 1));
	d_run.pMtrWFR_B->WaitStop();

	d_run.pOutBit[OUT_WFTAB_B_LOCK_SYN]->On();
	Sleep(g_MachDat.GetPageXPara(MACH_WF_KJ_SYN_DELAY, 1));

	g_UserMsgBox.ShowUserMsgBox("请更换B晶圆盘", OK_YEW);
	g_AutoDbWf_B.m_bWfTabOver = FALSE;
	g_AutoDbWf_B.m_iWfInsTimes = 1;
	g_AutoDbWf_B.Reset();

	d_run.pOutBit[OUT_WFTAB_B_LOCK_SYN]->Off();
	Sleep(g_MachDat.GetPageXPara(MACH_WF_KJ_SYN_DELAY, 1));
}


void DlgMainUiDebug::OnBnClickedBtnWfSrchStartB()
{
	if (!d_run.Get_AllReadOk()) return;

	if (g_MachDat.GetPageXPara(MACH_WF_SRH_MODE, 1) == 0)
	{
		g_UserMsgBox.ShowUserMsgBox("B#开启了晶圆不识别模式！", OK_YEW);
		return;
	}

	m_iSingleDebug = BtnWfSrchStart_THRID_B;
	AfxBeginThread(DebugThreadStartSingle, this);
}


void DlgMainUiDebug::OnBnClickedBtnWfSrchTestB()
{
	if (!d_run.Get_AllReadOk()) return;

	if (g_MachDat.GetPara(MACH_WF_SRH_MODE) == 0)
	{
		g_UserMsgBox.ShowUserMsgBox("开启了晶圆不识别模式！", OK_YEW);
		return;
	}

	m_iSingleDebug = BtnWfSrchTest_THRID_B;
	AfxBeginThread(DebugThreadStartSingle, this);
}


void DlgMainUiDebug::OnBnClickedBtnNextWfB()
{
	if (!d_run.Get_AllReadOk()) return;

	if (g_MachDat.GetPageXPara(MACH_WF_SRH_MODE, eDbPageB) == 0)
	{
		g_UserMsgBox.ShowUserMsgBox("B#开启了晶圆不识别模式！", OK_YEW);
		return;
	}

	m_iSingleDebug = BtnNextWf_THRID_B;
	AfxBeginThread(DebugThreadStartSingle, this);
}

// B#角度-
void DlgMainUiDebug::OnBnClickedBtnAnglePB()
{
}

// B#角度+
void DlgMainUiDebug::OnBnClickedBtnAngleNB()
{
}


void DlgMainUiDebug::OnBnClickedBtnAngleCalB()
{
	if (!d_run.Get_AllReadOk())	return;

	AngleCal(eDbPageB);

	OnBnClickedBtnWfSrchB();
}


void DlgMainUiDebug::OnBnClickedBtnClearColletB()
{
	if (!d_run.Get_AllReadOk()) return;

	d_run.pMtrBdZ_B->ConstMove(0, 5);
	d_run.pMtrBdZ_B->WaitStop();

	d_run.pMtrBdR_B->ConstMove(g_MachDat.GetPageXPara(MACH_BA_CLEAR_POS, 1), 5);
	while (d_run.pMtrBdR_B->IsMoving());
	Sleep(100);
	g_AutoDbDb_B.m_bBdClawPkReady = FALSE;
	g_AutoDbDb_B.Out_ColletBlow_On(TRUE);
	Sleep(100);
	g_AutoDbDb_B.Out_ColletBlow_On(FALSE);
	Sleep(100);
	g_AutoDbDb_B.Out_ColletBlow_On(TRUE);
	Sleep(100);
	g_AutoDbDb_B.Out_ColletBlow_On(FALSE);
	Sleep(100);
	g_AutoDbDb_B.Out_ColletBlow_On(TRUE);

	int rtn = g_UserMsgBox.ShowUserMsgBox("B#吸嘴吹气中......!", OK_YEW);
	g_AutoDbDb_B.Out_ColletBlow_On(FALSE);
}


void DlgMainUiDebug::OnBnClickedBtnDieBdStepB()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrBLueTapePkR->MoveAbs(g_MachDat.GetPara(MACH_WF_CHANGE_R_READY_POS));
	d_run.pMtrBLueTapePkR->WaitStop();

	if (g_ProgDataBd_B.GetPosTotal() == 0)
	{
		g_UserMsgBox.ShowUserMsgBox("B#固晶没有编程！", OK_YEW);
		return;
	}
	if (!g_AutoDbDb_B.m_bBdStripReady)
	{
		g_UserMsgBox.ShowUserMsgBox("B#固晶没有料片！", OK_YEW);
		return;
	}
	if (g_AutoDbDb_B.m_bBdOk)
	{
		g_UserMsgBox.ShowUserMsgBox(" B#固晶已完成！");
		return;
	}

	if (!g_AutoDbWf_B.m_bWfTabReady)
	{
		g_UserMsgBox.ShowUserMsgBox(" B#晶圆台没料！");
		return;
	}

	m_iSingleDebug = BtnDieBdStep_THRID_B;
	AfxBeginThread(DebugThreadStartSingle, this);
}


void DlgMainUiDebug::OnBnClickedBtnDieBdSigB()
{

	if (!d_run.Get_AllReadOk()) return;

	d_run.pMtrBLueTapePkR->MoveAbs(g_MachDat.GetPara(MACH_WF_CHANGE_R_READY_POS));
	d_run.pMtrBLueTapePkR->WaitStop();

	if (g_ProgDataBd_B.GetPosTotal() == 0)
	{
		g_UserMsgBox.ShowUserMsgBox("B#固晶没有编程！", OK_YEW);
		return;
	}
	if (!g_AutoDbDb_B.m_bBdStripReady)
	{
		g_UserMsgBox.ShowUserMsgBox("B#固晶没有料片！", OK_YEW);
		return;
	}
	if (g_AutoDbDb_B.m_bBdOk)
	{
		g_UserMsgBox.ShowUserMsgBox(" B#固晶已完成！");
		return;
	}

	if (!g_AutoDbWf_B.m_bWfTabReady)
	{
		g_UserMsgBox.ShowUserMsgBox(" B#晶圆台没料！");
		return;
	}

	m_iSingleDebug = BTN_DBSig_THRID_B;
	AfxBeginThread(DebugThreadStartSingle, this);
}


void DlgMainUiDebug::OnBnClickedBtnDieBdAutoB()
{
	if (!d_run.Get_AllReadOk()) return;

	d_run.pMtrBLueTapePkR->MoveAbs(g_MachDat.GetPara(MACH_WF_CHANGE_R_READY_POS));
	d_run.pMtrBLueTapePkR->WaitStop();

	if (g_ProgDataBd_B.GetPosTotal() == 0)
	{
		g_UserMsgBox.ShowUserMsgBox("B#固晶没有编程！", OK_YEW);
		return;
	}
	if (!g_AutoDbDb_B.m_bBdStripReady)
	{
		g_UserMsgBox.ShowUserMsgBox("B#固晶没有料片！", OK_YEW);
		return;
	}
	if (g_AutoDbDb_B.m_bBdOk)
	{
		g_UserMsgBox.ShowUserMsgBox("B#固晶已完成！");
		return;
	}

	if (!g_AutoDbWf_B.m_bWfTabReady)
	{
		g_UserMsgBox.ShowUserMsgBox("B#晶圆台没料！");
		return;
	}

	m_iSingleDebug = BtnDieBdAuto_THRID_B;
	AfxBeginThread(DebugThreadStartSingle, this);
}


void DlgMainUiDebug::OnBnClickedBtnEpTabOutput()
{
	OnBnClickedBtnSginleSjtabOut();
}


void DlgMainUiDebug::OnBnClickedBtnSingleDnEpInspect()
{
	if (!d_run.Get_AllReadOk()) return;

	if (!g_AllFlag.m_bEpTabReady)
	{
		g_UserMsgBox.ShowUserMsgBox(MSG_EPNoStrip, OK_YEW);
		return;
	}

	if (!g_AllFlag.m_bEpOk)
	{
		g_UserMsgBox.ShowUserMsgBox(MSG_EPNotFinished, OK_YEW);
		return;
	}

	if (!g_MachDat.GetPara(MACH_ENABLE_INSPECT2))
	{
		g_UserMsgBox.ShowUserMsgBox(MSG_EPInspectNoOpen, OK_YEW);
		return;
	}

	m_iSingleDebug = BtnSingleDnEpInspect_THRID;
	AfxBeginThread(DebugThreadStartSingle, this);
}


void DlgMainUiDebug::OnBnClickedBtnEpTabInput()
{
	if (!d_run.Get_AllReadOk()) return;
	if (g_AllFlag.m_bEpTabReady)
	{
		g_UserMsgBox.ShowUserMsgBox(MSG_EPReadyRefuse, OK_YEW);
		return;
	}

	m_iSingleDebug = BtnSingleDnPk_THRID;
	AfxBeginThread(DebugThreadStartSingle, this);

	/*if (!g_AllFlag.m_bSendClawReady)
	{
		g_UserMsgBox.ShowUserMsgBox(MSG_SendClawIn1Ready_Refuse, OK_YEW);
		return;
	}

	m_iSingleDebug = BtnEpTabInput_THRID;
	AfxBeginThread(DebugThreadStartSingle, this);*/
}

// 禁用其它按钮
void DlgMainUiDebug::EnableAllBtn(BOOL bEnable)
{
	if (gDlgMainBondWnd) gDlgMainBondWnd->EnableALlBtn(bEnable);

	m_EditCurBdGrp.EnableWindow(bEnable);
	m_EditCurBdPt.EnableWindow(bEnable);
	m_EditCurBdFd.EnableWindow(bEnable);
	m_EditCurBdGrp_B.EnableWindow(bEnable);
	m_EditCurBdPt_B.EnableWindow(bEnable);
	m_EditCurBdFd_B.EnableWindow(bEnable);
	m_EditCurEpGrp.EnableWindow(bEnable);
	m_EditCurEpPt.EnableWindow(bEnable);
	m_EditCurEpFd.EnableWindow(bEnable);
	pMtrContRotateP.EnableWindow(bEnable);
	pMtrContRotateN.EnableWindow(bEnable);
	pMtrContRotateP_B.EnableWindow(bEnable);
	pMtrContRotateN_B.EnableWindow(bEnable);

	for (int i = 0; i < m_iMaxBtn; i++) m_pAllBtn[i].EnableWindow(bEnable);

	for (int i = 0; i < m_iMaxChk; i++) m_pAllChk[i].EnableWindow(bEnable);
	if (bEnable)
	{
		if (g_AllFlag.m_bDemoMode)
		{
			for (int i = 0; i < m_iMaxChkSns; i++)
				m_pAllChkSns[i].EnableWindow(bEnable);
		}
		//GetDlgItem(IDC_CHECK_DEMO)->EnableWindow(g_LogIn.GetCurLogLevel());
	}
	else
	{
		for (int i = 0; i < m_iMaxChkSns; i++)
		{
			m_pAllChkSns[i].EnableWindow(bEnable);
		}
		//GetDlgItem(IDC_CHECK_DEMO)->EnableWindow(FALSE);
	}


	if (bEnable) ManualRefresh();
}


void DlgMainUiDebug::AngleCal(int nPageID)
{
	eCCDName eCCdid = eCCD_WF1;
	CBaseMotor* pMtrX = d_run.pMtrWFX;
	CBaseMotor* pMtrY = d_run.pMtrWFY;
	CBaseMotor* pMtrR = d_run.pMtrWFR;
	if (nPageID != eDbPageA)
	{
		eCCdid = eCCD_WF2;
		pMtrX = d_run.pMtrWFX_B;
		pMtrY = d_run.pMtrWFY_B;
		pMtrR = d_run.pMtrWFR_B;
	}

	int curPosx = pMtrX->GetPos();
	int curPosy = pMtrY->GetPos();
	int iSaveFindMode = g_Ins.GetPara(eCCdid, ePR_PT, eFINDMODE);// 保存查找模式
	g_Ins.SetPara(eCCdid, ePR_PT, eFINDMODE, 1);
	g_Ins.SoftTrig(eCCdid);
	g_Ins.WaitImageOk(eCCdid);
	g_Ins.DoSerach(eCCdid, ePR_PT);
	g_Ins.GetResult(eCCdid, ePR_PT, &m_Num, m_Score, m_Posx, m_Posy, m_Angle, &m_Time);
	g_Ins.SetPara(eCCdid, ePR_PT, eFINDMODE, iSaveFindMode);
	CString str;
	if (m_Num >= 1)
	{
		str.Format("识别OK--个数：%d,时间：%.0f ms", m_Num, m_Time);
		g_Log.LogShow2(str);
	}
	else
	{
		str.Format("识别NG--时间：%.0f ms", m_Time);
		g_Log.LogShow2(str);
		return;
	}
	double posx, posy, angle, OutPosX, OutPosY;
	GetCenterPos(posx, posy, angle);
	if (abs(angle) < 0.5)//	if (abs(angle) < g_MachDat.GetWfPara(PROG_F_ANGLE_MIN, 1) || abs(angle - 360) < g_MachDat.GetWfPara(PROG_F_ANGLE_MIN, 1))// 
		return;

	double ratex = g_Ins.GetParaF(eCCdid, eCAL_RESULT_RX);
	double ratey = g_Ins.GetParaF(eCCdid, eCAL_RESULT_RY);
	double rateXDir = g_Ins.GetParaF(eCCdid, eCAL_RX_DIR) > 0 ? 1.0 : -1.0;
	double rateYDir = g_Ins.GetParaF(eCCdid, eCAL_RY_DIR) > 0 ? 1.0 : -1.0;
	if (ratex < 0.000001 || ratey < 0.000001)
	{
		g_Log.LogShow2("请先做好标定，再定位!");
		return;
	}

	int  xx = curPosx;
	int  yy = curPosy;

	double dist = angle * g_MachDat.GetPageXPara(MACH_WF_R_PULSE_PER_DEG, nPageID);
	g_Log.LogShow2("识别角度%.2f", angle);
	pMtrR->MoveRel((int)dist);

	if (0 == nPageID)
	{
		g_HomMat2D_A.SetCenter(g_MachDat.GetPageXPara(MACH_WF_ROTATE_CENT_Y, nPageID), g_MachDat.GetPageXPara(MACH_WF_ROTATE_CENT_X, nPageID));
		g_HomMat2D_A.GetCalPos(yy, xx, angle, OutPosY, OutPosX);
	}
	else
	{
		g_HomMat2D_B.SetCenter(g_MachDat.GetPageXPara(MACH_WF_ROTATE_CENT_Y, nPageID), g_MachDat.GetPageXPara(MACH_WF_ROTATE_CENT_X, nPageID));
		g_HomMat2D_B.GetCalPos(yy, xx, angle, OutPosY, OutPosX);
	}

	double cx = g_MachDat.GetWfPara(MACH_F_WF_CEN_X, nPageID);
	double cy = g_MachDat.GetWfPara(MACH_F_WF_CEN_Y, nPageID);
	double  r = g_MachDat.GetWfPara(MACH_F_WF_CEN_R, nPageID);

	double dx = OutPosX - cx;
	double dy = OutPosY - cy;
	double dr = sqrt(dx * dx + dy * dy);
	if (dr < r)//在圆内
	{
		pMtrX->MoveAbs(OutPosX);
		pMtrY->MoveAbs(OutPosY);

		pMtrX->WaitStop();
		pMtrY->WaitStop();
	}
	else
	{
		g_Log.LogShow2("超出极限范围");
	}
	pMtrR->WaitStop();

	Sleep(200);

}

double DlgMainUiDebug::GetCenterPos(double& posx, double& posy)
{
	CTRealPoint RpCenter(CCD_W / 2, CCD_H / 2);
	CTRealPoint RpTemp;
	double dist1 = 10000;
	double dist = 0;
	for (int i = 0; i < m_Num; i++)
	{
		RpTemp.Set(m_Posx[i], m_Posy[i]);
		dist = RpCenter.CalDist(RpTemp);
		if (dist < dist1)
		{
			dist1 = dist;
			posx = m_Posx[i] - CCD_W / 2;
			posy = m_Posy[i] - CCD_H / 2;
		}
	}
	return dist1;
}

double DlgMainUiDebug::GetCenterPos(double& xpos, double& ypos, double& angle)
{
	CTRealPoint RpCenter(CCD_W / 2, CCD_H / 2);
	CTRealPoint RpTemp;
	double dist1 = 10000;
	double dist = 0;
	double tmpAngle = 0;
	for (int i = 0; i < m_Num; i++)
	{
		RpTemp.Set(m_Posx[i], m_Posy[i]);
		dist = RpCenter.CalDist(RpTemp);
		if (dist < dist1)
		{
			xpos = m_Posx[i];
			ypos = m_Posy[i];
			dist1 = dist;
			tmpAngle = m_Angle[i];
		}
	}
	if (tmpAngle > 180)
	{
		tmpAngle = tmpAngle - 360;
	}
	angle = tmpAngle;
	return dist1;
}

void DlgMainUiDebug::OnBnClickedBtnWfSrch()
{
	if (!d_run.Get_AllReadOk()) return;

	m_iSingleDebug = BtnWfSrch_THRID_A;
	AfxBeginThread(DebugThreadStartSingle, this);
}

void DlgMainUiDebug::OnBnClickedBtnWfSrchB()
{
	if (!d_run.Get_AllReadOk()) return;

	m_iSingleDebug = BtnWfSrch_THRID_B;
	AfxBeginThread(DebugThreadStartSingle, this);
}

void DlgMainUiDebug::WfChangeIn(DB_PAGEID ePageId)
{
	g_AllFlag.m_bRunFlag = TRUE;
	g_AllFlag.m_bAbort = FALSE;
	g_AllFlag.m_bStop = FALSE;
	EnableAllBtn(FALSE);

	if (eDbPageA == ePageId)
	{
		g_AllFlag.m_bSingleWfInPut1 = TRUE;

		AfxBeginThread(ThreadAutoWfInOut, NULL);

		Sleep(100);

		int rt = 1;
		while (rt)
		{
			rt = 0;
			rt += g_AllFlag.m_bWfInOutIsRuning;
			Sleep(100);
			DoEvent();
		}
		g_AllFlag.m_bSingleWfInPut1 = FALSE;
	}
	else
	{
		g_AllFlag.m_bSingleWfInPut2 = TRUE;

		AfxBeginThread(ThreadAutoWfInOut, NULL);

		Sleep(100);

		int rt = 1;
		while (rt)
		{
			rt = 0;
			rt += g_AllFlag.m_bWfInOutIsRuning;
			Sleep(100);
			DoEvent();
		}
		g_AllFlag.m_bSingleWfInPut2 = FALSE;
	}

	EnableAllBtn(TRUE);
	g_AllFlag.m_bRunFlag = FALSE;

}

void DlgMainUiDebug::WfChangeOut(DB_PAGEID ePageId)
{

	g_AllFlag.m_bRunFlag = TRUE;
	g_AllFlag.m_bAbort = FALSE;
	g_AllFlag.m_bStop = FALSE;
	EnableAllBtn(FALSE);

	if (eDbPageA == ePageId)
	{
		g_AllFlag.m_bSingleWfOutPut1 = TRUE;
	}
	else
	{
		g_AllFlag.m_bSingleWfOutPut2 = TRUE;
	}

	AfxBeginThread(ThreadAutoWfInOut, NULL);
	Sleep(100);

	int rt = 1;
	while (rt)
	{
		rt = 0;
		rt += g_AllFlag.m_bWfInOutIsRuning;
		Sleep(100);
		DoEvent();
	}

	if (eDbPageA == ePageId)
	{
		g_AllFlag.m_bSingleWfOutPut1 = FALSE;
	}
	else
	{
		g_AllFlag.m_bSingleWfOutPut2 = FALSE;
	}

	EnableAllBtn(TRUE);
	g_AllFlag.m_bRunFlag = FALSE;

}

void DlgMainUiDebug::BtnSinglePart2Input()
{
	g_AllFlag.m_bSinglePart2TabIn = TRUE;
	g_AllFlag.m_bRunFlag = TRUE;
	g_AllFlag.m_bAbort = FALSE;
	g_AllFlag.m_bStop = FALSE;
	EnableAllBtn(FALSE);

	AfxBeginThread(ThreadAutoBdTab2Out, NULL);
	//AfxBeginThread(ThreadAutoBdTab2, NULL);

	Sleep(100);


	int rt = 1;
	while (rt)
	{
		rt = 0;
		rt += g_AllFlag.m_bBdTabOutIsRuning_B;
		//rt += g_AllFlag.m_bBdTabIsRunning_B;
		Sleep(100);
		DoEvent();
	}
	EnableAllBtn(TRUE);

	g_AllFlag.m_bRunFlag = FALSE;
	g_AllFlag.m_bSinglePart2TabIn = FALSE;
}

void DlgMainUiDebug::DieBdSig(DB_PAGEID ePageId)
{
	g_AllFlag.m_bRunFlag = TRUE;
	g_AllFlag.m_bAbort = FALSE;
	g_AllFlag.m_bStop = FALSE;

	EnableAllBtn(FALSE);

	if (eDbPageA == ePageId)
	{
		g_AutoDbDb_A.m_bCanBd = TRUE;
		g_AutoDbDb_A.m_bSingleBd = TRUE;
		AfxBeginThread(ThreadAutoDbWh_A, NULL);
		AfxBeginThread(ThreadAutoDbDb_A, NULL);
		AfxBeginThread(ThreadAutoDbWf_A, NULL);
		Sleep(100);

		int rt = 1;
		while (rt)
		{
			rt = 0;
			rt += g_AutoDbDb_A.m_bDbWhIsRuning;
			rt += g_AllFlag.m_bDbDbIsRuning_A;
			rt += g_AllFlag.m_bDbWfIsRuning_A;
			Sleep(100);
			DoEvent();
		}
		g_AutoDbDb_A.m_bSingleBd = FALSE;
	}
	else
	{
		g_AutoDbDb_B.m_bCanBd = TRUE;
		g_AutoDbDb_B.m_bSingleBd = TRUE;
		AfxBeginThread(ThreadAutoDbWh_B, NULL);
		AfxBeginThread(ThreadAutoDbDb_B, NULL);
		AfxBeginThread(ThreadAutoDbWf_B, NULL);
		Sleep(100);

		int rt = 1;
		while (rt)
		{
			rt = 0;
			rt += g_AutoDbDb_B.m_bDbWhIsRuning;
			rt += g_AllFlag.m_bDbDbIsRuning_B;
			rt += g_AllFlag.m_bDbWfIsRuning_B;
			Sleep(100);
			DoEvent();
		}
		g_AutoDbDb_B.m_bSingleBd = FALSE;
	}

	EnableAllBtn(TRUE);
	g_AllFlag.m_bRunFlag = FALSE;

}

void DlgMainUiDebug::BtnDieBdStep()
{
	g_AutoDbDb_A.m_bSingleStepBd = TRUE;
	g_AllFlag.m_bRunFlag = TRUE;
	g_AllFlag.m_bAbort = FALSE;
	g_AllFlag.m_bStop = FALSE;
	g_AutoDbDb_A.m_bCanBd = TRUE;
	EnableAllBtn(FALSE);

	AfxBeginThread(ThreadAutoDbWh_A, NULL);
	AfxBeginThread(ThreadAutoDbDb_A, NULL);
	AfxBeginThread(ThreadAutoDbWf_A, NULL);

	Sleep(100);


	int rt = 1;
	while (rt)
	{
		rt = 0;
		rt += g_AutoDbDb_A.m_bDbWhIsRuning;
		rt += g_AllFlag.m_bDbDbIsRuning_A;
		rt += g_AllFlag.m_bDbWfIsRuning_A;
		Sleep(100);
		DoEvent();
	}
	EnableAllBtn(TRUE);

	g_AllFlag.m_bRunFlag = FALSE;
	g_AutoDbDb_A.m_bSingleStepBd = FALSE;
}

void DlgMainUiDebug::BtnDieBdAuto()
{
	d_run.LED_Green();
	g_AutoDbDb_A.m_bSingleAutoBd = TRUE;
	g_AllFlag.m_bRunFlag = TRUE;
	g_AllFlag.m_bAbort = FALSE;
	g_AllFlag.m_bStop = FALSE;
	g_AutoDbDb_A.m_bCanBd = TRUE;
	EnableAllBtn(FALSE);

	AfxBeginThread(ThreadAutoDbWh_A, NULL);
	AfxBeginThread(ThreadAutoDbDb_A, NULL);
	AfxBeginThread(ThreadAutoDbWf_A, NULL);

	Sleep(100);


	int rt = 1;
	while (rt)
	{
		rt = 0;
		rt += g_AutoDbDb_A.m_bDbWhIsRuning;
		rt += g_AllFlag.m_bDbDbIsRuning_A;
		rt += g_AllFlag.m_bDbWfIsRuning_A;
		Sleep(100);
		DoEvent();
	}
	EnableAllBtn(TRUE);

	d_run.LED_Yellow();

	g_AllFlag.m_bRunFlag = FALSE;
	g_AutoDbDb_A.m_bSingleAutoBd = FALSE;
}

void DlgMainUiDebug::BtnDieBdStep_B()
{
	g_AutoDbDb_B.m_bSingleStepBd = TRUE;
	g_AllFlag.m_bRunFlag = TRUE;
	g_AllFlag.m_bAbort = FALSE;
	g_AllFlag.m_bStop = FALSE;
	g_AutoDbDb_B.m_bCanBd = TRUE;
	EnableAllBtn(FALSE);

	AfxBeginThread(ThreadAutoDbWh_B, NULL);
	AfxBeginThread(ThreadAutoDbDb_B, NULL);
	AfxBeginThread(ThreadAutoDbWf_B, NULL);

	Sleep(100);


	int rt = 1;
	while (rt)
	{
		rt = 0;
		rt += g_AutoDbDb_B.m_bDbWhIsRuning;
		rt += g_AllFlag.m_bDbDbIsRuning_B;
		rt += g_AllFlag.m_bDbWfIsRuning_B;
		Sleep(100);
		DoEvent();
	}
	EnableAllBtn(TRUE);

	g_AllFlag.m_bRunFlag = FALSE;
	g_AutoDbDb_B.m_bSingleStepBd = FALSE;
}

void DlgMainUiDebug::BtnDieBdAuto_B()
{
	d_run.LED_Green();
	g_AutoDbDb_B.m_bSingleAutoBd = TRUE;
	g_AllFlag.m_bRunFlag = TRUE;
	g_AllFlag.m_bAbort = FALSE;
	g_AllFlag.m_bStop = FALSE;
	g_AutoDbDb_B.m_bCanBd = TRUE;
	EnableAllBtn(FALSE);

	AfxBeginThread(ThreadAutoDbWh_B, NULL);
	AfxBeginThread(ThreadAutoDbDb_B, NULL);
	AfxBeginThread(ThreadAutoDbWf_B, NULL);

	Sleep(100);


	int rt = 1;
	while (rt)
	{
		rt = 0;
		rt += g_AutoDbDb_B.m_bDbWhIsRuning;
		rt += g_AllFlag.m_bDbDbIsRuning_B;
		rt += g_AllFlag.m_bDbWfIsRuning_B;
		Sleep(100);
		DoEvent();
	}
	EnableAllBtn(TRUE);

	d_run.LED_Yellow();

	g_AllFlag.m_bRunFlag = FALSE;
	g_AutoDbDb_B.m_bSingleAutoBd = FALSE;
}

void DlgMainUiDebug::BtnSingleDnEpInspect()
{
	EnableAllBtn(FALSE);

	g_AllFlag.m_bSingleEpInspect = TRUE;
	g_AllFlag.m_bAbort = FALSE;
	g_AllFlag.m_bStop = FALSE;
	g_AllFlag.m_bRunFlag = TRUE;
	g_InsData2.m_bInspectOk = FALSE;

	AfxBeginThread(ThreadEpTab, NULL);

	Sleep(100);

	int rt = 1;
	while (rt)
	{
		rt = 0;
		rt += g_AllFlag.m_bEpTabIsRuning;
		Sleep(100);
		DoEvent();
	}

	g_AllFlag.m_bRunFlag = FALSE;
	g_AllFlag.m_bSingleEpInspect = FALSE;

	EnableAllBtn(TRUE);
}

void DlgMainUiDebug::BtnSingleBdtab2Input()
{
	g_AutoDbDb_B.m_bSingleBdTabIn = TRUE;
	g_AllFlag.m_bAbort = FALSE;
	g_AllFlag.m_bStop = FALSE;
	g_AllFlag.m_bRunFlag = TRUE;
	EnableAllBtn(FALSE);

	AfxBeginThread(ThreadAutoBdTab1Out, NULL);
	Sleep(100);

	while (g_AllFlag.m_bBdTabOutIsRuning_A)
	{
		Sleep(100);
		DoEvent();
	}

	EnableAllBtn(TRUE);
	g_AllFlag.m_bRunFlag = FALSE;
	g_AutoDbDb_B.m_bSingleBdTabIn = FALSE;


	//g_MySocket.DoSendMsg(SOCKET_REQ_BDTAB2_MOVE,2);//请求固晶台2移动到预出料位置
	/*CWnd* hwnd = FindWindow(NULL, "程序2");
	::SendMessage(hwnd->GetSafeHwnd(), WM_USER_BDTAB2_INPUT, 2, 0);*/
}

void DlgMainUiDebug::BtnSingleDnPk()
{
	g_AllFlag.m_bSingleDnPk = TRUE;
	g_AllFlag.m_bRunFlag = TRUE;
	g_AllFlag.m_bAbort = FALSE;
	g_AllFlag.m_bStop = FALSE;
	EnableAllBtn(FALSE);
	AfxBeginThread(ThreadAutoPkDn, NULL);
	Sleep(100);

	int rt = 1;
	while (rt)
	{
		rt = 0;
		rt += g_AllFlag.m_bPkDnIsRunning;
		Sleep(100);
		DoEvent();
	}

	EnableAllBtn(TRUE);
	g_AllFlag.m_bRunFlag = FALSE;
	g_AllFlag.m_bSingleDnPk = FALSE;
}

void DlgMainUiDebug::BtnSingleDnSj()
{
	g_AllFlag.m_bSingleDnSj = TRUE;
	g_AllFlag.m_bRunFlag = TRUE;
	g_AllFlag.m_bAbort = FALSE;
	g_AllFlag.m_bStop = FALSE;
	EnableAllBtn(FALSE);
	AfxBeginThread(ThreadAutoPkDn, NULL);
	Sleep(100);

	int rt = 1;
	while (rt)
	{
		rt = 0;
		rt += g_AllFlag.m_bPkDnIsRunning;
		Sleep(100);
		DoEvent();
	}

	EnableAllBtn(TRUE);
	g_AllFlag.m_bRunFlag = FALSE;
	g_AllFlag.m_bSingleDnSj = FALSE;
}

void DlgMainUiDebug::BtnSingleDnSjInspect()
{
	g_AllFlag.m_bSingleDnSjInspect = TRUE;
	g_AllFlag.m_bRunFlag = TRUE;
	g_AllFlag.m_bAbort = FALSE;
	g_AllFlag.m_bStop = FALSE;
	EnableAllBtn(FALSE);
	g_InsData1.m_bInspectOk = FALSE;
	AfxBeginThread(ThreadAutoPkDn, NULL);
	Sleep(100);


	int rt = 1;
	while (rt)
	{
		rt = 0;
		rt += g_AllFlag.m_bPkDnIsRunning;
		Sleep(100);
		DoEvent();
	}

	EnableAllBtn(TRUE);
	g_AllFlag.m_bRunFlag = FALSE;
	g_AllFlag.m_bSingleDnSjInspect = FALSE;
}

void DlgMainUiDebug::BtnSginleSjtabOut()
{
	g_AllFlag.m_bSingleSjTabOut = TRUE;
	g_AllFlag.m_bRunFlag = TRUE;
	g_AllFlag.m_bAbort = FALSE;
	g_AllFlag.m_bStop = FALSE;
	EnableAllBtn(FALSE);

	AfxBeginThread(ThreadAutoPkDn, NULL);

	Sleep(100);


	int rt = 1;
	while (rt)
	{
		rt = 0;
		rt += g_AllFlag.m_bPkDnIsRunning;
		Sleep(100);
		DoEvent();
	}
	EnableAllBtn(TRUE);

	g_AllFlag.m_bRunFlag = FALSE;
	g_AllFlag.m_bSingleSjTabOut = FALSE;
}

void DlgMainUiDebug::BtnSingleBdtabInput()
{
	g_AutoDbDb_A.m_bSingleBdTabIn = TRUE;
	g_AllFlag.m_bRunFlag = TRUE;
	g_AllFlag.m_bAbort = FALSE;
	g_AllFlag.m_bStop = FALSE;
	EnableAllBtn(FALSE);

	AfxBeginThread(ThreadAutoPkDn, NULL);
	AfxBeginThread(ThreadAutoBdTab1, NULL);

	Sleep(100);


	int rt = 1;
	while (rt)
	{
		rt = 0;
		rt += g_AllFlag.m_bPkDnIsRunning;
		rt += g_AllFlag.m_bBdTabIsRunning_A;
		Sleep(100);
		DoEvent();
	}
	EnableAllBtn(TRUE);

	g_AllFlag.m_bRunFlag = FALSE;
	g_AutoDbDb_A.m_bSingleBdTabIn = FALSE;
}

// 固晶台1出料
void DlgMainUiDebug::BtnSingleBdtabOutput()
{
	g_AutoDbDb_A.m_bSingleBdTabOut = TRUE;
	g_AllFlag.m_bRunFlag = TRUE;
	g_AllFlag.m_bAbort = FALSE;
	g_AllFlag.m_bStop = FALSE;
	EnableAllBtn(FALSE);

	AfxBeginThread(ThreadAutoBdTab1Out, NULL);
	AfxBeginThread(ThreadAutoBdTab1, NULL);

	Sleep(100);


	int rt = 1;
	while (rt)
	{
		rt = 0;
		rt += g_AllFlag.m_bBdTabOutIsRuning_A;
		rt += g_AllFlag.m_bBdTabIsRunning_A;
		Sleep(100);
		DoEvent();
	}
	EnableAllBtn(TRUE);

	g_AllFlag.m_bRunFlag = FALSE;
	g_AutoDbDb_A.m_bSingleBdTabOut = FALSE;
}

void DlgMainUiDebug::BtnEpAuto()
{
	d_run.LED_Green();
	EnableAllBtn(FALSE);

	g_AllFlag.m_bContEp = TRUE;
	g_AllFlag.m_bAbort = FALSE;
	g_AllFlag.m_bStop = FALSE;
	g_AllFlag.m_bRunFlag = TRUE;

	AfxBeginThread(ThreadAutoEp, NULL);

	Sleep(100);

	int rt = 1;
	while (rt)
	{
		rt = 0;
		rt += g_AllFlag.m_bEpIsRuning;
		Sleep(100);
		DoEvent();
	}

	g_AllFlag.m_bRunFlag = FALSE;
	g_AllFlag.m_bContEp = FALSE;

	EnableAllBtn(TRUE);
	d_run.LED_Yellow();
}

void DlgMainUiDebug::BtnSingleEp()
{
	d_run.LED_Green();
	EnableAllBtn(FALSE);

	g_AllFlag.m_bSingleEp = TRUE;
	g_AllFlag.m_bAbort = FALSE;
	g_AllFlag.m_bStop = FALSE;
	g_AllFlag.m_bRunFlag = TRUE;

	AfxBeginThread(ThreadAutoEp, NULL);

	Sleep(100);

	int rt = 1;
	while (rt)
	{
		rt = 0;
		rt += g_AllFlag.m_bEpIsRuning;
		Sleep(100);
		DoEvent();
	}

	g_AllFlag.m_bRunFlag = FALSE;
	g_AllFlag.m_bSingleEp = FALSE;

	EnableAllBtn(TRUE);
	d_run.LED_Yellow();
}

void DlgMainUiDebug::BtnEpTabInput()
{
	d_run.LED_Green();
	EnableAllBtn(FALSE);

	g_AllFlag.m_bEpTabInput = TRUE;
	g_AllFlag.m_bAbort = FALSE;
	g_AllFlag.m_bStop = FALSE;
	g_AllFlag.m_bRunFlag = TRUE;

	AfxBeginThread(ThreadAutoBdTab1Out, NULL);
	AfxBeginThread(ThreadEpTab, NULL);

	Sleep(100);

	int rt = 1;
	while (rt)
	{
		rt = 0;
		rt += g_AllFlag.m_bBdTabOutIsRuning_A;
		rt += g_AllFlag.m_bEpTabIsRuning;
		Sleep(100);
		DoEvent();
	}

	g_AllFlag.m_bRunFlag = FALSE;
	g_AllFlag.m_bEpTabInput = FALSE;

	EnableAllBtn(TRUE);
	d_run.LED_Yellow();
}

void DlgMainUiDebug::BtnEpTabOutput()
{
	g_AllFlag.m_bEpTabOutput = TRUE;
	g_AllFlag.m_bAbort = FALSE;
	g_AllFlag.m_bStop = FALSE;
	g_AllFlag.m_bRunFlag = TRUE;

	AfxBeginThread(ThreadEpTabOut, NULL);
	AfxBeginThread(ThreadEpTab, NULL);

	Sleep(100);

	int rt = 1;
	while (rt)
	{
		rt = 0;
		rt += g_AllFlag.m_bEpTabOutIsRuning;
		rt += g_AllFlag.m_bEpTabIsRuning;
		Sleep(100);
		DoEvent();
	}

	g_AllFlag.m_bRunFlag = FALSE;
	g_AllFlag.m_bEpTabOutput = FALSE;

	EnableAllBtn(TRUE);
	d_run.LED_Yellow();
}

void DlgMainUiDebug::BtnWfSrchTest(DB_PAGEID ePageId)
{
	g_AllFlag.m_bRunFlag = TRUE;
	g_AllFlag.m_bAbort = FALSE;
	g_AllFlag.m_bStop = FALSE;
	EnableAllBtn(FALSE);

	if (eDbPageA == ePageId)
	{
		g_AutoDbWf_A.m_bSingleWfTestDie = TRUE;
		AfxBeginThread(ThreadAutoDbWf_A, NULL);

		Sleep(100);


		int rt = 1;
		while (rt)
		{
			rt = 0;
			rt += g_AllFlag.m_bDbWfIsRuning_A;
			Sleep(100);
			DoEvent();
		}

		g_AutoDbWf_A.m_bSingleWfTestDie = FALSE;
	}
	else
	{
		g_AutoDbWf_B.m_bSingleWfTestDie = TRUE;
		AfxBeginThread(ThreadAutoDbWf_B, NULL);

		Sleep(100);


		int rt = 1;
		while (rt)
		{
			rt = 0;
			rt += g_AllFlag.m_bDbWfIsRuning_B;
			Sleep(100);
			DoEvent();
		}

		g_AutoDbWf_B.m_bSingleWfTestDie = FALSE;
	}

	EnableAllBtn(TRUE);
	g_AllFlag.m_bRunFlag = FALSE;
}

void DlgMainUiDebug::BtnNextWf(DB_PAGEID ePageId)
{
	g_AllFlag.m_bRunFlag = TRUE;
	g_AllFlag.m_bAbort = FALSE;
	g_AllFlag.m_bStop = FALSE;
	EnableAllBtn(FALSE);

	if (eDbPageA == ePageId)
	{
		g_AutoDbWf_A.m_bSingleWfNextDie = TRUE;
		AfxBeginThread(ThreadAutoDbWf_A, NULL);
		Sleep(100);

		int rt = 1;
		while (rt)
		{
			rt = 0;
			rt += g_AllFlag.m_bDbWfIsRuning_A;
			Sleep(100);
			DoEvent();
		}

		g_AutoDbWf_A.m_bSingleWfNextDie = FALSE;
	}
	else
	{
		g_AutoDbWf_B.m_bSingleWfNextDie = TRUE;
		AfxBeginThread(ThreadAutoDbWf_B, NULL);
		Sleep(100);

		int rt = 1;
		while (rt)
		{
			rt = 0;
			rt += g_AllFlag.m_bDbWfIsRuning_B;
			Sleep(100);
			DoEvent();
		}

		g_AutoDbWf_B.m_bSingleWfNextDie = FALSE;
	}


	EnableAllBtn(TRUE);
	g_AllFlag.m_bRunFlag = FALSE;
}

void DlgMainUiDebug::BtnWfSrchStart(DB_PAGEID ePageId)
{
	g_AllFlag.m_bRunFlag = TRUE;
	g_AllFlag.m_bAbort = FALSE;
	g_AllFlag.m_bStop = FALSE;
	EnableAllBtn(FALSE);

	if (eDbPageA == ePageId)
	{
		g_AutoDbWf_A.m_bSingleWfSerachStart = TRUE;
		AfxBeginThread(ThreadAutoDbWf_A, NULL);
		Sleep(100);
		int rt = 1;
		while (rt)
		{
			rt = 0;
			rt += g_AllFlag.m_bDbWfIsRuning_A;
			Sleep(100);
			DoEvent();
		}

		g_AutoDbWf_A.m_bSingleWfSerachStart = FALSE;
		g_AutoDbWf_A.Reset();
	}
	else
	{
		g_AutoDbWf_B.m_bSingleWfSerachStart = TRUE;
		AfxBeginThread(ThreadAutoDbWf_B, NULL);
		Sleep(100);
		int rt = 1;
		while (rt)
		{
			rt = 0;
			rt += g_AllFlag.m_bDbWfIsRuning_B;
			Sleep(100);
			DoEvent();
		}

		g_AutoDbWf_B.m_bSingleWfSerachStart = FALSE;
		g_AutoDbWf_B.Reset();
	}

	EnableAllBtn(TRUE);
	g_AllFlag.m_bRunFlag = FALSE;

}

void DlgMainUiDebug::BtnWfSrch(DB_PAGEID ePageId)
{
	g_AllFlag.m_bRunFlag = TRUE;
	g_AllFlag.m_bAbort = FALSE;
	g_AllFlag.m_bStop = FALSE;
	EnableAllBtn(FALSE);

	if (eDbPageA == ePageId)
	{
		g_AutoDbWf_A.m_bSingleWfSerach = TRUE;
		g_AutoDbWf_A.Reset();

		AfxBeginThread(ThreadAutoDbWf_A, NULL);
		Sleep(100);

		int rt = 1;
		while (rt)
		{
			rt = 0;
			rt += g_AllFlag.m_bDbWfIsRuning_A;
			Sleep(100);
			DoEvent();
		}
		g_AutoDbWf_A.m_bSingleWfSerach = FALSE;
	}
	else
	{
		g_AutoDbWf_B.m_bSingleWfSerach = TRUE;
		g_AutoDbWf_B.Reset();

		AfxBeginThread(ThreadAutoDbWf_B, NULL);
		Sleep(100);

		int rt = 1;
		while (rt)
		{
			rt = 0;
			rt += g_AllFlag.m_bDbWfIsRuning_B;
			Sleep(100);
			DoEvent();
		}
		g_AutoDbWf_B.m_bSingleWfSerach = FALSE;
	}

	EnableAllBtn(TRUE);
	g_AllFlag.m_bRunFlag = FALSE;

}

void DlgMainUiDebug::AutoRefresh() // 运行时自动刷新
{
	if (!g_AllFlag.m_bRunFlag) return;

	// 外部接料站状态
	//CheckDlgButton(IDC_CHK_REDAY_OUT, g_AllFlag.m_bPart2TabReady);
	//g_AllFlag.m_bBdDnOK = d_run.pInBit[IN_PART3_READY]->Get(); // 下料OK
	CheckDlgButton(IDC_CHK_REDAY_OUT, d_run.pInBit[IN_PART3_READY]->Get());
	CheckDlgButton(IDC_CHK_PART1_PUTOUT, d_run.pInBit[OUT_PART1_READY]->Get()); // 正在下料
	ManualRefresh();// 非运行时，不更新
}

//手动 或运行时更新，空闲时不更新
void DlgMainUiDebug::ManualRefresh() 
{
	// 更新组群、显示组群到EDIT
	m_EditCurBdGrp.InitVal(g_AutoDbDb_A.m_nCurGroupBonded);
	m_EditCurBdPt.InitVal(g_AutoDbDb_A.m_nCurDieBonded);
	m_EditCurBdFd.InitVal(g_AutoDbDb_A.m_nCurFdBonded);
	m_EditCurBdGrp_B.InitVal(g_AutoDbDb_B.m_nCurGroupBonded);
	m_EditCurBdPt_B.InitVal(g_AutoDbDb_B.m_nCurDieBonded);
	m_EditCurBdFd_B.InitVal(g_AutoDbDb_B.m_nCurFdBonded);
	m_EditCurEpGrp.InitVal(g_AllFlag.m_iEpCurGrp);
	m_EditCurEpPt.InitVal(g_AllFlag.m_iEpCurPt);
	m_EditCurEpFd.InitVal(g_AllFlag.m_iEpCurFd);

    CheckDlgButton(IDC_CHK_DN_CUR_FOR_SJ, g_AllFlag.m_bDnCurForSj);
    CheckDlgButton(IDC_CHK_DN_SJ_OK, g_AllFlag.m_bDnSjOk);
    CheckDlgButton(IDC_CHK_DN_SJ_INS_OK, g_InsData1.m_bInspectOk);
    CheckDlgButton(IDC_CHK_BD_OK, g_AutoDbDb_A.m_bBdOk);
    CheckDlgButton(IDC_CHK_BD_OK_B, g_AutoDbDb_B.m_bBdOk);
    CheckDlgButton(IDC_CHK_EP_OK, g_AllFlag.m_bEpOk);
    CheckDlgButton(IDC_CHK_WFTAB_READY_A, g_AutoDbWf_A.m_bWfTabReady);
    CheckDlgButton(IDC_CHK_WFTAB_READY_B, g_AutoDbWf_B.m_bWfTabReady);

    RefreshSns();
}

// 感应信号——运行时和空闲时都需要更新
void DlgMainUiDebug::RefreshSns()
{
    CheckDlgButton(IDC_CHK_SJTAB_READY, g_AllFlag.m_bDnSjTabReady);
    CheckDlgButton(IDC_CHK_BDTAB_READY, g_AutoDbDb_A.m_bBdStripReady);
    CheckDlgButton(IDC_CHK_BDTAB_READY_B, g_AutoDbDb_B.m_bBdStripReady);
    CheckDlgButton(IDC_CHK_EPTAB_READY, g_AllFlag.m_bEpTabReady);
    CheckDlgButton(IDC_CHK_WFTAB_READY_A, g_AutoDbWf_A.m_bWfTabReady);
    CheckDlgButton(IDC_CHK_WFTAB_READY_B, g_AutoDbWf_B.m_bWfTabReady);
    CheckDlgButton(IDC_CHK_DN_PK_CLAW_READY, d_run.m_pClawList[0]->bClawReady);
    CheckDlgButton(IDC_CHK_SEND_CLAW_READY, d_run.m_pClawList[1]->bClawReady);
    CheckDlgButton(IDC_CHK_SEND_CLAW2_READY, d_run.m_pClawList[2]->bClawReady);
    CheckDlgButton(IDC_CHK_PART2TAB_IN_POS, g_AllFlag.m_bPart1InOutPos);
	//CheckDlgButton(IDC_CHK_REDAY_OUT, g_AllFlag.m_bBdDnOK); // 点胶站准备好

}

//空闲状态读取感应器状态
void DlgMainUiDebug::ReadSns()
{
    if (!g_AllFlag.m_bRunFlag && !g_AllFlag.m_bDemoMode)
    {
        g_AllFlag.m_bDnSjTabReady = d_run.pInBit[IN_SJ_TAB_READY]->Get();			// 下片刷胶台有料
        g_AutoDbDb_A.m_bBdStripReady = d_run.pInBit[IN_BD_TAB1_REDAY]->Get();		// A#固晶工作台有料
        g_AutoDbDb_B.m_bBdStripReady = d_run.pInBit[IN_BD_TAB2_REDAY]->Get();		// B#固晶工作台有料
        //g_AutoDbWf_A.m_bWfTabReady = d_run.pInBit[IN_WF_TAB1_REDAY]->Get();			// A#WF工作台有料
        //g_AutoDbWf_B.m_bWfTabReady = d_run.pInBit[IN_WF_TAB2_REDAY]->Get();			// B#WF工作台有料
        d_run.m_pClawList[0]->bClawReady = d_run.m_pClawList[0]->pInBitVac->Get();	// 取料爪有料
        d_run.m_pClawList[1]->bClawReady = d_run.m_pClawList[1]->pInBitVac->Get();	// 1#送料爪有料
		d_run.m_pClawList[2]->bClawReady = d_run.m_pClawList[2]->pInBitVac->Get();	// 2#送料爪有料

        RefreshSns();
    }
}

// 外部接料位置到位 socket
void DlgMainUiDebug::OnBnClickedChkRedayOut()
{
	if (!g_AllFlag.m_bDemoMode) return;
	//g_AllFlag.m_bPart2TabInPosReady = IsDlgButtonChecked(IDC_CHK_REDAY_OUT);
	//g_MySocket.DoSendMsg(SOCKET_EPTAB_IN_SAFE_POS, g_AllFlag.m_bPart2TabInPosReady);
}

// 点胶台有料
void DlgMainUiDebug::OnBnClickedChkPart3Ep()
{
	if (!g_AllFlag.m_bDemoMode) return;
	g_AllFlag.m_bPart2TabInPosReady = IsDlgButtonChecked(IDC_CHK_PART3_EP);

	g_MySocket.DoSendMsg(SOCKET_BDTAB2_READY, g_AllFlag.m_bPart2TabReady);
}

// 机台1正在下料
void DlgMainUiDebug::OnBnClickedChkPart1Putout()
{
	if (!g_AllFlag.m_bDemoMode) return;
	g_AllFlag.m_bPart2TabInPosReady = IsDlgButtonChecked(IDC_CHK_PART1_PUTOUT);

	//g_MySocket.DoSendMsg(SOCKET_BDTAB2_OUT_CLAW_OK, g_AllFlag.m_bPart1DnOk);
}


void DlgMainUiDebug::OnBnClickedBtnBdPrpeGrp_B()
{
	--g_AutoDbDb_B.m_nCurGroupBonded;
	g_AutoDbDb_B.m_nCurDieBonded = 1;
	MoveToBdPt_B();
}

void DlgMainUiDebug::OnBnClickedBtnBdNextGrp_B()
{
	++g_AutoDbDb_B.m_nCurGroupBonded;
	g_AutoDbDb_B.m_nCurDieBonded = 1;
	MoveToBdPt_B();
}

void DlgMainUiDebug::OnBnClickedBtnBdPrepPt_B()
{
	--g_AutoDbDb_B.m_nCurDieBonded;
	MoveToBdPt_B();
}

void DlgMainUiDebug::OnBnClickedBtnBdNextPt_B()
{
	++g_AutoDbDb_B.m_nCurDieBonded;
	MoveToBdPt_B();
}

void DlgMainUiDebug::OnBnClickedBtnBdPrepFd_B()
{
	if (!g_ProgDataBd_B.m_bEnableFd)
	{
		return;
	}

	g_AutoDbDb_B.m_nCurFdBonded -= 1;
	if (g_AutoDbDb_B.m_nCurFdBonded < 1)
	{
		g_AutoDbDb_B.m_nCurFdBonded = g_ProgDataBd_B.m_iTTFd;
		g_AutoDbDb_B.m_nCurDieBonded -= 1;
		if (g_AutoDbDb_B.m_nCurDieBonded < 1)
		{
			g_AutoDbDb_B.m_nCurGroupBonded -= 1;
			if (g_AutoDbDb_B.m_nCurGroupBonded < 1)
			{
				g_AutoDbDb_B.m_nCurGroupBonded = 1;
				g_AutoDbDb_B.m_nCurDieBonded = 1;
				g_AutoDbDb_B.m_nCurFdBonded = 1;
			}
			else
			{
				g_AutoDbDb_B.m_nCurDieBonded = g_ProgDataBd_B.GetPosTotal();
			}
		}
	}
	MoveToBdPt_B();
}

void DlgMainUiDebug::OnBnClickedBtnBdNextFd_B()
{
	if (!g_ProgDataBd_B.m_bEnableFd)
	{
		return;
	}

	g_AutoDbDb_B.m_nCurFdBonded += 1;
	if (g_AutoDbDb_B.m_nCurFdBonded > g_ProgDataBd_B.m_iTTFd)
	{
		g_AutoDbDb_B.m_nCurFdBonded = 1;
		g_AutoDbDb_B.m_nCurDieBonded += 1;
		if (g_AutoDbDb_B.m_nCurDieBonded > g_ProgDataBd_B.GetPosTotal())
		{
			g_AutoDbDb_B.m_nCurGroupBonded += 1;
			if (g_AutoDbDb_B.m_nCurGroupBonded > g_ProgDataBd_B.GetGroupTotal())
			{
				g_AutoDbDb_B.m_nCurGroupBonded = g_ProgDataBd_B.GetGroupTotal();
				g_AutoDbDb_B.m_nCurDieBonded = g_ProgDataBd_B.GetPosTotal();
			}
			else
			{
				g_AutoDbDb_B.m_nCurDieBonded = 1;
			}
		}
	}

	MoveToBdPt_B();
}

void DlgMainUiDebug::OnBnClickedBtnBdPrpeGrp()
{
	--g_AutoDbDb_A.m_nCurGroupBonded;
	g_AutoDbDb_A.m_nCurDieBonded = 1;
	MoveToBdPt();
}

void DlgMainUiDebug::OnBnClickedBtnBdNextGrp()
{
	++g_AutoDbDb_A.m_nCurGroupBonded;
	g_AutoDbDb_A.m_nCurDieBonded = 1;
	MoveToBdPt();
}

void DlgMainUiDebug::OnBnClickedBtnBdPrepPt()
{
	--g_AutoDbDb_A.m_nCurDieBonded;
	MoveToBdPt();
}

void DlgMainUiDebug::OnBnClickedBtnBdNextPt()
{
	++g_AutoDbDb_A.m_nCurDieBonded;
	MoveToBdPt();
}

void DlgMainUiDebug::OnBnClickedBtnBdPrepFd()
{
	if (!g_ProgDataBd.m_bEnableFd)
	{
		return;
	}

	g_AutoDbDb_A.m_nCurFdBonded -= 1;
	if (g_AutoDbDb_A.m_nCurFdBonded < 1)
	{
		g_AutoDbDb_A.m_nCurFdBonded = g_ProgDataBd.m_iTTFd;
		g_AutoDbDb_A.m_nCurDieBonded -= 1;
		if (g_AutoDbDb_A.m_nCurDieBonded < 1)
		{
			g_AutoDbDb_A.m_nCurGroupBonded -= 1;
			if (g_AutoDbDb_A.m_nCurGroupBonded < 1)
			{
				g_AutoDbDb_A.m_nCurGroupBonded = 1;
				g_AutoDbDb_A.m_nCurDieBonded = 1;
				g_AutoDbDb_A.m_nCurFdBonded = 1;
			}
			else
			{
				g_AutoDbDb_A.m_nCurDieBonded = g_ProgDataBd.GetPosTotal();
			}
		}
	}
	MoveToBdPt();
}

void DlgMainUiDebug::OnBnClickedBtnBdNextFd()
{
	if (!g_ProgDataBd.m_bEnableFd)
	{
		return;
	}

	g_AutoDbDb_A.m_nCurFdBonded += 1;
	if (g_AutoDbDb_A.m_nCurFdBonded > g_ProgDataBd.m_iTTFd)
	{
		g_AutoDbDb_A.m_nCurFdBonded = 1;
		g_AutoDbDb_A.m_nCurDieBonded += 1;
		if (g_AutoDbDb_A.m_nCurDieBonded > g_ProgDataBd.GetPosTotal())
		{
			g_AutoDbDb_A.m_nCurGroupBonded += 1;
			if (g_AutoDbDb_A.m_nCurGroupBonded > g_ProgDataBd.GetGroupTotal())
			{
				g_AutoDbDb_A.m_nCurGroupBonded = g_ProgDataBd.GetGroupTotal();
				g_AutoDbDb_A.m_nCurDieBonded = g_ProgDataBd.GetPosTotal();
			}
			else
			{
				g_AutoDbDb_A.m_nCurDieBonded = 1;
			}
		}
	}

	MoveToBdPt();
}

void DlgMainUiDebug::MoveToBdPt()
{
	if (g_ProgDataBd.GetPosTotal() <= 0)
	{
		g_AutoDbDb_A.m_nCurFdBonded = 1;
		g_AutoDbDb_A.m_nCurDieBonded = 1;
		g_AutoDbDb_A.m_nCurGroupBonded = 1;
		g_UserMsgBox.ShowUserMsgBox(MSG_NoWHProgData);
		return;
	}
	if (g_AutoDbDb_A.m_nCurFdBonded > g_ProgDataBd.m_iTTFd)
	{
		g_AutoDbDb_A.m_nCurFdBonded = g_ProgDataBd.m_iTTFd;
	}
	if (g_AutoDbDb_A.m_nCurFdBonded < 1)
	{
		g_AutoDbDb_A.m_nCurFdBonded = 1;
	}
	if (g_AutoDbDb_A.m_nCurDieBonded < 1)
	{
		g_AutoDbDb_A.m_nCurGroupBonded--;
		if (g_AutoDbDb_A.m_nCurGroupBonded >= 1)
		{
			g_AutoDbDb_A.m_nCurDieBonded = g_ProgDataBd.GetPosTotal();
		}
		else
		{
			g_AutoDbDb_A.m_nCurDieBonded = 1;
		}
	}
	if (g_AutoDbDb_A.m_nCurDieBonded > g_ProgDataBd.GetPosTotal())
	{
		g_AutoDbDb_A.m_nCurGroupBonded++;
		if (g_AutoDbDb_A.m_nCurGroupBonded <= g_ProgDataBd.GetGroupTotal())
		{
			g_AutoDbDb_A.m_nCurDieBonded = 1;
		}
		else
		{
			g_AutoDbDb_A.m_nCurDieBonded = g_ProgDataBd.GetPosTotal();
		}

	}
	if (g_AutoDbDb_A.m_nCurGroupBonded < 1)
	{
		g_AutoDbDb_A.m_nCurGroupBonded = 1;
	}
	if (g_AutoDbDb_A.m_nCurGroupBonded > g_ProgDataBd.GetGroupTotal())
	{
		g_AutoDbDb_A.m_nCurGroupBonded = g_ProgDataBd.GetGroupTotal();
	}
	ManualRefresh();

	d_run.pMtrBdZ->MoveAbs(0);
	d_run.pMtrBdZ->WaitStop();

	int x, y;
	g_ProgDataBd.GetPos(g_AutoDbDb_A.m_nCurGroupBonded, g_AutoDbDb_A.m_nCurDieBonded, x, y);
	g_Log.LogShow2("当前组群:%d,当前点位:%d，x坐标:%d,y坐标:%d",
		g_AutoDbDb_A.m_nCurGroupBonded, g_AutoDbDb_A.m_nCurDieBonded, x, y);

	x += g_ProgDataBd.m_iBdOffX;
	y += g_ProgDataBd.m_iBdOffY;

	double mmx, mmy;
	int Fdx = 0, Fdy = 0;
	if (g_ProgDataBd.m_bEnableFd)
	{
		g_ProgDataBd.GetFdPos(g_AutoDbDb_A.m_nCurFdBonded, mmx, mmy);
		Fdx = d_run.pMtrWHX->MmToPulse(mmx);
		Fdy = d_run.pMtrWHY->MmToPulse(mmy);
	}

	d_run.pMtrWHX->MoveAbs(x + Fdx);
	d_run.pMtrWHY->MoveAbs(y + Fdy);
	d_run.pMtrWHX->WaitStop();
	d_run.pMtrWHY->WaitStop();
}

void DlgMainUiDebug::MoveToBdPt_B()
{
	if (g_ProgDataBd_B.GetPosTotal() <= 0)
	{
		g_AutoDbDb_B.m_nCurFdBonded = 1;
		g_AutoDbDb_B.m_nCurDieBonded = 1;
		g_AutoDbDb_B.m_nCurGroupBonded = 1;
		g_UserMsgBox.ShowUserMsgBox("固晶没有编程");
		return;
	}
	if (g_AutoDbDb_B.m_nCurFdBonded > g_ProgDataBd_B.m_iTTFd)
	{
		g_AutoDbDb_B.m_nCurFdBonded = g_ProgDataBd_B.m_iTTFd;
	}
	if (g_AutoDbDb_B.m_nCurFdBonded < 1)
	{
		g_AutoDbDb_B.m_nCurFdBonded = 1;
	}
	if (g_AutoDbDb_B.m_nCurDieBonded < 1)
	{
		g_AutoDbDb_B.m_nCurGroupBonded--;
		if (g_AutoDbDb_B.m_nCurGroupBonded >= 1)
		{
			g_AutoDbDb_B.m_nCurDieBonded = g_ProgDataBd_B.GetPosTotal();
		}
		else
		{
			g_AutoDbDb_B.m_nCurDieBonded = 1;
		}
	}
	if (g_AutoDbDb_B.m_nCurDieBonded > g_ProgDataBd_B.GetPosTotal())
	{
		g_AutoDbDb_B.m_nCurGroupBonded++;
		if (g_AutoDbDb_B.m_nCurGroupBonded <= g_ProgDataBd_B.GetGroupTotal())
		{
			g_AutoDbDb_B.m_nCurDieBonded = 1;
		}
		else
		{
			g_AutoDbDb_B.m_nCurDieBonded = g_ProgDataBd_B.GetPosTotal();
		}

	}
	if (g_AutoDbDb_B.m_nCurGroupBonded < 1)
	{
		g_AutoDbDb_B.m_nCurGroupBonded = 1;
	}
	if (g_AutoDbDb_B.m_nCurGroupBonded > g_ProgDataBd_B.GetGroupTotal())
	{
		g_AutoDbDb_B.m_nCurGroupBonded = g_ProgDataBd_B.GetGroupTotal();
	}
	ManualRefresh();

	d_run.pMtrBdZ_B->MoveAbs(0);
	d_run.pMtrBdZ_B->WaitStop();

	int x, y;
	g_ProgDataBd_B.GetPos(g_AutoDbDb_B.m_nCurGroupBonded, g_AutoDbDb_B.m_nCurDieBonded, x, y);
	g_Log.LogShow2("当前组群:%d,当前点位:%d，x#坐标:%d,y#坐标:%d",
		g_AutoDbDb_B.m_nCurGroupBonded, g_AutoDbDb_B.m_nCurDieBonded, x, y);

	x += g_ProgDataBd_B.m_iBdOffX;
	y += g_ProgDataBd_B.m_iBdOffY;

	double mmx, mmy;
	int Fdx = 0, Fdy = 0;
	if (g_ProgDataBd_B.m_bEnableFd)
	{
		g_ProgDataBd_B.GetFdPos(g_AutoDbDb_B.m_nCurFdBonded, mmx, mmy);
		Fdx = d_run.pMtrWHX_B->MmToPulse(mmx);
		Fdy = d_run.pMtrWHY_B->MmToPulse(mmy);
	}

	d_run.pMtrWHX_B->MoveAbs(x + Fdx);
	d_run.pMtrWHY_B->MoveAbs(y + Fdy);
	d_run.pMtrWHX_B->WaitStop();
	d_run.pMtrWHY_B->WaitStop();
}

void DlgMainUiDebug::MoveToEpPt()
{
	d_run.EpzMvSafePos();
	//d_run.EpxyMoveToBasePos();

	g_AutoEp.EpxyOffset(m_iEpCenterSel);

	if (g_ProgDataEp.GetPosTotal() <= 0)
	{
		g_AllFlag.m_iEpCurGrp = 1;
		g_AllFlag.m_iEpCurPt = 1;
		g_AllFlag.m_iEpCurFd = 1;
		g_UserMsgBox.ShowUserMsgBox(MSG_NoEPProgData);
		return;
	}

	if (g_AllFlag.m_iEpCurFd > g_ProgDataEp.m_iTTFd)
	{
		g_AllFlag.m_iEpCurFd = g_ProgDataEp.m_iTTFd;
	}
	if (g_AllFlag.m_iEpCurFd < 1)
	{
		g_AllFlag.m_iEpCurFd = 1;
	}
	if (g_AllFlag.m_iEpCurPt < 1)
	{
		g_AllFlag.m_iEpCurGrp--;
		if (g_AllFlag.m_iEpCurGrp >= 1)
		{
			g_AllFlag.m_iEpCurPt = g_ProgDataEp.GetPosTotal();
		}
		else
		{
			g_AllFlag.m_iEpCurGrp = 1;
			g_AllFlag.m_iEpCurPt = 1;
		}
	}
	if (g_AllFlag.m_iEpCurPt > g_ProgDataEp.GetPosTotal())
	{
		g_AllFlag.m_iEpCurGrp++;
		g_AllFlag.m_iEpCurPt = 1;
		if (g_AllFlag.m_iEpCurGrp > g_ProgDataEp.GetGroupTotal())
		{
			g_AllFlag.m_iEpCurPt = g_ProgDataEp.GetPosTotal();
		}
	}
	if (g_AllFlag.m_iEpCurGrp < 1)
	{
		g_AllFlag.m_iEpCurGrp = 1;
	}
	if (g_AllFlag.m_iEpCurGrp > g_ProgDataEp.GetGroupTotal())
	{
		g_AllFlag.m_iEpCurGrp = g_ProgDataEp.GetGroupTotal();
	}
	//ManualRefresh();

	int x, y;
	g_ProgDataEp.GetPos(g_AllFlag.m_iEpCurGrp, g_AllFlag.m_iEpCurPt, x, y);
	//g_Log.LogShow2("点胶台移动到当前点位：x = %d, y = %d\n",x,y);
	if (1 == m_iEpCenterSel)// 点胶头为中心
	{
		x += d_run.pMtrEpTabX->MmToPulse(g_Ins.GetParaF(eCCD_EP1, eOFFSETX));// 载台点胶补偿
		y += d_run.pMtrEpTabY->MmToPulse(g_Ins.GetParaF(eCCD_EP1, eOFFSETY));
		x += g_ProgDataEp.m_iBdOffX;
		y += g_ProgDataEp.m_iBdOffY;
	}

	double mmx, mmy;
	int Fdx = 0, Fdy = 0;
	if (g_ProgDataEp.m_bEnableFd)
	{
		g_ProgDataEp.GetFdPos(g_AllFlag.m_iEpCurFd, mmx, mmy);
		Fdx = d_run.pMtrEpTabX->MmToPulse(mmx);
		Fdy = d_run.pMtrEpTabY->MmToPulse(mmy);
	}

	d_run.pMtrEpTabX->MoveAbs(x + Fdx);
	d_run.pMtrEpTabY->MoveAbs(y + Fdy);

	d_run.pMtrEpTabX->WaitStop();
	d_run.pMtrEpTabY->WaitStop();
}

LRESULT DlgMainUiDebug::OnEndEdit(WPARAM wp, LPARAM lp)
{
	UINT iID = wp;
	switch (iID)
	{
	case IDC_EDIT_CUR_EP_GRP:
		g_AllFlag.m_iEpCurGrp = m_EditCurEpGrp.GetNval();
		MoveToEpPt();
		break;
	case IDC_EDIT_CUR_EP_PT:
		g_AllFlag.m_iEpCurPt = m_EditCurEpPt.GetNval();
		MoveToEpPt();
		break;
	case IDC_EDIT_CUR_EP_FD:
		g_AllFlag.m_iEpCurFd = m_EditCurEpFd.GetNval();
		MoveToEpPt();
		break;
	case IDC_EDIT_CUR_BD_GRP:
		g_AutoDbDb_A.m_nCurGroupBonded = m_EditCurBdGrp.GetNval();
		MoveToBdPt();
		break;
	case IDC_EDIT_CUR_BD_PT:
		g_AutoDbDb_A.m_nCurDieBonded = m_EditCurBdPt.GetNval();
		MoveToBdPt();
		break;
	case IDC_EDIT_CUR_BD_FD:
		g_AutoDbDb_A.m_nCurFdBonded = m_EditCurBdFd.GetNval();
		MoveToBdPt();
		break;
	case IDC_EDIT_CUR_BD_GRP2:
		g_AutoDbDb_B.m_nCurGroupBonded = m_EditCurBdGrp_B.GetNval();
		MoveToBdPt_B();
		break;
	case IDC_EDIT_CUR_BD_PT2:
		g_AutoDbDb_B.m_nCurDieBonded = m_EditCurBdPt_B.GetNval();
		MoveToBdPt_B();
		break;
	case IDC_EDIT_CUR_BD_FD2:
		g_AutoDbDb_B.m_nCurFdBonded = m_EditCurBdFd_B.GetNval();
		MoveToBdPt_B();
		break;
	}

	ManualRefresh();
	return 0;
}

void DlgMainUiDebug::OnBnClickedBtnEpPrpeGrp()
{
	--g_AllFlag.m_iEpCurGrp;
	g_AllFlag.m_iEpCurPt = 1;
	MoveToEpPt();
}


void DlgMainUiDebug::OnBnClickedBtnEpNextGrp()
{
	++g_AllFlag.m_iEpCurGrp;
	g_AllFlag.m_iEpCurPt = 1;
	MoveToEpPt();
}


void DlgMainUiDebug::OnBnClickedBtnEpPrepPt()
{
	--g_AllFlag.m_iEpCurPt;

	MoveToEpPt();
}


void DlgMainUiDebug::OnBnClickedBtnEpNextPt()
{
	++g_AllFlag.m_iEpCurPt;
	MoveToEpPt();
}


void DlgMainUiDebug::OnBnClickedBtnEpPrepFd()
{
	if (!g_ProgDataEp.m_bEnableFd)
	{
		return;
	}

	g_AllFlag.m_iEpCurFd -= 1;
	if (g_AllFlag.m_iEpCurFd < 1)
	{
		g_AllFlag.m_iEpCurFd = g_ProgDataEp.m_iTTFd;
		g_AllFlag.m_iEpCurPt -= 1;
		if (g_AllFlag.m_iEpCurPt < 1)
		{
			g_AllFlag.m_iEpCurGrp -= 1;
			if (g_AllFlag.m_iEpCurGrp < 1)
			{
				g_AllFlag.m_iEpCurGrp = 1;
				g_AllFlag.m_iEpCurPt = 1;
				g_AllFlag.m_iEpCurFd = 1;
			}
			else
			{
				g_AllFlag.m_iEpCurPt = g_ProgDataEp.GetPosTotal();
			}
		}
	}
	MoveToEpPt();
}

void DlgMainUiDebug::OnBnClickedBtnEpNextFd()
{

	d_run.EpzMvSafePos();
	d_run.EpxyMoveToBasePos();//保证相机在基准位置

	int nX, nY;
	g_ProgDataEp.GetPos(1, 1, nX, nY);

	g_Log.LogShow2("点胶台移动x = %d, y = %d\n", nX, nY);
	d_run.pMtrEpTabX->MoveAbs(nX);
	d_run.pMtrEpTabY->MoveAbs(nY);
	d_run.pMtrEpTabX->WaitStop();
	d_run.pMtrEpTabY->WaitStop();

	Sleep(g_MachDat.GetPara(MACH_WH_CCD_DELAY));
	double ratex2 = g_Ins.GetParaF(eCCD_EP1, eCAL_RESULT_RX_EP);
	double ratey2 = g_Ins.GetParaF(eCCD_EP1, eCAL_RESULT_RY_EP);
	double rateXDir2 = g_Ins.GetParaF(eCCD_EP1, eCAL_RX_DIR_EP) > 0 ? 1.0 : -1.0;
	double rateYDir2 = g_Ins.GetParaF(eCCD_EP1, eCAL_RY_DIR_EP) > 0 ? 1.0 : -1.0;

	//g_ProgDataEp.GetAdjPos(g_AllFlag.m_iEpCurGrp, g_AllFlag.m_iEpCurPt, x, y);
	//double xpos = d_run.pMtrEPX2->GetPosMm();
	//double ypos = d_run.pMtrEPY2->GetPosMm();

	Sleep(g_MachDat.GetPara(MACH_WH_CCD_DELAY));
	g_Ins.SoftTrig(eCCD_EP1);
	g_Ins.SoftTrig(eCCD_EP1);
	g_Ins.WaitImageOk(eCCD_EP1);
	g_Ins.DoSerach(eCCD_EP1, ePR_PT);

	double xx = 0;
	double yy = 0;
	double score, x, y, angle, time;

	g_Ins.GetResult(eCCD_EP1, ePR_PT, &score, &x, &y, &angle, &time);

	g_Log.LogShow2("识别分数=%.1f,偏移 x = %.2f, y = %.2f\n", score, x, y);
	g_Log.LogShow2("比列 ratex = %.6f, ratey = %.6f\n", ratex2, ratey2);


	xx = x * ratex2 * rateXDir2;
	yy = y * ratey2 * rateYDir2;
	g_Log.LogShow2("计算实际偏移位置 xx = %d, yy = %d", d_run.pMtrEPX1->MmToPulse(xx), d_run.pMtrEPY1->MmToPulse(yy));

	//xx += d_run.pMtrEPX2->PulseToMm(g_MachDat.GetPara(MACH_F_EP2_X_READY_POS));
	//yy += d_run.pMtrEPY2->PulseToMm(g_MachDat.GetPara(MACH_F_EP2_Y_READY_POS));
	//d_run.pMtrEPX2->MoveAbs(d_run.pMtrEPX2->MmToPulse(xx));
	//d_run.pMtrEPY2->MoveAbs(d_run.pMtrEPY2->MmToPulse(yy));

	int nPulseX = g_MachDat.GetPara(MACH_F_EP1_X_READY_POS) + d_run.pMtrEPX1->MmToPulse(xx);
	int nPulseY = g_MachDat.GetPara(MACH_F_EP1_Y_READY_POS) + d_run.pMtrEPY1->MmToPulse(yy);
	d_run.pMtrEPX1->MoveAbs(nPulseX);
	d_run.pMtrEPY1->MoveAbs(nPulseY);

	g_Log.LogShow2("计算最终移动位置 xx = %d, yy = %d", nPulseX, nPulseY);

	return;


	if (!g_ProgDataEp.m_bEnableFd)
	{
		return;
	}

	g_AllFlag.m_iEpCurFd += 1;
	if (g_AllFlag.m_iEpCurFd > g_ProgDataEp.m_iTTFd)
	{
		g_AllFlag.m_iEpCurFd = 1;
		g_AllFlag.m_iEpCurPt += 1;
		if (g_AllFlag.m_iEpCurPt > g_ProgDataEp.GetPosTotal())
		{
			g_AllFlag.m_iEpCurGrp += 1;
			if (g_AllFlag.m_iEpCurGrp > g_ProgDataEp.GetGroupTotal())
			{
				g_AllFlag.m_iEpCurGrp = g_ProgDataEp.GetGroupTotal();
				g_AllFlag.m_iEpCurPt = g_ProgDataEp.GetPosTotal();
			}
			else
			{
				g_AllFlag.m_iEpCurPt = 1;
			}
		}
	}

	MoveToEpPt();
}


void DlgMainUiDebug::OnBnClickedBtnSingleEp()
{
	if (!d_run.Get_AllReadOk()) return;
	if (!g_AllFlag.m_bEpTabReady)
	{
		g_UserMsgBox.ShowUserMsgBox(MSG_EPNoStripRefuse, OK_YEW);
		return;
	}
	if (g_ProgDataEp.GetPosTotal() == 0)
	{
		g_UserMsgBox.ShowUserMsgBox(MSG_NoEPProgData, OK_RED);
		return;
	}

	if (g_AllFlag.m_bEpOk)
	{
		g_UserMsgBox.ShowUserMsgBox(MSG_EPFinished, OK_YEW);
		return;
	}

	if (g_AllFlag.m_iEpCurPt > g_ProgDataEp.GetPosTotal() || g_AllFlag.m_iEpCurGrp > g_ProgDataEp.GetGroupTotal())
	{
		++g_AllFlag.m_iEpCurGrp;
		g_AllFlag.m_iEpCurPt = 1;
		if (g_AllFlag.m_iEpCurGrp > g_ProgDataEp.GetGroupTotal())
		{
			g_UserMsgBox.ShowUserMsgBox(MSG_EPFinished, OK_YEW);
			return;
		}

	}
	m_iSingleDebug = BtnSingleEp_THRID;
	AfxBeginThread(DebugThreadStartSingle, this);
}


void DlgMainUiDebug::OnBnClickedBtnEpAuto()
{
	// 点胶连续
	if (!d_run.Get_AllReadOk()) return;

	if (!g_AllFlag.m_bEpTabReady)
	{
		g_UserMsgBox.ShowUserMsgBox("点胶台没料！", OK_YEW);
		return;
	}
	if (g_ProgDataEp.GetPosTotal() == 0)
	{
		g_UserMsgBox.ShowUserMsgBox(MSG_NoEPProgData, OK_RED);
		return;
	}
	if (g_AllFlag.m_bEpOk)
	{
		g_UserMsgBox.ShowUserMsgBox(MSG_EPFinished, OK_YEW);
		return;
	}
	if (g_AllFlag.m_iEpCurPt > g_ProgDataEp.GetPosTotal() || g_AllFlag.m_iEpCurGrp > g_ProgDataEp.GetGroupTotal())
	{
		++g_AllFlag.m_iEpCurGrp;
		g_AllFlag.m_iEpCurPt = 1;
		if (g_AllFlag.m_iEpCurGrp > g_ProgDataEp.GetGroupTotal())
		{
			g_UserMsgBox.ShowUserMsgBox(MSG_EPFinished, OK_YEW);
			return;
		}
	}

	m_iSingleDebug = BtnEpAuto_THRID;
	AfxBeginThread(DebugThreadStartSingle, this);
}


void DlgMainUiDebug::OnBnClickedChkEptabReady()
{
	g_AllFlag.m_bEpTabReady = IsDlgButtonChecked(IDC_CHK_EPTAB_READY);
	g_AutoEp.ResetAdj();
	if (g_AllFlag.m_bEpTabReady)
	{
		d_run.pOutBit[OUT_EPTABLE_VAC]->On();
	}
	else
	{
		d_run.pOutBit[OUT_EPTABLE_VAC]->Off();
	}

}


void DlgMainUiDebug::OnBnClickedChkEpOk()
{
	g_AllFlag.m_bEpOk = IsDlgButtonChecked(IDC_CHK_EP_OK);
	if (!g_AllFlag.m_bEpOk)
	{
		g_AllFlag.m_iEpCurGrp = 1;
		g_AllFlag.m_iEpCurPt = 1;
		g_AllFlag.m_iEpCurFd = 1;
		g_AutoEp.ResetAdj();
		//ManualRefresh();
	}
}


void DlgMainUiDebug::OnBnClickedChkEpTrig()
{
	d_run.pMtrEpTabX->MoveAbs(g_MachDat.GetPara(MACH_EPTAB_TRIP_POS_X));
	d_run.pMtrEpTabY->MoveAbs(g_MachDat.GetPara(MACH_EPTAB_TRIP_POS_Y));
	d_run.pMtrEpTabX->WaitStop();
	d_run.pMtrEpTabY->WaitStop();

	if (IsDlgButtonChecked(IDC_CHK_EP_TRIG))
	{
		d_run.pOutBit[OUT_EP1_TRIG]->On();
		d_run.pOutBit[OUT_EP2_TRIG]->On();
	}
	else
	{
		d_run.pOutBit[OUT_EP1_TRIG]->Off();
		d_run.pOutBit[OUT_EP2_TRIG]->Off();
	}
}


void DlgMainUiDebug::OnBnClickedBtnEptabTrigpos()
{

	if (!d_run.Get_AllReadOk())	return;
	d_run.pMtrEpTabX->MoveAbs(g_MachDat.GetPara(MACH_EPTAB_TRIP_POS_X));
	d_run.pMtrEpTabY->MoveAbs(g_MachDat.GetPara(MACH_EPTAB_TRIP_POS_Y));
	d_run.pMtrEpTabX->WaitStop();
	d_run.pMtrEpTabY->WaitStop();
}


void DlgMainUiDebug::OnBnClickedBtnEpTest()
{

	d_run.pMtrEPZ1->MoveAbs(g_MachDat.GetPara(MACH_EP_Z_EP_POS));
	d_run.pMtrEPZ1->WaitStop();
	//...点胶ON
	d_run.pOutBit[OUT_EP1_TRIG]->On();

	Sleep(g_MachDat.GetPara(MACH_EP_EP_DELAY));
	//...OFF
	d_run.pOutBit[OUT_EP1_TRIG]->Off();

	Sleep(g_MachDat.GetPara(MACH_EP_AFTER_EP_DELAY));

	d_run.pMtrEPZ1->MoveAbs(g_MachDat.GetPara(MACH_EP1_Z_READY_POS));
	//d_run.pMtrEPZ2->MoveAbs(g_MachDat.GetPara(MACH_EP2_Z_READY_POS));
	d_run.pMtrEPZ1->WaitStop();
	//d_run.pMtrEPZ2->WaitStop();



	if (g_AutoDbDb_A.m_iBdCycle != 0)
	{
		double uph = 3600 / (g_AutoDbDb_A.m_iBdCycle * 1.0);
		CString str;
		str.Format("%.2f", uph);
		GetDlgItem(IDC_EDIT_BD_UPH)->SetWindowText(str);
	}
	else
	{
		GetDlgItem(IDC_EDIT_BD_UPH)->SetWindowText("0");
	}
	double uph = 3600 / (g_AutoDbDb_B.m_iBdCycle * 1.0);
}


