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

int CAutoOven::GetLoopTimes()
{
	return m_tmLoopCycle.Gets();
}

// 开始计时
void CAutoOven::SetStartTime()
{
	m_tmLoopCycle.Start();
}

// 炉膛状态
int CAutoOven::GetLoopStatus()
{
	return m_iWorkStatus;
}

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
	if (bIsLeft)
	{
		pos = g_MachDat.GetPara(MACH_OVEN_X_START_POS);
	}
	else
	{
		pos = g_MachDat.GetPara(MACH_OVEN_X_END_POS);
	}
	d_run.pMtrOvenTabY->MoveAbs(pos);
	d_run.pMtrOvenTabY->WaitStop();
}

// 炉膛Z轴运动位置：bDwon：TRUE：下位，FALSE：上位
BOOL CAutoOven::OvenUpDown(BOOL bDwon)
{
	int pos = 0;
	if (bDwon)
	{
		pos = g_MachDat.GetPara(MACH_OVEN_Z_DN_POS);
	}
	else
	{
		pos = g_MachDat.GetPara(MACH_OVEN_Z_UP_POS);
	}
	d_run.pMtrOvenTabZ->MoveAbs(pos);
	d_run.pMtrOvenTabZ->WaitStop();
	return TRUE;
}

BOOL CAutoOven::ExternalPermit()
{
	int  nTime = g_MachDat.GetPara(MACH_OVEN_INOUT_X_TIMES);
	if (nTime < 4)
	{
		nTime = 4;
	}
	if (LOOP_WAIT == m_iWorkStatus && g_MachDat.GetPara(MACH_OVEN_LOOP_TIME) - GetLoopTimes() > nTime)
	{
		return TRUE;
	}
	return FALSE;
}

/*
* 由于进料和出料在Z轴上位与在料爪上时都有可以被检测到的信号，所以进出料时强行修改进出料标记
* 如: Y轴向前推进，并回到下位后, 手动修改为进口没料，出口为感应器状态
*
* 出料口有料未推出属于循环之外异常问题，。需要手动移除料片，否则停炉。但这和异常情况只在人
*
*
* 150：的异常处理：
*
*
*/
int CAutoOven::Step()
{
	int rt = 1;

	switch (m_step)
	{
	case 0: // 炉膛状态，需要处理导常
	{
		OvenUpDown(TRUE);// 烤炉Z回到下位
		OvenLR(TRUE);// 烤炉Y回到起始位

		// 进炉膛与出炉膛
		g_AllFlag.m_bOvenInReady = d_run.InBitReady(IN_OVEN_IN_A_READY) && d_run.InBitReady(IN_OVEN_IN_B_READY);
		g_AllFlag.m_bOvenOutReady = d_run.InBitReady(IN_OVEN_OUT_B_READY);
		m_iWorkStatus = LOOP_WAIT;

		if (m_bError)// 异常处理
		{
			SetNextStep(150);
			break;
		}

		SetNextStep(100);
	}
	break;

	case 100: // 炉膛循环开始
	{
		if (g_AllFlag.m_bOvenStop)
		{
			SetNextStep(9999);
			break;
		}

		OvenUpDown(TRUE);// 烤炉Z#回到下位
		m_iWorkStatus = LOOP_WAIT;


	}
	break;

	case 150:// 出料口有料异常处理，等待料片处理完成(等待时间不能超过循环时间)
	{

	}
	break;

	case 200: // 开始循环
	{
		
	}
	break;

	case 9999:
	{
		OvenUpDown(FALSE);// 烤炉Z顶起
		m_iWorkStatus = LOOP_STOP;
		g_AllFlag.m_bOvenStop = TRUE;
		g_AllFlag.m_bStop = TRUE;
		m_tmLoopCycle.SetValid(FALSE);
		rt = 0;
	}
	break;
	}
	return rt;
}