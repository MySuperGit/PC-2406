#include "StdAfx.h"
#include "AllWork.h"

CAllFlag::CAllFlag()
{
#pragma region 暂停
	m_bStop= FALSE;
	m_bAbort= FALSE;
	m_bDemoMode= FALSE; 
	m_bRunFlag= FALSE;
	m_bOvenRunFlag = FALSE;
	m_bLastOne= FALSE;
	m_iSleepTime = 5;
	m_bExit = FALSE;
	m_bWaterListenFlag = TRUE;
	m_bWaterTListenFlag = TRUE;
	m_bNitrogenListenFlag = TRUE;
	m_bOvenTListenFlag = TRUE;
	m_bSeparateClawIsSafe = TRUE; 
	m_bSysStatExit = FALSE;
#pragma endregion 

#pragma region 单步模式
	 m_bSingleDnPk= FALSE;
	 m_bSingleDnSj= FALSE;
	 m_bSingleSjTabOut= FALSE;
	 m_bSingleDnSjInspect= FALSE;
	 m_bSingleBdTabIn= FALSE;
	 m_bSingleAutoBd_A= FALSE;
	 m_bSingleBdTabOut= FALSE;
	 m_bSingleBdTabIn_B= FALSE;
	 m_bSingleEpInspect = FALSE;
	 m_bEpTabInput = FALSE;
#pragma endregion 

#pragma region 感应标志
	m_bSendClawReady_A= FALSE; //送料爪有料
	m_bSendClawReady_A=FALSE;
	m_bSendClawReady_B=FALSE;
#pragma endregion

#pragma region 无感应器标志  
	 m_bDnSjOk= FALSE;    //下片刷胶完成
	 m_bDnCurForSj= FALSE;     //下片正向刷胶
	 m_bBdOk_A= FALSE;
	 m_bBdStripReady_A= FALSE;     //固晶工作台有料
	 m_bPart2TabReady= FALSE;     //固晶2工作台有料	
	 m_bPart2TabInPosReady= FALSE;  //固晶台2到上料位了
	 m_bPart2TabInSafePos= FALSE;
	 m_bEpTabReady = FALSE;//点胶工作台有料
	 m_bEpOk = FALSE;// 点胶完成

	 m_bCanBd_A = TRUE;
	 m_bPart2TabRunFlag = FALSE;
	 m_bEpAlgOk = FALSE;

	 m_bRcTabReady = FALSE;// 跳线台有料
	 m_bCutRcTabOk = FALSE;// 切跳线完成
	 m_bPkRcReady = FALSE;// 吸跳线完成
	  m_bBdRcOk = FALSE;   // 贴跳线完成

	 m_bSingleRc = FALSE; // 单次贴跳线
	 m_bContRc = FALSE;// 连续贴跳线
	 m_bSingleSendRc = FALSE;// 单步---送跳线
	 m_bSingleStepRc = FALSE;// 单步贴跳线
	 m_bSingleRcTabIn = FALSE;// 单步---跳线台进料

	 m_bSingleRcTabOut = FALSE;// 单步---跳线台出料
	 m_bSmClawReady = FALSE; //石墨料爪有料
	 m_bFirstRcTabOk = FALSE;// 第一次手动送跳线

	 m_bSingleSend2PutOut = FALSE;// 单步---2送料爪下料
	 m_bSmTabTripReady = FALSE;// 石墨板上有料片
	 m_bSmTabSmReady = FALSE;// 石墨台上有石墨
	 m_bOvenOutPermit = FALSE;// 烤炉出料允许
#pragma endregion

#pragma region 变量标志  
	m_eBdTabPos_A = eNone;// A#固晶台位置
	m_eBdTabPos_B = eNone;// B#固晶台位置
	m_eEpTabPos = eNone;// 点胶台位置
	m_iDnSjTimes  = 0;

	CurFdBonded_A = 1;
	CurDieBonded_A = 1;
	CurGroupBonded_A = 1;
	CurFdBonded_B = 1;
	CurDieBonded_B = 1;
	CurGroupBonded_B = 1;

	m_iEpCurFd = 1;
	m_iEpCurPt = 1;
	m_iEpCurGrp = 1;

	m_iWfPt1 = 1;
	m_iWfGrp1 = 1;

	m_iCutRcTabNum = 0;
	m_iCurBdRcPt = 1;
	m_iCurBdRcGrp = 1;

	m_iMissDieTimes = 1;
	m_iMissDieTimes_B = 1;
#pragma endregion

#pragma region 线程运行标志  
	m_bPkDnIsRunning= FALSE;
	m_bBdTabIsRunning_A= FALSE;
	m_bBdTabOutIsRuning_A= FALSE;
	m_bBdTabIsRunning_B = FALSE;
	m_bBdTabOutIsRuning_B = FALSE;

	m_bDbWhIsRuning_A= FALSE;
	m_bDbDbIsRuning_A= FALSE;
	m_bDbWfIsRuning_A= FALSE;

	m_bDbWhIsRuning_B = FALSE;
	m_bDbDbIsRuning_B = FALSE;
	m_bDbWfIsRuning_B = FALSE;

	m_bEpTabIsRuning = FALSE;
	m_bEpIsRuning = FALSE;
	m_bEpTabOutIsRuning = FALSE;
#pragma endregion

#pragma region 产量统计 
	m_iBdTT = 0;
	m_iBdCycle = 0;
	m_Die_Bd_TT = 0;
	m_tmCycle.Start();

	m_iBdTT_B = 0;
	m_iBdCycle_B = 0;
	m_Die_Bd_TT_B = 0;
	m_tmCycle_B.Start();

	m_iSmOutCounts = 0;
	m_iCutCycle = 0;
	m_iCutCounts = 0;
	m_tmCycle_B.Start();
#pragma endregion	
}

CAllFlag::~CAllFlag()
{

}

//BOOL CAllFlag::IsLastDelDbPt(int nPos)
//{
//	if (g_MachDat.GetPara(MACH_DEL_LAST_BD_NUM) > 0)
//	{
//		int iPosTotal = g_ProgDataBd.GetGroupTotal()*g_ProgDataBd.GetPosTotal();// 总点数
//		int nCurPos = (g_AllFlag.CurGroupBonded-1)*g_ProgDataBd.GetPosTotal()+ nPos;// 当前点位置
//		if ( nCurPos > iPosTotal-g_MachDat.GetPara(MACH_DEL_LAST_BD_NUM) )
//		{
//			return TRUE;
//		}
//	}
//	return FALSE;
//}

//BOOL CAllFlag::IsLastDelEpPt(int nPos)
//{
//	if (g_MachDat.GetPara(MACH_AFTER_CLOSE_EP2) > 0)
//	{
//		int iPosTotal = g_ProgDataEp.GetGroupTotal()*g_ProgDataEp.GetPosTotal();// 总点数
//		int nCurPos = (g_AllFlag.m_iEpCurGrp-1)*g_ProgDataEp.GetPosTotal()+ nPos;// 当前点数
//		if ( nCurPos > iPosTotal-g_MachDat.GetPara(MACH_AFTER_CLOSE_EP2) )
//		{
//			return TRUE;
//		}
//	}
//	return FALSE;
//}

