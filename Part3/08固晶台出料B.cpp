#include "StdAfx.h"
#include "IC_Bond.h"
#include "AllWork.h"

CAutoBdTab2Out::CAutoBdTab2Out()
{
	m_id = 8;
	m_strName = "B固晶台出料";
}

CAutoBdTab2Out::~CAutoBdTab2Out(){}

void CAutoBdTab2Out::SendClawLR(BOOL bIsLeft)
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
	d_run.pMtrSendX2->MoveAbs(pos);
	d_run.pMtrSendX2->WaitStop();
}

BOOL CAutoBdTab2Out::SendClawUpDown(BOOL bDwon)
{
	if (!bDwon)// 上升
	{
		if (!d_run.pInBit[IN_SEND_CLAW2_TOP]->Get()) //2送料爪复位信号读取失败
		{
			d_run.pOutBit[OUT_SEND_CLAW2_SYN]->Off();
			Sleep(g_MachDat.GetPara(MACH_SEND2_CLAW_UD_SYN_DELAY));
			if (!d_run.pInBit[IN_SEND_CLAW2_TOP]->Get())
			{
				return FALSE;
			}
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


int CAutoBdTab2Out::Step()
{
	int rt = 1;

	switch (m_step)
	{
	case 0:
	{
		if (!SendClawUpDown(FALSE))// 
		{
			g_UserMsgBox.ShowUserMsgBox("2送料爪气缸复位失败！", OK_RED);
			g_AllFlag.m_bStop = TRUE;
			SetNextStep(9999);
			break;
		}

		SetNextStep(100);
	}
	break;

	case 100:
	{
		if (g_AllFlag.m_bSendClawReady_B || g_AllFlag.m_bSinglePart2TabIn)
		{
			SetNextStep(1000);// 2送料爪有料去出料 [9/6/2023 Pillers]
		}
		else
		{
			SetNextStep(200);
		}
	}
	break;

	case 200: // 等待工作台到出料位置，2送料爪取料
	{
		if (g_AllFlag.m_bStop)
		{
			SetNextStep(9999);
			break;
		}
		if (g_MachDat.GetPageXPara(MACH_JUMP_BD, 1))
		{
			if (g_AllFlag.m_bBdStripReady_B && g_AllFlag.m_eBdTabPos_B == eOutPos) //工作台到出料位了
			{
				SetNextStep(300);
			}
		}
		else
		{
			if (g_AllFlag.m_bBdStripReady_B && g_AllFlag.m_bBdOk_B && g_AllFlag.m_eBdTabPos_B == eOutPos) //工作台到出料位了
			{
				SetNextStep(300);
			}
		}
	}
	break;

	case 300:
	{
		SendClawLR(TRUE);
		SendClawUpDown(TRUE);
		SetNextStep(400);
	}
	break;

	case 400: //平台关真空+延时
	{
		d_run.pOutBit[OUT_BDTAB_B_VAC]->Off();
		d_run.pOutBit[OUT_SEND_CLAW2_VAC]->On();
		Sleep(g_MachDat.GetPara(MACH_SEND2_CLAW_VAC_DELAY));

		SetNextStep(500);
	}
	break;

	case 500: //
	{
		if (!SendClawUpDown(FALSE))// 
		{
			g_UserMsgBox.ShowUserMsgBox("2送料爪取料后，没有上升到位！", OK_RED);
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

	case 700: //
	{
		g_AllFlag.m_bBdStripReady_B = FALSE;
		g_AllFlag.m_bSendClawReady_B = TRUE;
		g_MySocket.DoSendMsg(SOCKET_DB2_OUT_CLAW, 1);//B#送料爪有料
		g_AllFlag.m_bBdOk_B = FALSE;
		g_AllFlag.CurGroupBonded_B = 1;
		g_AllFlag.CurDieBonded_B = 1;
		g_AllFlag.CurFdBonded_B = 1;
		LogToMain("固晶B料爪取料完成");
		if (g_AllFlag.m_bSingleBdTabOut_B)
		{
			SetNextStep(9999);
			break;
		}
		SetNextStep(1000);
	}
	break;

	case 1000:
	{
		SendClawLR(FALSE);
		if (g_AllFlag.m_bStop)
		{
			SetNextStep(9999);
			break;
		}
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
						g_AllFlag.m_bStop = TRUE;
						d_run.pOutBit[OUT_SEND_CLAW1_VAC]->Off();
						g_UserMsgBox.ShowUserMsgBox("送料爪2没有料片", OK_RED);
						SetNextStep(9999);
						break;
					}
				}
			}
		}

		// 第二部分工作台到进料位且没有料片
		if (g_AllFlag.m_bPart2TabInPosReady && !g_AllFlag.m_bPart2TabReady)
		{
			SetNextStep(1100);
		}
	}
	break;

	case 1100:
	{
		SendClawUpDown(TRUE);// 送料爪下压 [2023-2-20 Pizhufan]

		d_run.pOutBit[OUT_SEND_CLAW2_VAC]->Off();// 送料爪松开料爪
		Sleep(g_MachDat.GetPara(MACH_SEND2_CLAW_VAC_DELAY));

		if (!SendClawUpDown(FALSE))
		{
			g_UserMsgBox.ShowUserMsgBox("B#固晶台上料完成后，送料爪气缸复位失败！", OK_RED);
			g_AllFlag.m_bStop = TRUE;
			SetNextStep(9999);
			break;
		}

		g_AllFlag.m_bPart2TabReady = TRUE;
		g_AllFlag.m_bSendClawReady_B = FALSE;
		g_AllFlag.m_bPart2TabInPosReady = FALSE;
		g_MySocket.DoSendMsg(SOCKET_DB2_OUT_CLAW, 0);//2#送料爪没有料
		//g_MySocket.DoSendMsg(SOCKET_BDTAB2_READY, 1);// 固晶台2有料了

		if (g_AllFlag.m_bPart2TabRunFlag)
		{
			SetNextStep(1200);
			break;
		}
		else
		{
			g_AllFlag.m_bPart2TabReady = TRUE;
			SetNextStep(1300);
			break;
		}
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
			LogToMain("固晶台B下料到第二部分工作台已完成");
			if (g_AllFlag.m_bSinglePart2TabIn)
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