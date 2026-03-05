#include "StdAfx.h"
#include "AllWork.h"

CAllFlag::CAllFlag()
{
#pragma region 暂停
	m_bStop= FALSE;
	m_bAbort= FALSE;
	m_bDemoMode= FALSE; 
	m_bRunFlag= FALSE;
	m_bLastOne= FALSE;
	m_bLastOne_B = FALSE;
	 m_iSleepTime = 5;
	 m_bExit = FALSE;
#pragma endregion 

#pragma region 单步模式
	 m_bSingleDnPk= FALSE;
	 m_bSingleDnSj= FALSE;
	 m_bSingleSjTabOut= FALSE;
	 m_bSingleDnSjInspect= FALSE;
	 m_bSingleEpInspect = FALSE;
	 m_bEpTabInput = FALSE;
#pragma endregion 

#pragma region 感应标志
#pragma endregion

#pragma region 无感应器标志  
	 m_bDnSjOk= FALSE;				//下片刷胶完成
	 m_bDnCurForSj= FALSE;			//下片正向刷胶
	 m_bPart2TabReady= FALSE;		//固晶2工作台有料	
	 m_bPart2TabInPosReady= FALSE;  //固晶台2到上料位了
	 m_bPart2TabInSafePos= FALSE;
	 m_bEpTabReady = FALSE;			//点胶工作台有料
	 m_bEpOk = FALSE;				// 点胶完成
	 m_bPart2TabRunFlag = FALSE;
	 m_bEpAlgOk = FALSE;
#pragma endregion

#pragma region 变量标志  
	m_eEpTabPos = eNone;// 点胶台位置
	m_iDnSjTimes  = 0;

	//CurFdBonded_B = 1;
	//CurDieBonded_B = 1;
	//CurGroupBonded_B = 1;

	m_iEpCurFd = 1;
	m_iEpCurPt = 1;
	m_iEpCurGrp = 1;

	m_iWfPt1 = 1;
	m_iWfGrp1 = 1;

#pragma endregion

#pragma region 线程运行标志  
	m_bPkDnIsRunning= FALSE;
	m_bBdTabIsRunning_A= FALSE;
	m_bBdTabOutIsRuning_A= FALSE;
	m_bBdTabIsRunning_B = FALSE;
	m_bBdTabOutIsRuning_B = FALSE;

	m_bDbDbIsRuning_A= FALSE;
	m_bDbWfIsRuning_A= FALSE;

	m_bDbDbIsRuning_B = FALSE;
	m_bDbWfIsRuning_B = FALSE;

	m_bEpTabIsRuning = FALSE;
	m_bEpIsRuning = FALSE;
	m_bEpTabOutIsRuning = FALSE;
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

