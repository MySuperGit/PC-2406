#include "StdAfx.h"
#include "IC_Bond.h"
#include "AllWork.h"

CAutoOvenOut::CAutoOvenOut()
{
	m_id = 17;
	m_strName = "烤炉出料";
	//m_bOvenInxSafe = FALSE;
}

CAutoOvenOut::~CAutoOvenOut(){}

void CAutoOvenOut::OvenOutXMove(int nPos) //  0：开始位置，1：结束位置
{
	int nMovePos = 0;
	switch (nPos)
	{
	case 0:
		nMovePos = g_MachDat.GetPara(MACH_OVEN_OUT_START_POS);
		break;
	case 1:
		nMovePos = g_MachDat.GetPara(MACH_OVEN_OUT_END_POS);
		break;
	default:
		nMovePos = g_MachDat.GetPara(MACH_OVEN_OUT_START_POS);
		break;
	}

	d_run.pMtrOvenOutClaw->MoveAbs(nMovePos);
	d_run.pMtrOvenOutClaw->WaitStop();
	Sleep(50);
}

BOOL CAutoOvenOut::OvenOutXMtrUpDown(BOOL bDwon)
{
	if (!bDwon)// 上升
	{
		if (!d_run.pInBit[IN_OVEN_OUT_TOP]->Get()) //
		{
			d_run.pOutBit[OUT_OVEN_OUT_SYN]->Off();
			Sleep(g_MachDat.GetPara(MACH_OVEN_OUTX_UD_SYN_DELAY));
			if (!d_run.pInBit[IN_OVEN_OUT_TOP]->Get())
			{
				return FALSE;
			}
		}
	}
	else// 下降
	{
		if (d_run.pInBit[IN_OVEN_OUT_TOP]->Get())
		{
			d_run.pOutBit[OUT_OVEN_OUT_SYN]->On();
			Sleep(g_MachDat.GetPara(MACH_OVEN_OUTX_UD_SYN_DELAY));
		}
	}
	return TRUE;
}

// 0:取料片位置， 1：放料片位置， 3：取石墨位置，3：放石墨位置
BOOL CAutoOvenOut::SendClawLR(int nPos)
{
	int nMovePos = 0;
	switch (nPos)
	{
	case 0:
		nMovePos = g_MachDat.GetPara(MACH_STIRP_OUT_PK_POS);
		break;
	case 1:
		nMovePos = g_MachDat.GetPara(MACH_STIRP_OUT_PUT_POS);
		break;
	case 2:
		nMovePos = g_MachDat.GetPara(MACH_SM_OUT_PK_POS);
		break;
	case 3:
		nMovePos = g_MachDat.GetPara(MACH_SM_OUT_PUT_POS);
		break;
	default:
		nMovePos = g_MachDat.GetPara(MACH_STIRP_OUT_PK_POS);
		break;
	}

	d_run.pMtrSmSeparateClaw->MoveAbs(nMovePos);
	d_run.pMtrSmSeparateClaw->WaitStop();
	Sleep(100);
	return TRUE;
}

BOOL CAutoOvenOut::StripClawUpDown(BOOL bDwon)
{
	if (!bDwon)// 上升
	{
		if (!d_run.pInBit[IN_SEPARATE_CLAW_TRIP_TOP]->Get()) // 复位信号读取失败
		{
			d_run.pOutBit[OUT_SEPARATE_CALW_TRIP_UD_SYN]->Off();
			Sleep(g_MachDat.GetPara(MACH_SEPARATE_STRIP_CLAW_UD_SYN_DELAY));
			if (!d_run.pInBit[IN_SEPARATE_CLAW_TRIP_TOP]->Get())
			{
				return FALSE;
			}
		}
	}
	else// 下降
	{
		if (d_run.pInBit[IN_SEPARATE_CLAW_TRIP_TOP]->Get()) // 复位信号读取成功
		{
			d_run.pOutBit[OUT_SEPARATE_CALW_TRIP_UD_SYN]->On();
			Sleep(g_MachDat.GetPara(MACH_SEPARATE_STRIP_CLAW_UD_SYN_DELAY));
		}
	}
	return TRUE;
}

BOOL CAutoOvenOut::SMClawUpDown(BOOL bDwon)
{
	if (!bDwon)// 上升
	{
		if (!d_run.pInBit[IN_SEPARATE_CLAW_SM_TOP]->Get()) // 复位信号读取失败
		{
			d_run.pOutBit[OUT_SEPARATE_CALW_SM_UD_SYN]->Off();
			Sleep(g_MachDat.GetPara(MACH_SEPARATE_SM_CLAW_UD_SYN_DELAY));
			if (!d_run.pInBit[IN_SEPARATE_CLAW_SM_TOP]->Get())
			{
				return FALSE;
			}
		}
	}
	else// 下降
	{
		if (d_run.pInBit[IN_SEPARATE_CLAW_SM_TOP]->Get()) // 复位信号读取成功
		{
			d_run.pOutBit[OUT_SEPARATE_CALW_SM_UD_SYN]->On();
			Sleep(g_MachDat.GetPara(MACH_SEPARATE_SM_CLAW_UD_SYN_DELAY));
		}
	}
	return TRUE;
}

BOOL CAutoOvenOut::SmOutIsSafe()
{
	// 没石墨 && 进炉x轴在预备位
	if (!g_AllFlag.m_bSmTabSmReady /*&& d_run.pMtrOvenPkClaw->GetEncPos() > g_MachDat.GetPara(MACH_OVEN_IN_READY_POS) - 100*/)
	{
		return TRUE;
	}
	return FALSE;
}


int CAutoOvenOut::Step()
{
	int rt = 1;

	switch (m_step)
	{
	case 0:
	{
		g_AllFlag.m_bSeparateClawSmPuting = FALSE;
		if (!StripClawUpDown(FALSE) )// 
		{
			g_UserMsgBox.ShowUserMsgBox("分离取料片爪气缸复位失败！", OK_RED);
			g_AllFlag.m_bOvenStop = TRUE;
			g_AllFlag.m_bStop = TRUE;
			SetNextStep(9999);
			break;
		}

		if (!SMClawUpDown(FALSE))// 
		{
			g_UserMsgBox.ShowUserMsgBox("分离取石墨爪气缸复位失败！", OK_RED);
			g_AllFlag.m_bOvenStop = TRUE;
			g_AllFlag.m_bStop = TRUE;
			SetNextStep(9999);
			break;
		}


		if (!OvenOutXMtrUpDown(FALSE))// 
		{
			g_UserMsgBox.ShowUserMsgBox("出炉气缸复位失败！", OK_RED);
			g_AllFlag.m_bOvenStop = TRUE;
			g_AllFlag.m_bStop = TRUE;
			SetNextStep(9999);
			break;
		}


		if (!SendClawLR(0))// 
		{
			g_UserMsgBox.ShowUserMsgBox("分离爪到取料片位置失败！", OK_RED);
			g_AllFlag.m_bOvenStop = TRUE;
			g_AllFlag.m_bStop = TRUE;
			SetNextStep(9999);
			break;
		}

		g_AllFlag.m_bSeparateClawIsSafe = TRUE;

		OvenOutXMove(0);// X回准备位置

		SetNextStep(100);
	}
	break;

	case 100:
	{
		if (g_AllFlag.m_bSingleSeparateClawPkStrip)// 单步--分离爪取料片
		{
			SetNextStep(1000);
			break;
		}

		if (g_AllFlag.m_bSingleSeparateClawOutStrip)// 单步--分离爪放料片
		{
			SetNextStep(2000);// 
			break;
		}
	 
		if (g_AllFlag.m_bSingleSeparateClawPkSm)// 单步--分离爪取石墨
		{
			SetNextStep(3000);
			break;
		}

		if (g_AllFlag.m_bSingleSeparateClawOutSm)// 单步--分离爪放石墨
		{
			SetNextStep(4000);// 
			break;
		}

		if (g_AllFlag.m_bSingleOvenOutXPush)// 单步--推料到分离点
		{
			SetNextStep(300);// 
			break;
		}


		 if (g_AllFlag.m_bSeparateClawTripReady)// 分离爪有料片2
		{
			SetNextStep(2000);// 分离爪下料片
			break;
		}

		 if (g_AllFlag.m_bSeparateClawSmReady)// 分离爪有石墨4
		 {
			 SetNextStep(4000);// 分离爪下石墨
			 break;
		 }

		if (g_AllFlag.m_bSeparateTabTripReady)// 分离点有料片1
		{
			SetNextStep(1000);// 取料片
			break;
		}

		if (g_AllFlag.m_bSeparateTabSmReady)// 分离点有石墨3
		{
			SetNextStep(3000);// 取石墨
			break;
		}

		SetNextStep(200);
	}
	break;

	case 200: // 等待出炉口有料
	{
		if (g_AllFlag.m_bOvenStop)
		{
			SetNextStep(9999);
			break;
		}
	
		if (g_AllFlag.m_bOvenOutReady && g_AutoOvenLoop.ExternalPermit()) // 出炉口有料&&出料时间足够
		{
			SetNextStep(300);
		}
	}
	break;

	case 300:// 推料到分离点
	{
		if (!OvenOutXMtrUpDown(FALSE))// 
		{
			g_UserMsgBox.ShowUserMsgBox("出炉气缸复位失败！", OK_RED);
			g_AllFlag.m_bOvenStop = TRUE;
			g_AllFlag.m_bStop = TRUE;
			SetNextStep(9999);
			break;
		}

		OvenOutXMove(0);
		OvenOutXMtrUpDown(TRUE);
		OvenOutXMove(1);

		if (!g_AllFlag.m_bDemoMode)
		{
			if (!d_run.InBitReady(IN_SEPARATE_TRACK_SM_READY))
			{
				OvenOutXMove(0);
				g_UserMsgBox.ShowUserMsgBox("推料到分离点完成后没有感应到石墨！", OK_RED);
				g_AllFlag.m_bOvenStop = TRUE;
				g_AllFlag.m_bStop = TRUE;
				g_AutoOvenLoop.SetError(TRUE);
				SetNextStep(9999);
				break;
			}
		}

		if (!OvenOutXMtrUpDown(FALSE))// 
		{
			/*g_UserMsgBox.ShowUserMsgBox("出炉气缸复位失败！", OK_RED);
			g_AllFlag.m_bOvenStop = TRUE;
			SetNextStep(9999);
			break;*/
		}

		OvenOutXMove(0);
		d_run.MtrGoHome(d_run.pMtrOvenOutClaw);

		g_AllFlag.m_bOvenOutReady = FALSE;
		g_AllFlag.m_bSeparateTabSmReady = TRUE;
		if (g_AllFlag.m_bOvenSmLoopTest)// 石墨预热时，没有料片
		{
			g_AllFlag.m_bSeparateTabTripReady = FALSE;
		}
		else
		{
			g_AllFlag.m_bSeparateTabTripReady = TRUE;
		}
		

		LogToMain("推料到分离点完成");
		if (g_AllFlag.m_bSingleOvenOutXPush)// 单步--推料到分离点
		{
			SetNextStep(9999);// 
			break;
		}

		SetNextStep(100);
	}
	break;

	case 1000: // 分离料取料片
	{
		if (!StripClawUpDown(FALSE) )//
		{
			g_UserMsgBox.ShowUserMsgBox("分离料爪气缸复位失败！", OK_RED);
			g_AllFlag.m_bOvenStop = TRUE;
			g_AllFlag.m_bStop = TRUE;
			SetNextStep(9999);
			break;
		}

		SendClawLR(0);

		StripClawUpDown(TRUE);

		SetNextStep(1100);

	}
	break;

	case 1100: // 打开真空
	{
		d_run.pOutBit[OUT_SEPARATE_CALW_TRIP_VAC]->On();
		Sleep(g_MachDat.GetPara(MACH_SEPARATE_STRIP_CLAW_VAC_DELAY));
		if (!StripClawUpDown(FALSE))//
		{
			g_UserMsgBox.ShowUserMsgBox("分离料爪气缸复位失败！", OK_RED);
			g_AllFlag.m_bOvenStop = TRUE;
			g_AllFlag.m_bStop = TRUE;
			SetNextStep(9999);
			break;
		}
		SetNextStep(1200);
	}
	break;

	case 1200: //出料料爪感应
	{
		if (!g_AllFlag.m_bDemoMode)
		{
			if (!d_run.InBitReady(IN_SEPARATE_CLAW_TRIP_READY)) // 出料料爪感应
			{
				d_run.pOutBit[OUT_SEPARATE_CALW_TRIP_VAC]->Off();
				g_UserMsgBox.ShowUserMsgBox("分离料爪没有感应到料片", OK_RED);
				g_AllFlag.m_bOvenStop = TRUE;
				g_AllFlag.m_bStop = TRUE;
				SetNextStep(9999);
				break;
			}
		}
		SetNextStep(1300);
	}
	break;

	case 1300: //
	{
		g_AllFlag.m_bSeparateClawTripReady = TRUE;
		g_AllFlag.m_bSeparateTabTripReady = FALSE;
		LogToMain("分离爪取料片完成");
		if (g_AllFlag.m_bSingleSeparateClawPkStrip)
		{
			SetNextStep(9999);
			break;
		}
		SetNextStep(2000);
	}
	break;

	case 2000: //等待出料口没料开始出料
	{
		if (g_AllFlag.m_bOvenStop)
		{
			SetNextStep(9999);
			break;
		}
		if (g_AllFlag.m_bTripExitReady)// 出口有料，先出料
		{
			g_AllFlag.m_bSeparateClawIsSafe = TRUE;
			break;
		}

		SetNextStep(2100);
		break;
	}
	break;

	case 2100:// 分离爪到放料位置
	{
		g_AllFlag.m_bSeparateClawIsSafe = FALSE;// 放料过程中不安全，不允许出料

		if (!StripClawUpDown(FALSE))//
		{
			g_UserMsgBox.ShowUserMsgBox("分离料爪气缸复位失败！", OK_RED);
			g_AllFlag.m_bOvenStop = TRUE;
			g_AllFlag.m_bStop = TRUE;
			SetNextStep(9999);
			break;
		}

		SendClawLR(1);// 到放料位置

		if (!g_AllFlag.m_bDemoMode)
		{
			if (!d_run.InBitReady(IN_SEPARATE_CLAW_TRIP_READY)) // 出料料爪感应
			{
				SendClawLR(0);
				d_run.pOutBit[OUT_SEPARATE_CALW_TRIP_VAC]->Off();
				g_AllFlag.m_bSeparateClawTripReady = FALSE;// 分离料爪没料
				g_AllFlag.m_bOvenStop = TRUE;
				g_AllFlag.m_bStop = TRUE;
				g_UserMsgBox.ShowUserMsgBox("分离料爪没有感应到料片", OK_RED);
				SetNextStep(9999);
				break;
			}
		}
		SetNextStep(2200);
	}
	break;

	case 2200:// 分离爪下压放料
	{
		StripClawUpDown(TRUE);
		d_run.pOutBit[OUT_SEPARATE_CALW_TRIP_VAC]->Off();
		Sleep(g_MachDat.GetPara(MACH_SEPARATE_STRIP_CLAW_VAC_DELAY));

		if (!StripClawUpDown(FALSE))
		{
			g_UserMsgBox.ShowUserMsgBox("分离料爪气缸复位失败！", OK_RED);
			g_AllFlag.m_bOvenStop = TRUE;
			g_AllFlag.m_bStop = TRUE;
			SetNextStep(9999);
			break;
		}

		if (!g_AllFlag.m_bDemoMode)
		{
			if (!d_run.InBitReady(IN_RMAG_PUSH_TRACK_READY)) // 推料轨道没有感应到料片
			{
				SendClawLR(0);// 到取料位置
				g_AllFlag.m_bSeparateClawTripReady = FALSE;// 分离料爪没料
				g_AllFlag.m_bOvenStop = TRUE;
				g_AllFlag.m_bStop = TRUE;
				g_UserMsgBox.ShowUserMsgBox("推料轨道没有感应到料片，分离爪放料失败", OK_RED);
				SetNextStep(9999);
				break;
			}
		}

		g_AllFlag.m_bTripExitReady = TRUE;
		g_AllFlag.m_bSeparateClawTripReady = FALSE;// 分离料爪没料
		LogToMain("分离爪放料到出料口已完成");
		if (g_AllFlag.m_bSingleSeparateClawOutStrip)
		{
			
			g_AllFlag.m_bOvenStop = TRUE;
			g_AllFlag.m_bStop = TRUE;
			SetNextStep(9999);// 
			break;
		}
		SetNextStep(3000);
		
	}
	break;

	case 3000: // 分离料取石墨
	{
		g_AllFlag.m_bSeparateClawIsSafe = FALSE;// 取石墨时，不允许出料
		if (!SMClawUpDown(FALSE))//
		{
			g_UserMsgBox.ShowUserMsgBox("分离取石墨料爪气缸复位失败！", OK_RED);
			g_AllFlag.m_bOvenStop = TRUE;
			g_AllFlag.m_bStop = TRUE;
			SetNextStep(9999);
			break;
		}

		SendClawLR(2);

		SMClawUpDown(TRUE);

		SetNextStep(3100);

	}
	break;

	case 3100: // 打开真空
	{
		d_run.pOutBit[OUT_SEPARATE_CALW_SM_VAC]->On();
		Sleep(g_MachDat.GetPara(MACH_SEPARATE_SM_CLAW_VAC_DELAY));
		if (!SMClawUpDown(FALSE))//
		{
			g_UserMsgBox.ShowUserMsgBox("分离取石墨料爪气缸复位失败！", OK_RED);
			g_AllFlag.m_bOvenStop = TRUE;
			g_AllFlag.m_bStop = TRUE;
			SetNextStep(9999);
			break;
		}

		SendClawLR(3);// 到放料位置

		SetNextStep(3200);
	}
	break;

	case 3200: //出料料爪感应
	{
		if (!g_AllFlag.m_bDemoMode)
		{
			if (!d_run.InBitReady(IN_SEPARATE_CLAW_SM_READY)) // 出料料爪感应
			{
				d_run.pOutBit[OUT_SEPARATE_CALW_SM_VAC]->Off();
				g_UserMsgBox.ShowUserMsgBox("分离料爪没有感应到石墨", OK_RED);
				g_AllFlag.m_bOvenStop = TRUE;
				g_AllFlag.m_bStop = TRUE;
				SetNextStep(9999);
				break;
			}
		}
		SetNextStep(3300);
	}
	break;

	case 3300: //
	{
		g_AllFlag.m_bSeparateClawIsSafe = TRUE;// 允许出料
		g_AllFlag.m_bSeparateClawSmReady = TRUE;
		g_AllFlag.m_bSeparateTabSmReady = FALSE;
		/*g_AllFlag.m_iSmOutCounts++;
		g_MachDat.SetPara(MACH_SM_OUT_TOTAL, g_AllFlag.m_iSmOutCounts);*/
		LogToMain("分离爪取石墨完成");
		if (g_AllFlag.m_bSingleSeparateClawPkSm)
		{
			SetNextStep(9999);
			break;
		}
		SetNextStep(4000);
	}
	break;

	case 4000: 
	{
		// 分离爪放石墨前料带满料检测
		if (!d_run.InBitReady(IN_ROLL_SM_FULL_READY)) // 可以放石墨
		{
			SetNextStep(4100);
			/*g_UserMsgBox.ShowUserMsgBox("传送带满料，清理后点确定按钮继续！", OK_RED);*/
			break;
		}
		SetNextStep(4050);
	}
	break;
	case 4050: 
	{
		if (g_AllFlag.m_bOvenStop)
		{
			SetNextStep(9999);
			break;
		}

		// 等待取完石墨完成
		if (g_AllFlag.m_bSmClawPking)
		{
			break;
		}

		g_AllFlag.m_bSeparateClawSmPuting = TRUE;

		if (d_run.InBitReady(IN_ROLL_SM_FULL_READY)) // 不可以放石墨
		{
			g_AutoPkSm.BeltRollSW(TRUE);// 再次启动传送带
			SetNextStep(4060);
			break;
		}
		else
		{
			SetNextStep(4100);
			break;
		}
	}
	break;
	case 4060:
	{
		if (g_AllFlag.m_bOvenStop)
		{
			SetNextStep(9999);
			break;
		}

		if (g_AllFlag.m_bBeltIsRuning)
		{
			if (!d_run.InBitReady(IN_ROLL_SM_FULL_READY)) // 检测到可以放料
			{
				SetNextStep(4100);
				break;
			}
			break;
		}

		if (d_run.InBitReady(IN_ROLL_SM_FULL_READY)) // 分离爪放石墨前检测到料带满料
		{
			g_UserMsgBox.ShowUserMsgBox("传送带满料，清理后点确定按钮继续！", OK_RED);
			if (d_run.InBitReady(IN_ROLL_SM_FULL_READY))
			{
				SetNextStep(4000);// 重新滚动
				break;
			}
		}
		SetNextStep(4100);
	}
	break;
	case 4100:// 分离爪到放石墨位置
	{
		g_AutoPkSm.BeltRollSW(FALSE);// 停止传送带

		if (!SMClawUpDown(FALSE))//
		{
			g_UserMsgBox.ShowUserMsgBox("分离料爪气缸复位失败！", OK_RED);
			g_AllFlag.m_bOvenStop = TRUE;
			g_AllFlag.m_bStop = TRUE;
			SetNextStep(9999);
			break;
		}

		SendClawLR(3);// 到放石墨位置

		if (!g_AllFlag.m_bDemoMode)
		{
			if (!d_run.InBitReady(IN_SEPARATE_CLAW_SM_READY)) // 分离料爪石墨感应
			{
				SendClawLR(0);
				d_run.pOutBit[OUT_SEPARATE_CALW_SM_VAC]->Off();
				g_AllFlag.m_bSeparateClawSmReady = FALSE;// 分离料爪没石墨
				g_AllFlag.m_bOvenStop = TRUE;
				g_AllFlag.m_bStop = TRUE;
				g_UserMsgBox.ShowUserMsgBox("分离料爪没有感应到石墨", OK_RED);
				SetNextStep(9999);
				break;
			}
		}
		SetNextStep(4200);
	}
	break;

	case 4200:// 分离爪下压放石墨
	{
		SMClawUpDown(TRUE);
		d_run.pOutBit[OUT_SEPARATE_CALW_SM_VAC]->Off();
		Sleep(g_MachDat.GetPara(MACH_SEPARATE_SM_CLAW_VAC_DELAY));

		if (!SMClawUpDown(FALSE))
		{
			g_UserMsgBox.ShowUserMsgBox("分离料爪气缸复位失败！", OK_RED);
			g_AllFlag.m_bOvenStop = TRUE;
			g_AllFlag.m_bStop = TRUE;
			SetNextStep(9999);
			break;
		}
		g_AllFlag.m_bSeparateClawSmPuting = FALSE;
		SendClawLR(0);// 到取料位置

		if (!g_AllFlag.m_bDemoMode)
		{
			//if (!d_run.InBitReady(IN_RMAG_PUSH_TRACK_READY)) // 推料轨道没有感应到料片
			//{
			//	SendClawLR(0);
			//	d_run.pOutBit[OUT_SM_CLAW_VAC]->Off();
			//	g_AllFlag.m_bSeparateClawTripReady = FALSE;// 分离料爪没料
			//	g_AllFlag.m_bOvenStop = TRUE;
			//	g_UserMsgBox.ShowUserMsgBox("推料轨道没有感应到料片，分离爪放料失败", OK_RED);
			//	SetNextStep(9999);
			//	break;
			//}
		}

		g_AllFlag.m_bSeparateClawSmReady = FALSE;// 分离料爪没石墨
		g_AllFlag.m_bSeparateClawSmPuting = FALSE;

		if (!g_AllFlag.m_bSmClawPking && !g_AllFlag.m_bBeltIsRuning)// 下料成功后启动传送带
		{
			g_AutoPkSm.BeltRollSW(TRUE);
		}
		LogToMain("分离爪放石墨到传送带已完成");

		if (g_AllFlag.m_bSingleSeparateClawOutSm)
		{
			SetNextStep(9999);
			break;
		}
		SetNextStep(100);
	}
	break;

	case 9999:
		{
		g_AllFlag.m_bSeparateClawSmPuting = FALSE;
			rt = 0;
		}
		break;
	}
	return rt;
}