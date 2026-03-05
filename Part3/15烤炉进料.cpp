#include "StdAfx.h"
#include "IC_Bond.h"
#include "AllWork.h"

CAutoPkSm::CAutoPkSm()
{
	m_id = 15;
	m_strName = "烤炉进料";

	m_dStartTime = 0;
}

CAutoPkSm::~CAutoPkSm() {}

void CAutoPkSm::BeltRollSW(BOOL bOn)
{
	if (bOn)
	{
		if (g_AllFlag.m_bBeltIsRuning)
		{
			g_AllFlag.m_bBeltStop = TRUE;
			Sleep(100);
		}
		g_AllFlag.m_bBeltStop = FALSE;
		AfxBeginThread(ThreadBeltRoll, NULL);
	}
	else
	{
		g_AllFlag.m_bBeltStop = TRUE;
	}
}

BOOL CAutoPkSm::RollTimeOut()
{
	if (m_dStartTime != 0)
	{
		int nRollTime = int(GetTickCount() - m_dStartTime) / 1000;
		if (nRollTime > 10)
		{
			return TRUE;
		}
	}

	return FALSE;
}

void CAutoPkSm::OvenInxMove(int nPos) // 0:准备位置， 1：压料位置， 2：开始位置，3：结束位置
{
	int nMovePos = 0;
	switch (nPos)
	{
	case 0:
		nMovePos = g_MachDat.GetPara(MACH_OVEN_IN_READY_POS);
		break;
	case 1:
		nMovePos = g_MachDat.GetPara(MACH_OVEN_IN_PRESS_POS);
		break;
	case 2:
		nMovePos = g_MachDat.GetPara(MACH_OVEN_IN_START_POS);
		break;
	case 3:
		nMovePos = g_MachDat.GetPara(MACH_OVEN_IN_END_POS);
		break;
	default:
		nMovePos = g_MachDat.GetPara(MACH_OVEN_IN_READY_POS);
		break;
	}

	d_run.pMtrOvenPkClaw->MoveAbs(nMovePos);
	d_run.pMtrOvenPkClaw->WaitStop();
	Sleep(50);
}

BOOL CAutoPkSm::OvenInXMtrUpDown(BOOL bDwon)
{
	if (!bDwon)// 上升
	{
		if (!d_run.pInBit[IN_OVEN_IN_TOP]->Get()) //
		{
			d_run.pOutBit[OUT_OVEN_IN_SYN]->Off();
			Sleep(g_MachDat.GetPara(MACH_OVEN_INX_UD_SYN_DELAY));
			if (!d_run.pInBit[IN_OVEN_IN_TOP]->Get())
			{
				return FALSE;
			}
		}
	}
	else// 下降
	{
		if (d_run.pInBit[IN_OVEN_IN_TOP]->Get())
		{
			d_run.pOutBit[OUT_OVEN_IN_SYN]->On();
			Sleep(g_MachDat.GetPara(MACH_OVEN_INX_UD_SYN_DELAY));
		}
	}
	return TRUE;
}


BOOL CAutoPkSm::SendClawLR(BOOL bIsLeft)
{
	if (bIsLeft)// 左（前）
	{
		if (!d_run.pInBit[IN_SM_CLAW_FRONT]->Get()) //到位信号读取失败
		{
			d_run.pOutBit[OUT_SM_CLAW_LR_SYN]->On();
			Sleep(g_MachDat.GetPara(MACH_SM_CLAW_LR_SYN_DELAY));
			if (!d_run.pInBit[IN_SM_CLAW_FRONT]->Get())
			{
				return FALSE;
			}
		}
	}
	else
	{
		if (!d_run.pInBit[IN_SM_CLAW_BACK]->Get()) //到位信号读取失败
		{
			d_run.pOutBit[OUT_SM_CLAW_LR_SYN]->Off();
			Sleep(g_MachDat.GetPara(MACH_SM_CLAW_LR_SYN_DELAY));
			if (!d_run.pInBit[IN_SM_CLAW_BACK]->Get())
			{
				return FALSE;
			}
		}
	}
	return TRUE;
}

BOOL CAutoPkSm::SendClawUpDown(BOOL bDwon)
{
	if (!bDwon)// 上升
	{
		if (!d_run.pInBit[IN_SM_CLAW_TOP]->Get()) // 复位信号读取失败
		{
			d_run.pOutBit[OUT_SM_CLAW_UD_SYN]->Off();
			Sleep(g_MachDat.GetPara(MACH_SM_CLAW_UD_SYN_DELAY));
			if (!d_run.pInBit[IN_SM_CLAW_TOP]->Get())
			{
				return FALSE;
			}
		}
	}
	else// 下降
	{
		if (d_run.pInBit[IN_SM_CLAW_TOP]->Get()) // 复位信号读取成功
		{
			d_run.pOutBit[OUT_SM_CLAW_UD_SYN]->On();
			Sleep(g_MachDat.GetPara(MACH_SM_CLAW_UD_SYN_DELAY));
		}
	}
	return TRUE;
}

BOOL CAutoPkSm::SmOutIsSafe()
{
	// 没石墨 && 进炉x轴在预备位
	if (!g_AllFlag.m_bSmTabSmReady /*&& d_run.pMtrOvenPkClaw->GetEncPos() > g_MachDat.GetPara(MACH_OVEN_IN_READY_POS) - 100*/)
		return TRUE;
	
	return FALSE;
}


int CAutoPkSm::Step()
{
	int rt = 1;

	switch (m_step)
	{
	case 0:
	{
		g_AllFlag.m_bSmClawPking = FALSE;

		if (!SendClawUpDown(FALSE))// 
		{
			g_UserMsgBox.ShowUserMsgBox("石墨料爪气缸复位失败！", OK_RED);
			g_AllFlag.m_bStop = TRUE;
			SetNextStep(9999);
			break;
		}

		BeltRollSW(TRUE);

		if (!OvenInXMtrUpDown(FALSE))// 
		{
			g_UserMsgBox.ShowUserMsgBox("进炉气缸复位失败！", OK_RED);
			g_AllFlag.m_bStop = TRUE;
			SetNextStep(9999);
			break;
		}


		if (!SendClawLR(FALSE))// 
		{
			g_UserMsgBox.ShowUserMsgBox("石墨料爪到取料位置失败！", OK_RED);
			g_AllFlag.m_bStop = TRUE;
			SetNextStep(9999);
			break;
		}

		OvenInxMove(0);// X#回准备位置

		SetNextStep(100);
	}
	break;

	case 100:
	{

		if (g_AllFlag.m_bSingleSmClawPk)// 单步--取石墨
		{
			SetNextStep(200);
			break;
		}

		if (g_AllFlag.m_bSingleSmClawOut)// 单步--放石墨
		{
			SetNextStep(1000);// 
			break;
		}

		if (g_AllFlag.m_bSingleOvenInXPush)// 单步--推料到炉口
		{
			SetNextStep(2100);// 
			break;
		}


		if (g_AllFlag.m_bSmTabSmReady)// 结合轨道有石墨
		{
			SetNextStep(2000);// 等待2送料爪下料
			break;
		}
		if (g_AllFlag.m_bSmClawReady)// 石墨料爪有石墨
		{
			SetNextStep(1000);// 放石墨
		}
		else
		{
			SetNextStep(200);//  取石墨
		}
	}
	break;

	case 200: // 等待送动带有石墨
	{
		if (g_AllFlag.m_bStop)
		{
			SetNextStep(9999);
			break;
		}

		if (/*g_AllFlag.m_bOvenSmLoopTest &&*/ g_AllFlag.m_bLastOne)// 石墨盘预热测试时，最后一个料片打开后不再进料
		{
			g_AllFlag.m_bSmClawPking = FALSE;
			break;
		}

		if (g_AllFlag.m_bSeparateClawSmPuting)
		{
			g_AllFlag.m_bSmClawPking = FALSE;
			break;
		}

		if (d_run.InBitReady(IN_ROLL_SM_READY)) // 传送带有石墨感应
		{
			SetNextStep(300);
			break;
		}
		else
		{
			BeltRollSW(TRUE);// 启动
			SetNextStep(250);
		}
	}
	break;
	case 250:
	{
		if (g_AllFlag.m_bStop)
		{
			SetNextStep(9999);
			break;
		}

		if (!g_AllFlag.m_bBeltIsRuning)// 传送带停止
		{
			if (!d_run.InBitReady(IN_ROLL_SM_READY))
			{
				g_UserMsgBox.ShowUserMsgBox("传送带没有石墨！", OK_RED);
				g_AllFlag.m_bSmClawPking = FALSE;
				Sleep(4000);
				SetNextStep(200);
				break;
			}
		}

		if (d_run.InBitReady(IN_ROLL_SM_READY)) // 传送带有石墨感应
		{
			SetNextStep(300);
			break;
		}
	}
	break;
	case 300:
	{
		if (g_AllFlag.m_bBeltIsRuning)
		{
			Sleep(500);
			BeltRollSW(FALSE);// 传送带停止
		}

		g_AllFlag.m_bSmClawPking = TRUE;

		if (!SendClawLR(FALSE) && !g_AllFlag.m_bDemoMode)// 
		{
			g_UserMsgBox.ShowUserMsgBox("石墨料爪到取料位置失败！", OK_RED);
			g_AllFlag.m_bStop = TRUE;
			SetNextStep(9999);
			break;
		}

		SendClawUpDown(TRUE);// 

		SetNextStep(400);
	}
	break;

	case 400: //关真空+延时
	{
		d_run.pOutBit[OUT_SM_CLAW_VAC]->On();
		Sleep(g_MachDat.GetPara(MACH_SEND2_CLAW_VAC_DELAY));

		SetNextStep(500);
	}
	break;

	case 500: //
	{
		if (!SendClawUpDown(FALSE) && !g_AllFlag.m_bDemoMode)// 
		{
			m_bSmClawPking = FALSE;
			g_UserMsgBox.ShowUserMsgBox("取石墨后，石墨料爪没有上升到位！", OK_RED);
			g_AllFlag.m_bStop = TRUE;
			SetNextStep(9999);
			break;
		}
		m_bSmClawPking = FALSE;
		SetNextStep(600);
	}
	break;

	case 600: //出料料爪感应
	{
		if (!g_AllFlag.m_bDemoMode)
		{
			if (!d_run.InBitReady(IN_SM_CLAW_READY)) // 出料料爪感应
			{
				d_run.pOutBit[OUT_SM_CLAW_VAC]->Off();
				g_UserMsgBox.ShowUserMsgBox("石墨料爪没有感应到石墨", OK_RED);
				g_AllFlag.m_bStop = TRUE;
				SetNextStep(9999);
				break;
			}
		}
		SetNextStep(700);
	}
	break;

	case 700: //
	{
		m_bSmClawPking = FALSE;
		g_AllFlag.m_bSmClawReady = TRUE;
		LogToMain("石墨爪取料完成");
		BeltRollSW(TRUE);// 传送带启动
		if (g_AllFlag.m_bSingleSmClawPk)
		{
			SetNextStep(9999);
			break;
		}
		SetNextStep(1000);
	}
	break;

	case 1000:
	{
		if (g_AllFlag.m_bStop)
		{
			SetNextStep(9999);
			break;
		}

		if (!SmOutIsSafe())// 等带可以安全出料
		{
			SetNextStep(1000);
			break;
		}

		if (!SendClawLR(TRUE) && !g_AllFlag.m_bDemoMode)// 
		{
			g_UserMsgBox.ShowUserMsgBox("石墨料爪到放料位置失败！", OK_RED);
			g_AllFlag.m_bStop = TRUE;
			SetNextStep(9999);
			break;
		}

		if (!g_AllFlag.m_bDemoMode)
		{
			if (!d_run.InBitReady(IN_SM_CLAW_READY)) // 出料料爪感应
			{
				d_run.pOutBit[OUT_SM_CLAW_VAC]->Off();
				g_AllFlag.m_bSmClawReady = FALSE;
				g_AllFlag.m_bStop = TRUE;
				g_UserMsgBox.ShowUserMsgBox("石墨料爪没有感应到石墨", OK_RED);

				SetNextStep(9999);
				break;
			}
		}

		SetNextStep(1100);
	}
	break;

	case 1100:
	{
		SendClawUpDown(TRUE);// 送料爪下压 [2023-2-20 Pizhufan]

		d_run.pOutBit[OUT_SM_CLAW_VAC]->Off();// 送料爪松开料爪
		Sleep(g_MachDat.GetPara(MACH_SEND2_CLAW_VAC_DELAY));

		if (!SendClawUpDown(FALSE) && !g_AllFlag.m_bDemoMode)
		{
			g_UserMsgBox.ShowUserMsgBox("石墨料爪气缸复位失败！", OK_RED);
			g_AllFlag.m_bStop = TRUE;
			SetNextStep(9999);
			break;
		}

		if (!SendClawLR(FALSE) && !g_AllFlag.m_bDemoMode)// 
		{
			g_UserMsgBox.ShowUserMsgBox("石墨料爪到取料位置失败！", OK_RED);
			g_AllFlag.m_bStop = TRUE;
			SetNextStep(9999);
			break;
		}


		if (!g_AllFlag.m_bDemoMode)
		{
			if (!d_run.InBitReady(IN_OVEN_SM_READY)) // 结合轨道有石墨感应失败
			{
				g_AllFlag.m_bSmClawReady = FALSE;
				g_AllFlag.m_bStop = TRUE;
				g_UserMsgBox.ShowUserMsgBox("结合轨道没有感应到石墨", OK_RED);

				SetNextStep(9999);
				break;
			}
		}

		if (!OvenInXMtrUpDown(FALSE))// 
		{
			g_UserMsgBox.ShowUserMsgBox("进炉气缸复位失败！", OK_RED);
			g_AllFlag.m_bStop = TRUE;
			SetNextStep(9999);
			break;
		}

		OvenInxMove(0);
		OvenInXMtrUpDown(TRUE);
		OvenInxMove(1);// 压料位置

		if (!OvenInXMtrUpDown(FALSE))// 
		{
			g_UserMsgBox.ShowUserMsgBox("进炉气缸复位失败！", OK_RED);
			g_AllFlag.m_bStop = TRUE;
			SetNextStep(9999);
			break;
		}

		OvenInxMove(0);// 复位


		g_AllFlag.m_bSmTabSmReady = TRUE;
		g_AllFlag.m_bSmClawReady = FALSE;
		SetNextStep(1200);
	}
	break;
	case 1200:
	{
		LogToMain("石墨已放入到结合轨道");
		if (g_AllFlag.m_bSingleSmClawOut)
		{
			SetNextStep(9999);
			break;
		}

		SetNextStep(2000);
	}
	break;

	case 2000: // 等待石墨上有料片且进料口没料
	{
		if (g_AllFlag.m_bStop)
		{
			SetNextStep(9999);
			break;
		}
		g_AllFlag.m_bSmClawPking = FALSE;
		if (g_AllFlag.m_bOvenSmLoopTest) // 结合轨道有料&& 进炉口没料&&进料时间足够
		{
			// 石墨盘预热时，不用等料片
			if (g_AllFlag.m_bSmTabSmReady && !g_AllFlag.m_bOvenInReady && g_AutoOvenLoop.ExternalPermit() && !g_AutoOvenLoop.m_bError) //  进炉口没料&&进料时间足够
			{
				LogToMain("石墨盘预热时,跳转到推料2");
				SetNextStep(2100);
				break;
			}
		}
		else
		{
			if (g_AllFlag.m_bSmTabSmReady && g_AllFlag.m_bSmTabTripReady && !g_AllFlag.m_bOvenInReady && g_AutoOvenLoop.ExternalPermit() && !g_AutoOvenLoop.m_bError) // 结合轨道有料&& 进炉口没料&&进料时间足够
			{
				LogToMain("结合轨道有料,进料口没有料，循环可以进料，且烤炉没有异常，去推料");
				SetNextStep(2100);
				break;
			}
		}
	}
	break;
	case 2100: // 推料到进炉口
	{
		if (!OvenInXMtrUpDown(FALSE))// 
		{
			g_UserMsgBox.ShowUserMsgBox("进炉气缸复位失败！", OK_RED);
			g_AllFlag.m_bStop = TRUE;
			SetNextStep(9999);
			break;
		}

		d_run.MtrGoHome(d_run.pMtrOvenPkClaw);
		OvenInxMove(2);//2：开始位置
		OvenInXMtrUpDown(TRUE);// 进炉气缸下压
		OvenInxMove(3);//3：结束位置
		BOOL bInReady = TRUE;
		if (!g_AllFlag.m_bDemoMode)// 推料到位后立马检测是否有料
		{
			// 004
			//bInReady = d_run.InBitReady(IN_OVEN_IN_READY);
		}

		if (!OvenInXMtrUpDown(FALSE))// 
		{
			g_UserMsgBox.ShowUserMsgBox("进炉气缸复位失败！", OK_RED);
			g_AllFlag.m_bStop = TRUE;
			SetNextStep(9999);
			break;
		}


		if (!g_AllFlag.m_bDemoMode)
		{
			if (!bInReady) // 进炉口感应到石墨提前
			{
				g_AllFlag.m_bSmTabSmReady = FALSE;
				g_AllFlag.m_bSmTabTripReady = FALSE;
				g_AllFlag.m_bOvenInReady = FALSE;
				g_AllFlag.m_bStop = TRUE;
				g_AllFlag.m_bOvenStop = TRUE;
				g_UserMsgBox.ShowUserMsgBox("进炉口没有感应到石墨", OK_RED);

				SetNextStep(9999);
				break;
			}
		}

		//d_run.MtrGoHome(d_run.pMtrOvenPkClaw);
		OvenInxMove(0);
		g_AllFlag.m_bSmTabSmReady = FALSE;
		g_AllFlag.m_bSmTabTripReady = FALSE;
		g_AllFlag.m_bOvenInReady = TRUE;
		g_AllFlag.m_bSaveOvenInReady = TRUE;

		LogToMain("推料到进炉口已完成");
		if (g_AllFlag.m_bSingleOvenInXPush)
		{
			// 单步推料进炉，需把烤炉Z顶起
			g_AutoOvenLoop.OvenUpDown(FALSE);// 烤炉Z顶起
			SetNextStep(9999);
			break;
		}

		SetNextStep(100);
	}
	break;

	case 9999:
	{
		BeltRollSW(FALSE);// 传送带停止
		g_AllFlag.m_bSmClawPking = FALSE;
		rt = 0;
	}
	break;
	}
	return rt;
}