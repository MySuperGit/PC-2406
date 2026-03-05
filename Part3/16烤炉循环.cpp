#include "StdAfx.h"
#include "IC_Bond.h"
#include "AllWork.h"

CAutoOven::CAutoOven()
{
	m_id = 16;
	m_tmLoopCycle.Start();
	m_tmLoopCycle.SetValid(FALSE);
	m_strName = "烤炉循环";
	m_iWorkStatus = LOOP_STOP;
	m_bError = FALSE;
}

CAutoOven::~CAutoOven() {}


// 停炉
void CAutoOven::DoAbort()
{
	m_tmLoopCycle.SetValid(FALSE);
	m_iWorkStatus = LOOP_STOP;
}

// 炉膛Y轴运动位置
void CAutoOven::OvenLR(BOOL bIsLeft)
{
	int pos = 0;
	if (bIsLeft) pos = g_MachDat.GetPara(MACH_OVEN_X_START_POS); // 开始 
	else pos = g_MachDat.GetPara(MACH_OVEN_X_END_POS); // 结束

	d_run.pMtrOvenTabY->MoveAbs(pos);
	d_run.pMtrOvenTabY->WaitStop();
}

// 炉膛Z轴运动位置：bDwon：TRUE：下位，FALSE：上位
BOOL CAutoOven::OvenUpDown(BOOL bDwon)
{
	int pos = 0;
	if (bDwon) pos = g_MachDat.GetPara(MACH_OVEN_Z_DN_POS); // 下位
	else pos = g_MachDat.GetPara(MACH_OVEN_Z_UP_POS); // 上位

	d_run.pMtrOvenTabZ->MoveAbs(pos);
	d_run.pMtrOvenTabZ->WaitStop();
	return TRUE;
}

// 是否允许进出炉膛 -- 准许外部操作使用
BOOL CAutoOven::ExternalPermit()
{
	int  nTime = g_MachDat.GetPara(MACH_OVEN_INOUT_X_TIMES); // 进出炉膛所需要时间
	if (nTime < 4) nTime = 4;

	if (LOOP_WAIT == m_iWorkStatus && (g_MachDat.GetPara(MACH_OVEN_LOOP_TIME) - GetLoopTimes() > nTime)) return TRUE;
	return FALSE;
}

int CAutoOven::Step()
{
	int rt = 1;

	switch (m_step)
	{
		// 炉膛启动时, 启动前状态检查. 进出料口是否满足循环条件(没料). 回到循环起始位置
		// 1.检测进出料口料片，2.检查炉膛MAP数据，3.Y#回初始位置
		// 进出炉膛时，需要检测进出料口料片，如果有料则停炉，等待料片处理完成
	case 0:
	{
		if (g_AllFlag.m_bOvenStop)
		{
			SetNextStep(9999);
			break;
		}
		SetStartTime();
		OvenUpDown(TRUE);
		m_iWorkStatus = LOOP_PAUSE;
		g_AllFlag.m_bOvenInReady	= d_run.pInBit[IN_OVEN_IN_A_READY]->Get() && d_run.pInBit[IN_OVEN_IN_B_READY]->Get();
		g_AllFlag.m_bOvenOutReady	= d_run.pInBit[IN_OVEN_OUT_B_READY]->Get();
		OvenLR(TRUE);
		//if (!g_AllFlag.m_bDemoMode) {
		//	if (g_AllFlag.m_bOvenInReady)
		//	{
		//		LogToMain("炉膛初次启动, 进料口安全检查未通过!\n  请检查进料口是否有料 ");
		//		g_UserMsgBox.ShowUserMsgBox("炉膛初次启动, 进料口安全检查未通过!", OK_RED);
		//	}
		//	else if (g_AllFlag.m_bOvenOutReady)
		//	{
		//		LogToMain("炉膛初次启动, 出料口安全检查未通过!\n  请检查进料口是否有料");
		//		g_UserMsgBox.ShowUserMsgBox("炉膛初次启动, 出料口安全检查未通过!", OK_RED);
		//	}
		//	if (m_bError) { // 异常处理
		//		SetNextStep(150);
		//		break;
		//	}
		//	OvenUpDown(FALSE);// 烤炉Z顶起
		//	g_AllFlag.m_bOvenStop = TRUE;
		//	m_iWorkStatus = LOOP_STOP;
		//	SetNextStep(9999);
		//}

		//// 初次启动时，出炉口有料，归为异常。升到上位，报警，停炉。
		//if (!g_AllFlag.m_bDemoMode) {
		//	if (g_AllFlag.m_bOvenOutReady)
		//	{
		//		OvenUpDown(FALSE);
		//		m_iWorkStatus = LOOP_PAUSE;	// 暂停中进出料口不允许操作
		//		g_AllFlag.m_bOvenStop = TRUE;
		//		g_UserMsgBox.ShowUserMsgBox("炉膛启动：\n检测出炉口有料，请处理! \n 确认处理完成后才能继续运行！", OK_CAN_YEW);
		//		SetNextStep(9999);			// 进炉或出炉有料，需要等待循环结束后再进行操作
		//		break;
		//	}
		//}
		g_AllFlag.m_bOvenInReady ? m_iWorkStatus = LOOP_MOVING : m_iWorkStatus = LOOP_WAIT;
		g_AllFlag.m_bOvenOutReady ? (g_AllFlag.m_bOvenOutPermit = TRUE) : (g_AllFlag.m_bOvenOutPermit = FALSE); // 准许炉膛出料
		OvenLR(TRUE);
		SetNextStep(100);
		break;
	}
	break;
	// 炉膛循环时，循环前进行检查
	// 每次循环开始，需要先到下位对进出料口进行异常检查,
	// 时间完成后进行推进
	case 100:
	{
		if (g_AllFlag.m_bOvenStop)
		{
			m_bError = TRUE;
			SetNextStep(9999);
			break;
		}
		if (LOOP_PAUSE == m_iWorkStatus && (GetLoopTimes() > g_MachDat.GetPara(MACH_OVEN_LOOP_TIME)))
		{
			OvenUpDown(FALSE);			// 烤炉Z顶起
			m_iWorkStatus = LOOP_STOP;	// 暂停时间超过设定时间，停炉
			g_AllFlag.m_bOvenStop = TRUE;
			g_UserMsgBox.ShowUserMsgBox("炉膛开始：\n炉膛暂停时间超过设定时间，炉膛停炉。\n建议对炉膛内未出炉料片进行工艺复查！", OK_CAN_YEW);
		}

		//m_bError = FALSE;
		OvenUpDown(TRUE); // 防止异常停炉后，再次启动时，Z轴没有到下位
		g_AllFlag.m_bOvenInReady = d_run.pInBit[IN_OVEN_IN_A_READY]->Get() && d_run.pInBit[IN_OVEN_IN_B_READY]->Get();
		g_AllFlag.m_bOvenOutReady = d_run.pInBit[IN_OVEN_OUT_B_READY]->Get();

		g_AllFlag.m_bOvenInReady ? m_iWorkStatus = LOOP_MOVING : m_iWorkStatus = LOOP_WAIT;
		g_AllFlag.m_bOvenOutReady ? (g_AllFlag.m_bOvenOutPermit = TRUE) : (g_AllFlag.m_bOvenOutPermit = FALSE); // 准许炉膛出料

		// 零秒开始：MACH_OVEN_LOOP_TIME + 1秒结束
		if (/*!g_AllFlag.m_bOvenOutReady || */GetLoopTimes() > g_MachDat.GetPara(MACH_OVEN_LOOP_TIME))
		{
			//LogToMain("炉子循环开始");
			m_iWorkStatus = LOOP_MOVING;
			g_AllFlag.m_bOvenOutPermit = FALSE; // 禁止炉膛出料
			SetNextStep(300);
			break;
		}
	}
	break;
	case 300:
	{
		if (g_AllFlag.m_bOvenStop)
		{
			m_bError = TRUE;
			SetNextStep(9999);
			break;
		}
		
		// 顶起前，对出料口进行检测，如果有料为导常
		SetStartTime();
		OvenUpDown(FALSE);			// 烤炉Z顶起
		OvenLR(FALSE);				// 烤炉Y到结束位
		OvenUpDown(TRUE);			// 烤炉Z到下位

		if (g_OvenData.GetStatus(AREA_MAX - 1, 1))	// 获取开始推料前：最后一个冷却区的状态
		{
			// 前推动作完成: 炉口没料，料片没有推到出炉口，卡料
			if (!d_run.InBitReady(IN_OVEN_OUT_A_READY) && !g_AllFlag.m_bDemoMode)
			{
				SetStartTime();
				OvenUpDown(FALSE);// 烤炉Z顶起
				m_iWorkStatus = LOOP_PAUSE;// 暂停中进出料口不允许操作
				LogToMain("炉膛出炉卡料，循环暂停");
				g_UserMsgBox.ShowUserMsgBox("炉膛出炉卡料! \n请检查炉膛出料口, 或炉膛内部: 卡料, 堆料!\n处理完成后点确定继续运行！", OK_CAN_YEW);
				LogToMain("炉膛出炉卡料异常处理完成，循环继续");

				OvenUpDown(TRUE);// 烤炉Z到下位
				//if (d_run.InBitReady(IN_OVEN_OUT_A_READY))// 出料口有料
				//{
				//	LogToMain("异常后出炉有料");
				//	g_AllFlag.m_bOvenOutReady = TRUE;
				//	m_iWorkStatus = LOOP_WAIT;
				//}
				//else
				//{
				//	LogToMain("异常后出炉没料");
				//	m_iWorkStatus = LOOP_MOVING;
				//	SetNextStep(100);
				//	break;
				//}
			}/*else g_AllFlag.m_bOvenOutReady = TRUE;*/
		}
		//else
		//{
		//	// 手动放置炉子中的料片
		//	if (d_run.pInBit[IN_OVEN_OUT_B_READY]->Get()) g_AllFlag.m_bOvenOutReady = TRUE;
		//}
		g_AllFlag.m_bOvenInReady = d_run.pInBit[IN_OVEN_IN_A_READY]->Get() && d_run.pInBit[IN_OVEN_IN_B_READY]->Get();
		g_AllFlag.m_bOvenOutReady = d_run.pInBit[IN_OVEN_OUT_B_READY]->Get();
		
		int nStatus = eNoStrip; // 手动放料(炉膛MAP)现无合适的方式识别
		g_AllFlag.m_bOvenInReady ? nStatus = eAutoReady : nStatus = eNoStrip;
		g_AllFlag.m_bOvenInReady ? m_iWorkStatus = LOOP_MOVING : m_iWorkStatus = LOOP_WAIT;
		g_OvenData.PushBack(nStatus); // 数据前推一格
		g_AllFlag.m_bOvenOutReady ? (g_AllFlag.m_bOvenOutPermit = TRUE) : (g_AllFlag.m_bOvenOutPermit = FALSE);

		if (GetLoopTimes() > g_MachDat.GetPara(MACH_OVEN_LOOP_TIME))
		{
			OvenUpDown(FALSE);
			LogToMain("单次运行动作超过循环设定时间");
			g_UserMsgBox.ShowUserMsgBox("单次运行动作超过循环设定时间！", OK_CAN_YEW);
			g_AllFlag.m_bOvenStop = TRUE;
			m_iWorkStatus = LOOP_STOP;
			SetNextStep(9999);
			break;
		}

		
		OvenLR(TRUE);	// 烤炉Y回到起始位
		
		//if (g_AllFlag.m_bOvenStop)
		//{
		//	SetNextStep(9999);
		//	break;
		//}
		//LogToMain("炉子本次动作已完成，等待本次时间完成");
		SetNextStep(100);
		break;
	}
	break;
	//// 异常处理
	//case 500:
	//{
	//}
	//break;
	//// 推料出料
	//case 1000:
	//{
	//}
	//break;

	case 9999:
	{
		OvenUpDown(FALSE);// 烤炉Z顶起
		m_iWorkStatus = LOOP_STOP;
		g_AllFlag.m_bStop = TRUE;
		g_AllFlag.m_bOvenStop = TRUE;
		m_tmLoopCycle.SetValid(FALSE);
		rt = 0;
	}
	break;
	}
	return rt;
}