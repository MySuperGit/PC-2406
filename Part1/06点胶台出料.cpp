#include "StdAfx.h"
#include "allwork.h"

CAutoEpTabOut::CAutoEpTabOut()
{
	m_id = 6;
	m_strName = "点胶台出料";
}

CAutoEpTabOut::~CAutoEpTabOut(){}

int CAutoEpTabOut::Step()
{
	int rt = 1;
	static int iStep = -1;
	if (m_step != iStep)
	{
		iStep = m_step;
		//g_Log.LogShow2(_T("点胶出料步骤：%d---g_AllFlag.m_bBd2StripReady=%d---g_AllFlag.m_bSendClaw2Ready=%d"),m_step,g_AllFlag.m_bBd2StripReady,g_AllFlag.m_bSendClaw2Ready);
	}
	

	switch (m_step)
	{
	case 0:// 关闭送料爪2气缸
	{
		if (d_run.pOutBit[OUT_SEND2_UD_SYN]->Get())
		{
			d_run.pOutBit[OUT_SEND2_UD_SYN]->Off();
			Sleep(g_MachDat.GetPara(MACH_SEND_CLAW_UD_SYN_DELAY));
		}
		SetNextStep(100);
	}
	break;

	case 100:
	{
		if (g_AutoBdTab2Out.m_pClaw->bClawReady) //料爪2有料
		{
			SetNextStep(5000); //去下料
			break;
		}
		else
		{
			SetNextStep(200); // 送料爪2去取料
			break;
		}
	}
	break;

	case 200:
	{
		if (g_AllFlag.m_bStop)
		{
			SetNextStep(9999);
			break;
		}
		if (g_MachDat.GetPara(MACH_JUMP_EP))
		{
			if (g_AllFlag.m_bEpTabReady && g_AllFlag.m_eEpTabPos == eOutPos) //工作台到出料位了
			{
				SetNextStep(300);
			}	
		}
		else
		{
			if (g_AllFlag.m_bEpTabReady && g_AllFlag.m_bEpOk && g_AllFlag.m_eEpTabPos == eOutPos) //工作台到出料位了
			{
				SetNextStep(300);
			}	
		}
	}
	break;

	case 300://取料---料抓2下压
	{
		//送料爪X去取料位
		d_run.pMtrSend2X->MoveAbs(g_MachDat.GetPara(MACH_F_SEND_CLAW2_PK_POS));
		d_run.pMtrSend2X->WaitStop();

		d_run.pOutBit[OUT_SEND2_UD_SYN]->On();// 下压料爪
		Sleep(g_MachDat.GetPara(MACH_SEND2_CLAW_UD_SYN_DELAY));

		d_run.pOutBit[OUT_EPTABLE_VAC]->Off();// 关闭工作台真空
		Sleep(g_MachDat.GetPara(MACH_SEND2_CLAW_UD_SYN_DELAY));
		
		d_run.pOutBit[OUT_SEND_CLAW2_VAC]->On();// 料爪抬起
		Sleep(g_MachDat.GetPara(MACH_SEND2_CLAW_VAC_DELAY));
		SetNextStep(400);
	}
	break;

	case 400://取料---料抓2抬起
	{
		d_run.pOutBit[OUT_SEND2_UD_SYN]->Off();
		Sleep(g_MachDat.GetPara(MACH_SEND2_CLAW_UD_SYN_DELAY));
		SetNextStep(500);
	}
	break;

	case 500://取料---料抓2料片检测
	{
		if (!g_AllFlag.m_bDemoMode)
		{
			if (!d_run.pInBit[IN_SEND_CLAW2_READY]->Get())
			{
				Sleep(200);
				if (!d_run.pInBit[IN_SEND_CLAW2_READY]->Get())
				{
					g_AllFlag.m_bStop = TRUE;
					d_run.pOutBit[OUT_SEND_CLAW2_VAC]->Off();
					g_UserMsgBox.ShowUserMsgBox("点胶台出料爪取料失败", OK_RED);	
					SetNextStep(9999);
					break;
				}
			}
			//if (!g_AllFlag.m_bDemoMode)
			//{
			//	if (d_run.pInBit[IN_BDTAB_READY1]->Get() || d_run.pInBit[IN_BDTAB_READY2]->Get() || d_run.pInBit[IN_BDTAB_READY3]->Get() || d_run.pInBit[IN_BDTAB_READY4]->Get())
			//	{
			//		Sleep(100);
			//		if (d_run.pInBit[IN_BDTAB_READY1]->Get() || d_run.pInBit[IN_BDTAB_READY2]->Get() || d_run.pInBit[IN_BDTAB_READY3]->Get() || d_run.pInBit[IN_BDTAB_READY4]->Get())
			//		{
			//			g_AllFlag.m_bStop = TRUE;
			//			int rtn = g_UserMsgBox.ShowUserMsgBox("固晶台出料后仍然感应到有料片",OK_CAN_RED);
			//			SetNextStep(9999);
			//			break;
			//		}
			//	}
			//}
			//if (!d_run.pInBit[IN_SEND_CLAW2_UP_TOPOS]->Get())
			//{
			//	Sleep(100);
			//	if (!d_run.pInBit[IN_SEND_CLAW2_UP_TOPOS]->Get())
			//	{
			//		g_AllFlag.m_bStop = TRUE;
			//		int rtn = g_UserMsgBox.ShowUserMsgBox("送料爪2气缸上未到位", OK_CAN_RED);
			//		SetNextStep(9999);
			//		break;
			//	}
			//}
			//if (g_MachDat.GetPara(MACH_ENABLE_SEND_SYN_TOPOS_SNS))
			//{
			//	if (!d_run.GetSns_SendClaw2Syn())
			//	{
			//		Sleep(100);
			//		if (!d_run.GetSns_SendClaw2Syn())
			//		{
			//			g_AllFlag.m_bStop = TRUE;
			//			int rtn =g_UserMsgBox.ShowUserMsgBox("送料爪2气缸到位信号未到位",OK_CAN_RED);
			//			SetNextStep(9999);
			//			break;
			//		}
			//	}
			//}
		}
		SetNextStep(700);
	}
	break;

	case 700:  ////取料---完成
	{

		g_AllFlag.m_bEpTabReady = FALSE;
		g_AutoBdTab2Out.m_pClaw->bClawReady = TRUE;
		if (g_MachDat.GetPara(MACH_JUMP_EP))
		{
			g_AllFlag.m_bEpOk = TRUE;
		}
		else
		{
			g_AllFlag.m_bEpOk = FALSE;
		}

		g_AllFlag.m_iEpCurGrp = 1;
		g_AllFlag.m_iEpCurPt = 1;
		g_AllFlag.m_iEpCurFd = 1;

		LogToMain("送料爪2取料完成！");
		if (g_AllFlag.m_bEpTabOutput)
		{
			SetNextStep(9999);
			break;
		}
		SetNextStep(5000);
	}
	break;

	case 5000:
	{

		SetNextStep(5100);
	}
	break;

	case 5100:
	{
		if (!g_AllFlag.m_bDemoMode)
		{
			//if (!(d_run.pInBit[IN_SEND_CLAW2_READY1]->Get() && d_run.pInBit[IN_SEND_CLAW2_READY2]->Get() && d_run.pInBit[IN_SEND_CLAW2_READY3]->Get() && d_run.pInBit[IN_SEND_CLAW2_READY4]->Get()))
			//{
			//	Sleep(200);
			//	if (!(d_run.pInBit[IN_SEND_CLAW2_READY1]->Get() && d_run.pInBit[IN_SEND_CLAW2_READY2]->Get() && d_run.pInBit[IN_SEND_CLAW2_READY3]->Get() && d_run.pInBit[IN_SEND_CLAW2_READY4]->Get()))
			//	{
			//		int rtn = g_UserMsgBox.ShowUserMsgBox("送料爪2送料过程掉料", OK_CAN_RED);
			//		if (rtn == IDCANCEL)
			//		{
			//			g_AllFlag.m_bStop = TRUE;
			//			SetNextStep(9999);
			//			break;
			//		}
			//	}

			//}
		}
		SetNextStep(5200);
	}
	break;

	case 5200:
	{
		if (g_AllFlag.m_bStop)
		{
			SetNextStep(9999);
			break;
		}
		if (!g_AllFlag.m_bDemoMode)
        {
			if (!d_run.pInBit[IN_SEND_CLAW2_READY]->Get())
			{
				Sleep(200);
				if (!d_run.pInBit[IN_SEND_CLAW2_READY]->Get())
				{
					g_AllFlag.m_bStop = TRUE;
					d_run.pOutBit[OUT_SEND_CLAW2_VAC]->Off();
					g_UserMsgBox.ShowUserMsgBox(MSG_EPClawNoStrip, OK_RED);
					SetNextStep(9999);
					break;
				}
			}
		}
		if (g_AllFlag.m_bPart2TabInPosReady && !g_AllFlag.m_bPart2TabReady)//固晶台2有无料片不判断
		{
			SetNextStep(5300);
		}
	}
	break;

	case 5300:
	{
		// 送料爪2到X到出料位置
		d_run.pMtrSend2X->MoveAbs(g_MachDat.GetPara(MACH_F_SEND_CLAW2_OUT_POS));
		d_run.pMtrSend2X->WaitStop();

		if (g_MachDat.GetPara(MACH_SEND2_VAC_OFF))
		{
			d_run.pOutBit[OUT_SEND_CLAW2_VAC]->Off();// 料爪真空关闭
			Sleep(g_MachDat.GetPara(MACH_SEND2_CLAW_VAC_DELAY));
		}

		d_run.pOutBit[OUT_SEND2_UD_SYN]->On();
		Sleep(g_MachDat.GetPara(MACH_SEND2_CLAW_UD_SYN_DELAY));

		if (g_MachDat.GetPara(MACH_SEND2_VAC_OFF)==0)
		{
			d_run.pOutBit[OUT_SEND_CLAW2_VAC]->Off();// 料爪真空关闭
			Sleep(g_MachDat.GetPara(MACH_SEND2_CLAW_VAC_DELAY));
		}

		d_run.pOutBit[OUT_SEND2_UD_SYN]->Off();
		Sleep(g_MachDat.GetPara(MACH_SEND2_CLAW_UD_SYN_DELAY));

	
		//g_AllFlag.m_bBd2StripReady = TRUE;//机台1下料完成,机台2有料
		g_AutoBdTab2Out.m_pClaw->bClawReady = FALSE;
		g_AllFlag.m_bPart2TabInPosReady = FALSE;
		g_MySocket.DoSendMsg(SOCKET_BDTAB2_READY, 1);//机台2有料
		g_MySocket.DoSendMsg(SOCKET_DB2_OUT_CLAW, 1);//出料爪有料为1

		d_run.pMtrSend2X->MoveAbs(g_MachDat.GetPara(MACH_F_SEND_CLAW2_PK_POS));
		d_run.pMtrSend2X->WaitStop();
		
		//DataSwapSys(1,SWAPdATA_BDTAB2_READY,1); //机台1下料完成,机台2有料
		//DataSwapSys(1,SWAPdATA_BDTAB2_IN_POS_READY,0); //下料完成了，置固晶台2到上料位了为0
		//DataSwapSys(1,SWAPdATA_BDTAB1_OUT_CLAW_READY,0); //出料爪有料为0

		if (g_AllFlag.m_bEpTabOutput)
		{
			SetNextStep(9999);
			break;
		}
		else
		{
			SetNextStep(0);
			break;
		}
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