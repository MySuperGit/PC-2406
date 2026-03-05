#include "StdAfx.h"
#include "allwork.h"

CAutoMagOut::CAutoMagOut()
{
	m_id = 18;
	m_strName = "料盒出料";
}

CAutoMagOut::~CAutoMagOut() {}

// 料盒是否准备到位：有料盒返回TRUE
BOOL CAutoMagOut::IsRMagReady()
{
	if (d_run.pInBit[IN_RMAG_READY]->Get() != 1) return FALSE;
	if (d_run.InBitIsValid(IN_RMAG_READY2) && d_run.pInBit[IN_RMAG_READY2]->Get() != 1) return FALSE;

	return TRUE;
}

// 右料盒开关: bLock: TURE表示锁定，FALSE表示松开。
BOOL CAutoMagOut::RMagLockOnoff(BOOL bLock)
{
	BOOL bRet = TRUE;

	if (bLock)	// 锁定
	{
		d_run.pOutBit[OUT_RMAG_LOCK_SYN]->On();
		Sleep(g_MachDat.GetPara(MACH_RMAG_LOCK_SYN_DELAY));
		
		// 锁定失败，重新锁定
		if (!(d_run.pInBit[IN_RMAG_LOCK_READY]->Get() && d_run.pInBit[IN_RMAG_LOCK_READY2]->Get())) 
		{
			d_run.pOutBit[OUT_RMAG_LOCK_SYN]->On();
			Sleep(g_MachDat.GetPara(MACH_RMAG_LOCK_SYN_DELAY));
			if (!(d_run.pInBit[IN_RMAG_LOCK_READY]->Get() && d_run.pInBit[IN_RMAG_LOCK_READY2]->Get())) bRet = FALSE;
		}
	}
	else// 松开
	{
		d_run.pOutBit[OUT_RMAG_LOCK_SYN]->Off();
		Sleep(g_MachDat.GetPara(MACH_RMAG_LOCK_SYN_DELAY));

		// 解锁失败，重新解锁
		if (d_run.pInBit[IN_RMAG_LOCK_READY]->Get() && d_run.pInBit[IN_RMAG_LOCK_READY2]->Get())
		{
			d_run.pOutBit[OUT_RMAG_LOCK_SYN]->Off();
			Sleep(g_MachDat.GetPara(MACH_RMAG_LOCK_SYN_DELAY));
			if (d_run.pInBit[IN_RMAG_LOCK_READY]->Get() && d_run.pInBit[IN_RMAG_LOCK_READY2]->Get()) bRet = FALSE;
		}
	}

	if (g_bOffLineWork) return TRUE; // 离线模式不检测

	return bRet;
}


// 出炉推料气缸: bDwon: TRUE(上升)，FALSE(下降)
BOOL CAutoMagOut::OvenOutXMtrUpDown(BOOL bDwon)
{
	if (bDwon)
	{
		d_run.pOutBit[OUT_OVEN_OUT_VAC]->Off();
		Sleep(g_MachDat.GetPara(MACH_OVEN_OUTX_UD_SYN_DELAY));

		if (!d_run.pInBit[IN_OVEN_OUT_SYN_READY]->Get())
		{
			d_run.pOutBit[OUT_OVEN_OUT_VAC]->Off();
			Sleep(g_MachDat.GetPara(MACH_OVEN_OUTX_UD_SYN_DELAY));
			if (!d_run.pInBit[IN_OVEN_OUT_SYN_READY]->Get()) return FALSE;
		}
	}
	else
	{
		d_run.pOutBit[OUT_OVEN_OUT_VAC]->On();
		Sleep(g_MachDat.GetPara(MACH_OVEN_OUTX_UD_SYN_DELAY));

		if (d_run.pInBit[IN_OVEN_OUT_SYN_READY]->Get())
		{
			d_run.pOutBit[OUT_OVEN_OUT_VAC]->On();
			Sleep(g_MachDat.GetPara(MACH_OVEN_OUTX_UD_SYN_DELAY));
			if (d_run.pInBit[IN_OVEN_OUT_SYN_READY]->Get()) return FALSE;
		}
	}
	return TRUE;
}

//  0：开始位置，1：结束位置
void CAutoMagOut::OvenOutXMove(int nPos)
{
	int nMovePos = 0;
	switch (nPos)
	{
	case 0:
		nMovePos = g_MachDat.GetPara(MACH_RMAG_PUSH_X_START_POS);
		break;
	case 1:
		nMovePos = g_MachDat.GetPara(MACH_RMAG_PUSH_X_END_POS);
		break;
	default:
		nMovePos = g_MachDat.GetPara(MACH_RMAG_PUSH_X_START_POS);
		break;
	}

	d_run.pMtrOvenOutClaw->MoveAbs(nMovePos);
	d_run.pMtrOvenOutClaw->WaitStop();
	Sleep(50);
}

int CAutoMagOut::JustSlotR(int slot)
{
	g_AllFlag.m_iCurMagSlotR = slot;
	if (g_AllFlag.m_iCurMagSlotR < 1) g_AllFlag.m_iCurMagSlotR = 1;

	if (g_AllFlag.m_iCurMagSlotR > g_MachDat.GetPara(MACH_RMAG_Z_LAYERS))
	{
		g_AllFlag.m_iCurMagSlotR = g_MachDat.GetPara(MACH_RMAG_Z_LAYERS);
	}

	int spaces = g_MachDat.GetPara(MACH_RMAG_Z_GAPSTEP);
	int pos = g_MachDat.GetPara(MACH_RMAG_Z_FIRSTPOS) + (spaces * (g_AllFlag.m_iCurMagSlotR - 1));
	if (d_run.pMtrRMagZ->GetPos() != pos)
	{
		if (d_run.pMtrRMagZ->IsMoving())
		{
			d_run.pMtrRMagZ->StopMove();
			Sleep(100);
		}
		d_run.pMtrRMagZ->MoveAbs(pos);
		d_run.pMtrRMagZ->WaitStop();
	}

	g_MachDat.SetPara(MACH_CURMAGSLOT_R, g_AllFlag.m_iCurMagSlotR);
	g_MachDat.Save();
	return 0;
}

// 料盒加载
BOOL CAutoMagOut::LoadMagR()
{
	// 有料盒不需要加载直接去当前层
	if (IsRMagReady()) return TRUE;

	d_run.pMtrRMagZ->WaitStop();
	g_AllFlag.m_iCurMagSlotR = 1;
	g_MachDat.SetPara(MACH_CURMAGSLOT_R, g_AllFlag.m_iCurMagSlotR);

	if (!RMagLockOnoff(FALSE))
	{
		g_UserMsgBox.ShowUserMsgBox("料盒加载时，气缸解锁失败！", OK_RED);
		return FALSE;
	}

	// 料盒移动到加载高度
	d_run.pMtrRMagZ->MoveAbs(g_MachDat.GetPara(MACH_RMAG_Z_LOADPOS));
	d_run.pMtrRMagZ->WaitStop();
	Sleep(10);

	// 靠近料盒方向
	int nDir = g_MachDat.GetPara(MACH_RMAG_Y_UNLOAD_PK) - g_MachDat.GetPara(MACH_RMAG_Y_UNLOAD_OUT);
	int nLimitPos = d_run.pMtrRMagLoadY->GetLimitP();
	if (nDir < 0) nLimitPos = d_run.pMtrRMagLoadY->GetLimitN();

	CCpuTimer m_ctmTemp;
	d_run.pMtrRMagLoadY->MoveAbs(nLimitPos);
	Sleep(10);
	m_ctmTemp.Start();

	while (d_run.pMtrRMagLoadY->IsMoving())
	{
		// 检测到料盒到位
		if (IsRMagReady()) break;
		if (m_ctmTemp.Gets() > 4000) break;
		Sleep(10);
	}

	int  nPos = 1500;
	if (nDir < 0) nPos = -1500;
	d_run.pMtrRMagLoadY->MoveRel(nPos);
	d_run.pMtrRMagLoadY->StopMove();
	Sleep(100);

	if (!IsRMagReady())// 检测到料盒到位
	{
		d_run.pMtrRMagLoadY->Home();// 回原点
		g_UserMsgBox.ShowUserMsgBox("出料端料盒载入完成后检测不到料盒！", OK_RED);
		return FALSE;
	}

	// 料盒Z#移动到加载回退
	d_run.pMtrRMagZ->MoveAbs(g_MachDat.GetPara(MACH_RMAG_Z_LOAD_BACKPOS));
	d_run.pMtrRMagZ->WaitStop();
	if (!RMagLockOnoff(TRUE)) 
	{
		g_UserMsgBox.ShowUserMsgBox("料盒加载完成，料盒气缸锁定失败！", OK_RED);
		return FALSE;
	}

	// 往前料盒方向走500个脉冲
	if (nDir < 0) nPos = -1000;
	else nPos = 1000;

	d_run.pMtrRMagLoadY->MoveRel(nPos);
	d_run.pMtrRMagLoadY->WaitStop();
	Sleep(100);

	d_run.pMtrRMagLoadY->Home();// 回原点
	JustSlotR(g_AllFlag.m_iCurMagSlotR);
	return TRUE;
}

// 料盒排出
BOOL CAutoMagOut::UnLoadMagR()
{
	if (d_run.pInBit[IN_RMAG_FULL]->Get() == 1)// 检测到料盒排满
	{
		g_UserMsgBox.ShowUserMsgBox("料盒排出时: 检测到料盒排满, 不能排出！", OK_RED);
		return FALSE;
	}

	g_AllFlag.m_iCurMagSlotR = 1;
	g_MachDat.SetPara(MACH_CURMAGSLOT_R, g_AllFlag.m_iCurMagSlotR);

	if (!IsRMagReady())
	{
		g_UserMsgBox.ShowUserMsgBox("料盒排出时: 未检测到料盒, 不能排出！", OK_RED);
		return TRUE;
	}

	// Z#移动到料盒排出高度, Y#移动到取料盒位置, 打开锁料盒气缸
	d_run.pMtrRMagZ->MoveAbs(g_MachDat.GetPara(MACH_RMAG_Z_UNLOADPOS));
	d_run.pMtrRMagZ->WaitStop();
	d_run.pMtrRMagOutY->MoveAbs(g_MachDat.GetPara(MACH_RMAG_Y_UNLOAD_PK));
	d_run.pMtrRMagOutY->WaitStop();
	if (!RMagLockOnoff(FALSE))
	{
		g_UserMsgBox.ShowUserMsgBox("料盒排出时: 料盒气缸解锁失败!", OK_RED);
		return FALSE;
	}

	//d_run.pOutBit[OUT_RMAG_LOCK_SYN]->On();// 固定气缸松开
	//Sleep(g_MachDat.GetPara(MACH_RMAG_LOCK_SYN_DELAY));
	//// 移动到料盒准允排出高度
	//d_run.pMtrRMagZ->MoveAbs(g_MachDat.GetPara(MACH_RMAG_Z_UNLOCK_POS));
	//d_run.pMtrRMagZ->WaitStop();
	//Sleep(10);

	// Z#回到 Y#拖出料盒
	d_run.pMtrRMagZ->MoveAbs(g_MachDat.GetPara(MACH_RMAG_Z_LOADPOS));
	Sleep(1000); // 留1000ms等待#Y就位取料盒
	d_run.pMtrRMagOutY->MoveAbs(g_MachDat.GetPara(MACH_RMAG_Y_UNLOAD_OUT));
	//while (d_run.pMtrRMagOutY->IsMoving())
	//{
	//	if (d_run.pInBit[IN_RMAG_FULL]->Get())// 检测到料盒排满
	//	{
	//		d_run.pMtrRMagOutY->StopMove();
	//		break;
	//	}
	//	Sleep(3);
	//}
	//d_run.pMtrRMagZ->WaitStop();
	d_run.pMtrRMagOutY->WaitStop();
	//Sleep(50);

	// 料盒向下移动到料盒加载高度, 同时对盒料排出部分回零
	

	//d_run.pMtrRMagOutY->WaitHome();
	Sleep(10);

	if (d_run.pInBit[IN_RMAG_FULL]->Get() == 1)// 检测到料盒排满
	{
		g_UserMsgBox.ShowUserMsgBox("检测到料盒排满，请尽快处理！", OK_YEW); // 黄灯
		return FALSE;
	}

	return TRUE;
}

int CAutoMagOut::Step()
{
	int rt = 1;
	static int iStep = -1;
	if (m_step != iStep) iStep = m_step;

	switch (m_step)
	{
	case 0: // 判断有无料盒
	{
		d_run.pOutBit[OUT_OVEN_OUT_VAC]->Off();
		d_run.pMtrOvenOutClaw->MoveAbs(g_MachDat.GetPara(MACH_RMAG_PUSH_X_START_POS));
		d_run.pMtrOvenOutClaw->WaitStop();

		if (IsRMagReady())
		{
			SetNextStep(200);
			
			break;
		}

		SetNextStep(300); // 没有料盒去载入料盒
	}
	break;

	case 100:
	{
		SetNextStep(200);
	}
	break;

	case 200:// 有料盒，去当前层
	{
		if (g_AllFlag.m_bOvenStop/* || g_AllFlag.m_bStop*/)
		{
			SetNextStep(9999);
			break;
		}
		if (g_AllFlag.m_iCurMagSlotR > g_MachDat.GetPara(MACH_RMAG_Z_LAYERS))
		{
			SetNextStep(1000);// 去换料盒
			break;
		}

		// 确定料盒固定气缸是否锁定
		if (!RMagLockOnoff(TRUE))
		{
			g_UserMsgBox.ShowUserMsgBox("加载料盒时，料盒气缸未锁定，或锁定失败！", OK_RED);
			d_run.pOutBit[OUT_RMAG_LOCK_SYN]->Off();// 固定气缸松开
			//g_AllFlag.m_bStop = TRUE;
			g_AllFlag.m_bOvenStop = TRUE;
			SetNextStep(9999);
			break;
		}
		JustSlotR(g_AllFlag.m_iCurMagSlotR);// 去到当前层
		SetNextStep(400);
		break;

	}
	break;

	case 300:// 加载料盒
	{
		if (!LoadMagR())
		{
			//g_AllFlag.m_bStop = TRUE;
			g_AllFlag.m_bOvenStop = TRUE;
			SetNextStep(9999);
			break;
		}
		SetNextStep(200);
	}
	break;

	case 400:
	{
		if (g_AllFlag.m_bOvenStop/* || g_AllFlag.m_bStop*/)
		{
			SetNextStep(9999);
			break;
		}

		// 推料轨道有料，且分离爪取完石墨
		//if ((g_AllFlag.m_bTripExitReady && g_AllFlag.m_bSeparateClawIsSafe) || g_AllFlag.m_bSingleMagOut)

		// 推料到出料盒
		if (g_AllFlag.m_bOvenOutPermit)
		{
			SetNextStep(500);
			break;
		}
	}
	break;

	case 500:// 推进料盒
	{
		if (g_AllFlag.m_bOvenStop/* || g_AllFlag.m_bStop*/)
		{
			SetNextStep(9999);
			break;
		}

		JustSlotR(g_AllFlag.m_iCurMagSlotR);// 去到当前层

		//BOOL bPushError = FALSE;
		 //炉膛暂停时，不允准推料
		//if (g_AutoOvenLoop.m_iWorkStatus == LOOP_STOP)
		//{
		//	SetNextStep(9999);
		//	break;
		//}

		// 先上升气缸到开始位置(异常停止：复位)，再下降气缸到结束位置。推料结束后复位
		g_AllFlag.m_bOvenOutPermit = FALSE;
		OvenOutXMtrUpDown(FALSE);
		OvenOutXMove(1);

		if (!OvenOutXMtrUpDown(TRUE))
		{
			g_UserMsgBox.ShowUserMsgBox("出炉气缸复位失败！", OK_RED);
			g_AllFlag.m_bOvenStop = TRUE;
			//g_AllFlag.m_bStop = TRUE;
			SetNextStep(9999);
			break;
		}
		OvenOutXMove(0);
		//while (d_run.pMtrOvenOutClaw->IsMoving())
		//{
		//	if (d_run.pInBit[IN_RMAG_PUSH_ERROR]->Get())
		//	{
		//		bPushError = TRUE;
		//		d_run.pMtrOvenOutClaw->StopMove();
		//		break;
		//	}
		//	Sleep(10);
		//}
		//if (d_run.pInBit[IN_RMAG_PUSH_ERROR]->Get())
		//{
		//	bPushError = TRUE;
		//}
		//if (bPushError)
		//{
		//	g_UserMsgBox.ShowUserMsgBox("推料杆感应到卡料，请检查出料口是否有料片？", OK_RED);
		//	g_AllFlag.m_bStop = TRUE;
		//	SetNextStep(9999);
		//	break;
		//}
		//d_run.pOutBit[OUT_OVEN_OUT_VAC]->Off();
		//Sleep(100);
		//if (d_run.pInBit[IN_OVEN_OUT_SYN_READY]->Get()) {
		//	g_UserMsgBox.ShowUserMsgBox("推料料爪气缸复位失败！", OK_RED);
		//	SetNextStep(9999);
		//	break;
		//}
		//OvenOutXMove(0);
		//// 推杆先回原点
		//d_run.pMtrOvenOutClaw->MoveAbs(g_MachDat.GetPara(MACH_RMAG_PUSH_X_START_POS));
		//d_run.pMtrOvenOutClaw->WaitStop();
		//d_run.MtrGoHome(d_run.pMtrOvenOutClaw);

		if (d_run.pInBit[IN_RMAG_PUSH_ERROR]->Get())
		{
			g_UserMsgBox.ShowUserMsgBox("炉膛出料：料片入盒感应到卡料，请检查！", OK_RED);
			g_AllFlag.m_bOvenStop = TRUE;
			//g_AllFlag.m_bStop = TRUE;
			SetNextStep(9999);
			break;
		}

		g_AllFlag.m_iCurMagSlotR++;
		g_MachDat.SetPara(MACH_CURMAGSLOT_R, g_AllFlag.m_iCurMagSlotR);

		//g_AllFlag.m_bTripExitReady = FALSE; //004
		//g_AllFlag.m_iSmOutCounts++;
		//g_MachDat.SetPara(MACH_SM_OUT_TOTAL, g_AllFlag.m_iSmOutCounts);
		g_AllFlag.m_iBdTT++;
		g_MachDat.SetPara(MACH_TT_BD, g_AllFlag.m_iBdTT);

		// 上料后，料盒是否需要换料盒
		if (g_AllFlag.m_iCurMagSlotR > g_MachDat.GetPara(MACH_RMAG_Z_LAYERS))
			SetNextStep(1000);
		else SetNextStep(1100);
	}
	break;

	case 1000:// 料盒切换
	{
		if (!UnLoadMagR()) // 卸载失败停炉
		{
			g_AllFlag.m_bOvenStop = TRUE;
			SetNextStep(9999);
			break;
		}
		else
		{
			if (!LoadMagR())// 卸载成功后，加载料盒失败
			{
				g_AllFlag.m_bOvenStop = TRUE;
				SetNextStep(9999);
				break;
			}
		}
		if (g_AllFlag.m_bSingleMagOut)
		{
			g_AllFlag.m_bOvenStop = TRUE;
			SetNextStep(9999);
			break;
		}

		SetNextStep(1100);
		break;
	}
	break;
	case 1100:
	{
		JustSlotR(g_AllFlag.m_iCurMagSlotR);
		SetNextStep(0);
		break;
	}
	break;
	case 9999:
	{
		d_run.pOutBit[OUT_OVEN_OUT_VAC]->Off();
		OvenOutXMove(0); // 停止后回开始位
		g_AllFlag.m_bStop = TRUE;
		g_AllFlag.m_bOvenStop = FALSE;
		rt = 0;
	}
	break;
	}
	return rt;
}