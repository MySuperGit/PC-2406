#include "StdAfx.h"
#include "IC_Bond.h"
#include "AllWork.h"

CAutoRcTabOut::CAutoRcTabOut()
{
	m_id = 14;
	m_strName = "跳线台出料";
}

CAutoRcTabOut::~CAutoRcTabOut() {}

// 进炉膛料爪：TRUE：跳线台，FALSE：炉子
void CAutoRcTabOut::SendClawLR(BOOL bIsLeft)
{
	int pos = 0;
	if (bIsLeft)
	{
		pos = g_MachDat.GetPara(MACH_F_SEND_CLAW2_PK_POS);
	}
	else
	{
		pos = g_MachDat.GetPara(MACH_F_SEND_CLAW2_OUT_POS);
	}
	d_run.pMtrOvenPkClaw->MoveAbs(pos);
	d_run.pMtrOvenPkClaw->WaitStop();
}

// 进炉膛料爪上下：TRUE：下位，FALSE：上位
BOOL CAutoRcTabOut::SendClawUpDown(BOOL bDwon)
{
	if (!bDwon)// 上升
	{
		d_run.pOutBit[OUT_SEND_CLAW2_SYN]->Off();
		Sleep(g_MachDat.GetPara(MACH_SEND2_CLAW_UD_SYN_DELAY));
		if (!d_run.pInBit[IN_SEND_CLAW2_TOP]->Get()) //2送料爪复位信号读取失败
		{
			d_run.pOutBit[OUT_SEND_CLAW2_SYN]->Off();
			Sleep(g_MachDat.GetPara(MACH_SEND2_CLAW_UD_SYN_DELAY));
			if (!d_run.pInBit[IN_SEND_CLAW2_TOP]->Get()) return FALSE;
		}
	}
	else// 下降
	{
		//if (d_run.pInBit[OUT_SEND_CLAW2_SYN]->Get()) // 送料爪气缸关闭状态
		{
			d_run.pOutBit[OUT_SEND_CLAW2_SYN]->On();
			Sleep(g_MachDat.GetPara(MACH_SEND2_CLAW_UD_SYN_DELAY));
		}
	}
	return TRUE;
}

BOOL CAutoRcTabOut::RcTabOutIsSafe()
{
	// 结合轨道有石墨 && 结合轨道没有料片 
	if (g_AllFlag.m_bSmTabSmReady && !g_AllFlag.m_bSmTabTripReady)
	{
		return TRUE;
	}
	return FALSE;
}


int CAutoRcTabOut::Step()
{
	int rt = 1;

	switch (m_step)
	{
	case 0:
	{
		if (!SendClawUpDown(FALSE))// 
		{
			g_UserMsgBox.ShowUserMsgBox("进炉膛料爪气缸复位失败！", OK_RED);
			g_AllFlag.m_bStop = TRUE;
			SetNextStep(9999);
			break;
		}

		SetNextStep(100);
	}
	break;

	case 100:
	{
		if (g_AllFlag.m_bSendClawReady_B || g_AllFlag.m_bSingleSend2PutOut)
		{
			SetNextStep(1000);// 进炉膛料爪有料去出料
			break;
		}
		else
		{
			SetNextStep(200);
		}
	}
	break;

	case 200: // 等待工作台到出料位置，进炉膛料爪取料
	{
		if (g_AllFlag.m_bStop)
		{
			SetNextStep(9999);
			break;
		}

		if (g_AllFlag.m_bRcTabReady && g_AllFlag.m_bBdRcOk && g_AllFlag.m_eRcTabPos == eOutPos) //工作台到出料位了
		{
			SetNextStep(300);
			break;
		}

	}
	break;

	case 300:
	{
		if (g_AllFlag.m_bStop)
		{
			SetNextStep(9999);
			break;
		}

		SendClawLR(TRUE);
		SendClawUpDown(TRUE);
		SetNextStep(400);
	}
	break;

	case 400: // 平台关真空 + 延时
	{
		//d_run.pOutBit[OUT_RCTABLE_VAC]->Off(); 004 关闭
		d_run.pOutBit[OUT_SEND_CLAW2_VAC]->On();
		Sleep(g_MachDat.GetPara(MACH_SEND2_CLAW_VAC_DELAY));

		SetNextStep(500);
	}
	break;
	case 500: //
	{
		if (!SendClawUpDown(FALSE))// 
		{
			g_UserMsgBox.ShowUserMsgBox("进炉膛料爪取料后，没有上升到位！", OK_RED);
			g_AllFlag.m_bStop = TRUE;
			SetNextStep(9999);
			break;
		}
		SetNextStep(600);
	}
	break;
	case 600: //出料料爪感应
	{
		if (!g_AllFlag.m_bDemoMode)
		{
			if (!d_run.pInBit[IN_SEND_CLAW2_READY]->Get()) //出料料爪感应
			{
				Sleep(200);
				if (!d_run.pInBit[IN_SEND_CLAW2_READY]->Get()) //出料料爪感应
				{
					Sleep(200);
					if (!d_run.pInBit[IN_SEND_CLAW2_READY]->Get())
					{
						d_run.pOutBit[OUT_SEND_CLAW2_VAC]->Off();
						g_UserMsgBox.ShowUserMsgBox(MSG_SendClawInFailed, OK_RED);
						g_AllFlag.m_bStop = TRUE;
						SetNextStep(9999);
						break;
					}
				}
			}
		}
		SetNextStep(700);
	}
	break;

	case 700:
	{
		g_AllFlag.m_bRcTabReady = FALSE;
		g_AllFlag.m_bSendClawReady_B = TRUE;
		g_MachDat.GetPara(MACH_JUMP_RC)
			? (g_AllFlag.m_bBdRcOk = TRUE) : (g_AllFlag.m_bBdRcOk = FALSE);

		g_AllFlag.m_iCurBdRcPt = 1;
		g_AllFlag.m_iCurBdRcGrp = 1;
		LogToMain("进炉膛料爪取料完成！");
		if (g_AllFlag.m_bSingleRcTabOut)
		{
			SetNextStep(9999);
			break;
		}
		SetNextStep(900);
	}
	break;
	case 900:
	{
		if (g_AllFlag.m_bStop)
		{
			SetNextStep(9999);
			break;
		}

		SendClawLR(FALSE);// 2送料爪移动到炉膛
		if (!g_AllFlag.m_bDemoMode)
		{
			if (!d_run.InBitReady(IN_SEND_CLAW2_READY))//出料料爪感应
			{
				g_AllFlag.m_bStop = TRUE;
				d_run.pOutBit[OUT_SEND_CLAW2_VAC]->Off();
				g_UserMsgBox.ShowUserMsgBox("进炉膛料爪掉料", OK_RED);
				SetNextStep(9999);
				break;
			}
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
		// 等待可以安全出料
		//if (!RcTabOutIsSafe())
		//{
		//	SetNextStep(1000);
		//	break;
		//}
		if (g_AutoOvenLoop.ExternalPermit())
		{
			SetNextStep(1100);
			break;
		}
	}
	break;

	case 1100:
	{
		if (g_AllFlag.m_bStop)
		{
			SetNextStep(9999);
			break;
		}
		SendClawLR(FALSE);		// 2送料爪移动到炉膛
		SendClawUpDown(TRUE);	// 送料爪下压
		d_run.pOutBit[OUT_SEND_CLAW2_VAC]->Off();
		Sleep(g_MachDat.GetPara(MACH_SEND2_CLAW_VAC_DELAY));

		//if (!SendClawUpDown(FALSE))
		if (!SendClawUpDown(FALSE))
		{
			g_UserMsgBox.ShowUserMsgBox("炉膛上料完成后，料爪气缸复位失败！", OK_RED);
			g_AllFlag.m_bStop = TRUE;
			SetNextStep(9999);
			break;
		}

		SendClawLR(TRUE);// 2送料爪移动到左侧

		//g_AllFlag.m_bSmTabTripReady = TRUE;
		g_AllFlag.m_bSendClawReady_B = FALSE;
		SetNextStep(1300);
	}
	break;
	case 1200:
	{
		//if (!g_AllFlag.m_bPart2TabReady)// 等待第二部分处理完成
		//{
		//	break;
		//}
		SetNextStep(1300);
	}
	break;
	case 1300:
	{
		LogToMain("跳线台下料到烤炉已完成");
		if (g_AllFlag.m_bSingleSend2PutOut)
		{
			SetNextStep(9999);
			break;
		}

		SetNextStep(0);
	}
	break;

	case 9999:
	{
		rt = 0;
	}
	break;
	}
	return rt;
}
