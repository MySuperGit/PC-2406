// DlgSysRcOut.cpp : 实现文件
//

#include "stdafx.h"
#include "IC_Bond.h"
#include "DlgSysEpRc.h"
#include "afxdialogex.h"


// DlgSysRcOut 对话框

IMPLEMENT_DYNAMIC(DlgSysEpRc, CDialogBasEx)

DlgSysEpRc::DlgSysEpRc(CWnd* pParent /*=NULL*/)
	: CDialogBasEx(DlgSysEpRc::IDD, pParent)
{

}

DlgSysEpRc::~DlgSysEpRc()
{
	if (m_pAllBtn) delete [] m_pAllBtn;
}

void DlgSysEpRc::DoDataExchange(CDataExchange* pDX)
{
	CDialogBasEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(DlgSysEpRc, CDialogBasEx)
	ON_WM_SHOWWINDOW()
	ON_BN_CLICKED(IDC_GET_EP_Z_READY_POS, &DlgSysEpRc::OnBnClickedGetEpZReadyPos)
	ON_BN_CLICKED(IDC_MV_EP_Z_READY_POS, &DlgSysEpRc::OnBnClickedMvEpZReadyPos)
	ON_BN_CLICKED(IDC_GET_EP_X_READY_POS, &DlgSysEpRc::OnBnClickedGetEpXReadyPos)
	ON_BN_CLICKED(IDC_MV_EP_X_READY_POS, &DlgSysEpRc::OnBnClickedMvEpXReadyPos)
	ON_BN_CLICKED(IDC_GET_EP_Y_READY_POS, &DlgSysEpRc::OnBnClickedGetEpYReadyPos)
	ON_BN_CLICKED(IDC_MV_EP_Y_READY_POS, &DlgSysEpRc::OnBnClickedMvEpYReadyPos)
	ON_BN_CLICKED(IDC_GET_EP_Z_PREP_EP_POS, &DlgSysEpRc::OnBnClickedGetEpZPrepEpPos)
	ON_BN_CLICKED(IDC_MV_EP_Z_PREP_EP_POS, &DlgSysEpRc::OnBnClickedMvEpZPrepEpPos)
	ON_BN_CLICKED(IDC_GET_EP_Z_EP_POS, &DlgSysEpRc::OnBnClickedGetEpZEpPos)
	ON_BN_CLICKED(IDC_MV_EP_Z_EP_POS, &DlgSysEpRc::OnBnClickedMvEpZEpPos)
	ON_BN_CLICKED(IDC_GET_EP2_Z_EP_POS, &DlgSysEpRc::OnBnClickedGetEpZ2EpPos)
	ON_BN_CLICKED(IDC_MV_EP2_Z_EP_POS, &DlgSysEpRc::OnBnClickedMvEpZ2EpPos)
	ON_BN_CLICKED(IDC_GET_PK_RC_Z_READY_POS, &DlgSysEpRc::OnBnClickedGetPkRcZReadyPos)
	ON_BN_CLICKED(IDC_BTN_PK_RC_Z_READY_POS, &DlgSysEpRc::OnBnClickedBtnPkRcZReadyPos)
	ON_BN_CLICKED(IDC_GET_PK_RC_X_PK_POS, &DlgSysEpRc::OnBnClickedGetPkRcXPkPos)
	ON_BN_CLICKED(IDC_BTN_PK_RC_X_PK_POS, &DlgSysEpRc::OnBnClickedBtnPkRcXPkPos)
	ON_BN_CLICKED(IDC_GET_PK_RC_Y_PK_POS, &DlgSysEpRc::OnBnClickedGetPkRcYPkPos)
	ON_BN_CLICKED(IDC_BTN_PK_RC_Y_PK_POS, &DlgSysEpRc::OnBnClickedBtnPkRcYPkPos)
	ON_BN_CLICKED(IDC_GET_PK_RC_Z_PREP_PK_POS, &DlgSysEpRc::OnBnClickedGetPkRcZPrepPkPos)
	ON_BN_CLICKED(IDC_BTN_PK_RC_Z_PREP_PK_POS, &DlgSysEpRc::OnBnClickedBtnPkRcZPrepPkPos)
	ON_BN_CLICKED(IDC_GET_PK_RC_Z_PK_POS, &DlgSysEpRc::OnBnClickedGetPkRcZPkPos)
	ON_BN_CLICKED(IDC_BTN_PK_RC_Z_PK_POS, &DlgSysEpRc::OnBnClickedBtnPkRcZPkPos)
	ON_BN_CLICKED(IDC_GET_PK_RC_BAD_POS, &DlgSysEpRc::OnBnClickedGetPkRcBadPos)
	ON_BN_CLICKED(IDC_BTN_PK_RC_BAD_POS, &DlgSysEpRc::OnBnClickedBtnPkRcBadPos)
	ON_BN_CLICKED(IDC_GET_RC_SP_IN_POS, &DlgSysEpRc::OnBnClickedGetRcSpInPos)
	ON_BN_CLICKED(IDC_MV_RC_SP_IN_POS, &DlgSysEpRc::OnBnClickedMvRcSpInPos)
	ON_BN_CLICKED(IDC_GET_RC_SP_OUT_POS, &DlgSysEpRc::OnBnClickedGetRcSpOutPos)
	ON_BN_CLICKED(IDC_MV_RC_SP_OUT_POS, &DlgSysEpRc::OnBnClickedMvRcSpOutPos)
	ON_BN_CLICKED(IDC_GET_BD_RC_X_POS, &DlgSysEpRc::OnBnClickedGetBdRcXPos)
	ON_BN_CLICKED(IDC_BTN_BD_RC_X_POS, &DlgSysEpRc::OnBnClickedBtnBdRcXPos)
	ON_BN_CLICKED(IDC_GET_BD_RC_Y_POS, &DlgSysEpRc::OnBnClickedGetBdRcYPos)
	ON_BN_CLICKED(IDC_BTN_BD_RC_Y_POS, &DlgSysEpRc::OnBnClickedBtnBdRcYPos)
	ON_BN_CLICKED(IDC_GET_PKRC_BD_Y_POS, &DlgSysEpRc::OnBnClickedGetPkrcBdYPos)
	ON_BN_CLICKED(IDC_BTN_PKRC_BD_Y_POS, &DlgSysEpRc::OnBnClickedBtnPkrcBdYPos)
	ON_BN_CLICKED(IDC_GET_BD_RC_Z_PREP_POS, &DlgSysEpRc::OnBnClickedGetBdRcZPrepPos)
	ON_BN_CLICKED(IDC_BTN_BD_RC_Z_PREP_POS, &DlgSysEpRc::OnBnClickedBtnBdRcZPrepPos)
	ON_BN_CLICKED(IDC_GET_BD_RC_Z_POS, &DlgSysEpRc::OnBnClickedGetBdRcZPos)
	ON_BN_CLICKED(IDC_BTN_BD_RC_Z_POS, &DlgSysEpRc::OnBnClickedBtnBdRcZPos)
	ON_BN_CLICKED(IDC_GET_SP_Z_READY_POS, &DlgSysEpRc::OnBnClickedGetSpZReadyPos)
	ON_BN_CLICKED(IDC_MV_SP_Z_READY_POS, &DlgSysEpRc::OnBnClickedMvSpZReadyPos)
	ON_BN_CLICKED(IDC_GET_SP_Z_DL_POS, &DlgSysEpRc::OnBnClickedGetSpZDlPos)
	ON_BN_CLICKED(IDC_MV_SP_Z_DL_POS, &DlgSysEpRc::OnBnClickedMvSpZDlPos)
	ON_BN_CLICKED(IDC_GET_SP_Z_JL_POS, &DlgSysEpRc::OnBnClickedGetSpZJlPos)
	ON_BN_CLICKED(IDC_MV_SP_Z_JL_POS, &DlgSysEpRc::OnBnClickedMvSpZJlPos)
	ON_BN_CLICKED(IDC_GET_PREP_WORKTAB_PK_POS, &DlgSysEpRc::OnBnClickedGetPrepWorktabPkPos)
	ON_BN_CLICKED(IDC_MV_PREP_WORKTAB_PK_POS, &DlgSysEpRc::OnBnClickedMvPrepWorktabPkPos)
	ON_BN_CLICKED(IDC_GET_PREP_WORKTAB_PK_POS_Y, &DlgSysEpRc::OnBnClickedGetPrepWorktabPkPosY)
	ON_BN_CLICKED(IDC_MV_PREP_WORKTAB_PK_POS_Y, &DlgSysEpRc::OnBnClickedMvPrepWorktabPkPosY)
	ON_BN_CLICKED(IDC_GET_WORKTAB_PK_POS, &DlgSysEpRc::OnBnClickedGetWorktabPkPos)
	ON_BN_CLICKED(IDC_MV_WORKTAB_PK_POS, &DlgSysEpRc::OnBnClickedMvWorktabPkPos)
	ON_BN_CLICKED(IDC_GET_WORKTAB_PK_POS_Y, &DlgSysEpRc::OnBnClickedGetWorktabPkPosY)
	ON_BN_CLICKED(IDC_MV_WORKTAB_PK_POS_Y, &DlgSysEpRc::OnBnClickedMvWorktabPkPosY)
	ON_BN_CLICKED(IDC_GET_WORKTAB_OUT_POS, &DlgSysEpRc::OnBnClickedGetWorktabOutPos)
	ON_BN_CLICKED(IDC_MV_WORKTAB_OUT_POS, &DlgSysEpRc::OnBnClickedMvWorktabOutPos)
	ON_BN_CLICKED(IDC_GET_WORKTAB_OUT_POS_Y, &DlgSysEpRc::OnBnClickedGetWorktabOutPosY)
	ON_BN_CLICKED(IDC_MV_WORKTAB_OUT_POS_Y, &DlgSysEpRc::OnBnClickedMvWorktabOutPosY)
	ON_BN_CLICKED(IDC_CHECK_JUMP4_RC2_FLAG, &DlgSysEpRc::OnBnClickedCheckJump4Rc2Flag)
	ON_BN_CLICKED(IDC_CHECK_RC_PK_PURG_FLAG, &DlgSysEpRc::OnBnClickedCheckRcPkPurgFlag)
	ON_BN_CLICKED(IDC_CHK_RC_FAIL_MODE, &DlgSysEpRc::OnBnClickedChkRcFailMode)
	ON_BN_CLICKED(IDC_GET_PREP_WORKTAB_OUT_POS, &DlgSysEpRc::OnBnClickedGetPrepWorktabOutPos)
	ON_BN_CLICKED(IDC_MV_PREP_WORKTAB_OUT_POS, &DlgSysEpRc::OnBnClickedMvPrepWorktabOutPos)
	ON_BN_CLICKED(IDC_GET_PREP_WORKTAB_OUT_POS_Y, &DlgSysEpRc::OnBnClickedGetPrepWorktabOutPosY)
	ON_BN_CLICKED(IDC_MV_PREP_WORKTAB_OUT_POS_Y, &DlgSysEpRc::OnBnClickedMvPrepWorktabOutPosY)
	ON_BN_CLICKED(IDC_GET_PREP_RCTAB_IN_POS_X, &DlgSysEpRc::OnBnClickedGetPrepRctabInPosX)
	ON_BN_CLICKED(IDC_MV_PREP_RCTAB_IN_POS_X, &DlgSysEpRc::OnBnClickedMvPrepRctabInPosX)
	ON_BN_CLICKED(IDC_GET_PREP_RCTAB_IN_POS_Y, &DlgSysEpRc::OnBnClickedGetPrepRctabInPosY)
	ON_BN_CLICKED(IDC_MV_PREP_RCTAB_IN_POS_Y, &DlgSysEpRc::OnBnClickedMvPrepRctabInPosY)
	ON_BN_CLICKED(IDC_GET_RCTAB_IN_POS_X, &DlgSysEpRc::OnBnClickedGetRctabInPosX)
	ON_BN_CLICKED(IDC_MV_RCTAB_IN_POS_X, &DlgSysEpRc::OnBnClickedMvRctabInPosX)
	ON_BN_CLICKED(IDC_GET_RCTAB_IN_POS_Y, &DlgSysEpRc::OnBnClickedGetRctabInPosY)
	ON_BN_CLICKED(IDC_MV_RCTAB_IN_POS_Y, &DlgSysEpRc::OnBnClickedMvRctabInPosY)
	ON_BN_CLICKED(IDC_GET_RCTAB_OUT_POS_X, &DlgSysEpRc::OnBnClickedGetRctabOutPosX)
	ON_BN_CLICKED(IDC_MV_RCTAB_OUT_POS_X, &DlgSysEpRc::OnBnClickedMvRctabOutPosX)
	ON_BN_CLICKED(IDC_GET_RCTAB_OUT_POS_Y, &DlgSysEpRc::OnBnClickedGetRctabOutPosY)
	ON_BN_CLICKED(IDC_MV_RCTAB_OUT_POS_Y, &DlgSysEpRc::OnBnClickedMvRctabOutPosY)
	ON_BN_CLICKED(IDC_GET_EP2_Z_READY_POS, &DlgSysEpRc::OnBnClickedGetEp2ZReadyPos)
	ON_BN_CLICKED(IDC_MV_EP2_Z_READY_POS, &DlgSysEpRc::OnBnClickedMvEp2ZReadyPos)
	ON_BN_CLICKED(IDC_GET_EP2_X_READY_POS, &DlgSysEpRc::OnBnClickedGetEp2XReadyPos)
	ON_BN_CLICKED(IDC_MV_EP2_X_READY_POS, &DlgSysEpRc::OnBnClickedMvEp2XReadyPos)
	ON_BN_CLICKED(IDC_GET_EP2_Y_READY_POS, &DlgSysEpRc::OnBnClickedGetEp2YReadyPos)
	ON_BN_CLICKED(IDC_MV_EP2_Y_READY_POS, &DlgSysEpRc::OnBnClickedMvEp2YReadyPos)
	ON_BN_CLICKED(IDC_GET_EP2_Z_PREP_EP_POS, &DlgSysEpRc::OnBnClickedGetEp2ZPrepEpPos)
	ON_BN_CLICKED(IDC_MV_EP2_Z_PREP_EP_POS, &DlgSysEpRc::OnBnClickedMvEp2ZPrepEpPos)
	ON_BN_CLICKED(IDC_GET_EP2_Z_EP_POS, &DlgSysEpRc::OnBnClickedGetEp2ZEpPos)
	ON_BN_CLICKED(IDC_MV_EP2_Z_EP_POS, &DlgSysEpRc::OnBnClickedMvEp2ZEpPos)
	ON_BN_CLICKED(IDC_GET_EP1_OFFSETX, &DlgSysEpRc::OnBnClickedGetEp1Offsetx)
	ON_BN_CLICKED(IDC_MV_EP1_OFFSETX, &DlgSysEpRc::OnBnClickedMvEp1Offsetx)
	ON_BN_CLICKED(IDC_GET_EP1_OFFSETY, &DlgSysEpRc::OnBnClickedGetEp1Offsety)
	ON_BN_CLICKED(IDC_MV_EP1_OFFSETY, &DlgSysEpRc::OnBnClickedMvEp1Offsety)
	ON_BN_CLICKED(IDC_GET_EP2_OFFSETX, &DlgSysEpRc::OnBnClickedGetEp2Offsetx)
	ON_BN_CLICKED(IDC_MV_EP2_OFFSETX, &DlgSysEpRc::OnBnClickedMvEp2Offsetx)
	ON_BN_CLICKED(IDC_GET_EP2_OFFSETY, &DlgSysEpRc::OnBnClickedGetEp2Offsety)
	ON_BN_CLICKED(IDC_MV_EP2_OFFSETY, &DlgSysEpRc::OnBnClickedMvEp2Offsety)
	ON_BN_CLICKED(IDC_GET_EPTAB_TRIP_POSX, &DlgSysEpRc::OnBnClickedGetEptabTripPosx)
	ON_BN_CLICKED(IDC_GET_EPTAB_TRIP_POSY, &DlgSysEpRc::OnBnClickedGetEptabTripPosy)
	ON_BN_CLICKED(IDC_MV_EPTAB_TRIP_POSX, &DlgSysEpRc::OnBnClickedMvEptabTripPosx)
	ON_BN_CLICKED(IDC_MV_EPTAB_TRIP_POSY, &DlgSysEpRc::OnBnClickedMvEptabTripPosy)
	ON_BN_CLICKED(IDC_CHK_SEND2_VAC_OFF, &DlgSysEpRc::OnBnClickedChkSend2VacOff)
	ON_BN_CLICKED(IDC_GET_EPTAB_CLEAN_POSX, &DlgSysEpRc::OnBnClickedGetEptabCleanPosx)
	ON_BN_CLICKED(IDC_MV_EPTAB_CLEAN_POSX, &DlgSysEpRc::OnBnClickedMvEptabCleanPosx)
	ON_BN_CLICKED(IDC_GET_EPTAB_CLEAN_POSY, &DlgSysEpRc::OnBnClickedGetEptabCleanPosy)
	ON_BN_CLICKED(IDC_MV_EPTAB_CLEAN_POSY, &DlgSysEpRc::OnBnClickedMvEptabCleanPosy)
	ON_BN_CLICKED(IDC_GET_PK_CLAW_PK_POS, &DlgSysEpRc::OnBnClickedGetPkClawPkPos)
	ON_BN_CLICKED(IDC_MV_PK_CLAW_PK_POS, &DlgSysEpRc::OnBnClickedMvPkClawPkPos)
	ON_BN_CLICKED(IDC_GET_PK_CLAW_OUT_POS, &DlgSysEpRc::OnBnClickedGetPkClawOutPos)
	ON_BN_CLICKED(IDC_MV_PK_CLAW_OUT_POS, &DlgSysEpRc::OnBnClickedMvPkClawOutPos)
	ON_BN_CLICKED(IDC_CHK_SEND2_JL_SYN, &DlgSysEpRc::OnBnClickedChkSend2JlSyn)
	ON_BN_CLICKED(IDC_CHK_SEND2_UN_SYN, &DlgSysEpRc::OnBnClickedChkSend2UnSyn)
END_MESSAGE_MAP()


// DlgSysRcOut 消息处理程序


BOOL DlgSysEpRc::OnInitDialog()
{
	CDialogBasEx::OnInitDialog();

	// TODO:  在此添加额外的初始化
	m_EditPkClawPkPos.SubclassDlgItem(IDC_EDIT_PK_CLAW_PK_POS, this);
	m_EditPkClawPutPos.SubclassDlgItem(IDC_EDIT_PK_CLAW_OUT_POS, this);
	m_EditEp2ZReadyPos.SubclassDlgItem(IDC_EDIT_EP2_Z_READY_POS,this);
	m_EditEp2XReadyPos.SubclassDlgItem(IDC_EDIT_EP2_X_READY_POS,this);
	m_EditEp2YReadyPos.SubclassDlgItem(IDC_EDIT_EP2_Y_READY_POS,this);
	m_EditEp2ZPrepEpPos.SubclassDlgItem(IDC_EDIT_EP2_Z_PREP_EP_POS,this);

	m_EditEpZReadyPos.SubclassDlgItem(IDC_EDIT_EP_Z_READY_POS,this);
	m_EditEpXReadyPos.SubclassDlgItem(IDC_EDIT_EP_X_READY_POS,this);
	m_EditEpYReadyPos.SubclassDlgItem(IDC_EDIT_EP_Y_READY_POS,this);
	m_EditEpZPrepEpPos.SubclassDlgItem(IDC_EDIT_EP_Z_PREP_EP_POS,this);
	m_EditEpZEpPos.SubclassDlgItem(IDC_EDIT_EP_Z_EP_POS,this);
	m_EditEpZ2EpPos.SubclassDlgItem(IDC_EDIT_EP2_Z_EP_POS,this);

	m_EditEp1OffsetX.SubclassDlgItem(IDC_EDIT_EP1_OFFSETX,this);
	m_EditEp2OffsetX.SubclassDlgItem(IDC_EDIT_EP2_OFFSETX,this);
	m_EditEp1OffsetY.SubclassDlgItem(IDC_EDIT_EP1_OFFSETY,this);
	m_EditEp2OffsetY.SubclassDlgItem(IDC_EDIT_EP2_OFFSETY,this);

	m_EditPkRcZReadyPos.SubclassDlgItem(IDC_EDIT_PK_RC_Z_READY_POS,this);
	m_EditPkRcXPkPos.SubclassDlgItem(IDC_EDIT_PK_RC_X_PK_POS,this);
	m_EditPkRcYPkPos.SubclassDlgItem(IDC_EDIT_PK_RC_Y_PK_POS,this);
	m_EditPKRcZPrepPkPos.SubclassDlgItem(IDC_EDIT_PK_RC_Z_PREP_PK_POS,this);
	m_EditPkRcZPkPos.SubclassDlgItem(IDC_EDIT_PK_RC_Z_PK_POS,this);
	m_EditPkRcBadPos.SubclassDlgItem(IDC_EDIT_PK_RC_BAD_POS,this);

	m_EditRcSpInPos.SubclassDlgItem(IDC_EDIT_RC_SP_IN_POS,this);
	m_EditRcSpOutPos.SubclassDlgItem(IDC_EDIT_RC_SP_OUT_POS,this);

	m_EditBdRcXPos.SubclassDlgItem(IDC_EDIT_BD_RC_X_POS,this);
	m_EditBdRcYPos.SubclassDlgItem(IDC_EDIT_BD_RC_Y_POS,this);
	m_EditPkRcBdYPos.SubclassDlgItem(IDC_EDIT_PKRC_BD_Y_POS,this);
	m_EditBdRcZPrepPos.SubclassDlgItem(IDC_EDIT_BD_RC_Z_PREP_POS,this);
	m_EditBdRcZPos.SubclassDlgItem(IDC_EDIT_BD_RC_Z_POS,this);

	m_EditSpZReadyPos.SubclassDlgItem(IDC_EDIT_SP_Z_READY_POS,this);
	m_EditSpZDlPos.SubclassDlgItem(IDC_EDIT_SP_Z_DL_POS,this);
	m_EditSPZZlPos.SubclassDlgItem(IDC_EDIT_SP_Z_JL_POS,this);

	m_EditSpTTLayer.SubclassDlgItem(IDC_EDIT_SP_TT_LAYER,this);

	m_EditPrepWorkTabPkPos.SubclassDlgItem(IDC_EDIT_PREP_WORKTAB_PK_POS,this);
	m_EditPrepWorkTabPkPosY.SubclassDlgItem(IDC_EDIT_PREP_WORKTAB_PK_POS_Y,this);
	m_EditWorkTabPkPos.SubclassDlgItem(IDC_EDIT_WORKTAB_PK_POS,this);
	m_EditWorkTabPkPosY.SubclassDlgItem(IDC_EDIT_WORKTAB_PK_POS_Y,this);
	m_EditWorkTabOutPos.SubclassDlgItem(IDC_EDIT_WORKTAB_OUT_POS,this);
	m_EditWorkTabOutPosY.SubclassDlgItem(IDC_EDIT_WORKTAB_OUT_POS_Y,this);

	m_EditEPTabTripPosX.SubclassDlgItem(IDC_EDIT_EPTAB_TRIP_POSX,this);
	m_EditEPTabTripPosY.SubclassDlgItem(IDC_EDIT_EPTAB_TRIP_POSY,this);

	m_EditEPTabCleanPosX.SubclassDlgItem(IDC_EDIT_EPTAB_CLEAN_POSX, this);
	m_EditEPTabCleanPosY.SubclassDlgItem(IDC_EDIT_EPTAB_CLEAN_POSY, this);

	m_EditPrepEpTabOutPosX.SubclassDlgItem(IDC_EDIT_PREP_WORKTAB_OUT_POS,this);
	m_EditPrepEpTabOutPosY.SubclassDlgItem(IDC_EDIT_PREP_WORKTAB_OUT_POS_Y,this);

	m_EditPrepRcTabInPosX.SubclassDlgItem(IDC_EDIT_PREP_RCTAB_IN_POS_X,this);
	m_EditPrepRcTabInPosY.SubclassDlgItem(IDC_EDIT_PREP_RCTAB_IN_POS_Y,this);
	m_EditRcTabInPosX.SubclassDlgItem(IDC_EDIT_RCTAB_IN_POS_X,this);
	m_EditRcTabInPosY.SubclassDlgItem(IDC_EDIT_RCTAB_IN_POS_Y,this);
	m_EditRcTabOutPosX.SubclassDlgItem(IDC_EDIT_RCTAB_OUT_POS_X,this);
	m_EditRcTabOutPosY.SubclassDlgItem(IDC_EDIT_RCTAB_OUT_POS_Y,this);

	m_ChkSend2VacOff.SubclassDlgItem(IDC_CHK_SEND2_VAC_OFF, this);
	m_BtnChkRcVac.SubclassDlgItem(IDC_CHECK_RC_VAC, this);
	m_ChkPkClawVac.SubclassDlgItem(IDC_CHK_PKCLAW_VAC, this);
	m_ChkPkClawUDSyn.SubclassDlgItem(IDC_CHK_PKCLAW_SYN, this);
	m_ChkSend2UDSyn.SubclassDlgItem(IDC_CHK_SEND2_UN_SYN, this);
	m_ChkSend2JlSyn.SubclassDlgItem(IDC_CHK_SEND2_JL_SYN, this);
	m_ChkSend3Jl1Syn.SubclassDlgItem(IDC_CHK_SEND3_JL1_SYN, this);
	m_ChkSend3Jl2Syn.SubclassDlgItem(IDC_CHK_SEND3_JL2_SYN, this);
	m_ChkSend3Jl3Syn.SubclassDlgItem(IDC_CHK_SEND3_JL3_SYN, this);
	m_ChkSend3Jl4Syn.SubclassDlgItem(IDC_CHK_SEND3_JL4_SYN, this);
	m_ChkSp1Syn.SubclassDlgItem(IDC_CHK_SP1_SYN, this);
	m_ChkSp2Syn.SubclassDlgItem(IDC_CHK_SP2_SYN, this);

	m_EditAfterCloseEp2.SubclassDlgItem(IDC_EDIT_AFTER_CLOSE_EP2, this);
	m_EditPreptPcs.SubclassDlgItem(IDC_EDIT_PREPT_PCS, this);


	int nVal = 0,nMax = 10000000,nMin = -10000000;
	//double dVal = 0.0,nMax = 10000.00,nMin = -10000.00;
	m_EditEp2ZReadyPos.SetParams(nMax,nMin);
	m_EditEp2XReadyPos.SetParams(nMax,nMin);
	m_EditEp2YReadyPos.SetParams(nMax,nMin);
	m_EditEp2ZPrepEpPos.SetParams(nMax,nMin);

	m_EditEpZReadyPos.SetParams(nMax,nMin);
	m_EditEpXReadyPos.SetParams(nMax,nMin);
	m_EditEpYReadyPos.SetParams(nMax,nMin);
	m_EditEpZPrepEpPos.SetParams(nMax,nMin);
	m_EditEpZEpPos.SetParams(nMax,nMin);
	m_EditEpZ2EpPos.SetParams(nMax,nMin);

	m_EditEp1OffsetX.SetParams(nMax,nMin);
	m_EditEp2OffsetX.SetParams(nMax,nMin);
	m_EditEp1OffsetY.SetParams(nMax,nMin);
	m_EditEp2OffsetY.SetParams(nMax,nMin);

	m_EditPkRcZReadyPos.SetParams(nMax,nMin);
	m_EditPkRcXPkPos.SetParams(nMax,nMin);
	m_EditPkRcYPkPos.SetParams(nMax,nMin);
	m_EditPKRcZPrepPkPos.SetParams(nMax,nMin);
	m_EditPkRcZPkPos.SetParams(nMax,nMin);
	m_EditPkRcBadPos.SetParams(nMax,nMin);

	m_EditRcSpInPos.SetParams(nMax,nMin);
	m_EditRcSpOutPos.SetParams(nMax,nMin);

	m_EditBdRcXPos.SetParams(nMax,nMin);
	m_EditBdRcYPos.SetParams(nMax,nMin);
	m_EditPkRcBdYPos.SetParams(nMax,nMin);
	m_EditBdRcZPrepPos.SetParams(nMax,nMin);
	m_EditBdRcZPos.SetParams(nMax,nMin);

	m_EditSpZReadyPos.SetParams(nMax,nMin);
	m_EditSpZDlPos.SetParams(nMax,nMin);
	m_EditSPZZlPos.SetParams(nMax,nMin);

	m_EditSpTTLayer.SetParams(nMax,nMin);

	m_EditAfterCloseEp2.SetParams(nMax, nMin);
	m_EditPreptPcs.SetParams(1000, 2);

	m_EditPrepWorkTabPkPos.SetParams(nMax,nMin);
	m_EditPrepWorkTabPkPosY.SetParams(nMax,nMin);
	m_EditWorkTabPkPos.SetParams(nMax,nMin);
	m_EditWorkTabPkPosY.SetParams(nMax,nMin);

	m_EditWorkTabOutPos.SetParams(nMax,nMin);
	m_EditWorkTabOutPosY.SetParams(nMax,nMin);

	m_EditEPTabTripPosX.SetParams(nMax,nMin);
	m_EditEPTabTripPosY.SetParams(nMax,nMin);

	m_EditEPTabCleanPosX.SetParams(nMax, nMin);
	m_EditEPTabCleanPosY.SetParams(nMax, nMin);

	m_EditPrepEpTabOutPosX.SetParams(nMax,nMin);
	m_EditPrepEpTabOutPosY.SetParams(nMax,nMin);

	m_EditPrepRcTabInPosX.SetParams(nMax,nMin);
	m_EditPrepRcTabInPosY.SetParams(nMax,nMin);
	m_EditRcTabInPosX.SetParams(nMax,nMin);
	m_EditRcTabInPosY.SetParams(nMax,nMin);
	m_EditRcTabOutPosX.SetParams(nMax,nMin);
	m_EditRcTabOutPosY.SetParams(nMax,nMin);

	m_EditPkClawPkPos.SetParams(nMax, nMin);
	m_EditPkClawPutPos.SetParams(nMax, nMin);

	m_VecBtnID.push_back(IDC_GET_PK_CLAW_PK_POS);
	m_VecBtnID.push_back(IDC_MV_PK_CLAW_PK_POS);
	m_VecBtnID.push_back(IDC_GET_PK_CLAW_OUT_POS);
	m_VecBtnID.push_back(IDC_MV_PK_CLAW_OUT_POS);

	m_VecBtnID.push_back(IDC_GET_EP2_Z_READY_POS);
	m_VecBtnID.push_back(IDC_GET_EP2_X_READY_POS);
	m_VecBtnID.push_back(IDC_GET_EP2_Y_READY_POS);
	m_VecBtnID.push_back(IDC_GET_EP2_Z_PREP_EP_POS);
	m_VecBtnID.push_back(IDC_MV_EP2_Z_READY_POS);
	m_VecBtnID.push_back(IDC_MV_EP2_X_READY_POS);
	m_VecBtnID.push_back(IDC_MV_EP2_Y_READY_POS);
	m_VecBtnID.push_back(IDC_MV_EP2_Z_PREP_EP_POS);

	m_VecBtnID.push_back(IDC_GET_EP_Z_READY_POS);
	m_VecBtnID.push_back(IDC_GET_EP_X_READY_POS);
	m_VecBtnID.push_back(IDC_GET_EP_Y_READY_POS);
	m_VecBtnID.push_back(IDC_GET_EP_Z_PREP_EP_POS);
	m_VecBtnID.push_back(IDC_GET_EP2_Z_EP_POS);
	m_VecBtnID.push_back(IDC_GET_EP_Z_EP_POS);
	m_VecBtnID.push_back(IDC_GET_EP1_OFFSETX);
	m_VecBtnID.push_back(IDC_GET_EP2_OFFSETX);
	m_VecBtnID.push_back(IDC_GET_EP1_OFFSETY);
	m_VecBtnID.push_back(IDC_GET_EP2_OFFSETY);
	m_VecBtnID.push_back(IDC_MV_EP_Z_READY_POS);
	m_VecBtnID.push_back(IDC_MV_EP_X_READY_POS);
	m_VecBtnID.push_back(IDC_MV_EP_Y_READY_POS);
	m_VecBtnID.push_back(IDC_MV_EP_Z_PREP_EP_POS);
	m_VecBtnID.push_back(IDC_MV_EP_Z_EP_POS);
	m_VecBtnID.push_back(IDC_MV_EP2_Z_EP_POS);
	m_VecBtnID.push_back(IDC_MV_EP1_OFFSETX);
	m_VecBtnID.push_back(IDC_MV_EP2_OFFSETX);
	m_VecBtnID.push_back(IDC_MV_EP1_OFFSETY);
	m_VecBtnID.push_back(IDC_MV_EP2_OFFSETY);

	m_VecBtnID.push_back(IDC_GET_PK_RC_Z_READY_POS);
	m_VecBtnID.push_back(IDC_GET_PK_RC_X_PK_POS);
	m_VecBtnID.push_back(IDC_GET_PK_RC_Y_PK_POS);
	m_VecBtnID.push_back(IDC_GET_PK_RC_Z_PREP_PK_POS);
	m_VecBtnID.push_back(IDC_GET_PK_RC_Z_PK_POS);
	m_VecBtnID.push_back(IDC_GET_PK_RC_BAD_POS);
	m_VecBtnID.push_back(IDC_BTN_PK_RC_Z_READY_POS);
	m_VecBtnID.push_back(IDC_BTN_PK_RC_X_PK_POS);
	m_VecBtnID.push_back(IDC_BTN_PK_RC_Y_PK_POS);
	m_VecBtnID.push_back(IDC_BTN_PK_RC_Z_PREP_PK_POS);
	m_VecBtnID.push_back(IDC_BTN_PK_RC_Z_PK_POS);
	m_VecBtnID.push_back(IDC_BTN_PK_RC_BAD_POS);

	m_VecBtnID.push_back(IDC_GET_RC_SP_IN_POS);
	m_VecBtnID.push_back(IDC_GET_RC_SP_OUT_POS);
	m_VecBtnID.push_back(IDC_MV_RC_SP_IN_POS);
	m_VecBtnID.push_back(IDC_MV_RC_SP_OUT_POS);

	m_VecBtnID.push_back(IDC_GET_BD_RC_X_POS);
	m_VecBtnID.push_back(IDC_GET_BD_RC_Y_POS);
	m_VecBtnID.push_back(IDC_GET_PKRC_BD_Y_POS);
	m_VecBtnID.push_back(IDC_GET_BD_RC_Z_PREP_POS);
	m_VecBtnID.push_back(IDC_GET_BD_RC_Z_POS);
	m_VecBtnID.push_back(IDC_BTN_BD_RC_X_POS);
	m_VecBtnID.push_back(IDC_BTN_BD_RC_Y_POS);
	m_VecBtnID.push_back(IDC_BTN_PKRC_BD_Y_POS);
	m_VecBtnID.push_back(IDC_BTN_BD_RC_Z_PREP_POS);
	m_VecBtnID.push_back(IDC_BTN_BD_RC_Z_POS);

	m_VecBtnID.push_back(IDC_GET_SP_Z_READY_POS);
	m_VecBtnID.push_back(IDC_GET_SP_Z_DL_POS);
	m_VecBtnID.push_back(IDC_GET_SP_Z_JL_POS);
	m_VecBtnID.push_back(IDC_MV_SP_Z_READY_POS);
	m_VecBtnID.push_back(IDC_MV_SP_Z_DL_POS);
	m_VecBtnID.push_back(IDC_MV_SP_Z_JL_POS);

	m_VecBtnID.push_back(IDC_GET_WORKTAB_PK_POS);
	m_VecBtnID.push_back(IDC_GET_WORKTAB_OUT_POS);
	m_VecBtnID.push_back(IDC_GET_WORKTAB_PK_POS_Y);
	m_VecBtnID.push_back(IDC_GET_WORKTAB_OUT_POS_Y);
	m_VecBtnID.push_back(IDC_GET_EPTAB_TRIP_POSX);
	m_VecBtnID.push_back(IDC_GET_EPTAB_TRIP_POSY);
	m_VecBtnID.push_back(IDC_GET_EPTAB_CLEAN_POSX);
	m_VecBtnID.push_back(IDC_GET_EPTAB_CLEAN_POSY);
	m_VecBtnID.push_back(IDC_MV_EPTAB_CLEAN_POSX);
	m_VecBtnID.push_back(IDC_MV_EPTAB_CLEAN_POSY);

	m_VecBtnID.push_back(IDC_GET_PREP_WORKTAB_PK_POS);
	m_VecBtnID.push_back(IDC_GET_PREP_WORKTAB_PK_POS_Y);
	m_VecBtnID.push_back(IDC_MV_PREP_WORKTAB_PK_POS);
	m_VecBtnID.push_back(IDC_MV_PREP_WORKTAB_PK_POS_Y);

	m_VecBtnID.push_back(IDC_MV_WORKTAB_PK_POS);
	m_VecBtnID.push_back(IDC_MV_WORKTAB_OUT_POS);
	m_VecBtnID.push_back(IDC_MV_WORKTAB_PK_POS_Y);
	m_VecBtnID.push_back(IDC_MV_WORKTAB_OUT_POS_Y);
	m_VecBtnID.push_back(IDC_MV_EPTAB_TRIP_POSX);
	m_VecBtnID.push_back(IDC_MV_EPTAB_TRIP_POSY);

	m_VecBtnID.push_back(IDC_GET_PREP_WORKTAB_OUT_POS);
	m_VecBtnID.push_back(IDC_GET_PREP_WORKTAB_OUT_POS_Y);
	m_VecBtnID.push_back(IDC_MV_PREP_WORKTAB_OUT_POS);
	m_VecBtnID.push_back(IDC_MV_PREP_WORKTAB_OUT_POS_Y);

	m_VecBtnID.push_back(IDC_GET_PREP_RCTAB_IN_POS_X);
	m_VecBtnID.push_back(IDC_GET_PREP_RCTAB_IN_POS_Y);
	m_VecBtnID.push_back(IDC_GET_RCTAB_IN_POS_X);
	m_VecBtnID.push_back(IDC_GET_RCTAB_IN_POS_Y);
	m_VecBtnID.push_back(IDC_GET_RCTAB_OUT_POS_X);
	m_VecBtnID.push_back(IDC_GET_RCTAB_OUT_POS_Y);
	m_VecBtnID.push_back(IDC_MV_PREP_RCTAB_IN_POS_X);
	m_VecBtnID.push_back(IDC_MV_PREP_RCTAB_IN_POS_Y);
	m_VecBtnID.push_back(IDC_MV_RCTAB_IN_POS_X);
	m_VecBtnID.push_back(IDC_MV_RCTAB_IN_POS_Y);
	m_VecBtnID.push_back(IDC_MV_RCTAB_OUT_POS_X);
	m_VecBtnID.push_back(IDC_MV_RCTAB_OUT_POS_Y);

	m_iMaxBtn = m_VecBtnID.size();
	m_pAllBtn= new CButtonEx[m_iMaxBtn];
	for (int i=0;i<m_iMaxBtn;i++)
	{
		m_pAllBtn[i].SubclassDlgItem(m_VecBtnID[i],this);
	}

	m_BtnChk_JUMP4_RC2_FLAG.SubclassDlgItem(IDC_CHECK_JUMP4_RC2_FLAG,this);
	m_BtnChk_RC_PK_PURG_FLAG.SubclassDlgItem(IDC_CHECK_RC_PK_PURG_FLAG,this);

	//m_ChkJumpEp.SubclassDlgItem(IDC_CHK_JUMP_EP,this);
	//m_ChkJumpRc.SubclassDlgItem(IDC_CHK_JUMP_RC, this);

	return TRUE;  // return TRUE unless you set the focus to a control
	// 异常: OCX 属性页应返回 FALSE
}


void DlgSysEpRc::OnShowWindow(BOOL bShow, UINT nStatus)
{
	CDialogBasEx::OnShowWindow(bShow, nStatus);

	// TODO: 在此处添加消息处理程序代码
	//if (bShow)
	//{
	//	::PostMessageA(gDlgMainBondWnd->GetSafeHwnd(),WM_USER_MAIN_PAGE_UPDOWN,1,0);
	//}
	//else
	//{
	//	::PostMessageA(gDlgMainBondWnd->GetSafeHwnd(),WM_USER_MAIN_PAGE_UPDOWN,0,0);
	//}

	if (bShow)
	{
		m_EditEp2ZReadyPos.InitVal(g_MachDat.GetPara(MACH_EP2_Z_READY_POS));
		m_EditEp2XReadyPos.InitVal(g_MachDat.GetPara(MACH_F_EP2_X_READY_POS));
		m_EditEp2YReadyPos.InitVal(g_MachDat.GetPara(MACH_F_EP2_Y_READY_POS));
		m_EditEp2ZPrepEpPos.InitVal(g_MachDat.GetPara(MACH_EP2_Z_PREP_EP_POS));

		m_EditEpZReadyPos.InitVal(g_MachDat.GetPara(MACH_EP1_Z_READY_POS));
		m_EditEpXReadyPos.InitVal(g_MachDat.GetPara(MACH_F_EP1_X_READY_POS));
		m_EditEpYReadyPos.InitVal(g_MachDat.GetPara(MACH_F_EP1_Y_READY_POS));
		m_EditEpZPrepEpPos.InitVal(g_MachDat.GetPara(MACH_EP_Z_PREP_EP_POS));
		m_EditEpZEpPos.InitVal(g_MachDat.GetPara(MACH_EP_Z_EP_POS));
		m_EditEpZ2EpPos.InitVal(g_MachDat.GetPara(MACH_EP_Z2_EP_POS));

		m_EditEp1OffsetX.InitVal(g_MachDat.GetPara(MACH_EP1_X_OFFSET));
		m_EditEp2OffsetX.InitVal(g_MachDat.GetPara(MACH_EP2_X_OFFSET));
		m_EditEp1OffsetY.InitVal(g_MachDat.GetPara(MACH_EP1_Y_OFFSET));
		m_EditEp2OffsetY.InitVal(g_MachDat.GetPara(MACH_EP2_Y_OFFSET));
		

		m_EditPkRcZReadyPos.InitVal(g_MachDat.GetPara(MACH_RC_PK_Z_POS));
		m_EditPkRcXPkPos.InitVal(g_MachDat.GetPara(MACH_F_PK_RC_X_PK_POS));
		m_EditPkRcYPkPos.InitVal(g_MachDat.GetPara(MACH_RC_PK_Y_POS));
		m_EditPKRcZPrepPkPos.InitVal(g_MachDat.GetPara(MACH_PK_RC_Z_PREP_PK_POS));
		m_EditPkRcZPkPos.InitVal(g_MachDat.GetPara(MACH_PK_RC_READY_Z_POS));
		m_EditPkRcBadPos.InitVal(g_MachDat.GetPara(MACH_F_PK_RC_BAD_POS));

		m_EditRcSpInPos.InitVal(g_MachDat.GetPara(MACH_F_RC_SP_IN_POS));
		m_EditRcSpOutPos.InitVal(g_MachDat.GetPara(MACH_F_RC_SP_OUT_POS));

		m_EditBdRcXPos.InitVal(g_MachDat.GetPara(MACH_RC_BD_X_POS));
		m_EditBdRcYPos.InitVal(g_MachDat.GetPara(MACH_RC_BD_Y_POS));
		m_EditPkRcBdYPos.InitVal(g_MachDat.GetPara(MACH_F_PK_RC_BD_Y_POS));
		m_EditBdRcZPrepPos.InitVal(g_MachDat.GetPara(MACH_BD_RC_Z_PRPE_POS));
		m_EditBdRcZPos.InitVal(g_MachDat.GetPara(MACH_RC_BD_Z_POS));	

		m_EditSpZReadyPos.InitVal(g_MachDat.GetPara(MACH_RC_SP_Z_READY_POS));
		m_EditSpZDlPos.InitVal(g_MachDat.GetPara(MACH_RC_SP_Z_DL_POS));
		m_EditSPZZlPos.InitVal(g_MachDat.GetPara(MACH_RC_SP_Z_JL_POS));

		m_EditSpTTLayer.InitVal(g_MachDat.GetPara(MACH_RC_SP_IN_TOTAL_LAYER));


		m_EditPrepWorkTabPkPos.InitVal(g_MachDat.GetPara(MACH_EPTAB_PREP_IN_POS_X));
		m_EditPrepWorkTabPkPosY.InitVal(g_MachDat.GetPara(MACH_EPTAB_PREP_IN_POS_Y));
		m_EditWorkTabPkPos.InitVal(g_MachDat.GetPara(MACH_EPTAB_INPUT_X));
		m_EditWorkTabPkPosY.InitVal(g_MachDat.GetPara(MACH_EPTAB_INPUT_Y));
		m_EditWorkTabOutPos.InitVal(g_MachDat.GetPara(MACH_EPTAB_OUTPUT_X));
		m_EditWorkTabOutPosY.InitVal(g_MachDat.GetPara(MACH_EPTAB_OUTPUT_Y));
		m_EditEPTabTripPosX.InitVal(g_MachDat.GetPara(MACH_EPTAB_TRIP_POS_X));
		m_EditEPTabTripPosY.InitVal(g_MachDat.GetPara(MACH_EPTAB_TRIP_POS_Y));
		m_EditEPTabCleanPosX.InitVal(g_MachDat.GetPara(MACH_EPTAB_CLEAN_POS_X));
		m_EditEPTabCleanPosY.InitVal(g_MachDat.GetPara(MACH_EPTAB_CLEAN_POS_Y));

		m_BtnChk_JUMP4_RC2_FLAG.SetCheck(g_MachDat.GetPara(MACH_RC_JMP4_RC2_FLAG));

		m_BtnChk_RC_PK_PURG_FLAG.SetCheck(g_MachDat.GetPara(MACH_RC_PK_PURG_FLAG));

		CheckDlgButton(IDC_CHK_RC_FAIL_MODE,g_MachDat.GetPara(MACH_RC_FAIL_MODE));

		CheckDlgButton(IDC_CHK_JUMP_EP, g_MachDat.GetPara(MACH_JUMP_EP));
		CheckDlgButton(IDC_CHK_JUMP_RC, g_MachDat.GetPara(MACH_JUMP_RC));

		CheckDlgButton(IDC_CHECK_EP_ADJ, g_MachDat.GetPara(MACH_EP_ALG_MODE));
		CheckDlgButton(IDC_CHECK_EP_PERPT_CAL, g_MachDat.GetPara(MACH_EP_PREPT_SWITCH));

		if (IsDlgButtonChecked(IDC_CHK_RC_FAIL_MODE))
		{
			GetDlgItem(IDC_CHK_RC_FAIL_MODE)->SetWindowText("吸跳线失败去下一组");
		}
		else
		{
			GetDlgItem(IDC_CHK_RC_FAIL_MODE)->SetWindowText("吸跳线失败去下一点");
		}

		
		m_EditPrepEpTabOutPosX.InitVal(g_MachDat.GetPara(MACH_EPTAB_PREP_OUT_POS_X));
		m_EditPrepEpTabOutPosY.InitVal(g_MachDat.GetPara(MACH_EPTAB_PREP_OUT_POS_Y));

		m_EditPrepRcTabInPosX.InitVal(g_MachDat.GetPara(MACH_RCTAB_PREP_IN_POS_X));
		m_EditPrepRcTabInPosY.InitVal(g_MachDat.GetPara(MACH_RCTAB_PREP_IN_POS_Y));
		m_EditRcTabInPosX.InitVal(g_MachDat.GetPara(MACH_RCTAB_X_IN_POS));
		m_EditRcTabInPosY.InitVal(g_MachDat.GetPara(MACH_RCTAB_Y_IN_POS));
		m_EditRcTabOutPosX.InitVal(g_MachDat.GetPara(MACH_RCTAB_X_OUT_POS));
		m_EditRcTabOutPosY.InitVal(g_MachDat.GetPara(MACH_RCTAB_Y_OUT_POS));

		m_EditPkClawPkPos.InitVal(g_MachDat.GetPara(MACH_PK_CLAW_PK_POS));
		m_EditPkClawPutPos.InitVal(g_MachDat.GetPara(MACH_PK_CLAW_PUT_POS));


		m_EditAfterCloseEp2.InitVal(g_MachDat.GetPara(MACH_AFTER_CLOSE_EP2));
		m_EditPreptPcs.InitVal(g_MachDat.GetPara(MACH_EPO_PREPT_PCS));

		m_ChkSend2VacOff.SetCheck(g_MachDat.GetPara(MACH_SEND2_VAC_OFF));
		//m_BtnChkRcVac.Init(d_run.pOutBit[OUT_PK_RC_VAC]);
		m_ChkPkClawUDSyn.Init(d_run.pOutBit[OUT_PK_CLAW_UD_SYN]);
		m_ChkPkClawVac.Init(d_run.pOutBit[OUT_PK_CLAW_VAC]);
		m_ChkSend2UDSyn.Init(d_run.pOutBit[OUT_SEND1_UD_SYN]);
		m_ChkSend2JlSyn.Init(d_run.pOutBit[OUT_SEND_CLAW1_VAC]);
		//m_ChkSend3Jl1Syn.Init(d_run.pOutBit[OUT_SL_CLAW_VAC]);
		//m_ChkSend3Jl2Syn.Init(d_run.pOutBit[OUT_SL_CLAW_SYN2]);
		//m_ChkSend3Jl3Syn.Init(d_run.pOutBit[OUT_SL_CLAW_SYN3]);
		//m_ChkSend3Jl4Syn.Init(d_run.pOutBit[OUT_SL_CLAW_SYN4]);

		//m_ChkSp1Syn.Init(d_run.pOutBit[OUT_SP1_SYN]);
		//m_ChkSp2Syn.Init(d_run.pOutBit[OUT_SP2_SYN]);
	}
	else
	{
		g_MachDat.SetPara(MACH_SEND2_VAC_OFF, IsDlgButtonChecked(IDC_CHK_SEND2_VAC_OFF));
		g_MachDat.SetPara(MACH_EP2_Z_READY_POS,m_EditEp2ZReadyPos.GetNval());
		g_MachDat.SetPara(MACH_F_EP2_X_READY_POS,m_EditEp2XReadyPos.GetNval());
		g_MachDat.SetPara(MACH_F_EP2_Y_READY_POS,m_EditEp2YReadyPos.GetNval());
		g_MachDat.SetPara(MACH_EP2_Z_PREP_EP_POS,m_EditEp2ZPrepEpPos.GetNval());

		g_MachDat.SetPara(MACH_EP1_Z_READY_POS,m_EditEpZReadyPos.GetNval());
		g_MachDat.SetPara(MACH_F_EP1_X_READY_POS,m_EditEpXReadyPos.GetNval());
		g_MachDat.SetPara(MACH_F_EP1_Y_READY_POS,m_EditEpYReadyPos.GetNval());
		g_MachDat.SetPara(MACH_EP_Z_PREP_EP_POS,m_EditEpZPrepEpPos.GetNval());
		g_MachDat.SetPara(MACH_EP_Z_EP_POS,m_EditEpZEpPos.GetNval());
		g_MachDat.SetPara(MACH_EP_Z2_EP_POS,m_EditEpZ2EpPos.GetNval());

		g_MachDat.SetPara(MACH_EP1_X_OFFSET,m_EditEp1OffsetX.GetNval());
		g_MachDat.SetPara(MACH_EP2_X_OFFSET,m_EditEp2OffsetX.GetNval());
		g_MachDat.SetPara(MACH_EP1_Y_OFFSET,m_EditEp1OffsetY.GetNval());
		g_MachDat.SetPara(MACH_EP2_Y_OFFSET,m_EditEp2OffsetY.GetNval());

		g_MachDat.SetPara(MACH_RC_PK_Z_POS,m_EditPkRcZReadyPos.GetNval());
		g_MachDat.SetPara(MACH_F_PK_RC_X_PK_POS,m_EditPkRcXPkPos.GetNval());
		g_MachDat.SetPara(MACH_RC_PK_Y_POS,m_EditPkRcYPkPos.GetNval());
		g_MachDat.SetPara(MACH_PK_RC_Z_PREP_PK_POS,m_EditPKRcZPrepPkPos.GetNval());
		g_MachDat.SetPara(MACH_PK_RC_READY_Z_POS,m_EditPkRcZPkPos.GetNval());
		g_MachDat.SetPara(MACH_F_PK_RC_BAD_POS,m_EditPkRcBadPos.GetNval());

		g_MachDat.SetPara(MACH_F_RC_SP_IN_POS,m_EditRcSpInPos.GetNval());
		g_MachDat.SetPara(MACH_F_RC_SP_OUT_POS,m_EditRcSpOutPos.GetNval());

		g_MachDat.SetPara(MACH_RC_BD_X_POS,m_EditBdRcXPos.GetNval());
		g_MachDat.SetPara(MACH_RC_BD_Y_POS,m_EditBdRcYPos.GetNval());
		g_MachDat.SetPara(MACH_F_PK_RC_BD_Y_POS,m_EditPkRcBdYPos.GetNval());
		g_MachDat.SetPara(MACH_BD_RC_Z_PRPE_POS,m_EditBdRcZPrepPos.GetNval());
		g_MachDat.SetPara(MACH_RC_BD_Z_POS,m_EditBdRcZPos.GetNval());

		g_MachDat.SetPara(MACH_RC_SP_Z_READY_POS,m_EditSpZReadyPos.GetNval());
		g_MachDat.SetPara(MACH_RC_SP_Z_DL_POS,m_EditSpZDlPos.GetNval());
		g_MachDat.SetPara(MACH_RC_SP_Z_JL_POS,m_EditSPZZlPos.GetNval());

		g_MachDat.SetPara(MACH_RC_SP_IN_TOTAL_LAYER,m_EditSpTTLayer.GetNval());
		g_MachDat.SetPara(MACH_RC_SP_OUT_TOTAL_LAYER,m_EditSpTTLayer.GetNval());


		g_MachDat.SetPara(MACH_EPTAB_PREP_IN_POS_X,m_EditPrepWorkTabPkPos.GetNval());
		g_MachDat.SetPara(MACH_EPTAB_PREP_IN_POS_Y,m_EditPrepWorkTabPkPosY.GetNval());
		g_MachDat.SetPara(MACH_EPTAB_INPUT_X,m_EditWorkTabPkPos.GetNval());
		g_MachDat.SetPara(MACH_EPTAB_INPUT_Y,m_EditWorkTabPkPosY.GetNval());
		g_MachDat.SetPara(MACH_EPTAB_OUTPUT_X,m_EditWorkTabOutPos.GetNval());
		g_MachDat.SetPara(MACH_EPTAB_OUTPUT_Y,m_EditWorkTabOutPosY.GetNval());
		g_MachDat.SetPara(MACH_EPTAB_TRIP_POS_X,m_EditEPTabTripPosX.GetNval());
		g_MachDat.SetPara(MACH_EPTAB_TRIP_POS_Y,m_EditEPTabTripPosY.GetNval());
		g_MachDat.SetPara(MACH_EPTAB_CLEAN_POS_X, m_EditEPTabCleanPosX.GetNval());
		g_MachDat.SetPara(MACH_EPTAB_CLEAN_POS_Y, m_EditEPTabCleanPosY.GetNval());

		g_MachDat.SetPara(MACH_EPTAB_PREP_OUT_POS_X, m_EditPrepEpTabOutPosX.GetNval());
		g_MachDat.SetPara(MACH_EPTAB_PREP_OUT_POS_Y, m_EditPrepEpTabOutPosY.GetNval());

		g_MachDat.SetPara(MACH_RCTAB_PREP_IN_POS_X, m_EditPrepRcTabInPosX.GetNval());
		g_MachDat.SetPara(MACH_RCTAB_PREP_IN_POS_Y, m_EditPrepRcTabInPosY.GetNval());
		g_MachDat.SetPara(MACH_RCTAB_X_IN_POS, m_EditRcTabInPosX.GetNval());
		g_MachDat.SetPara(MACH_RCTAB_Y_IN_POS, m_EditRcTabInPosY.GetNval());
		g_MachDat.SetPara(MACH_RCTAB_X_OUT_POS, m_EditRcTabOutPosX.GetNval());
		g_MachDat.SetPara(MACH_RCTAB_Y_OUT_POS, m_EditRcTabOutPosY.GetNval());

		g_MachDat.SetPara(MACH_PK_CLAW_PK_POS, m_EditPkClawPkPos.GetNval());
		g_MachDat.SetPara(MACH_PK_CLAW_PUT_POS, m_EditPkClawPutPos.GetNval());

		g_MachDat.SetPara(MACH_AFTER_CLOSE_EP2, m_EditAfterCloseEp2.GetNval());
		g_MachDat.SetPara(MACH_EPO_PREPT_PCS, m_EditPreptPcs.GetNval());

		g_MachDat.SetPara(MACH_JUMP_EP, IsDlgButtonChecked(IDC_CHK_JUMP_EP));
		g_MachDat.SetPara(MACH_JUMP_RC, IsDlgButtonChecked(IDC_CHK_JUMP_RC));
		g_MachDat.SetPara(MACH_EP_ALG_MODE, IsDlgButtonChecked(IDC_CHECK_EP_ADJ));
		g_MachDat.SetPara(MACH_EP_PREPT_SWITCH, IsDlgButtonChecked(IDC_CHECK_EP_PERPT_CAL));


		d_run.pMtrEPZ1->MoveAbs(g_MachDat.GetPara(MACH_EP1_Z_READY_POS));
		//d_run.pMtrPkRcZ->MoveAbs(g_MachDat.GetPara(MACH_PK_RC_Z_READY_POS));


		{
			int rt = m_BtnChk_JUMP4_RC2_FLAG.GetCheck();
			g_MachDat.SetPara(MACH_RC_JMP4_RC2_FLAG,rt);

			rt =m_BtnChk_RC_PK_PURG_FLAG.GetCheck();
			g_MachDat.SetPara(MACH_RC_PK_PURG_FLAG,rt);


		}
		g_MachDat.SetPara(MACH_RC_FAIL_MODE,IsDlgButtonChecked(IDC_CHK_RC_FAIL_MODE));


		g_MachDat.Save();
		d_run.pMtrEPZ1->WaitStop();
		//d_run.pMtrPkRcZ->WaitStop();
	}
}



void DlgSysEpRc::OnBnClickedGetEpZReadyPos()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditEpZReadyPos.InitVal(d_run.pMtrEPZ1->GetPos());
}


void DlgSysEpRc::OnBnClickedMvEpZReadyPos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrEPZ1->MoveAbs(m_EditEpZReadyPos.GetNval());
	d_run.pMtrEPZ1->WaitStop();
}


void DlgSysEpRc::OnBnClickedGetEpXReadyPos()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditEpXReadyPos.InitVal(d_run.pMtrEPX1->GetPos());
}


void DlgSysEpRc::OnBnClickedMvEpXReadyPos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrEPX1->MoveAbs(m_EditEpXReadyPos.GetNval());
	d_run.pMtrEPX1->WaitStop();
}


void DlgSysEpRc::OnBnClickedGetEpYReadyPos()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditEpYReadyPos.InitVal(d_run.pMtrEPY1->GetPos());
}


void DlgSysEpRc::OnBnClickedMvEpYReadyPos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrEPY1->MoveAbs(m_EditEpYReadyPos.GetNval());
	d_run.pMtrEPY1->WaitStop();
}


void DlgSysEpRc::OnBnClickedGetEpZPrepEpPos()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditEpZPrepEpPos.InitVal(d_run.pMtrEPZ1->GetPos());
}


void DlgSysEpRc::OnBnClickedMvEpZPrepEpPos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrEPZ1->MoveAbs(m_EditEpZPrepEpPos.GetNval());
	d_run.pMtrEPZ1->WaitStop();
}


void DlgSysEpRc::OnBnClickedGetEpZEpPos()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditEpZEpPos.InitVal(d_run.pMtrEPZ1->GetPos());
}


void DlgSysEpRc::OnBnClickedMvEpZEpPos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrEPZ1->MoveAbs(m_EditEpZEpPos.GetNval());
	d_run.pMtrEPZ1->WaitStop();
}

void DlgSysEpRc::OnBnClickedGetEpZ2EpPos()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditEpZ2EpPos.InitVal(d_run.pMtrEPZ2->GetPos());
}


void DlgSysEpRc::OnBnClickedMvEpZ2EpPos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrEPZ2->MoveAbs(m_EditEpZ2EpPos.GetNval());
	d_run.pMtrEPZ2->WaitStop();
}


void DlgSysEpRc::OnBnClickedGetPkRcZReadyPos()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	//m_EditPkRcZReadyPos.InitVal(d_run.pMtrPkRcZ->GetPos()); 
}


void DlgSysEpRc::OnBnClickedBtnPkRcZReadyPos()
{
	if (!d_run.Get_AllReadOk()) return;
	//d_run.pMtrPkRcZ->MoveAbs(m_EditPkRcZReadyPos.GetNval());
	//d_run.pMtrPkRcZ->WaitStop();
}


void DlgSysEpRc::OnBnClickedGetPkRcXPkPos()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	//m_EditPkRcXPkPos.InitVal(d_run.pMtrSpX->GetPos()); 
}


void DlgSysEpRc::OnBnClickedBtnPkRcXPkPos()
{
	if (!d_run.Get_AllReadOk()) return;
	//d_run.pMtrSpX->MoveAbs(m_EditPkRcXPkPos.GetNval());
	//d_run.pMtrSpX->WaitStop();
}


void DlgSysEpRc::OnBnClickedGetPkRcYPkPos()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	//m_EditPkRcYPkPos.InitVal(d_run.pMtrPkRcY->GetPos());
}


void DlgSysEpRc::OnBnClickedBtnPkRcYPkPos()
{
	if (!d_run.Get_AllReadOk()) return;
	//d_run.pMtrPkRcY->MoveAbs(m_EditPkRcYPkPos.GetNval());
	//d_run.pMtrPkRcY->WaitStop();
}


void DlgSysEpRc::OnBnClickedGetPkRcZPrepPkPos()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	//m_EditPKRcZPrepPkPos.InitVal(d_run.pMtrPkRcZ->GetPos());
}


void DlgSysEpRc::OnBnClickedBtnPkRcZPrepPkPos()
{
	if (!d_run.Get_AllReadOk()) return;
	//d_run.pMtrPkRcZ->MoveAbs(m_EditPKRcZPrepPkPos.GetNval());
	//d_run.pMtrPkRcZ->WaitStop();
}


void DlgSysEpRc::OnBnClickedGetPkRcZPkPos()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	//m_EditPkRcZPkPos.InitVal(d_run.pMtrPkRcZ->GetPos());
}


void DlgSysEpRc::OnBnClickedBtnPkRcZPkPos()
{
	if (!d_run.Get_AllReadOk()) return;
	//d_run.pMtrPkRcZ->MoveAbs(m_EditPkRcZPkPos.GetNval());
	//d_run.pMtrPkRcZ->WaitStop();
}


void DlgSysEpRc::OnBnClickedGetPkRcBadPos()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	//m_EditPkRcBadPos.InitVal(d_run.pMtrPkRcY->GetPos());
}


void DlgSysEpRc::OnBnClickedBtnPkRcBadPos()
{
	if (!d_run.Get_AllReadOk()) return;
	//d_run.pMtrPkRcY->MoveAbs(m_EditPkRcBadPos.GetNval());
	//d_run.pMtrPkRcY->WaitStop();
}


void DlgSysEpRc::OnBnClickedGetRcSpInPos()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	//m_EditRcSpInPos.InitVal(d_run.pMtrSpX->GetPos());
}


void DlgSysEpRc::OnBnClickedMvRcSpInPos()
{
	if (!d_run.Get_AllReadOk()) return;
	//d_run.pMtrSpX->MoveAbs(m_EditRcSpInPos.GetNval());
	//d_run.pMtrSpX->WaitStop();
}


void DlgSysEpRc::OnBnClickedGetRcSpOutPos()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	//m_EditRcSpOutPos.InitVal(d_run.pMtrSpX->GetPos());
}


void DlgSysEpRc::OnBnClickedMvRcSpOutPos()
{
	if (!d_run.Get_AllReadOk()) return;
	//d_run.pMtrSpX->MoveAbs(m_EditRcSpOutPos.GetNval());
	//d_run.pMtrSpX->WaitStop();
}


void DlgSysEpRc::OnBnClickedGetBdRcXPos()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditBdRcXPos.InitVal(d_run.pMtrEpTabX->GetPos());
}


void DlgSysEpRc::OnBnClickedBtnBdRcXPos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrEpTabX->MoveAbs(m_EditBdRcXPos.GetNval());
	d_run.pMtrEpTabX->WaitStop();
}




void DlgSysEpRc::OnBnClickedGetBdRcYPos()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditBdRcYPos.InitVal(d_run.pMtrEpTabY->GetPos());
}


void DlgSysEpRc::OnBnClickedBtnBdRcYPos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrEpTabY->MoveAbs(m_EditBdRcYPos.GetNval());
	d_run.pMtrEpTabY->WaitStop();
}


void DlgSysEpRc::OnBnClickedGetPkrcBdYPos()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	//m_EditPkRcBdYPos.InitVal(d_run.pMtrPkRcY->GetPos());
}


void DlgSysEpRc::OnBnClickedBtnPkrcBdYPos()
{
	if (!d_run.Get_AllReadOk()) return;

	/*d_run.pMtrSlZ->MoveAbs(g_MachDat.GetPara(MACH_SL_Z_READY_POS));
	d_run.pMtrSlZ->WaitStop();
	d_run.pMtrSlX->MoveAbs(g_MachDat.GetPara(MACH_SEND_CLAW3_READY_POS));
	d_run.pMtrSlX->WaitStop();

	d_run.pMtrPkRcZ->MoveAbs(m_EditPkRcZReadyPos.GetNval());
	d_run.pMtrPkRcZ->WaitStop();
	d_run.pMtrPkRcY->MoveAbs(m_EditPkRcBdYPos.GetNval());
	d_run.pMtrPkRcY->WaitStop();*/
}


void DlgSysEpRc::OnBnClickedGetBdRcZPrepPos()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	//m_EditBdRcZPrepPos.InitVal(d_run.pMtrPkRcZ->GetPos());
}


void DlgSysEpRc::OnBnClickedBtnBdRcZPrepPos()
{
	if (!d_run.Get_AllReadOk()) return;
	/*d_run.pMtrPkRcZ->MoveAbs(m_EditBdRcZPrepPos.GetNval());
	d_run.pMtrPkRcZ->WaitStop();*/
}


void DlgSysEpRc::OnBnClickedGetBdRcZPos()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	//m_EditBdRcZPos.InitVal(d_run.pMtrPkRcZ->GetPos());
}


void DlgSysEpRc::OnBnClickedBtnBdRcZPos()
{
	if (!d_run.Get_AllReadOk()) return;
	//d_run.pMtrPkRcZ->MoveAbs(m_EditBdRcZPos.GetNval());
	//d_run.pMtrPkRcZ->WaitStop();
}


void DlgSysEpRc::OnBnClickedGetSpZReadyPos()
{
	//if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	//m_EditSpZReadyPos.InitVal(d_run.pMtrSpZ->GetPos());
}


void DlgSysEpRc::OnBnClickedMvSpZReadyPos()
{
	//if (!d_run.Get_AllReadOk()) return;
	//d_run.pMtrSpZ->MoveAbs(g_MachDat.GetPara(MACH_RC_SP_Z_READY_POS));
	//d_run.pMtrSpZ->WaitStop();
}


void DlgSysEpRc::OnBnClickedGetSpZDlPos()
{
	//if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	//m_EditSpZDlPos.InitVal(d_run.pMtrSpZ->GetPos());
}


void DlgSysEpRc::OnBnClickedMvSpZDlPos()
{
	//if (!d_run.Get_AllReadOk()) return;
	//d_run.pMtrSpZ->MoveAbs(g_MachDat.GetPara(MACH_RC_SP_Z_DL_POS));
	//d_run.pMtrSpZ->WaitStop();
}


void DlgSysEpRc::OnBnClickedGetSpZJlPos()
{
	//if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	//m_EditSPZZlPos.InitVal(d_run.pMtrSpZ->GetPos());
}


void DlgSysEpRc::OnBnClickedMvSpZJlPos()
{
	//if (!d_run.Get_AllReadOk()) return;
	//d_run.pMtrSpZ->MoveAbs(g_MachDat.GetPara(MACH_RC_SP_Z_JL_POS));
	//d_run.pMtrSpZ->WaitStop();
}

void DlgSysEpRc::OnBnClickedGetPrepWorktabPkPos()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditPrepWorkTabPkPos.InitVal(d_run.pMtrEpTabX->GetPos());
}

void DlgSysEpRc::OnBnClickedMvPrepWorktabPkPos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrEpTabX->MoveAbs(m_EditPrepWorkTabPkPos.GetNval());
	d_run.pMtrEpTabX->WaitStop();
}


void DlgSysEpRc::OnBnClickedGetPrepWorktabPkPosY()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditPrepWorkTabPkPosY.InitVal(d_run.pMtrEpTabY->GetPos());
}


void DlgSysEpRc::OnBnClickedMvPrepWorktabPkPosY()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrEpTabY->MoveAbs(m_EditPrepWorkTabPkPosY.GetNval());
	d_run.pMtrEpTabY->WaitStop();
}


void DlgSysEpRc::OnBnClickedGetWorktabPkPos()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditWorkTabPkPos.InitVal(d_run.pMtrEpTabX->GetPos());
}


void DlgSysEpRc::OnBnClickedMvWorktabPkPos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrEpTabX->MoveAbs(m_EditWorkTabPkPos.GetNval());
	d_run.pMtrEpTabX->WaitStop();
}


void DlgSysEpRc::OnBnClickedGetWorktabPkPosY()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditWorkTabPkPosY.InitVal(d_run.pMtrEpTabY->GetPos());
}


void DlgSysEpRc::OnBnClickedMvWorktabPkPosY()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrEpTabY->MoveAbs(m_EditWorkTabPkPosY.GetNval());
	d_run.pMtrEpTabY->WaitStop();
}

void DlgSysEpRc::OnBnClickedGetPrepWorktabOutPos()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos,  OK_CAN_YEW)) return;
	m_EditPrepEpTabOutPosX.InitVal(d_run.pMtrEpTabX->GetPos());
}


void DlgSysEpRc::OnBnClickedMvPrepWorktabOutPos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrEpTabX->MoveAbs(m_EditPrepEpTabOutPosX.GetNval());
	d_run.pMtrEpTabX->WaitStop();
}


void DlgSysEpRc::OnBnClickedGetPrepWorktabOutPosY()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos,  OK_CAN_YEW)) return;
	m_EditPrepEpTabOutPosY.InitVal(d_run.pMtrEpTabY->GetPos());
}


void DlgSysEpRc::OnBnClickedMvPrepWorktabOutPosY()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrEpTabY->MoveAbs(m_EditPrepEpTabOutPosY.GetNval());
	d_run.pMtrEpTabY->WaitStop();
}


void DlgSysEpRc::OnBnClickedGetWorktabOutPos()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditWorkTabOutPos.InitVal(d_run.pMtrEpTabX->GetPos());
}


void DlgSysEpRc::OnBnClickedMvWorktabOutPos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrEpTabX->MoveAbs(m_EditWorkTabOutPos.GetNval());
	d_run.pMtrEpTabX->WaitStop();
}


void DlgSysEpRc::OnBnClickedGetWorktabOutPosY()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditWorkTabOutPosY.InitVal(d_run.pMtrEpTabY->GetPos());
}


void DlgSysEpRc::OnBnClickedMvWorktabOutPosY()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrEpTabY->MoveAbs(m_EditWorkTabOutPosY.GetNval());
	d_run.pMtrEpTabY->WaitStop();
}


void DlgSysEpRc::OnBnClickedCheckJump4Rc2Flag()
{
	int rt = m_BtnChk_JUMP4_RC2_FLAG.GetCheck();
	g_MachDat.SetPara(MACH_RC_JMP4_RC2_FLAG,rt);
}


void DlgSysEpRc::OnBnClickedCheckRcPkPurgFlag()
{

	int rt = m_BtnChk_RC_PK_PURG_FLAG.GetCheck();
	g_MachDat.SetPara(MACH_RC_PK_PURG_FLAG,rt);

}


void DlgSysEpRc::Update_UI(void)
{
	int rt = g_LogIn.GetCurLogLevel();
	BOOL rt1 = FALSE;
	if (rt <= 0)
	{
		rt1 = TRUE;
	}

	m_EditEp2ZReadyPos.SetReadOnly(rt1);
	m_EditEp2XReadyPos.SetReadOnly(rt1);
	m_EditEp2YReadyPos.SetReadOnly(rt1);
	m_EditEp2ZPrepEpPos.SetReadOnly(rt1);

	m_EditEpZReadyPos.SetReadOnly(rt1);
	m_EditEpXReadyPos.SetReadOnly(rt1);
	m_EditEpYReadyPos.SetReadOnly(rt1);
	m_EditEpZPrepEpPos.SetReadOnly(rt1);
	m_EditEpZEpPos.SetReadOnly(rt1);
	m_EditEpZ2EpPos.SetReadOnly(rt1);
	m_EditEp1OffsetX.SetReadOnly(rt1);
	m_EditEp1OffsetY.SetReadOnly(rt1);
	m_EditEp2OffsetX.SetReadOnly(rt1);
	m_EditEp2OffsetY.SetReadOnly(rt1);

	m_EditPkRcZReadyPos.SetReadOnly(rt1);
	m_EditPkRcXPkPos.SetReadOnly(rt1);
	m_EditPkRcYPkPos.SetReadOnly(rt1);
	m_EditPKRcZPrepPkPos.SetReadOnly(rt1);
	m_EditPkRcZPkPos.SetReadOnly(rt1);
	m_EditPkRcBadPos.SetReadOnly(rt1);

	m_EditRcSpInPos.SetReadOnly(rt1);
	m_EditRcSpOutPos.SetReadOnly(rt1);

	m_EditBdRcXPos.SetReadOnly(rt1);
	m_EditBdRcYPos.SetReadOnly(rt1);
	m_EditPkRcBdYPos.SetReadOnly(rt1);
	m_EditBdRcZPrepPos.SetReadOnly(rt1);
	m_EditBdRcZPos;

	m_EditSpZReadyPos.SetReadOnly(rt1);
	m_EditSpZDlPos.SetReadOnly(rt1);
	m_EditSPZZlPos.SetReadOnly(rt1);

	m_EditSpTTLayer.SetReadOnly(rt1);

	m_EditPrepWorkTabPkPos.SetReadOnly(rt1);
	m_EditPrepWorkTabPkPosY.SetReadOnly(rt1);
	m_EditWorkTabPkPos.SetReadOnly(rt1);
	m_EditWorkTabPkPosY.SetReadOnly(rt1);
	m_EditWorkTabOutPos.SetReadOnly(rt1);
	m_EditWorkTabOutPosY.SetReadOnly(rt1);
	m_EditEPTabTripPosX.SetReadOnly(rt1);
	m_EditEPTabTripPosY.SetReadOnly(rt1);
	m_EditEPTabCleanPosX.SetReadOnly(rt1);
	m_EditEPTabCleanPosY.SetReadOnly(rt1);

	m_EditBdRcZPos.SetReadOnly(rt1);

	m_EditPrepEpTabOutPosX.SetReadOnly(rt1);
	m_EditPrepEpTabOutPosY.SetReadOnly(rt1);

	m_EditPrepRcTabInPosX.SetReadOnly(rt1);
	m_EditPrepRcTabInPosY.SetReadOnly(rt1);
	m_EditRcTabInPosX.SetReadOnly(rt1);
	m_EditRcTabInPosY.SetReadOnly(rt1);
	m_EditRcTabOutPosX.SetReadOnly(rt1);
	m_EditRcTabOutPosY.SetReadOnly(rt1);

	m_EditPkClawPkPos.SetReadOnly(rt1);
	m_EditPkClawPutPos.SetReadOnly(rt1);

	rt1 = !rt1;

	GetDlgItem(IDC_CHK_JUMP_EP)->EnableWindow(rt1);
	GetDlgItem(IDC_CHK_JUMP_RC)->EnableWindow(rt1);

	GetDlgItem(IDC_GET_PK_CLAW_PK_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_PK_CLAW_OUT_POS)->EnableWindow(rt1);

	GetDlgItem(IDC_GET_EPTAB_CLEAN_POSX)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_EPTAB_CLEAN_POSY)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_EP2_Z_READY_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_EP2_X_READY_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_EP2_Y_READY_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_EP2_Z_PREP_EP_POS)->EnableWindow(rt1);

	GetDlgItem(IDC_GET_EP_Z_READY_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_EP_X_READY_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_EP_Y_READY_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_EP_Z_PREP_EP_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_EP_Z_EP_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_EP2_Z_EP_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_EP1_OFFSETX)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_EP2_OFFSETX)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_EP1_OFFSETY)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_EP2_OFFSETY)->EnableWindow(rt1);

	GetDlgItem(IDC_GET_PK_RC_Z_READY_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_PK_RC_X_PK_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_PK_RC_Y_PK_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_PK_RC_Z_PREP_PK_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_PK_RC_Z_PK_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_PK_RC_BAD_POS)->EnableWindow(rt1);

	GetDlgItem(IDC_GET_RC_SP_IN_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_RC_SP_OUT_POS)->EnableWindow(rt1);


	GetDlgItem(IDC_GET_BD_RC_X_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_BD_RC_Y_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_PKRC_BD_Y_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_BD_RC_Z_PREP_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_BD_RC_Z_POS)->EnableWindow(rt1);


	GetDlgItem(IDC_GET_SP_Z_READY_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_SP_Z_DL_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_SP_Z_JL_POS)->EnableWindow(rt1);

	GetDlgItem(IDC_GET_PREP_WORKTAB_PK_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_WORKTAB_PK_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_WORKTAB_OUT_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_WORKTAB_PK_POS_Y)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_WORKTAB_OUT_POS_Y)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_PREP_WORKTAB_PK_POS_Y)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_EPTAB_TRIP_POSX)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_EPTAB_TRIP_POSY)->EnableWindow(rt1);


	m_BtnChk_JUMP4_RC2_FLAG.EnableWindow(rt1);
	m_BtnChk_RC_PK_PURG_FLAG.EnableWindow(rt1);


	GetDlgItem(IDC_GET_PREP_WORKTAB_OUT_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_PREP_WORKTAB_OUT_POS_Y)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_PREP_RCTAB_IN_POS_X)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_PREP_RCTAB_IN_POS_Y)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_RCTAB_IN_POS_X)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_RCTAB_IN_POS_Y)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_RCTAB_OUT_POS_X)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_RCTAB_OUT_POS_Y)->EnableWindow(rt1);
}

void DlgSysEpRc::OnBnClickedChkRcFailMode()
{
	if (IsDlgButtonChecked(IDC_CHK_RC_FAIL_MODE))
	{
		GetDlgItem(IDC_CHK_RC_FAIL_MODE)->SetWindowText("吸跳线失败去下一组");
	}
	else
	{
		GetDlgItem(IDC_CHK_RC_FAIL_MODE)->SetWindowText("吸跳线失败去下一点");
	}
}




void DlgSysEpRc::OnBnClickedGetPrepRctabInPosX()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos,  OK_CAN_YEW)) return;
	//m_EditPrepRcTabInPosX.InitVal(d_run.pMtrRcTabX->GetPos());
}


void DlgSysEpRc::OnBnClickedMvPrepRctabInPosX()
{
	if (!d_run.Get_AllReadOk()) return;
	//d_run.pMtrRcTabX->MoveAbs(m_EditPrepRcTabInPosX.GetNval());
	//d_run.pMtrRcTabX->WaitStop();
}


void DlgSysEpRc::OnBnClickedGetPrepRctabInPosY()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos,  OK_CAN_YEW)) return;
	//m_EditPrepRcTabInPosY.InitVal(d_run.pMtrRcTabY->GetPos());
}


void DlgSysEpRc::OnBnClickedMvPrepRctabInPosY()
{
	if (!d_run.Get_AllReadOk()) return;
	//d_run.pMtrRcTabY->MoveAbs(m_EditPrepRcTabInPosY.GetNval());
	//d_run.pMtrRcTabY->WaitStop();
}


void DlgSysEpRc::OnBnClickedGetRctabInPosX()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos,  OK_CAN_YEW)) return;
	//m_EditRcTabInPosX.InitVal(d_run.pMtrRcTabX->GetPos());
}


void DlgSysEpRc::OnBnClickedMvRctabInPosX()
{
	if (!d_run.Get_AllReadOk()) return;
	if (d_run.pMtrEpTabX->GetPos() > m_EditPrepEpTabOutPosX.GetNval())
	{
		d_run.pMtrEpTabX->MoveAbs(m_EditPrepEpTabOutPosX.GetNval());
		d_run.pMtrEpTabX->WaitStop();
	}
	//d_run.pMtrRcTabX->MoveAbs(m_EditRcTabInPosX.GetNval());
	//d_run.pMtrRcTabX->WaitStop();
}


void DlgSysEpRc::OnBnClickedGetRctabInPosY()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos,  OK_CAN_YEW)) return;
	//m_EditRcTabInPosY.InitVal(//d_run.pMtrRcTabX->GetPos());
}


void DlgSysEpRc::OnBnClickedMvRctabInPosY()
{
	if (!d_run.Get_AllReadOk()) return;
	//d_run.pMtrRcTabX->MoveAbs(m_EditRcTabInPosY.GetNval());
	//d_run.pMtrRcTabX->WaitStop();
}


void DlgSysEpRc::OnBnClickedGetRctabOutPosX()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos,  OK_CAN_YEW)) return;
	//m_EditRcTabOutPosX.InitVal(d_run.pMtrRcTabX->GetPos());
}


void DlgSysEpRc::OnBnClickedMvRctabOutPosX()
{
	if (!d_run.Get_AllReadOk()) return;
	//d_run.pMtrRcTabX->MoveAbs(m_EditRcTabOutPosX.GetNval());
	//d_run.pMtrRcTabX->WaitStop();
}


void DlgSysEpRc::OnBnClickedGetRctabOutPosY()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos,  OK_CAN_YEW)) return;
	//m_EditRcTabOutPosY.InitVal(//d_run.pMtrRcTabX->GetPos());
}


void DlgSysEpRc::OnBnClickedMvRctabOutPosY()
{
	if (!d_run.Get_AllReadOk()) return;
	//d_run.pMtrRcTabX->MoveAbs(m_EditRcTabOutPosY.GetNval());
	//d_run.pMtrRcTabX->WaitStop();
}


void DlgSysEpRc::OnBnClickedGetEp2ZReadyPos()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditEp2ZReadyPos.InitVal(d_run.pMtrEPZ2->GetPos());
}


void DlgSysEpRc::OnBnClickedMvEp2ZReadyPos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrEPZ2->MoveAbs(m_EditEp2ZReadyPos.GetNval());
	d_run.pMtrEPZ2->WaitStop();
}


void DlgSysEpRc::OnBnClickedGetEp2XReadyPos()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditEp2XReadyPos.InitVal(d_run.pMtrEPX2->GetPos());
}


void DlgSysEpRc::OnBnClickedMvEp2XReadyPos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrEPX2->MoveAbs(m_EditEp2XReadyPos.GetNval());
	d_run.pMtrEPX2->WaitStop();
}


void DlgSysEpRc::OnBnClickedGetEp2YReadyPos()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditEp2YReadyPos.InitVal(d_run.pMtrEPY2->GetPos());
}


void DlgSysEpRc::OnBnClickedMvEp2YReadyPos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrEPY2->MoveAbs(m_EditEp2YReadyPos.GetNval());
	d_run.pMtrEPY2->WaitStop();
}


void DlgSysEpRc::OnBnClickedGetEp2ZPrepEpPos()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditEp2ZPrepEpPos.InitVal(d_run.pMtrEPZ2->GetPos());
}


void DlgSysEpRc::OnBnClickedMvEp2ZPrepEpPos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrEPZ2->MoveAbs(m_EditEp2ZPrepEpPos.GetNval());
	d_run.pMtrEPZ2->WaitStop();
}


void DlgSysEpRc::OnBnClickedGetEp2ZEpPos()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditEpZ2EpPos.InitVal(d_run.pMtrEPZ2->GetPos());
}


void DlgSysEpRc::OnBnClickedMvEp2ZEpPos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrEPZ2->MoveAbs(m_EditEpZ2EpPos.GetNval());
	d_run.pMtrEPZ2->WaitStop();
}


void DlgSysEpRc::OnBnClickedGetEp1Offsetx()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditEp1OffsetX.InitVal(d_run.pMtrEPX1->GetPos());
}


void DlgSysEpRc::OnBnClickedMvEp1Offsetx()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrEPX1->MoveAbs(m_EditEp1OffsetX.GetNval());
	d_run.pMtrEPX1->WaitStop();
}


void DlgSysEpRc::OnBnClickedGetEp1Offsety()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditEp1OffsetY.InitVal(d_run.pMtrEPY1->GetPos());
}


void DlgSysEpRc::OnBnClickedMvEp1Offsety()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrEPY1->MoveAbs(m_EditEp1OffsetY.GetNval());
	d_run.pMtrEPY1->WaitStop();
}


void DlgSysEpRc::OnBnClickedGetEp2Offsetx()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditEp2OffsetX.InitVal(d_run.pMtrEPX2->GetPos());
}


void DlgSysEpRc::OnBnClickedMvEp2Offsetx()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrEPX2->MoveAbs(m_EditEp2OffsetX.GetNval());
	d_run.pMtrEPX2->WaitStop();
}


void DlgSysEpRc::OnBnClickedGetEp2Offsety()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditEp2OffsetY.InitVal(d_run.pMtrEPY2->GetPos());
}


void DlgSysEpRc::OnBnClickedMvEp2Offsety()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrEPX2->MoveAbs(m_EditEp2OffsetY.GetNval());
	d_run.pMtrEPX2->WaitStop();
}


void DlgSysEpRc::OnBnClickedGetEptabTripPosx()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditEPTabTripPosX.InitVal(d_run.pMtrEpTabX->GetPos());
}


void DlgSysEpRc::OnBnClickedGetEptabTripPosy()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditEPTabTripPosY.InitVal(d_run.pMtrEpTabY->GetPos());
}


void DlgSysEpRc::OnBnClickedMvEptabTripPosx()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrEpTabX->MoveAbs(m_EditEPTabTripPosX.GetNval());
	d_run.pMtrEpTabX->WaitStop();
}


void DlgSysEpRc::OnBnClickedMvEptabTripPosy()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrEpTabY->MoveAbs(m_EditEPTabTripPosY.GetNval());
	d_run.pMtrEpTabY->WaitStop();
}

void DlgSysEpRc::OnBnClickedChkSend2VacOff()
{
	g_MachDat.SetPara(MACH_SEND2_VAC_OFF, IsDlgButtonChecked(IDC_CHK_SEND2_VAC_OFF));
}


void DlgSysEpRc::OnBnClickedGetEptabCleanPosx()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditEPTabCleanPosX.InitVal(d_run.pMtrEpTabX->GetPos());
}


void DlgSysEpRc::OnBnClickedMvEptabCleanPosx()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrEpTabX->MoveAbs(m_EditEPTabCleanPosX.GetNval());
	d_run.pMtrEpTabX->WaitStop();
}


void DlgSysEpRc::OnBnClickedGetEptabCleanPosy()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditEPTabCleanPosY.InitVal(d_run.pMtrEpTabY->GetPos());
}


void DlgSysEpRc::OnBnClickedMvEptabCleanPosy()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrEpTabY->MoveAbs(m_EditEPTabCleanPosY.GetNval());
	d_run.pMtrEpTabY->WaitStop();
}


void DlgSysEpRc::OnBnClickedGetPkClawPkPos()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	//m_EditPkClawPkPos.InitVal(d_run.pMtrPkClawX->GetPos());
}


void DlgSysEpRc::OnBnClickedMvPkClawPkPos()
{
	if (!d_run.Get_AllReadOk()) return;
	//d_run.pMtrPkClawX->MoveAbs(m_EditPkClawPkPos.GetNval());
	//d_run.pMtrPkClawX->WaitStop();
}


void DlgSysEpRc::OnBnClickedGetPkClawOutPos()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	//m_EditPkClawPutPos.InitVal(d_run.pMtrPkClawX->GetPos());
}


void DlgSysEpRc::OnBnClickedMvPkClawOutPos()
{
	if (!d_run.Get_AllReadOk()) return;
	//d_run.pMtrPkClawX->MoveAbs(m_EditPkClawPutPos.GetNval());
	//d_run.pMtrPkClawX->WaitStop();
}

// 取料真空 -- 点胶中转
void DlgSysEpRc::OnBnClickedChkSend2JlSyn()
{
	// TODO: 在此添加控件通知处理程序代码
}

// 取料气缸 -- 点胶中转
void DlgSysEpRc::OnBnClickedChkSend2UnSyn()
{
	// TODO: 在此添加控件通知处理程序代码
}
