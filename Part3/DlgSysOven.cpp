// DlgSysOven.cpp: 实现文件
//
#include "stdafx.h"
#include "IC_Bond.h"
#include "DlgSysOven.h"
#include "afxdialogex.h"


// DlgSysOven 对话框

IMPLEMENT_DYNAMIC(DlgSysOven, CDialogBasEx)

DlgSysOven::DlgSysOven(CWnd* pParent /*=nullptr*/)
	: CDialogBasEx(DlgSysOven::IDD, pParent)
{

}

DlgSysOven::~DlgSysOven()
{
}

void DlgSysOven::DoDataExchange(CDataExchange* pDX)
{
	CDialogBasEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(DlgSysOven, CDialogBasEx)
	ON_WM_SHOWWINDOW()
	ON_BN_CLICKED(IDC_GET_SM_OUT_PK_POS, &DlgSysOven::OnBnClickedGetSmOutPkPos)
	ON_BN_CLICKED(IDC_MV_SM_OUT_PK_POS, &DlgSysOven::OnBnClickedMvSmOutPkPos)
	ON_BN_CLICKED(IDC_GET_SM_OUT_PUT_POS, &DlgSysOven::OnBnClickedGetSmOutPutPos)
	ON_BN_CLICKED(IDC_MV_SM_OUT_PUT_POS, &DlgSysOven::OnBnClickedMvSmOutPutPos)
	ON_BN_CLICKED(IDC_GET_STRIP_OUT_PK_POS, &DlgSysOven::OnBnClickedGetStripOutPkPos)
	ON_BN_CLICKED(IDC_MV_STRIP_OUT_PK_POS, &DlgSysOven::OnBnClickedMvStripOutPkPos)
	ON_BN_CLICKED(IDC_GET_STRIP_OUT_PUT_POS, &DlgSysOven::OnBnClickedGetStripOutPutPos)
	ON_BN_CLICKED(IDC_MV_STRIP_OUT_PUT_POS, &DlgSysOven::OnBnClickedMvStripOutPutPos)
	ON_BN_CLICKED(IDC_GET_OVEN_IN_READY_POS, &DlgSysOven::OnBnClickedGetOvenInReadyPos)
	ON_BN_CLICKED(IDC_MV_OVEN_IN_READY_POS, &DlgSysOven::OnBnClickedMvOvenInReadyPos)
	ON_BN_CLICKED(IDC_GET_OVEN_IN_PRESS_POS, &DlgSysOven::OnBnClickedGetOvenInPressPos)
	ON_BN_CLICKED(IDC_MV_OVEN_IN_PRESS_POS, &DlgSysOven::OnBnClickedMvOvenInPressPos)
	ON_BN_CLICKED(IDC_GET_OVEN_IN_START_POS, &DlgSysOven::OnBnClickedGetOvenInStartPos)
	ON_BN_CLICKED(IDC_MV_OVEN_IN_START_POS, &DlgSysOven::OnBnClickedMvOvenInStartPos)
	ON_BN_CLICKED(IDC_GET_OVEN_IN_END_POS, &DlgSysOven::OnBnClickedGetOvenInEndPos)
	ON_BN_CLICKED(IDC_MV_OVEN_IN_END_POS, &DlgSysOven::OnBnClickedMvOvenInEndPos)
	ON_BN_CLICKED(IDC_GET_OVEN_OUT_START_POS, &DlgSysOven::OnBnClickedGetOvenOutStartPos)
	ON_BN_CLICKED(IDC_MV_OVEN_OUT_START_POS, &DlgSysOven::OnBnClickedMvOvenOutStartPos)
	ON_BN_CLICKED(IDC_GET_OVEN_OUT_END_POS, &DlgSysOven::OnBnClickedGetOvenOutEndPos)
	ON_BN_CLICKED(IDC_MV_OVEN_OUT_END_POS, &DlgSysOven::OnBnClickedMvOvenOutEndPos)
	ON_BN_CLICKED(IDC_GET_OVEN_X_START_POS, &DlgSysOven::OnBnClickedGetOvenXStartPos)
	ON_BN_CLICKED(IDC_MV_OVEN_X_START_POS, &DlgSysOven::OnBnClickedMvOvenXStartPos)
	ON_BN_CLICKED(IDC_GET_OVEN_X_END_POS, &DlgSysOven::OnBnClickedGetOvenXEndPos)
	ON_BN_CLICKED(IDC_MV_OVEN_X_END_POS, &DlgSysOven::OnBnClickedMvOvenXEndPos)
	ON_BN_CLICKED(IDC_GET_OVEN_Z_UP_POS, &DlgSysOven::OnBnClickedGetOvenZUpPos)
	ON_BN_CLICKED(IDC_MV_OVEN_Z_UP_POS, &DlgSysOven::OnBnClickedMvOvenZUpPos)
	ON_BN_CLICKED(IDC_GET_OVEN_Z_DN_POS, &DlgSysOven::OnBnClickedGetOvenZDnPos)
	ON_BN_CLICKED(IDC_MV_OVEN_Z_DN_POS, &DlgSysOven::OnBnClickedMvOvenZDnPos)

	ON_BN_CLICKED(IDC_GET_STEPR, &DlgSysOven::OnBnClickedGetStepR)
	ON_BN_CLICKED(IDC_BTN_SLOT_PRE_R, &DlgSysOven::OnBnClickedBtnSlotPreR)
	ON_BN_CLICKED(IDC_BTN_SLOT_NEXT_R, &DlgSysOven::OnBnClickedBtnSlotNextR)
	ON_BN_CLICKED(IDC_GET_RMAG_Z_FIRSTPOS, &DlgSysOven::OnBnClickedGetRmagZFirstpos)
	ON_BN_CLICKED(IDC_MV_RMAG_Z_FIRSTPOS, &DlgSysOven::OnBnClickedMvRmagZFirstpos)
	ON_BN_CLICKED(IDC_GET_RMAG_Z_LASTPOS, &DlgSysOven::OnBnClickedGetRmagZLastpos)
	ON_BN_CLICKED(IDC_MV_RMAG_Z_LASTPOS, &DlgSysOven::OnBnClickedMvRmagZLastpos)
	ON_BN_CLICKED(IDC_GET_RMAG_Z_LOADPOS, &DlgSysOven::OnBnClickedGetRmagZLoadpos)
	ON_BN_CLICKED(IDC_MV_RMAG_Z_LOADPOS, &DlgSysOven::OnBnClickedMvRmagZLoadpos)
	ON_BN_CLICKED(IDC_GET_RMAG_Z_LOAD_BACKPOS, &DlgSysOven::OnBnClickedGetRmagZLoadBackpos)
	ON_BN_CLICKED(IDC_MV_RMAG_Z_LOAD_BACKPOS, &DlgSysOven::OnBnClickedMvRmagZLoadBackpos)
	ON_BN_CLICKED(IDC_GET_RMAG_Z_UNLOADPOS, &DlgSysOven::OnBnClickedGetRmagZUnloadpos)
	ON_BN_CLICKED(IDC_MV_RMAG_Z_UNLOADPOS, &DlgSysOven::OnBnClickedMvRmagZUnloadpos)
	ON_BN_CLICKED(IDC_GET_RMAG_Z_UNLOAD_BACKPOS, &DlgSysOven::OnBnClickedGetRmagZUnloadBackpos)
	ON_BN_CLICKED(IDC_MV_RMAG_Z_UNLOAD_BACKPOS, &DlgSysOven::OnBnClickedMvRmagZUnloadBackpos)
	ON_BN_CLICKED(IDC_GET_RMAG_Y_UNLOAD_PK, &DlgSysOven::OnBnClickedGetRmagYUnloadPk)
	ON_BN_CLICKED(IDC_MV_RMAG_Y_UNLOAD_PK, &DlgSysOven::OnBnClickedMvRmagYUnloadPk)
	ON_BN_CLICKED(IDC_GET_RMAG_Y_UNLOAD_OUT, &DlgSysOven::OnBnClickedGetRmagYUnloadOut)
	ON_BN_CLICKED(IDC_MV_RMAG_Y_UNLOAD_OUT, &DlgSysOven::OnBnClickedMvRmagYUnloadOut)
	ON_BN_CLICKED(IDC_GET_RMAG_Z_UNLOCK_POS, &DlgSysOven::OnBnClickedGetRmagZUnlockPos)
	ON_BN_CLICKED(IDC_MV_RMAG_Z_UNLOCK_POS, &DlgSysOven::OnBnClickedMvRmagZUnlockPos)
	ON_BN_CLICKED(IDC_GET_RMAG_PUSH_X_START_POS, &DlgSysOven::OnBnClickedGetRmagPushXStartPos)
	ON_BN_CLICKED(IDC_MV_RMAG_PUSH_X_START_POS, &DlgSysOven::OnBnClickedMvRmagPushXStartPos)
	ON_BN_CLICKED(IDC_GET_RMAG_PUSH_X_END_POS, &DlgSysOven::OnBnClickedGetRmagPushXEndPos)
	ON_BN_CLICKED(IDC_MV_RMAG_PUSH_X_END_POS, &DlgSysOven::OnBnClickedMvRmagPushXEndPos)
END_MESSAGE_MAP()

BOOL DlgSysOven::OnInitDialog()
{
	CDialogBasEx::OnInitDialog();

	//排出料盒
	m_EditMagzLayersR.SubclassDlgItem(IDC_EDIT_RMAG_Z_LAYERS, this);
	m_EditMagzCurSoltR.SubclassDlgItem(IDC_EDIT_CURMAGSLOT_R, this);
	m_EditMagzStepR.SubclassDlgItem(IDC_EDIT_RMAG_Z_GAPSTEP, this);
	m_EditMagzFirstPosR.SubclassDlgItem(IDC_EDIT_RMAG_Z_FIRSTPOS, this);
	m_EditMagzLastPosR.SubclassDlgItem(IDC_EDIT_RMAG_Z_LASTPOS, this);
	m_EditMagzLoadPosR.SubclassDlgItem(IDC_EDIT_RMAG_Z_LOADPOS, this);
	m_EditMagzLoadBackPosR.SubclassDlgItem(IDC_EDIT_RMAG_Z_LOAD_BACKPOS, this);
	m_EditMagzOutPosR.SubclassDlgItem(IDC_EDIT_RMAG_Z_UNLOADPOS, this);
	m_EditMagzOutBackPosR.SubclassDlgItem(IDC_EDIT_RMAG_Z_UNLOAD_BACKPOS, this);
	m_EditMagYUnLoadPkPosR.SubclassDlgItem(IDC_EDIT_RMAG_Y_UNLOAD_PK, this);
	m_EditMagYUnLoadOutPosR.SubclassDlgItem(IDC_EDIT_RMAG_Y_UNLOAD_OUT, this);
	m_EditMagzUnLockPosR.SubclassDlgItem(IDC_EDIT_RMAG_Z_UNLOCK_POS, this);
	m_EditMagPushXStartPosR.SubclassDlgItem(IDC_EDIT_RMAG_PUSH_X_START_POS, this);
	m_EditMagPushXEndPosR.SubclassDlgItem(IDC_EDIT_RMAG_PUSH_X_END_POS, this);

	// 分离爪Y位置
	m_EditSmOutPkPos.SubclassDlgItem(IDC_EDIT_SM_OUT_PK_POS, this);
	m_EditSmOutPutPos.SubclassDlgItem(IDC_EDIT_SM_OUT_PUT_POS, this);
	m_EditStripOutPkPos.SubclassDlgItem(IDC_EDIT_STRIP_OUT_PK_POS, this);
	m_EditStripOutPutPos.SubclassDlgItem(IDC_EDIT_STRIP_OUT_PUT_POS, this);

	// 进炉X轴位置
	m_EditOvenInReadyPos.SubclassDlgItem(IDC_EDIT_OVEN_IN_READY_POS, this);
	m_EditOvenInPressPos.SubclassDlgItem(IDC_EDIT_OVEN_IN_PRESS_POS, this);
	m_EditOvenInStartPos.SubclassDlgItem(IDC_EDIT_OVEN_IN_START_POS, this); 
	m_EditOvenInEndPos.SubclassDlgItem(IDC_EDIT_OVEN_IN_END_POS, this);

	// 出炉X轴位置
	m_EditOvenOutStartPos.SubclassDlgItem(IDC_EDIT_OVEN_OUT_START_POS, this);
	m_EditOvenOutEndPos.SubclassDlgItem(IDC_EDIT_OVEN_OUT_END_POS, this);

	// 烤炉设置
	m_EditOvenXStartPos.SubclassDlgItem(IDC_EDIT_OVEN_X_START_POS, this);
	m_EditOvenXEndPos.SubclassDlgItem(IDC_EDIT_OVEN_X_END_POS, this);
	m_EditOvenZUpPos.SubclassDlgItem(IDC_EDIT_OVEN_Z_UP_POS, this);
	m_EditOvenZDownPos.SubclassDlgItem(IDC_EDIT_OVEN_Z_DN_POS, this);
	m_EditOvenLoopTime.SubclassDlgItem(IDC_EDIT_OVEN_LOOP_TIME, this);

	// io控件绑定
	m_ChkOvenInSyn.SubclassDlgItem(IDC_CHK_OVEN_IN, this);// 进炉气缸
	m_ChkOvenInSyn.Init(d_run.pOutBit[OUT_OVEN_IN_SYN]);

	m_ChkOvenOutSyn.SubclassDlgItem(IDC_CHK_OVEN_OUT, this);// 出炉气缸
	m_ChkOvenOutSyn.Init(d_run.pOutBit[OUT_OVEN_OUT_SYN]);

	m_ChkSmClawLRSyn.SubclassDlgItem(IDC_CHK_SM_CLAW_LR_SYN, this);// 石墨爪左右气缸
	m_ChkSmClawLRSyn.Init(d_run.pOutBit[OUT_SM_CLAW_LR_SYN]);

	m_ChkSmClawSyn.SubclassDlgItem(IDC_CHK_SM_CLAW_SYN, this);// 石墨爪上下气缸
	m_ChkSmClawSyn.Init(d_run.pOutBit[OUT_SM_CLAW_UD_SYN]);

	m_ChkSmClawVac.SubclassDlgItem(IDC_CHK_SM_CLAW_VAC, this);// 石墨爪真空
	m_ChkSmClawVac.Init(d_run.pOutBit[OUT_SM_CLAW_VAC]);

	m_ChkSeparateClawTripSyn.SubclassDlgItem(IDC_CHK_SEPARATE_CLAW_TRIP_SYN, this);// 分离爪取料气缸
	m_ChkSeparateClawTripSyn.Init(d_run.pOutBit[OUT_SEPARATE_CALW_TRIP_UD_SYN]);

	m_ChkSeparateClawTripVac.SubclassDlgItem(IDC_CHK_SEPARATE_CLAW_TRIP_VAC, this);// 分离爪取料真空
	m_ChkSeparateClawTripVac.Init(d_run.pOutBit[OUT_SEPARATE_CALW_TRIP_VAC]);

	m_ChkSeparateClawSmSyn.SubclassDlgItem(IDC_CHK_SEPARATE_CLAW_SM_SYN, this);// 分离爪取盘气缸
	m_ChkSeparateClawSmSyn.Init(d_run.pOutBit[OUT_SEPARATE_CALW_SM_UD_SYN]);

	m_ChkSeparateClawSmVac.SubclassDlgItem(IDC_CHK_SEPARATE_CLAW_SM_VAC, this);// 分离爪取盘真空
	m_ChkSeparateClawSmVac.Init(d_run.pOutBit[OUT_SEPARATE_CALW_SM_VAC]);

	m_ChkRMagLockSyn.SubclassDlgItem(IDC_CHK_MAG_LOCK_SYN, this);// 料盒固定气缸
	m_ChkRMagLockSyn.Init(d_run.pOutBit[OUT_RMAG_LOCK_SYN]);


	int nMin = -2000000, nVal = 0, nMax = 200000000;

	//右侧料盒
	m_EditMagzLayersR.SetParams(0, 100);
	m_EditMagzCurSoltR.SetParams(0, 100);
	m_EditMagzStepR.SetParams(nMax, nMin);
	m_EditMagzFirstPosR.SetParams(nMax, nMin);
	m_EditMagzLastPosR.SetParams(nMax, nMin);
	m_EditMagzLoadPosR.SetParams(nMax, nMin);
	m_EditMagzLoadBackPosR.SetParams(nMax, nMin);
	m_EditMagzOutPosR.SetParams(nMax, nMin);
	m_EditMagzOutBackPosR.SetParams(nMax, nMin);
	m_EditMagYUnLoadPkPosR.SetParams(nMax, nMin);
	m_EditMagYUnLoadOutPosR.SetParams(nMax, nMin);
	m_EditMagzUnLockPosR.SetParams(nMax, nMin);
	m_EditMagPushXStartPosR.SetParams(nMax, nMin);
	m_EditMagPushXEndPosR.SetParams(nMax, nMin);

	// 分离爪Y位置
	m_EditSmOutPkPos.SetParams(nMax, nMin);
	m_EditSmOutPutPos.SetParams(nMax, nMin);
	m_EditStripOutPkPos.SetParams(nMax, nMin);
	m_EditStripOutPutPos.SetParams(nMax, nMin);

	// 进炉X轴位置
	m_EditOvenInReadyPos.SetParams(nMax, nMin);
	m_EditOvenInPressPos.SetParams(nMax, nMin);
	m_EditOvenInStartPos.SetParams(nMax, nMin);
	m_EditOvenInEndPos.SetParams(nMax, nMin);

	// 出炉X轴位置
	m_EditOvenOutStartPos.SetParams(nMax, nMin);
	m_EditOvenOutEndPos.SetParams(nMax, nMin);

	// 烤炉设置
	m_EditOvenXStartPos.SetParams(nMax, nMin);
	m_EditOvenXEndPos.SetParams(nMax, nMin);
	m_EditOvenZUpPos.SetParams(nMax, nMin);
	m_EditOvenZDownPos.SetParams(nMax, nMin);
	m_EditOvenLoopTime.SetParams(nMax, nMin);

	
	/***--右进料料盒UI--**************************************************************/
	m_VecBtnID.push_back(IDC_BTN_SLOT_PRE_R);
	m_VecBtnID.push_back(IDC_BTN_SLOT_NEXT_R);
	m_VecBtnID.push_back(IDC_GET_STEPR);
	m_VecBtnID.push_back(IDC_GET_RMAG_Z_FIRSTPOS);
	m_VecBtnID.push_back(IDC_MV_RMAG_Z_FIRSTPOS);
	m_VecBtnID.push_back(IDC_GET_RMAG_Z_LASTPOS);
	m_VecBtnID.push_back(IDC_MV_RMAG_Z_LASTPOS);
	m_VecBtnID.push_back(IDC_GET_RMAG_Z_LOADPOS);
	m_VecBtnID.push_back(IDC_MV_RMAG_Z_LOADPOS);
	m_VecBtnID.push_back(IDC_GET_RMAG_Z_LOAD_BACKPOS);
	m_VecBtnID.push_back(IDC_MV_RMAG_Z_LOAD_BACKPOS);
	m_VecBtnID.push_back(IDC_GET_RMAG_Z_UNLOADPOS);
	m_VecBtnID.push_back(IDC_MV_RMAG_Z_UNLOADPOS);
	m_VecBtnID.push_back(IDC_GET_RMAG_Z_UNLOAD_BACKPOS);
	m_VecBtnID.push_back(IDC_MV_RMAG_Z_UNLOAD_BACKPOS);
	m_VecBtnID.push_back(IDC_GET_RMAG_Y_UNLOAD_PK);
	m_VecBtnID.push_back(IDC_MV_RMAG_Y_UNLOAD_PK);
	m_VecBtnID.push_back(IDC_GET_RMAG_Y_UNLOAD_OUT);
	m_VecBtnID.push_back(IDC_MV_RMAG_Y_UNLOAD_OUT);
	m_VecBtnID.push_back(IDC_GET_RMAG_Z_UNLOCK_POS);
	m_VecBtnID.push_back(IDC_MV_RMAG_Z_UNLOCK_POS);
	m_VecBtnID.push_back(IDC_GET_RMAG_PUSH_X_START_POS);
	m_VecBtnID.push_back(IDC_MV_RMAG_PUSH_X_START_POS);
	m_VecBtnID.push_back(IDC_GET_RMAG_PUSH_X_END_POS);
	m_VecBtnID.push_back(IDC_MV_RMAG_PUSH_X_END_POS);

	// 分离爪Y位置
	m_VecBtnID.push_back(IDC_GET_SM_OUT_PK_POS);
	m_VecBtnID.push_back(IDC_GET_SM_OUT_PUT_POS);
	m_VecBtnID.push_back(IDC_GET_STRIP_OUT_PK_POS);
	m_VecBtnID.push_back(IDC_GET_STRIP_OUT_PUT_POS);
	m_VecBtnID.push_back(IDC_MV_SM_OUT_PK_POS);
	m_VecBtnID.push_back(IDC_MV_SM_OUT_PUT_POS);
	m_VecBtnID.push_back(IDC_MV_STRIP_OUT_PK_POS);
	m_VecBtnID.push_back(IDC_MV_STRIP_OUT_PUT_POS);

	// 进炉X轴位置
	m_VecBtnID.push_back(IDC_GET_OVEN_IN_READY_POS);
	m_VecBtnID.push_back(IDC_GET_OVEN_IN_PRESS_POS);
	m_VecBtnID.push_back(IDC_GET_OVEN_IN_START_POS);
	m_VecBtnID.push_back(IDC_GET_OVEN_IN_END_POS);
	m_VecBtnID.push_back(IDC_MV_OVEN_IN_READY_POS);
	m_VecBtnID.push_back(IDC_MV_OVEN_IN_PRESS_POS);
	m_VecBtnID.push_back(IDC_MV_OVEN_IN_START_POS);
	m_VecBtnID.push_back(IDC_MV_OVEN_IN_END_POS);

	// 出炉X轴位置
	m_VecBtnID.push_back(IDC_GET_OVEN_OUT_START_POS);
	m_VecBtnID.push_back(IDC_GET_OVEN_OUT_END_POS);
	m_VecBtnID.push_back(IDC_MV_OVEN_OUT_START_POS);
	m_VecBtnID.push_back(IDC_MV_OVEN_OUT_END_POS);

	// 烤炉设置
	m_VecBtnID.push_back(IDC_GET_OVEN_X_START_POS);
	m_VecBtnID.push_back(IDC_GET_OVEN_X_END_POS);
	m_VecBtnID.push_back(IDC_GET_OVEN_Z_UP_POS);
	m_VecBtnID.push_back(IDC_GET_OVEN_Z_DN_POS);
	m_VecBtnID.push_back(IDC_MV_OVEN_X_START_POS);
	m_VecBtnID.push_back(IDC_MV_OVEN_X_END_POS);
	m_VecBtnID.push_back(IDC_MV_OVEN_Z_UP_POS);
	m_VecBtnID.push_back(IDC_MV_OVEN_Z_DN_POS);

	//id不能冲突
	m_iMaxBtn = m_VecBtnID.size();
	m_pAllBtn = new CButtonEx[m_iMaxBtn];
	for (int i = 0; i < m_iMaxBtn; i++)
	{
		m_pAllBtn[i].SubclassDlgItem(m_VecBtnID[i], this);
	}
	return TRUE;  // return TRUE unless you set the focus to a control
	// 异常: OCX 属性页应返回 FALSE
}

void DlgSysOven::OnShowWindow(BOOL bShow, UINT nStatus)
{
	CDialogBasEx::OnShowWindow(bShow, nStatus);

	// TODO: 在此处添加消息处理程序代码
	if (bShow)
	{
		m_ChkOvenInSyn.Refresh();
		m_ChkOvenOutSyn.Refresh();
		m_ChkSmClawLRSyn.Refresh();
		m_ChkSmClawSyn.Refresh();
		m_ChkSmClawVac.Refresh();
		m_ChkSeparateClawTripSyn.Refresh();
		m_ChkSeparateClawTripVac.Refresh();
		m_ChkSeparateClawSmSyn.Refresh();
		m_ChkSeparateClawSmVac.Refresh();
		m_ChkRMagLockSyn.Refresh();

		// 右料盒参数
		m_EditMagzLayersR.InitVal(g_MachDat.GetPara(MACH_RMAG_Z_LAYERS));
		m_EditMagzCurSoltR.InitVal(g_MachDat.GetPara(MACH_CURMAGSLOT_R));
		m_EditMagzStepR.InitVal(g_MachDat.GetPara(MACH_RMAG_Z_GAPSTEP));
		m_EditMagzFirstPosR.InitVal(g_MachDat.GetPara(MACH_RMAG_Z_FIRSTPOS));
		m_EditMagzLastPosR.InitVal(g_MachDat.GetPara(MACH_RMAG_Z_LASTPOS));
		m_EditMagzLoadPosR.InitVal(g_MachDat.GetPara(MACH_RMAG_Z_LOADPOS));
		m_EditMagzLoadBackPosR.InitVal(g_MachDat.GetPara(MACH_RMAG_Z_LOAD_BACKPOS));
		m_EditMagzOutPosR.InitVal(g_MachDat.GetPara(MACH_RMAG_Z_UNLOADPOS));
		m_EditMagzOutBackPosR.InitVal(g_MachDat.GetPara(MACH_RMAG_Z_UNLOAD_BACKPOS));
		m_EditMagYUnLoadPkPosR.InitVal(g_MachDat.GetPara(MACH_RMAG_Y_UNLOAD_PK));
		m_EditMagYUnLoadOutPosR.InitVal(g_MachDat.GetPara(MACH_RMAG_Y_UNLOAD_OUT));
		m_EditMagzUnLockPosR.InitVal(g_MachDat.GetPara(MACH_RMAG_Z_UNLOCK_POS));
		m_EditMagPushXStartPosR.InitVal(g_MachDat.GetPara(MACH_RMAG_PUSH_X_START_POS));
		m_EditMagPushXEndPosR.InitVal(g_MachDat.GetPara(MACH_RMAG_PUSH_X_END_POS));

		// 分离爪Y位置
		m_EditSmOutPkPos.InitVal(g_MachDat.GetPara(MACH_SM_OUT_PK_POS));
		m_EditSmOutPutPos.InitVal(g_MachDat.GetPara(MACH_SM_OUT_PUT_POS));
		m_EditStripOutPkPos.InitVal(g_MachDat.GetPara(MACH_STIRP_OUT_PK_POS));
		m_EditStripOutPutPos.InitVal(g_MachDat.GetPara(MACH_STIRP_OUT_PUT_POS));

		// 进炉X轴位置
		m_EditOvenInReadyPos.InitVal(g_MachDat.GetPara(MACH_OVEN_IN_READY_POS));
		m_EditOvenInPressPos.InitVal(g_MachDat.GetPara(MACH_OVEN_IN_PRESS_POS));
		m_EditOvenInStartPos.InitVal(g_MachDat.GetPara(MACH_OVEN_IN_START_POS));
		m_EditOvenInEndPos.InitVal(g_MachDat.GetPara(MACH_OVEN_IN_END_POS));

		// 出炉X轴位置
		m_EditOvenOutStartPos.InitVal(g_MachDat.GetPara(MACH_OVEN_OUT_START_POS));
		m_EditOvenOutEndPos.InitVal(g_MachDat.GetPara(MACH_OVEN_OUT_END_POS));

		// 烤炉设置
		m_EditOvenXStartPos.InitVal(g_MachDat.GetPara(MACH_OVEN_X_START_POS));
		m_EditOvenXEndPos.InitVal(g_MachDat.GetPara(MACH_OVEN_X_END_POS));
		m_EditOvenZUpPos.InitVal(g_MachDat.GetPara(MACH_OVEN_Z_UP_POS));
		m_EditOvenZDownPos.InitVal(g_MachDat.GetPara(MACH_OVEN_Z_DN_POS));
		m_EditOvenLoopTime.InitVal(g_MachDat.GetPara(MACH_OVEN_LOOP_TIME));

	}
	else
	{
		// 右料盒参数
		g_AllFlag.m_iCurMagSlotR = m_EditMagzCurSoltR.GetNval();
		g_MachDat.SetPara(MACH_RMAG_Z_LAYERS, m_EditMagzLayersR.GetNval());
		g_MachDat.SetPara(MACH_CURMAGSLOT_R, m_EditMagzCurSoltR.GetNval());
		g_MachDat.SetPara(MACH_RMAG_Z_GAPSTEP, m_EditMagzStepR.GetNval());
		g_MachDat.SetPara(MACH_RMAG_Z_FIRSTPOS, m_EditMagzFirstPosR.GetNval());
		g_MachDat.SetPara(MACH_RMAG_Z_LASTPOS, m_EditMagzLastPosR.GetNval());
		g_MachDat.SetPara(MACH_RMAG_Z_LOADPOS, m_EditMagzLoadPosR.GetNval());
		g_MachDat.SetPara(MACH_RMAG_Z_LOAD_BACKPOS, m_EditMagzLoadBackPosR.GetNval());
		g_MachDat.SetPara(MACH_RMAG_Z_UNLOADPOS, m_EditMagzOutPosR.GetNval());
		g_MachDat.SetPara(MACH_RMAG_Z_UNLOAD_BACKPOS, m_EditMagzOutBackPosR.GetNval());
		g_MachDat.SetPara(MACH_RMAG_Y_UNLOAD_PK, m_EditMagYUnLoadPkPosR.GetNval());
		g_MachDat.SetPara(MACH_RMAG_Y_UNLOAD_OUT, m_EditMagYUnLoadOutPosR.GetNval());
		g_MachDat.SetPara(MACH_RMAG_Z_UNLOCK_POS, m_EditMagzUnLockPosR.GetNval());
		g_MachDat.SetPara(MACH_RMAG_PUSH_X_START_POS, m_EditMagPushXStartPosR.GetNval());
		g_MachDat.SetPara(MACH_RMAG_PUSH_X_END_POS, m_EditMagPushXEndPosR.GetNval());


		// 分离爪Y位置
		g_MachDat.SetPara(MACH_SM_OUT_PK_POS, m_EditSmOutPkPos.GetNval());
		g_MachDat.SetPara(MACH_SM_OUT_PUT_POS, m_EditSmOutPutPos.GetNval());
		g_MachDat.SetPara(MACH_STIRP_OUT_PK_POS, m_EditStripOutPkPos.GetNval());
		g_MachDat.SetPara(MACH_STIRP_OUT_PUT_POS, m_EditStripOutPutPos.GetNval());

		// 进炉X轴位置
		g_MachDat.SetPara(MACH_OVEN_IN_READY_POS, m_EditOvenInReadyPos.GetNval());
		g_MachDat.SetPara(MACH_OVEN_IN_PRESS_POS, m_EditOvenInPressPos.GetNval());
		g_MachDat.SetPara(MACH_OVEN_IN_START_POS, m_EditOvenInStartPos.GetNval());
		g_MachDat.SetPara(MACH_OVEN_IN_END_POS, m_EditOvenInEndPos.GetNval());

		// 出炉X轴位置
		g_MachDat.SetPara(MACH_OVEN_OUT_START_POS, m_EditOvenOutStartPos.GetNval());
		g_MachDat.SetPara(MACH_OVEN_OUT_END_POS, m_EditOvenOutEndPos.GetNval());

		// 烤炉设置
		g_MachDat.SetPara(MACH_OVEN_X_START_POS, m_EditOvenXStartPos.GetNval());
		g_MachDat.SetPara(MACH_OVEN_X_END_POS, m_EditOvenXEndPos.GetNval());
		g_MachDat.SetPara(MACH_OVEN_Z_UP_POS, m_EditOvenZUpPos.GetNval());
		g_MachDat.SetPara(MACH_OVEN_Z_DN_POS, m_EditOvenZDownPos.GetNval());
		g_MachDat.SetPara(MACH_OVEN_LOOP_TIME, m_EditOvenLoopTime.GetNval());

		g_MachDat.Save();

		/*d_run.pMtrDnPkZ->MoveAbs(g_MachDat.GetPara(MACH_DN_PK_Z_READY_POS));
		d_run.pMtrDnSjZ->MoveAbs(g_MachDat.GetPara(MACH_DN_SJ_READY_Z_POS))
		d_run.pMtrDnPkZ->WaitStop();
		d_run.pMtrDnSjZ->WaitStop();*/
	}
}

void DlgSysOven::Update_UI()
{
	int rt = g_LogIn.GetCurLogLevel();
	BOOL rt1 = FALSE;
	if (rt <= 0)
	{
		rt1 = TRUE;
	}

	rt1 = !rt1;
	// 料盒
	SetWndEnable(IDC_EDIT_RMAG_Z_FIRSTPOS,rt1);//--- 右料盒首层
	SetWndEnable(IDC_EDIT_RMAG_Z_LASTPOS, rt1);//--- 右料盒尾层
	SetWndEnable(IDC_EDIT_RMAG_Z_LOADPOS, rt1);//--- 右料盒加载高度
	SetWndEnable(IDC_EDIT_RMAG_Z_LOAD_BACKPOS, rt1);//--- 右料盒加载回退高度
	SetWndEnable(IDC_EDIT_RMAG_Z_UNLOADPOS, rt1);//--- 右料盒排出高度
	SetWndEnable(IDC_EDIT_RMAG_Z_UNLOAD_BACKPOS, rt1);//--- 右料盒排出回退高度
	SetWndEnable(IDC_EDIT_RMAG_Y_UNLOAD_PK, rt1);//--- 右料盒排出Y开始位置
	SetWndEnable(IDC_EDIT_RMAG_Y_UNLOAD_OUT, rt1);//--- 右料盒排出Y结束位置
	SetWndEnable(IDC_EDIT_RMAG_Z_UNLOCK_POS, rt1);//--- 右料盒排出解锁高度
	SetWndEnable(IDC_EDIT_RMAG_PUSH_X_START_POS, rt1); //--- 右料盒推料X开始位置
	SetWndEnable(IDC_EDIT_RMAG_PUSH_X_END_POS, rt1);//--- 右料盒推料X结束位置

	// 料盒
	SetWndEnable(IDC_GET_STEPR, rt1);
	SetWndEnable(IDC_EDIT_RMAG_Z_LAYERS, rt1);
	SetWndEnable(IDC_GET_RMAG_Z_UNLOCK_POS, rt1);
	SetWndEnable(IDC_GET_RMAG_Z_FIRSTPOS, rt1);
	SetWndEnable(IDC_GET_RMAG_Z_LASTPOS, rt1);
	SetWndEnable(IDC_GET_RMAG_Z_LOADPOS, rt1);
	SetWndEnable(IDC_GET_RMAG_Z_LOAD_BACKPOS, rt1);
	SetWndEnable(IDC_GET_RMAG_Z_UNLOADPOS, rt1);
	SetWndEnable(IDC_GET_RMAG_Z_UNLOAD_BACKPOS, rt1);
	SetWndEnable(IDC_GET_RMAG_Y_UNLOAD_PK, rt1);
	SetWndEnable(IDC_GET_RMAG_Y_UNLOAD_OUT, rt1);
	SetWndEnable(IDC_GET_RMAG_PUSH_X_START_POS, rt1);
	SetWndEnable(IDC_GET_RMAG_PUSH_X_END_POS, rt1);

	// 分离爪Y位置
	SetWndEnable(IDC_EDIT_SM_OUT_PK_POS, rt1);
	SetWndEnable(IDC_EDIT_SM_OUT_PUT_POS, rt1);
	SetWndEnable(IDC_EDIT_STRIP_OUT_PK_POS, rt1);
	SetWndEnable(IDC_EDIT_STRIP_OUT_PUT_POS, rt1);
	SetWndEnable(IDC_GET_SM_OUT_PK_POS, rt1);
	SetWndEnable(IDC_GET_SM_OUT_PUT_POS, rt1);
	SetWndEnable(IDC_GET_STRIP_OUT_PK_POS, rt1);
	SetWndEnable(IDC_GET_STRIP_OUT_PUT_POS, rt1);

	// 进炉X轴位置
	SetWndEnable(IDC_EDIT_OVEN_IN_READY_POS, rt1);
	SetWndEnable(IDC_EDIT_OVEN_IN_PRESS_POS, rt1);
	SetWndEnable(IDC_EDIT_OVEN_IN_START_POS, rt1);
	SetWndEnable(IDC_EDIT_OVEN_IN_END_POS, rt1);
	SetWndEnable(IDC_GET_OVEN_IN_READY_POS, rt1);
	SetWndEnable(IDC_GET_OVEN_IN_PRESS_POS, rt1);
	SetWndEnable(IDC_GET_OVEN_IN_START_POS, rt1);
	SetWndEnable(IDC_GET_OVEN_IN_END_POS, rt1);

	// 出炉X轴位置
	SetWndEnable(IDC_EDIT_OVEN_OUT_START_POS, rt1);
	SetWndEnable(IDC_EDIT_OVEN_OUT_END_POS, rt1);
	SetWndEnable(IDC_GET_OVEN_OUT_START_POS, rt1);
	SetWndEnable(IDC_GET_OVEN_OUT_END_POS, rt1);

	// 烤炉设置
	SetWndEnable(IDC_EDIT_OVEN_X_START_POS, rt1);
	SetWndEnable(IDC_EDIT_OVEN_X_END_POS, rt1);
	SetWndEnable(IDC_EDIT_OVEN_Z_UP_POS, rt1);
	SetWndEnable(IDC_EDIT_OVEN_Z_DN_POS, rt1);
	SetWndEnable(IDC_GET_OVEN_X_START_POS, rt1);
	SetWndEnable(IDC_GET_OVEN_X_END_POS, rt1);
	SetWndEnable(IDC_GET_OVEN_Z_UP_POS, rt1);
	SetWndEnable(IDC_GET_OVEN_Z_DN_POS, rt1);
	SetWndEnable(IDC_EDIT_OVEN_LOOP_TIME, rt1);
}


void DlgSysOven::OnBnClickedGetSmOutPkPos()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox("确认获取吗？", OK_CAN_YEW)) return;
	m_EditSmOutPkPos.InitVal(d_run.pMtrSmSeparateClaw->GetPos());
}


void DlgSysOven::OnBnClickedMvSmOutPkPos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrSmSeparateClaw->MoveAbs(m_EditSmOutPkPos.GetNval());
	d_run.pMtrSmSeparateClaw->WaitStop();
}


void DlgSysOven::OnBnClickedGetSmOutPutPos()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox("确认获取吗？", OK_CAN_YEW)) return;
	m_EditSmOutPutPos.InitVal(d_run.pMtrSmSeparateClaw->GetPos());
}


void DlgSysOven::OnBnClickedMvSmOutPutPos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrSmSeparateClaw->MoveAbs(m_EditSmOutPutPos.GetNval());
	d_run.pMtrSmSeparateClaw->WaitStop();
}


void DlgSysOven::OnBnClickedGetStripOutPkPos()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox("确认获取吗？", OK_CAN_YEW)) return;
	m_EditStripOutPkPos.InitVal(d_run.pMtrSmSeparateClaw->GetPos());
}


void DlgSysOven::OnBnClickedMvStripOutPkPos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrSmSeparateClaw->MoveAbs(m_EditStripOutPkPos.GetNval());
	d_run.pMtrSmSeparateClaw->WaitStop();
}


void DlgSysOven::OnBnClickedGetStripOutPutPos()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox("确认获取吗？", OK_CAN_YEW)) return;
	m_EditStripOutPutPos.InitVal(d_run.pMtrSmSeparateClaw->GetPos());
}


void DlgSysOven::OnBnClickedMvStripOutPutPos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrSmSeparateClaw->MoveAbs(m_EditStripOutPutPos.GetNval());
	d_run.pMtrSmSeparateClaw->WaitStop();
}


void DlgSysOven::OnBnClickedGetOvenInReadyPos()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox("确认获取吗？", OK_CAN_YEW)) return;
	m_EditOvenInReadyPos.InitVal(d_run.pMtrOvenPkClaw->GetPos());
}


void DlgSysOven::OnBnClickedMvOvenInReadyPos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrOvenPkClaw->MoveAbs(m_EditOvenInReadyPos.GetNval());
	d_run.pMtrOvenPkClaw->WaitStop();
}


void DlgSysOven::OnBnClickedGetOvenInPressPos()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox("确认获取吗？", OK_CAN_YEW)) return;
	m_EditOvenInPressPos.InitVal(d_run.pMtrOvenPkClaw->GetPos());
}


void DlgSysOven::OnBnClickedMvOvenInPressPos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrOvenPkClaw->MoveAbs(m_EditOvenInPressPos.GetNval());
	d_run.pMtrOvenPkClaw->WaitStop();
}


void DlgSysOven::OnBnClickedGetOvenInStartPos()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox("确认获取吗？", OK_CAN_YEW)) return;
	m_EditOvenInStartPos.InitVal(d_run.pMtrOvenPkClaw->GetPos());
}


void DlgSysOven::OnBnClickedMvOvenInStartPos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrOvenPkClaw->MoveAbs(m_EditOvenInStartPos.GetNval());
	d_run.pMtrOvenPkClaw->WaitStop();
}


void DlgSysOven::OnBnClickedGetOvenInEndPos()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox("确认获取吗？", OK_CAN_YEW)) return;
	m_EditOvenInEndPos.InitVal(d_run.pMtrOvenPkClaw->GetPos());
}


void DlgSysOven::OnBnClickedMvOvenInEndPos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrOvenPkClaw->MoveAbs(m_EditOvenInEndPos.GetNval());
	d_run.pMtrOvenPkClaw->WaitStop();
}


void DlgSysOven::OnBnClickedGetOvenOutStartPos()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox("确认获取吗？", OK_CAN_YEW)) return;
	m_EditOvenOutStartPos.InitVal(d_run.pMtrOvenOutClaw->GetPos());
}


void DlgSysOven::OnBnClickedMvOvenOutStartPos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrOvenOutClaw->MoveAbs(m_EditOvenOutStartPos.GetNval());
	d_run.pMtrOvenOutClaw->WaitStop();
}


void DlgSysOven::OnBnClickedGetOvenOutEndPos()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox("确认获取吗？", OK_CAN_YEW)) return;
	m_EditOvenOutEndPos.InitVal(d_run.pMtrOvenOutClaw->GetPos());
}


void DlgSysOven::OnBnClickedMvOvenOutEndPos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrOvenOutClaw->MoveAbs(m_EditOvenOutEndPos.GetNval());
	d_run.pMtrOvenOutClaw->WaitStop();
}


void DlgSysOven::OnBnClickedGetOvenXStartPos()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox("确认获取吗？", OK_CAN_YEW)) return;
	m_EditOvenXStartPos.InitVal(d_run.pMtrOvenTabY->GetPos());
}


void DlgSysOven::OnBnClickedMvOvenXStartPos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrOvenTabY->MoveAbs(m_EditOvenXStartPos.GetNval());
	d_run.pMtrOvenTabY->WaitStop();
}


void DlgSysOven::OnBnClickedGetOvenXEndPos()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox("确认获取吗？", OK_CAN_YEW)) return;
	m_EditOvenXEndPos.InitVal(d_run.pMtrOvenTabY->GetPos());
}


void DlgSysOven::OnBnClickedMvOvenXEndPos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrOvenTabY->MoveAbs(m_EditOvenXEndPos.GetNval());
	d_run.pMtrOvenTabY->WaitStop();
}


void DlgSysOven::OnBnClickedGetOvenZUpPos()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox("确认获取吗？", OK_CAN_YEW)) return;
	m_EditOvenZUpPos.InitVal(d_run.pMtrOvenTabZ->GetPos());
}


void DlgSysOven::OnBnClickedMvOvenZUpPos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrOvenTabZ->MoveAbs(m_EditOvenZUpPos.GetNval());
	d_run.pMtrOvenTabZ->WaitStop();
}


void DlgSysOven::OnBnClickedGetOvenZDnPos()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox("确认获取吗？", OK_CAN_YEW)) return;
	m_EditOvenZDownPos.InitVal(d_run.pMtrOvenTabZ->GetPos());
}


void DlgSysOven::OnBnClickedMvOvenZDnPos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrOvenTabZ->MoveAbs(m_EditOvenZDownPos.GetNval());
	d_run.pMtrOvenTabZ->WaitStop();
}


void DlgSysOven::OnBnClickedGetStepR()
{
	if (IDNO == g_UserMsgBox.ShowUserMsgBox("确定重新计算料层间距吗？", OK_CAN_YEW))return;

	if (m_EditMagzLayersR.GetNval() < 2)
	{
		g_UserMsgBox.ShowUserMsgBox("计算失败，请重新设置料层总数！", OK_RED);
		return;
	}

	int spaces = m_EditMagzLastPosR.GetNval() - m_EditMagzFirstPosR.GetNval();

	spaces = int(spaces / (m_EditMagzLayersR.GetNval() - 1));

	g_MachDat.SetPara(MACH_RMAG_Z_GAPSTEP, spaces);

	m_EditMagzStepR.InitVal(spaces);
}


void DlgSysOven::OnBnClickedBtnSlotPreR()
{
	if (!d_run.Get_AllReadOk()) return;
	g_MachDat.SetPara(MACH_RMAG_Z_LAYERS, m_EditMagzLayersR.GetNval());
	g_AutoMagOut.JustSlotR(--g_AllFlag.m_iCurMagSlotR);
	m_EditMagzCurSoltR.InitVal(g_AllFlag.m_iCurMagSlotR);
}


void DlgSysOven::OnBnClickedBtnSlotNextR()
{
	if (!d_run.Get_AllReadOk()) return;
	g_MachDat.SetPara(MACH_RMAG_Z_LAYERS, m_EditMagzLayersR.GetNval());
	g_AutoMagOut.JustSlotR(++g_AllFlag.m_iCurMagSlotR);
	m_EditMagzCurSoltR.InitVal(g_AllFlag.m_iCurMagSlotR);
}

// 右料盒首层
void DlgSysOven::OnBnClickedGetRmagZFirstpos()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditMagzFirstPosR.InitVal(d_run.pMtrRMagZ->GetPos());
}

void DlgSysOven::OnBnClickedMvRmagZFirstpos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrRMagZ->MoveAbs(m_EditMagzFirstPosR.GetNval());
	d_run.pMtrRMagZ->WaitStop();
}

// 右料盒尾层位置
void DlgSysOven::OnBnClickedGetRmagZLastpos()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditMagzLastPosR.InitVal(d_run.pMtrRMagZ->GetPos());
}

void DlgSysOven::OnBnClickedMvRmagZLastpos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrRMagZ->MoveAbs(m_EditMagzLastPosR.GetNval());
	d_run.pMtrRMagZ->WaitStop();
}

// 右料盒加载高度
void DlgSysOven::OnBnClickedGetRmagZLoadpos()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditMagzLoadPosR.InitVal(d_run.pMtrRMagZ->GetPos());
}

void DlgSysOven::OnBnClickedMvRmagZLoadpos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrRMagZ->MoveAbs(m_EditMagzLoadPosR.GetNval());
	d_run.pMtrRMagZ->WaitStop();
}

// 右料盒加载回退高度
void DlgSysOven::OnBnClickedGetRmagZLoadBackpos()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditMagzLoadBackPosR.InitVal(d_run.pMtrRMagZ->GetPos());
}

void DlgSysOven::OnBnClickedMvRmagZLoadBackpos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrRMagZ->MoveAbs(m_EditMagzLoadBackPosR.GetNval());
	d_run.pMtrRMagZ->WaitStop();
}

//右料盒排出高度
void DlgSysOven::OnBnClickedGetRmagZUnloadpos()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditMagzOutPosR.InitVal(d_run.pMtrRMagZ->GetPos());
}

void DlgSysOven::OnBnClickedMvRmagZUnloadpos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrRMagZ->MoveAbs(m_EditMagzOutPosR.GetNval());
	d_run.pMtrRMagZ->WaitStop();
}

//右料盒排出回退高度
void DlgSysOven::OnBnClickedGetRmagZUnloadBackpos()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditMagzOutBackPosR.InitVal(d_run.pMtrRMagZ->GetPos());
}

void DlgSysOven::OnBnClickedMvRmagZUnloadBackpos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrRMagZ->MoveAbs(m_EditMagzOutBackPosR.GetNval());
	d_run.pMtrRMagZ->WaitStop();
}

//右料盒排出取料Y位置
void DlgSysOven::OnBnClickedGetRmagYUnloadPk()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditMagYUnLoadPkPosR.InitVal(d_run.pMtrRMagOutY->GetPos());
}
void DlgSysOven::OnBnClickedMvRmagYUnloadPk()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrRMagOutY->MoveAbs(m_EditMagYUnLoadPkPosR.GetNval());
	d_run.pMtrRMagOutY->WaitStop();
}

//右料盒排出Y位置
void DlgSysOven::OnBnClickedGetRmagYUnloadOut()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditMagYUnLoadOutPosR.InitVal(d_run.pMtrRMagOutY->GetPos());
}

void DlgSysOven::OnBnClickedMvRmagYUnloadOut()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrRMagOutY->MoveAbs(m_EditMagYUnLoadOutPosR.GetNval());
	d_run.pMtrRMagOutY->WaitStop();
}

//--- 右料盒排出解锁高度
void DlgSysOven::OnBnClickedGetRmagZUnlockPos()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditMagzUnLockPosR.InitVal(d_run.pMtrRMagZ->GetPos());
}


void DlgSysOven::OnBnClickedMvRmagZUnlockPos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrRMagZ->MoveAbs(m_EditMagzUnLockPosR.GetNval());
	d_run.pMtrRMagZ->WaitStop();
}

void DlgSysOven::OnBnClickedGetRmagPushXStartPos()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditMagPushXStartPosR.InitVal(d_run.pMtrOvenOutClaw->GetPos());
}


void DlgSysOven::OnBnClickedMvRmagPushXStartPos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrOvenOutClaw->MoveAbs(m_EditMagPushXStartPosR.GetNval());
	d_run.pMtrOvenOutClaw->WaitStop();
}


void DlgSysOven::OnBnClickedGetRmagPushXEndPos()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditMagPushXEndPosR.InitVal(d_run.pMtrOvenOutClaw->GetPos());
}


void DlgSysOven::OnBnClickedMvRmagPushXEndPos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrOvenOutClaw->MoveAbs(m_EditMagPushXEndPosR.GetNval());
	d_run.pMtrOvenOutClaw->WaitStop();
}
