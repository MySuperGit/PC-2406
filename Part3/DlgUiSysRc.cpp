// DlgUiSysRc.cpp: 实现文件
//

#include "stdafx.h"
#include "IC_Bond.h"
#include "DlgUiSysRc.h"
#include "afxdialogex.h"


// DlgUiSysRc 对话框

IMPLEMENT_DYNAMIC(DlgUiSysRc, CDialogBasEx)

DlgUiSysRc::DlgUiSysRc(CWnd* pParent /*=nullptr*/)
	: CDialogBasEx(IDD_UIDLG_SYS_RC, pParent)
{

}

DlgUiSysRc::~DlgUiSysRc()
{
	if (m_pAllBtn)
	{
		delete[] m_pAllBtn;
	}
}

void DlgUiSysRc::DoDataExchange(CDataExchange* pDX)
{
	CDialogBasEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(DlgUiSysRc, CDialogBasEx)
	ON_WM_SHOWWINDOW()
	ON_BN_CLICKED(IDC_GET_RC_READY_Z_POS, &DlgUiSysRc::OnBnClickedGetRcReadyZPos)
	ON_BN_CLICKED(IDC_MV_RC_READY_Z_POS, &DlgUiSysRc::OnBnClickedMvRcReadyZPos)
	ON_BN_CLICKED(IDC_GET_RC_READY_Y_POS, &DlgUiSysRc::OnBnClickedGetRcReadyYPos)
	ON_BN_CLICKED(IDC_MV_RC_READY_Y_POS, &DlgUiSysRc::OnBnClickedMvRcReadyYPos)
	ON_BN_CLICKED(IDC_GET_RC_PK_Y_POS, &DlgUiSysRc::OnBnClickedGetRcPkYPos)
	ON_BN_CLICKED(IDC_MV_RC_PK_Y_POS, &DlgUiSysRc::OnBnClickedMvRcPkYPos)
	ON_BN_CLICKED(IDC_MV_RC_PK_Z_POS, &DlgUiSysRc::OnBnClickedMvRcPkZPos)
	ON_BN_CLICKED(IDC_GET_RC_PK_Z_POS, &DlgUiSysRc::OnBnClickedGetRcPkZPos)
	ON_BN_CLICKED(IDC_GET_RC_BD_X_POS, &DlgUiSysRc::OnBnClickedGetRcBdXPos)
	ON_BN_CLICKED(IDC_MV_RC_BD_X_POS, &DlgUiSysRc::OnBnClickedMvRcBdXPos)
	ON_BN_CLICKED(IDC_GET_RC_BD_Y_POS, &DlgUiSysRc::OnBnClickedGetRcBdYPos)
	ON_BN_CLICKED(IDC_MV_RC_BD_Y_POS, &DlgUiSysRc::OnBnClickedMvRcBdYPos)
	ON_BN_CLICKED(IDC_GET_RC_BD_Z_POS, &DlgUiSysRc::OnBnClickedGetRcBdZPos)
	ON_BN_CLICKED(IDC_MV_RC_BD_Z_POS, &DlgUiSysRc::OnBnClickedMvRcBdZPos)
	ON_BN_CLICKED(IDC_GET_RC_CLEAR_Y_POS, &DlgUiSysRc::OnBnClickedGetRcClearYPos)
	ON_BN_CLICKED(IDC_MV_RC_CLEAR_Y_POS, &DlgUiSysRc::OnBnClickedMvRcClearYPos)
	ON_BN_CLICKED(IDC_MV_RCTAB_IN_POS, &DlgUiSysRc::OnBnClickedMvRctabInPos)
	ON_BN_CLICKED(IDC_GET_RCTAB_PREP_OUT_POS, &DlgUiSysRc::OnBnClickedGetRctabPrepOutPos)
	ON_BN_CLICKED(IDC_MV_RCTAB_PREP_OUT_POS, &DlgUiSysRc::OnBnClickedMvRctabPrepOutPos)
	ON_BN_CLICKED(IDC_GET_RCTAB_OUT_POS, &DlgUiSysRc::OnBnClickedGetRctabOutPos)
	ON_BN_CLICKED(IDC_MV_RCTAB_OUT_POS, &DlgUiSysRc::OnBnClickedMvRctabOutPos)
	ON_BN_CLICKED(IDC_GET_SEND_RC_X_POS, &DlgUiSysRc::OnBnClickedGetSendRcXPos)
	ON_BN_CLICKED(IDC_MV_SEND_RC_X_POS, &DlgUiSysRc::OnBnClickedMvSendRcXPos)
	ON_BN_CLICKED(IDC_GET_CUT_RC_READY_Z_POS, &DlgUiSysRc::OnBnClickedGetCutRcReadyZPos)
	ON_BN_CLICKED(IDC_MV_CUT_RC_READY_Z_POS, &DlgUiSysRc::OnBnClickedMvCutRcReadyZPos)
	ON_BN_CLICKED(IDC_GET_CUT_RC_PREP_CUT_Z_POS, &DlgUiSysRc::OnBnClickedGetCutRcPrepCutZPos)
	ON_BN_CLICKED(IDC_MV_CUT_RC_PREP_CUT_Z_POS, &DlgUiSysRc::OnBnClickedMvCutRcPrepCutZPos)
	ON_BN_CLICKED(IDC_GET_CUT_RC_CUT_Z_POS, &DlgUiSysRc::OnBnClickedGetCutRcCutZPos)
	ON_BN_CLICKED(IDC_MV_CUT_RC_CUT_Z_POS, &DlgUiSysRc::OnBnClickedMvCutRcCutZPos)
	ON_BN_CLICKED(IDC_GET_RCTAB_IN_POS, &DlgUiSysRc::OnBnClickedGetRctabInPos)
	ON_BN_CLICKED(IDC_GET_RC_PK_Y_POS2, &DlgUiSysRc::OnBnClickedGetRcPkYPos2)
	ON_BN_CLICKED(IDC_MV_RC_PK_Y_POS2, &DlgUiSysRc::OnBnClickedMvRcPkYPos2)
	ON_BN_CLICKED(IDC_GET_RC_PK_Z_POS2, &DlgUiSysRc::OnBnClickedGetRcPkZPos2)
	ON_BN_CLICKED(IDC_MV_RC_PK_Z_POS2, &DlgUiSysRc::OnBnClickedMvRcPkZPos2)
	ON_BN_CLICKED(IDC_GET_CUT_RC_CUT_Z_POS2, &DlgUiSysRc::OnBnClickedGetCutRcCutZPos2)
	ON_BN_CLICKED(IDC_MV_CUT_RC_CUT_Z_POS2, &DlgUiSysRc::OnBnClickedMvCutRcCutZPos2)
	ON_BN_CLICKED(IDC_GET_SEND_RC_START_X_POS, &DlgUiSysRc::OnBnClickedGetSendRcStartXPos)
	ON_BN_CLICKED(IDC_MV_SEND_RC_START_X_POS, &DlgUiSysRc::OnBnClickedMvSendRcStartXPos)
	ON_BN_CLICKED(IDC_GET_SEND_RC_END_X_POS, &DlgUiSysRc::OnBnClickedGetSendRcEndXPos)
	ON_BN_CLICKED(IDC_MV_SEND_RC_END_X_POS, &DlgUiSysRc::OnBnClickedMvSendRcEndXPos)
	ON_BN_CLICKED(IDC_BTN_CAL_SEND_RC_DIST, &DlgUiSysRc::OnBnClickedBtnCalSendRcDist)
	ON_BN_CLICKED(IDC_GET_RC_BD_PREP_Z_POS, &DlgUiSysRc::OnBnClickedGetRcBdPrepZPos)
	ON_BN_CLICKED(IDC_MV_RC_BD_PREP_Z_POS, &DlgUiSysRc::OnBnClickedMvRcBdPrepZPos)
	ON_BN_CLICKED(IDC_GET_RCTAB_Y_IN_POS, &DlgUiSysRc::OnBnClickedGetRctabYInPos)
	ON_BN_CLICKED(IDC_MV_RCTAB_Y_IN_POS, &DlgUiSysRc::OnBnClickedMvRctabYInPos)
	ON_BN_CLICKED(IDC_GET_RCTAB_Y_PREP_OUT_POS, &DlgUiSysRc::OnBnClickedGetRctabYPrepOutPos)
	ON_BN_CLICKED(IDC_MV_RCTAB_Y_PREP_OUT_POS, &DlgUiSysRc::OnBnClickedMvRctabYPrepOutPos)
	ON_BN_CLICKED(IDC_GET_RCTAB_Y_OUT_POS, &DlgUiSysRc::OnBnClickedGetRctabYOutPos)
	ON_BN_CLICKED(IDC_MV_RCTAB_Y_OUT_POS, &DlgUiSysRc::OnBnClickedMvRctabYOutPos)
	ON_BN_CLICKED(IDC_GET_RCTAB_X_PREP_IN_POS, &DlgUiSysRc::OnBnClickedGetRctabXPrepInPos)
	ON_BN_CLICKED(IDC_MV_RCTAB_X_PREP_IN_POS, &DlgUiSysRc::OnBnClickedMvRctabXPrepInPos)
	ON_BN_CLICKED(IDC_GET_RCTAB_Y_PREP_IN_POS, &DlgUiSysRc::OnBnClickedGetRctabYPrepInPos)
	ON_BN_CLICKED(IDC_MV_RCTAB_Y_PREP_IN_POS, &DlgUiSysRc::OnBnClickedMvRctabYPrepInPos)
	ON_BN_CLICKED(IDC_GET_SEND_RC_END_X_POS2, &DlgUiSysRc::OnBnClickedGetSendRcEndXPos2)
	ON_BN_CLICKED(IDC_MV_SEND_RC_END_X_POS2, &DlgUiSysRc::OnBnClickedMvSendRcEndXPos2)
	ON_BN_CLICKED(IDC_GET_SNED_CLAW2_PK_POS, &DlgUiSysRc::OnBnClickedGetSnedClaw2PkPos)
	ON_BN_CLICKED(IDC_MV_SNED_CLAW2_PK_POS, &DlgUiSysRc::OnBnClickedMvSnedClaw2PkPos)
	ON_BN_CLICKED(IDC_GET_SEND_CLAW2_OUT_POS, &DlgUiSysRc::OnBnClickedGetSendClaw2OutPos)
	ON_BN_CLICKED(IDC_MV_SEND_CLAW2_OUT_POS, &DlgUiSysRc::OnBnClickedMvSendClaw2OutPos)
END_MESSAGE_MAP()


// DlgUiSysRc 消息处理程序


BOOL DlgUiSysRc::OnInitDialog()
{
	CDialogBasEx::OnInitDialog();

	// TODO:  在此添加额外的初始化
	m_EditRcReadyZPos.SubclassDlgItem(IDC_EDIT_RC_READY_Z_POS,this);
	m_EditRcReadyYPos.SubclassDlgItem(IDC_EDIT_RC_READY_Y_POS,this);
	m_EditRcPkYPos.SubclassDlgItem(IDC_EDIT_RC_PK_Y_POS,this);
	m_EditRcPkZPos.SubclassDlgItem(IDC_EDIT_RC_PK_Z_POS,this);
	m_EditRcBdXPos.SubclassDlgItem(IDC_EDIT_RC_BD_X_POS,this);
	m_EditRcBdYPos.SubclassDlgItem(IDC_EDIT_RC_BD_Y_POS,this);
	m_EditRcBdZPos.SubclassDlgItem(IDC_EDIT_RC_BD_Z_POS,this);
	m_EditClearYPos.SubclassDlgItem(IDC_EDIT_RC_CLEAR_Y_POS,this);

	m_EditRcTabPrepInPos.SubclassDlgItem(IDC_EDIT_RCTAB_X_PREP_IN_POS, this);
	m_EditRcTabPrepInPos_Y.SubclassDlgItem(IDC_EDIT_RCTAB_Y_PREP_IN_POS, this);
	m_EditRcTabInPos.SubclassDlgItem(IDC_EDIT_RCTAB_IN_POS,this);
	m_EditRcTabInPos_Y.SubclassDlgItem(IDC_EDIT_RCTAB_Y_IN_POS, this);
	m_EditRcTabPrepOutPos.SubclassDlgItem(IDC_EDIT_RCTAB_PREP_OUT_POS,this);
	m_EditRcTabPrepOutPos_Y.SubclassDlgItem(IDC_EDIT_RCTAB_Y_PREP_OUT_POS, this);
	m_EditRcTabOutPos.SubclassDlgItem(IDC_EDIT_RCTAB_OUT_POS,this);
	m_EditRcTabOutPos_Y.SubclassDlgItem(IDC_EDIT_RCTAB_Y_OUT_POS, this);

	m_EditSendRcXPos.SubclassDlgItem(IDC_EDIT_SEND_RC_X_POS,this);

	m_EditCutRcReadyZPos.SubclassDlgItem(IDC_EDIT_CUT_RC_READY_Z_POS,this);
	m_EditCutRcPrepCutZPos.SubclassDlgItem(IDC_EDIT_CUT_RC_PREP_CUT_Z_POS,this);
	m_EditCutRcCutZPos.SubclassDlgItem(IDC_EDIT_CUT_RC_CUT_Z_POS,this);
	m_EditCutSpd.SubclassDlgItem(IDC_EDIT_CUT_SPD,this);
	m_EditCutLimit.SubclassDlgItem(IDC_EDIT_CUT_LIMIT, this);

	m_EditRcPkYPos2.SubclassDlgItem(IDC_EDIT_RC_PK_Y_POS2,this);
	m_EditRcPkZPos2.SubclassDlgItem(IDC_EDIT_RC_PK_Z_POS2,this);

	m_EditCutRcCutZPos2.SubclassDlgItem(IDC_EDIT_CUT_RC_CUT_Z_POS2,this);

	m_EditSendRcStartXPos.SubclassDlgItem(IDC_EDIT_SEND_RC_START_X_POS,this);
	m_EditSendRcEndXPos.SubclassDlgItem(IDC_EDIT_SEND_RC_END_X_POS,this);
	m_EditSendRcEndXPos2.SubclassDlgItem(IDC_EDIT_SEND_RC_END_X_POS2, this);
	m_EditSendRcNums.SubclassDlgItem(IDC_EDIT_SEND_RC_NUMS,this);
	m_EditSendRcDist.SubclassDlgItem(IDC_EDIT_SEND_RC_DIST,this);

	m_EditRcBdPrepZPos.SubclassDlgItem(IDC_EDIT_RC_BD_PREP_Z_POS, this);
	m_EditRcSlowSpd.SubclassDlgItem(IDC_EDIT_RC_SLOW_SPD, this);

	m_EditSendClaw2PkPos.SubclassDlgItem(IDC_EDIT_SNED_CLAW2_PK_POS, this);
	m_EditSendClaw2OutPos.SubclassDlgItem(IDC_EDIT_SEND_CLAW2_OUT_POS, this);

	int nMin = -20000000, nVal = 0, nMax = 20000000;

	m_EditSendClaw2PkPos.SetParams(nMax, nMin);
	m_EditSendClaw2OutPos.SetParams(nMax, nMin);
	m_EditRcReadyZPos.SetParams(nMax,nMin);
	m_EditRcReadyYPos.SetParams(nMax,nMin);
	m_EditRcPkYPos.SetParams(nMax,nMin);
	m_EditRcPkZPos.SetParams(nMax,nMin);
	m_EditRcBdXPos.SetParams(nMax,nMin);
	m_EditRcBdYPos.SetParams(nMax,nMin);
	m_EditRcBdZPos.SetParams(nMax,nMin);
	m_EditClearYPos.SetParams(nMax,nMin);

	m_EditRcTabPrepInPos.SetParams(nMax, nMin);
	m_EditRcTabPrepInPos_Y.SetParams(nMax, nMin);
	m_EditRcTabInPos.SetParams(nMax,nMin);
	m_EditRcTabInPos_Y.SetParams(nMax, nMin);
	m_EditRcTabPrepOutPos.SetParams(nMax,nMin);
	m_EditRcTabPrepOutPos_Y.SetParams(nMax, nMin);
	m_EditRcTabOutPos.SetParams(nMax,nMin);
	m_EditRcTabOutPos_Y.SetParams(nMax, nMin);

	m_EditSendRcXPos.SetParams(nMax,nMin);

	m_EditCutRcReadyZPos.SetParams(nMax,nMin);
	m_EditCutRcPrepCutZPos.SetParams(nMax,nMin);
	m_EditCutRcCutZPos.SetParams(nMax,nMin);
	m_EditCutSpd.SetParams(nMax,nMin);
	m_EditCutLimit.SetParams(nMax, nMin);


	m_EditRcPkYPos2.SetParams(nMax, nMin);
	m_EditRcPkZPos2.SetParams(nMax, nMin);
	m_EditCutRcCutZPos2.SetParams(nMax, nMin);
	m_EditSendRcStartXPos.SetParams(nMax, nMin);
	m_EditSendRcEndXPos.SetParams(nMax, nMin);
	m_EditSendRcEndXPos2.SetParams(nMax, nMin);
	m_EditSendRcNums.SetParams(100, 2);
	m_EditSendRcDist.SetParams(nMax, nMin);

	m_EditRcBdPrepZPos.SetParams(nMax, nMin);
	m_EditRcSlowSpd.SetParams(50, 1);


	m_VecBtnID.push_back(IDC_GET_RC_READY_Z_POS);
	m_VecBtnID.push_back(IDC_GET_RC_READY_Y_POS);
	m_VecBtnID.push_back(IDC_GET_RC_PK_Y_POS);
	m_VecBtnID.push_back(IDC_GET_RC_PK_Z_POS);
	m_VecBtnID.push_back(IDC_GET_RC_BD_X_POS);
	m_VecBtnID.push_back(IDC_GET_RC_BD_Y_POS);
	m_VecBtnID.push_back(IDC_GET_RC_BD_Z_POS);
	m_VecBtnID.push_back(IDC_GET_RC_CLEAR_Y_POS);

	m_VecBtnID.push_back(IDC_MV_RC_READY_Z_POS);
	m_VecBtnID.push_back(IDC_MV_RC_READY_Y_POS);
	m_VecBtnID.push_back(IDC_MV_RC_PK_Y_POS);
	m_VecBtnID.push_back(IDC_MV_RC_PK_Z_POS);
	m_VecBtnID.push_back(IDC_MV_RC_BD_X_POS);
	m_VecBtnID.push_back(IDC_MV_RC_BD_Y_POS);
	m_VecBtnID.push_back(IDC_MV_RC_BD_Z_POS);
	m_VecBtnID.push_back(IDC_MV_RC_CLEAR_Y_POS);

	m_VecBtnID.push_back(IDC_GET_RCTAB_X_PREP_IN_POS);
	m_VecBtnID.push_back(IDC_GET_RCTAB_Y_PREP_IN_POS);
	m_VecBtnID.push_back(IDC_GET_RCTAB_IN_POS);
	m_VecBtnID.push_back(IDC_GET_RCTAB_PREP_OUT_POS);
	m_VecBtnID.push_back(IDC_GET_RCTAB_OUT_POS);
	m_VecBtnID.push_back(IDC_GET_RCTAB_Y_IN_POS);
	m_VecBtnID.push_back(IDC_GET_RCTAB_Y_PREP_OUT_POS);
	m_VecBtnID.push_back(IDC_GET_RCTAB_Y_OUT_POS);
	m_VecBtnID.push_back(IDC_GET_SEND_RC_END_X_POS2);
	m_VecBtnID.push_back(IDC_MV_SEND_RC_END_X_POS2);
	m_VecBtnID.push_back(IDC_GET_SNED_CLAW2_PK_POS);
	m_VecBtnID.push_back(IDC_MV_SNED_CLAW2_PK_POS);
	m_VecBtnID.push_back(IDC_GET_SEND_CLAW2_OUT_POS);
	m_VecBtnID.push_back(IDC_MV_SEND_CLAW2_OUT_POS);

	m_VecBtnID.push_back(IDC_MV_RCTAB_X_PREP_IN_POS);
	m_VecBtnID.push_back(IDC_MV_RCTAB_Y_PREP_IN_POS);
	m_VecBtnID.push_back(IDC_MV_RCTAB_IN_POS);
	m_VecBtnID.push_back(IDC_MV_RCTAB_PREP_OUT_POS);
	m_VecBtnID.push_back(IDC_MV_RCTAB_OUT_POS);
	m_VecBtnID.push_back(IDC_MV_RCTAB_Y_IN_POS);
	m_VecBtnID.push_back(IDC_MV_RCTAB_Y_PREP_OUT_POS);
	m_VecBtnID.push_back(IDC_MV_RCTAB_Y_OUT_POS);

	m_VecBtnID.push_back(IDC_GET_SEND_RC_X_POS);
	m_VecBtnID.push_back(IDC_MV_SEND_RC_X_POS);

	m_VecBtnID.push_back(IDC_GET_CUT_RC_READY_Z_POS);
	m_VecBtnID.push_back(IDC_GET_CUT_RC_PREP_CUT_Z_POS);
	m_VecBtnID.push_back(IDC_GET_CUT_RC_CUT_Z_POS);

	m_VecBtnID.push_back(IDC_MV_CUT_RC_READY_Z_POS);
	m_VecBtnID.push_back(IDC_MV_CUT_RC_PREP_CUT_Z_POS);
	m_VecBtnID.push_back(IDC_MV_CUT_RC_CUT_Z_POS);

	m_VecBtnID.push_back(IDC_GET_RC_PK_Y_POS2);
	m_VecBtnID.push_back(IDC_GET_RC_PK_Z_POS2);
	m_VecBtnID.push_back(IDC_MV_RC_PK_Y_POS2);
	m_VecBtnID.push_back(IDC_MV_RC_PK_Z_POS2);

	m_VecBtnID.push_back(IDC_GET_CUT_RC_CUT_Z_POS2);
	m_VecBtnID.push_back(IDC_MV_CUT_RC_CUT_Z_POS2);

	m_VecBtnID.push_back(IDC_GET_SEND_RC_START_X_POS);
	m_VecBtnID.push_back(IDC_GET_SEND_RC_END_X_POS);
	m_VecBtnID.push_back(IDC_BTN_CAL_SEND_RC_DIST);
	m_VecBtnID.push_back(IDC_MV_SEND_RC_START_X_POS);
	m_VecBtnID.push_back(IDC_MV_SEND_RC_END_X_POS);

	m_VecBtnID.push_back(IDC_GET_RC_BD_PREP_Z_POS);
	m_VecBtnID.push_back(IDC_MV_RC_BD_PREP_Z_POS);

	m_iMaxBtn = m_VecBtnID.size();
	m_pAllBtn = new CButtonEx[m_iMaxBtn];
	for (int i = 0; i < m_iMaxBtn; i++)
	{
		m_pAllBtn[i].SubclassDlgItem(m_VecBtnID[i], this);
		//m_pAllBtn[i].MoveWindow(cx - 70 - g_WndOfSetX, y, 47, 22);
		//m_pAllBtn[i].SetButtonImage(L"res\\BoxControl_Close.png");
	}

	m_ChkDnHppkClawSyn.SubclassDlgItem(IDC_CHK_DN_HPPK_CLAW_SYN2, this);
	m_ChkDnHppkClawVac.SubclassDlgItem(IDC_CHK_DN_HPPK_CLAW_VAC2, this);

	m_ChkRcSendXSyn.SubclassDlgItem(IDC_CHK_SEND_RC_SYN, this);

	m_ChkPkRcVac.SubclassDlgItem(IDC_CHK_PK_RC_VAC, this);
	m_ChkPkRcBlow.SubclassDlgItem(IDC_CHK_PK_RC_BLOW, this);

	//m_ChkBdRcLocSyn.SubclassDlgItem(IDC_CHK_BDRC_LOC_SYN, this);

	return TRUE;  // return TRUE unless you set the focus to a control
				  // 异常: OCX 属性页应返回 FALSE
}

void DlgUiSysRc::Update_UI()
{
	int rt = g_LogIn.GetCurLogLevel();
	BOOL rt1 = FALSE;
	if (rt <= 0)
	{
		rt1 = TRUE;
	}
	rt1 = !rt1;


	GetDlgItem(IDC_GET_RC_READY_Z_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_RC_READY_Y_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_RC_PK_Y_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_RC_PK_Z_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_RC_BD_X_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_RC_BD_Y_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_RC_BD_Z_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_RC_CLEAR_Y_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_RCTAB_X_PREP_IN_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_RCTAB_Y_PREP_IN_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_RCTAB_IN_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_RCTAB_PREP_OUT_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_RCTAB_OUT_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_RCTAB_Y_IN_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_RCTAB_Y_PREP_OUT_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_RCTAB_Y_OUT_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_SEND_RC_END_X_POS2)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_SNED_CLAW2_PK_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_SEND_CLAW2_OUT_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_SEND_RC_X_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_CUT_RC_READY_Z_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_CUT_RC_PREP_CUT_Z_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_CUT_RC_CUT_Z_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_RC_PK_Y_POS2)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_RC_PK_Z_POS2)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_CUT_RC_CUT_Z_POS2)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_SEND_RC_START_X_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_SEND_RC_END_X_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_RC_BD_PREP_Z_POS)->EnableWindow(rt1);

	GetDlgItem(IDC_EDIT_RC_READY_Z_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_EDIT_RC_READY_Y_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_EDIT_RC_PK_Y_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_EDIT_RC_PK_Z_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_EDIT_RC_BD_X_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_EDIT_RC_BD_Y_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_EDIT_RC_BD_Z_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_EDIT_RC_CLEAR_Y_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_EDIT_RCTAB_X_PREP_IN_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_EDIT_RCTAB_Y_PREP_IN_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_EDIT_RCTAB_IN_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_EDIT_RCTAB_PREP_OUT_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_EDIT_RCTAB_OUT_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_EDIT_RCTAB_Y_IN_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_EDIT_RCTAB_Y_PREP_OUT_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_EDIT_RCTAB_Y_OUT_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_EDIT_SEND_RC_END_X_POS2)->EnableWindow(rt1);
	GetDlgItem(IDC_EDIT_SNED_CLAW2_PK_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_EDIT_SEND_CLAW2_OUT_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_EDIT_SEND_RC_X_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_EDIT_CUT_RC_READY_Z_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_EDIT_CUT_RC_PREP_CUT_Z_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_EDIT_CUT_RC_CUT_Z_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_EDIT_RC_PK_Y_POS2)->EnableWindow(rt1);
	GetDlgItem(IDC_EDIT_RC_PK_Z_POS2)->EnableWindow(rt1);
	GetDlgItem(IDC_EDIT_CUT_RC_CUT_Z_POS2)->EnableWindow(rt1);
	GetDlgItem(IDC_EDIT_SEND_RC_START_X_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_EDIT_SEND_RC_END_X_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_EDIT_RC_BD_PREP_Z_POS)->EnableWindow(rt1);

	GetDlgItem(IDC_EDIT_RC_SLOW_SPD)->EnableWindow(rt1);
	GetDlgItem(IDC_EDIT_SEND_RC_NUMS)->EnableWindow(rt1);
	GetDlgItem(IDC_EDIT_SEND_RC_DIST)->EnableWindow(rt1);
	GetDlgItem(IDC_EDIT_CUT_SPD)->EnableWindow(rt1);
	GetDlgItem(IDC_EDIT_CUT_LIMIT)->EnableWindow(rt1);
	

	GetDlgItem(IDC_BTN_CAL_SEND_RC_DIST)->EnableWindow(rt1);

}


void DlgUiSysRc::OnShowWindow(BOOL bShow, UINT nStatus)
{
	CDialogBasEx::OnShowWindow(bShow, nStatus);

	if (bShow)
	{
		m_EditSendClaw2PkPos.InitVal(g_MachDat.GetPara(MACH_F_SEND_CLAW2_PK_POS));
		m_EditSendClaw2OutPos.InitVal(g_MachDat.GetPara(MACH_F_SEND_CLAW2_OUT_POS));

		m_EditRcReadyZPos.InitVal(g_MachDat.GetPara(MACH_PK_RC_READY_Z_POS));
		m_EditRcReadyYPos.InitVal(g_MachDat.GetPara(MACH_RC_READY_Y_POS));
		m_EditRcPkYPos.InitVal(g_MachDat.GetPara(MACH_RC_PK_Y_POS));
		m_EditRcPkZPos.InitVal(g_MachDat.GetPara(MACH_RC_PK_Z_POS));
		m_EditRcBdXPos.InitVal(g_MachDat.GetPara(MACH_RC_BD_X_POS));
		m_EditRcBdYPos.InitVal(g_MachDat.GetPara(MACH_RC_BD_Y_POS));
		m_EditRcBdZPos.InitVal(g_MachDat.GetPara(MACH_RC_BD_Z_POS));
		m_EditClearYPos.InitVal(g_MachDat.GetPara(MACH_RC_CLEAR_Y_POS));

		m_EditRcTabPrepInPos.InitVal(g_MachDat.GetPara(MACH_RCTAB_PREP_IN_POS_X));
		m_EditRcTabPrepInPos_Y.InitVal(g_MachDat.GetPara(MACH_RCTAB_PREP_IN_POS_Y));
		m_EditRcTabInPos.InitVal(g_MachDat.GetPara(MACH_RCTAB_X_IN_POS));
		m_EditRcTabInPos_Y.InitVal(g_MachDat.GetPara(MACH_RCTAB_Y_IN_POS));
		m_EditRcTabPrepOutPos.InitVal(g_MachDat.GetPara(MACH_RCTAB_X_PREP_OUT_POS));
		m_EditRcTabPrepOutPos_Y.InitVal(g_MachDat.GetPara(MACH_RCTAB_Y_PREP_OUT_POS));
		m_EditRcTabOutPos.InitVal(g_MachDat.GetPara(MACH_RCTAB_X_OUT_POS));
		m_EditRcTabOutPos_Y.InitVal(g_MachDat.GetPara(MACH_RCTAB_Y_OUT_POS));
		

		m_EditSendRcXPos.InitVal(g_MachDat.GetPara(MACH_SEND_RC_X_POS));

		m_EditCutRcReadyZPos.InitVal(g_MachDat.GetPara(MACH_CUT_RC_READY_Z_POS));
		m_EditCutRcPrepCutZPos.InitVal(g_MachDat.GetPara(MACH_CUT_RC_PREP_CUT_Z_POS));
		m_EditCutRcCutZPos.InitVal(g_MachDat.GetPara(MACH_CUT_RC_CUT_Z_POS));
		m_EditCutSpd.InitVal(g_MachDat.GetPara(MACH_CUT_SPD));
		m_EditCutLimit.InitVal(g_MachDat.GetPara(MACH_CUT_LIMIT));

		m_EditRcPkYPos2.InitVal(g_MachDat.GetPara(MACH_RC_PK_Y_POS2));
		m_EditRcPkZPos2.InitVal(g_MachDat.GetPara(MACH_RC_PK_Z_POS2));
		m_EditCutRcCutZPos2.InitVal(g_MachDat.GetPara(MACH_CUT_RC_CUT_Z_POS2));
		m_EditSendRcStartXPos.InitVal(g_MachDat.GetPara(MACH_SEND_RC_START_X_POS));
		m_EditSendRcEndXPos.InitVal(g_MachDat.GetPara(MACH_SEND_RC_END_X_POS));
		m_EditSendRcEndXPos2.InitVal(g_MachDat.GetPara(MACH_SEND_RC_END_X_POS2));
		m_EditSendRcNums.InitVal(g_MachDat.GetPara(MACH_SEND_RC_NUMS));
		m_EditSendRcDist.InitVal(g_MachDat.GetPara(MACH_SEND_RC_DIST));

		CheckDlgButton(IDC_CHK_ENALBE_CLEAR_RC, g_MachDat.GetPara(MACH_ENALBE_CLEAR_RC_BLOW));

		m_EditRcBdPrepZPos.InitVal(g_MachDat.GetPara(MACH_RC_BD_PREP_Z_POS));
		m_EditRcSlowSpd.InitVal(g_MachDat.GetPara(MACH_RC_SLOW_SPD));

		CheckDlgButton(IDC_ENABLE_RC_SLOW_MODE, g_MachDat.GetPara(MACH_ENALBE_RC_SLOW_MODE));

		CheckDlgButton(IDC_CHK_BDRC_ENABLE_ENC, g_MachDat.GetPara(MACH_BDRC_ENABLE_ENC));


		m_ChkDnHppkClawSyn.Init(d_run.pOutBit[OUT_SEND_CLAW2_SYN]);
		m_ChkDnHppkClawVac.Init(d_run.pOutBit[OUT_SEND_CLAW2_VAC]);

		m_ChkRcSendXSyn.Init(d_run.pOutBit[OUT_CLIP_CLAW_SYN]);

		m_ChkPkRcVac.Init(d_run.pOutBit[OUT_PK_RC_VAC1]);
		m_ChkPkRcBlow.Init(d_run.pOutBit[OUT_PK_RC_VAC2]);

		//m_ChkBdRcLocSyn.Init(d_run.pOutBit[OUT_BD_RC_LOC_SYN]);
	}
	else
	{
		g_MachDat.SetPara(MACH_F_SEND_CLAW2_PK_POS, m_EditSendClaw2PkPos.GetNval());
		g_MachDat.SetPara(MACH_F_SEND_CLAW2_OUT_POS, m_EditSendClaw2OutPos.GetNval());

		g_MachDat.SetPara(MACH_PK_RC_READY_Z_POS, m_EditRcReadyZPos.GetNval());
		g_MachDat.SetPara(MACH_RC_READY_Y_POS, m_EditRcReadyYPos.GetNval());
		g_MachDat.SetPara(MACH_RC_PK_Y_POS, m_EditRcPkYPos.GetNval());
		g_MachDat.SetPara(MACH_RC_PK_Z_POS, m_EditRcPkZPos.GetNval());
		g_MachDat.SetPara(MACH_RC_BD_X_POS, m_EditRcBdXPos.GetNval());
		g_MachDat.SetPara(MACH_RC_BD_Y_POS, m_EditRcBdYPos.GetNval());
		g_MachDat.SetPara(MACH_RC_BD_Z_POS, m_EditRcBdZPos.GetNval());
		g_MachDat.SetPara(MACH_RC_CLEAR_Y_POS, m_EditClearYPos.GetNval());

		g_MachDat.SetPara(MACH_RCTAB_PREP_IN_POS_X, m_EditRcTabPrepInPos.GetNval());
		g_MachDat.SetPara(MACH_RCTAB_PREP_IN_POS_Y, m_EditRcTabPrepInPos_Y.GetNval());
		g_MachDat.SetPara(MACH_RCTAB_X_IN_POS, m_EditRcTabInPos.GetNval());
		g_MachDat.SetPara(MACH_RCTAB_Y_IN_POS, m_EditRcTabInPos_Y.GetNval());
		g_MachDat.SetPara(MACH_RCTAB_X_PREP_OUT_POS, m_EditRcTabPrepOutPos.GetNval());
		g_MachDat.SetPara(MACH_RCTAB_Y_PREP_OUT_POS, m_EditRcTabPrepOutPos_Y.GetNval());
		g_MachDat.SetPara(MACH_RCTAB_X_OUT_POS, m_EditRcTabOutPos.GetNval());
		g_MachDat.SetPara(MACH_RCTAB_Y_OUT_POS, m_EditRcTabOutPos_Y.GetNval());

		g_MachDat.SetPara(MACH_SEND_RC_X_POS, m_EditSendRcXPos.GetNval());

		g_MachDat.SetPara(MACH_CUT_RC_READY_Z_POS, m_EditCutRcReadyZPos.GetNval());
		g_MachDat.SetPara(MACH_CUT_RC_PREP_CUT_Z_POS, m_EditCutRcPrepCutZPos.GetNval());
		g_MachDat.SetPara(MACH_CUT_RC_CUT_Z_POS, m_EditCutRcCutZPos.GetNval());
		g_MachDat.SetPara(MACH_CUT_SPD, m_EditCutSpd.GetNval());
		g_MachDat.SetPara(MACH_CUT_LIMIT, m_EditCutLimit.GetNval());

		g_MachDat.SetPara(MACH_RC_PK_Y_POS2, m_EditRcPkYPos2.GetNval());
		g_MachDat.SetPara(MACH_RC_PK_Z_POS2, m_EditRcPkZPos2.GetNval());
		g_MachDat.SetPara(MACH_CUT_RC_CUT_Z_POS2, m_EditCutRcCutZPos2.GetNval());
		g_MachDat.SetPara(MACH_SEND_RC_START_X_POS, m_EditSendRcStartXPos.GetNval());
		g_MachDat.SetPara(MACH_SEND_RC_END_X_POS, m_EditSendRcEndXPos.GetNval());
		g_MachDat.SetPara(MACH_SEND_RC_END_X_POS2, m_EditSendRcEndXPos2.GetNval());
		g_MachDat.SetPara(MACH_SEND_RC_NUMS, m_EditSendRcNums.GetNval());
		g_MachDat.SetPara(MACH_SEND_RC_DIST, m_EditSendRcDist.GetNval());

		g_MachDat.SetPara(MACH_ENALBE_CLEAR_RC_BLOW,IsDlgButtonChecked(IDC_CHK_ENALBE_CLEAR_RC));

		g_MachDat.SetPara(MACH_RC_BD_PREP_Z_POS, m_EditRcBdPrepZPos.GetNval());
		g_MachDat.SetPara(MACH_RC_SLOW_SPD, m_EditRcSlowSpd.GetNval());

		g_MachDat.SetPara(MACH_ENALBE_RC_SLOW_MODE, IsDlgButtonChecked(IDC_ENABLE_RC_SLOW_MODE));

		g_MachDat.SetPara(MACH_BDRC_ENABLE_ENC, IsDlgButtonChecked(IDC_CHK_BDRC_ENABLE_ENC));

		g_MachDat.Save();

		d_run.pMtrPkRcZ->MoveAbs(m_EditRcReadyZPos.GetNval());
		d_run.pMtrCutRcZ->MoveAbs(m_EditCutRcReadyZPos.GetNval());
		d_run.pMtrCutRcZ->WaitStop();
		d_run.pMtrPkRcZ->WaitStop();

		if (d_run.pMtrRcTabX->GetPos() > g_MachDat.GetPara(MACH_RCTAB_X_PREP_OUT_POS))
		{
			d_run.pMtrRcTabX->MoveAbs(g_MachDat.GetPara(MACH_RCTAB_X_PREP_OUT_POS));
			d_run.pMtrRcTabX->WaitStop();
		}
	}
}


void DlgUiSysRc::OnBnClickedGetRcReadyZPos()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox("确认获取吗？", OK_CAN_YEW)) return;
	m_EditRcReadyZPos.InitVal(d_run.pMtrPkRcZ->GetPos());
}


void DlgUiSysRc::OnBnClickedMvRcReadyZPos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrPkRcZ->MoveAbs(m_EditRcReadyZPos.GetNval());
	d_run.pMtrPkRcZ->WaitStop();
}


void DlgUiSysRc::OnBnClickedGetRcReadyYPos()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox("确认获取吗？", OK_CAN_YEW)) return;
	m_EditRcReadyYPos.InitVal(d_run.pMtrPkRcY->GetPos());
}


void DlgUiSysRc::OnBnClickedMvRcReadyYPos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrPkRcZ->MoveAbs(m_EditRcReadyZPos.GetNval());
	d_run.pMtrPkRcZ->WaitStop();

	d_run.pMtrPkRcY->MoveAbs(m_EditRcReadyYPos.GetNval());
	d_run.pMtrPkRcY->WaitStop();
}


void DlgUiSysRc::OnBnClickedGetRcPkYPos()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox("确认获取吗？", OK_CAN_YEW)) return;
	m_EditRcPkYPos.InitVal(d_run.pMtrPkRcY->GetPos());
}


void DlgUiSysRc::OnBnClickedMvRcPkYPos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrPkRcZ->MoveAbs(m_EditRcReadyZPos.GetNval());
	d_run.pMtrPkRcZ->WaitStop();

	d_run.pMtrPkRcY->MoveAbs(m_EditRcPkYPos.GetNval());
	d_run.pMtrPkRcY->WaitStop();
}

void DlgUiSysRc::OnBnClickedGetRcPkZPos()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox("确认获取吗？", OK_CAN_YEW)) return;
	m_EditRcPkZPos.InitVal(d_run.pMtrPkRcZ->GetPos());
}

void DlgUiSysRc::OnBnClickedMvRcPkZPos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrPkRcZ->MoveAbs(m_EditRcPkZPos.GetNval());
	d_run.pMtrPkRcZ->WaitStop();
}

void DlgUiSysRc::OnBnClickedGetRcPkYPos2()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox("确认获取吗？", OK_CAN_YEW)) return;
	m_EditRcPkYPos2.InitVal(d_run.pMtrPkRcY->GetPos());
}


void DlgUiSysRc::OnBnClickedMvRcPkYPos2()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrPkRcZ->MoveAbs(m_EditRcReadyZPos.GetNval());
	d_run.pMtrPkRcZ->WaitStop();

	d_run.pMtrPkRcY->MoveAbs(m_EditRcPkYPos2.GetNval());
	d_run.pMtrPkRcY->WaitStop();
}


void DlgUiSysRc::OnBnClickedGetRcPkZPos2()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox("确认获取吗？", OK_CAN_YEW)) return;
	m_EditRcPkZPos2.InitVal(d_run.pMtrPkRcZ->GetPos());
}


void DlgUiSysRc::OnBnClickedMvRcPkZPos2()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrPkRcZ->MoveAbs(m_EditRcPkZPos2.GetNval());
	d_run.pMtrPkRcZ->WaitStop();
}


void DlgUiSysRc::OnBnClickedGetRcBdXPos()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox("确认获取吗？", OK_CAN_YEW)) return;
	m_EditRcBdXPos.InitVal(d_run.pMtrRcTabX->GetPos());
}


void DlgUiSysRc::OnBnClickedMvRcBdXPos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrPkRcZ->MoveAbs(m_EditRcReadyZPos.GetNval());
	d_run.pMtrPkRcZ->WaitStop();

	d_run.pMtrRcTabX->MoveAbs(m_EditRcBdXPos.GetNval());
	d_run.pMtrRcTabX->WaitStop();
}


void DlgUiSysRc::OnBnClickedGetRcBdYPos()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox("确认获取吗？", OK_CAN_YEW)) return;
	m_EditRcBdYPos.InitVal(d_run.pMtrPkRcY->GetPos());
}


void DlgUiSysRc::OnBnClickedMvRcBdYPos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrPkRcZ->MoveAbs(m_EditRcReadyZPos.GetNval());
	d_run.pMtrPkRcZ->WaitStop();

	d_run.pMtrPkRcY->MoveAbs(m_EditRcBdYPos.GetNval());
	d_run.pMtrPkRcY->WaitStop();
}


void DlgUiSysRc::OnBnClickedGetRcBdZPos()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox("确认获取吗？", OK_CAN_YEW)) return;
	m_EditRcBdZPos.InitVal(d_run.pMtrPkRcZ->GetPos());
}


void DlgUiSysRc::OnBnClickedMvRcBdZPos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrPkRcZ->MoveAbs(m_EditRcBdZPos.GetNval());
	d_run.pMtrPkRcZ->WaitStop();
}


void DlgUiSysRc::OnBnClickedGetRcClearYPos()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox("确认获取吗？", OK_CAN_YEW)) return;
	m_EditClearYPos.InitVal(d_run.pMtrPkRcY->GetPos());
}


void DlgUiSysRc::OnBnClickedMvRcClearYPos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrPkRcZ->MoveAbs(m_EditRcReadyZPos.GetNval());
	d_run.pMtrPkRcZ->WaitStop();

	d_run.pMtrPkRcY->MoveAbs(m_EditClearYPos.GetNval());
	d_run.pMtrPkRcY->WaitStop();
}

void DlgUiSysRc::OnBnClickedGetRctabInPos()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox("确认获取吗？", OK_CAN_YEW)) return;
	m_EditRcTabInPos.InitVal(d_run.pMtrRcTabX->GetPos());
}

void DlgUiSysRc::OnBnClickedMvRctabInPos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrPkRcZ->MoveAbs(m_EditRcReadyZPos.GetNval());
	d_run.pMtrPkRcZ->WaitStop();

	d_run.pMtrRcTabX->MoveAbs(m_EditRcTabInPos.GetNval());
	d_run.pMtrRcTabX->WaitStop();
}


void DlgUiSysRc::OnBnClickedGetRctabPrepOutPos()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox("确认获取吗？", OK_CAN_YEW)) return;
	m_EditRcTabPrepOutPos.InitVal(d_run.pMtrRcTabX->GetPos());
}


void DlgUiSysRc::OnBnClickedMvRctabPrepOutPos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrPkRcZ->MoveAbs(m_EditRcReadyZPos.GetNval());
	d_run.pMtrPkRcZ->WaitStop();

	d_run.pMtrRcTabX->MoveAbs(m_EditRcTabPrepOutPos.GetNval());
	d_run.pMtrRcTabX->WaitStop();
}


void DlgUiSysRc::OnBnClickedGetRctabOutPos()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox("确认获取吗？", OK_CAN_YEW)) return;
	m_EditRcTabOutPos.InitVal(d_run.pMtrRcTabX->GetPos());
}


void DlgUiSysRc::OnBnClickedMvRctabOutPos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrPkRcZ->MoveAbs(m_EditRcReadyZPos.GetNval());
	d_run.pMtrPkRcZ->WaitStop();

	d_run.pMtrRcTabX->MoveAbs(m_EditRcTabOutPos.GetNval());
	d_run.pMtrRcTabX->WaitStop();
}


void DlgUiSysRc::OnBnClickedGetSendRcXPos()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox("确认获取吗？", OK_CAN_YEW)) return;
	m_EditSendRcXPos.InitVal(d_run.pMtrCutRcY->GetPos());
}


void DlgUiSysRc::OnBnClickedMvSendRcXPos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrCutRcY->HomeZero();
	d_run.pMtrCutRcY->MoveAbs(m_EditSendRcXPos.GetNval());
	d_run.pMtrCutRcY->WaitStop();
}


void DlgUiSysRc::OnBnClickedGetCutRcReadyZPos()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox("确认获取吗？", OK_CAN_YEW)) return;
	m_EditCutRcReadyZPos.InitVal(d_run.pMtrCutRcZ->GetPos());
}


void DlgUiSysRc::OnBnClickedMvCutRcReadyZPos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrCutRcZ->MoveAbs(m_EditCutRcReadyZPos.GetNval());
	d_run.pMtrCutRcZ->WaitStop();
}


void DlgUiSysRc::OnBnClickedGetCutRcPrepCutZPos()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox("确认获取吗？", OK_CAN_YEW)) return;
	m_EditCutRcPrepCutZPos.InitVal(d_run.pMtrCutRcZ->GetPos());
}


void DlgUiSysRc::OnBnClickedMvCutRcPrepCutZPos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrCutRcZ->MoveAbs(m_EditCutRcPrepCutZPos.GetNval());
	d_run.pMtrCutRcZ->WaitStop();
}


void DlgUiSysRc::OnBnClickedGetCutRcCutZPos()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox("确认获取吗？", OK_CAN_YEW)) return;
	m_EditCutRcCutZPos.InitVal(d_run.pMtrCutRcZ->GetPos());
}


void DlgUiSysRc::OnBnClickedMvCutRcCutZPos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrCutRcZ->MoveAbs(m_EditCutRcCutZPos.GetNval());
	d_run.pMtrCutRcZ->WaitStop();
}

void DlgUiSysRc::OnBnClickedGetCutRcCutZPos2()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox("确认获取吗？", OK_CAN_YEW)) return;
	m_EditCutRcCutZPos2.InitVal(d_run.pMtrCutRcZ->GetPos());
}


void DlgUiSysRc::OnBnClickedMvCutRcCutZPos2()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrCutRcZ->MoveAbs(m_EditCutRcCutZPos2.GetNval());
	d_run.pMtrCutRcZ->WaitStop();
}


void DlgUiSysRc::OnBnClickedGetSendRcStartXPos()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox("确认获取吗？", OK_CAN_YEW)) return;
	m_EditSendRcStartXPos.InitVal(d_run.pMtrCutRcY->GetPos());
}


void DlgUiSysRc::OnBnClickedMvSendRcStartXPos()
{
	d_run.pMtrCutRcY->MoveAbs(m_EditSendRcStartXPos.GetNval());
	d_run.pMtrCutRcY->WaitStop();
}


void DlgUiSysRc::OnBnClickedGetSendRcEndXPos()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox("确认获取吗？", OK_CAN_YEW)) return;
	m_EditSendRcEndXPos.InitVal(d_run.pMtrCutRcY->GetPos());
}


void DlgUiSysRc::OnBnClickedMvSendRcEndXPos()
{
	if (!d_run.Get_AllReadOk()) return;
	
	d_run.pMtrCutRcY->MoveAbs(m_EditSendRcEndXPos.GetNval());
	d_run.pMtrCutRcY->WaitStop();
}


void DlgUiSysRc::OnBnClickedBtnCalSendRcDist()
{
	int iStart = m_EditSendRcStartXPos.GetNval();
	int iEnd = m_EditSendRcEndXPos.GetNval();
	int Nums = m_EditSendRcNums.GetNval();

	m_EditSendRcDist.InitVal((iEnd - iStart) / (Nums - 1)) ;
}


void DlgUiSysRc::OnBnClickedGetRcBdPrepZPos()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox("确认获取吗？", OK_CAN_YEW)) return;
	m_EditRcBdPrepZPos.InitVal(d_run.pMtrPkRcZ->GetPos());
}


void DlgUiSysRc::OnBnClickedMvRcBdPrepZPos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrPkRcZ->MoveAbs(m_EditRcBdPrepZPos.GetNval());
	d_run.pMtrPkRcZ->WaitStop();
}


void DlgUiSysRc::OnBnClickedGetRctabYInPos()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox("确认获取吗？", OK_CAN_YEW)) return;
	m_EditRcTabInPos_Y.InitVal(d_run.pMtrRcTabY->GetPos());
}


void DlgUiSysRc::OnBnClickedMvRctabYInPos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrPkRcZ->MoveAbs(m_EditRcReadyZPos.GetNval());
	d_run.pMtrPkRcZ->WaitStop();

	d_run.pMtrRcTabY->MoveAbs(m_EditRcTabInPos_Y.GetNval());
	d_run.pMtrRcTabY->WaitStop();
}


void DlgUiSysRc::OnBnClickedGetRctabYPrepOutPos()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox("确认获取吗？", OK_CAN_YEW)) return;
	m_EditRcTabPrepOutPos_Y.InitVal(d_run.pMtrRcTabY->GetPos());
}


void DlgUiSysRc::OnBnClickedMvRctabYPrepOutPos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrPkRcZ->MoveAbs(m_EditRcReadyZPos.GetNval());
	d_run.pMtrPkRcZ->WaitStop();

	d_run.pMtrRcTabY->MoveAbs(m_EditRcTabPrepOutPos_Y.GetNval());
	d_run.pMtrRcTabY->WaitStop();
}


void DlgUiSysRc::OnBnClickedGetRctabYOutPos()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox("确认获取吗？", OK_CAN_YEW)) return;
	m_EditRcTabOutPos_Y.InitVal(d_run.pMtrRcTabY->GetPos());
}


void DlgUiSysRc::OnBnClickedMvRctabYOutPos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrPkRcZ->MoveAbs(m_EditRcReadyZPos.GetNval());
	d_run.pMtrPkRcZ->WaitStop();

	d_run.pMtrRcTabY->MoveAbs(m_EditRcTabOutPos_Y.GetNval());
	d_run.pMtrRcTabY->WaitStop();
}


void DlgUiSysRc::OnBnClickedGetRctabXPrepInPos()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox("确认获取吗？", OK_CAN_YEW)) return;
	m_EditRcTabPrepInPos.InitVal(d_run.pMtrRcTabX->GetPos());
}


void DlgUiSysRc::OnBnClickedMvRctabXPrepInPos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrPkRcZ->MoveAbs(m_EditRcReadyZPos.GetNval());
	d_run.pMtrPkRcZ->WaitStop();

	d_run.pMtrRcTabX->MoveAbs(m_EditRcTabPrepInPos.GetNval());
	d_run.pMtrRcTabX->WaitStop();
}


void DlgUiSysRc::OnBnClickedGetRctabYPrepInPos()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox("确认获取吗？", OK_CAN_YEW)) return;
	m_EditRcTabPrepInPos_Y.InitVal(d_run.pMtrRcTabY->GetPos());
}


void DlgUiSysRc::OnBnClickedMvRctabYPrepInPos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrPkRcZ->MoveAbs(m_EditRcReadyZPos.GetNval());
	d_run.pMtrPkRcZ->WaitStop();

	d_run.pMtrRcTabY->MoveAbs(m_EditRcTabPrepInPos_Y.GetNval());
	d_run.pMtrRcTabY->WaitStop();
}


void DlgUiSysRc::OnBnClickedGetSendRcEndXPos2()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox("确认获取吗？", OK_CAN_YEW)) return;
	m_EditSendRcEndXPos2.InitVal(d_run.pMtrCutRcY->GetPos());
}


void DlgUiSysRc::OnBnClickedMvSendRcEndXPos2()
{
	if (!d_run.Get_AllReadOk()) return;

	d_run.pMtrCutRcY->MoveAbs(m_EditSendRcEndXPos2.GetNval());
	d_run.pMtrCutRcY->WaitStop();
}


void DlgUiSysRc::OnBnClickedGetSnedClaw2PkPos()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox(/*MSG_SureGetPos*/"确认获取吗？", OK_CAN_YEW)) return;
	m_EditSendClaw2PkPos.InitVal(d_run.pMtrOvenPkClaw->GetPos());
}


void DlgUiSysRc::OnBnClickedMvSnedClaw2PkPos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrOvenPkClaw->MoveAbs(m_EditSendClaw2PkPos.GetNval());
	d_run.pMtrOvenPkClaw->WaitStop();
}


void DlgUiSysRc::OnBnClickedGetSendClaw2OutPos()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditSendClaw2OutPos.InitVal(d_run.pMtrOvenPkClaw->GetPos());
}


void DlgUiSysRc::OnBnClickedMvSendClaw2OutPos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrOvenPkClaw->MoveAbs(m_EditSendClaw2OutPos.GetNval());
	d_run.pMtrOvenPkClaw->WaitStop();
}
