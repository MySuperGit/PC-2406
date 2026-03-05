#include "StdAfx.h"
#include "IC_Bond.h"
#include "AllWork.h"

CAutoBdTab2Out::CAutoBdTab2Out()
{
	m_id = 8;
	m_strName = "B#固晶台出料";
	m_pClaw = NULL;
}

CAutoBdTab2Out::~CAutoBdTab2Out(){}


// 送料爪 -- 0: 进料位 1: 出料位 2: 安全位置
void CAutoBdTab2Out::SendClawLR(int nPos)
{
	if (m_pClaw->pMtrClawX = NULL) return;
	int nMovePos = 0;

	if (0 == nPos)			// 0:左
	{
		nMovePos = g_MachDat.GetPara(MACH_F_SEND_CLAW2_PK_POS);
	}
	else if (1 == nPos)		// 1：右
	{
		nMovePos = g_MachDat.GetPara(MACH_F_SEND_CLAW2_OUT_POS);
	}
	else					// 2：安全位置
	{
		nMovePos = g_MachDat.GetPara(MACH_F_SEND_CLAW2_SATE_POS);
	}
	m_pClaw->pMtrClawX->MoveAbs(nMovePos);
	m_pClaw->pMtrClawX->WaitStop();

}

// 料爪上下气缸 TRUE:下位 FALSE:上位
BOOL CAutoBdTab2Out::SendClawUpDown(BOOL bDwon)
{
	BOOL bRet = TRUE;

	if (m_pClaw->pSynClawZ != NULL)
	{
		if (!bDwon)
		{
			if (!d_run.pInBit[IN_SEND_CLAW2_TOP]->Get()) // 料爪不在上位
			{
				m_pClaw->ClawZSynCtrl(FALSE); // 上升
				Sleep(g_MachDat.GetPara(MACH_SEND2_CLAW_UD_SYN_DELAY));
				if (!d_run.pInBit[IN_SEND_CLAW2_TOP]->Get()) bRet = FALSE;
			}
		}
		else
		{
			if (d_run.pInBit[IN_SEND_CLAW2_TOP]->Get()) // 料爪在上位
			{
				m_pClaw->ClawZSynCtrl(TRUE);
				Sleep(g_MachDat.GetPara(MACH_SEND2_CLAW_UD_SYN_DELAY));
				if (d_run.pInBit[IN_SEND_CLAW2_TOP]->Get()) bRet = FALSE;
			}
		}
	}

	if (g_bOffLineWork) return TRUE;

	return bRet;
}


int CAutoBdTab2Out::Step()
{
	int rt = 1;

	switch (m_step)
	{
	case 0:
	{
		if (!SendClawUpDown(FALSE))
		{
			g_UserMsgBox.ShowUserMsgBox("2#送料爪气缸复位失败！", OK_RED);
			g_AllFlag.m_bStop = TRUE;
			SetNextStep(9999);
			break;
		}
		SetNextStep(100);
	}
	break;

	case 100:
	{
		if (m_pClaw->bClawReady || g_AllFlag.m_bSinglePart2TabIn)
		{
			// 去出料，取料位
			SendClawLR(1);
			SetNextStep(1000);
		}
		else {
			// 去取料，进料位
			SendClawLR(0);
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
			if (g_AutoDbDb_B.m_bBdStripReady && g_AutoDbDb_B.m_eBdTabPos == eOutPos) //工作台到出料位了
			{
				SetNextStep(300);
			}
		}
		else
		{
			if (g_AutoDbDb_B.m_bBdStripReady && g_AutoDbDb_B.m_bBdOk && g_AutoDbDb_B.m_eBdTabPos == eOutPos) //工作台到出料位了
			{
				SetNextStep(300);
			}
		}
	}
	break;

	case 300:
	{
		SendClawLR(0);
		SendClawUpDown(TRUE);
		SetNextStep(400);
	}
	break;

	case 400: //平台关真空+延时
	{
		//d_run.pOutBit[OUT_BDTAB_B_VAC]->Off();
		//d_run.pOutBit[OUT_SEND_CLAW2_VAC]->On();
		m_pClaw->ClawVacCtrl(TRUE);
		Sleep(g_MachDat.GetPara(MACH_SEND2_CLAW_VAC_DELAY));

		SetNextStep(500);
	}
	break;

	case 500:
	{
		if (!SendClawUpDown(FALSE))
		{
			g_UserMsgBox.ShowUserMsgBox("2#送料爪取料后，没有上升到位！", OK_RED);
			g_AllFlag.m_bStop = TRUE;
			SetNextStep(9999);
			break;
		}
		SetNextStep(600);
	}
	break;

	case 600: //出料料爪感应
	{
		if (!g_AllFlag.m_bDemoMode && !d_run.InBitReady(m_pClaw->pInBitVac))
		{
			//d_run.pOutBit[]->Off
			m_pClaw->ClawVacCtrl(FALSE);
			g_UserMsgBox.ShowUserMsgBox(m_pClaw->strUserName + "取料失败！", OK_RED);
			g_AllFlag.m_bStop = TRUE;
			SetNextStep(9999);
			break;
		}
		SetNextStep(700);
	}
	break;

	case 700:
	{
		SendClawLR(1); // 到安全位置
		g_AutoDbDb_B.m_bBdStripReady = FALSE;
		m_pClaw->bClawReady = TRUE;
		g_AutoDbDb_B.m_bBdOk = FALSE;
		g_AutoDbDb_B.m_nCurGroupBonded = 1;
		g_AutoDbDb_B.m_nCurDieBonded = 1;
		g_AutoDbDb_B.m_nCurFdBonded = 1;
		LogToMain("B#固晶料爪取料完成");

		if (g_AutoDbDb_B.m_bSingleBdTabOut)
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

		SendClawLR(1); // 出料位

		// 工作台到进料位, 且没有料片
		//if (g_AllFlag.m_bPart2TabInPosReady && !g_AllFlag.m_bPart2TabReady)
		if (d_run.pInBit[IN_PART3_READY]->Get()/* && !g_AllFlag.m_bBdDnOK*/)
		{
			//g_AllFlag.m_bBdDnOK = TRUE;
			SetNextStep(1100);
			break;
		}
	}
	break;

	case 1100: // 出料
	{
		//g_AllFlag.m_bRunFlag = TRUE;
		d_run.pOutBit[OUT_PART1_READY]->On(); // part1正在下料，2送料爪有料
		SendClawLR(1);
		if (!g_AllFlag.m_bDemoMode)
		{
			if (!d_run.InBitReady(m_pClaw->pInBitVac))//出料料爪感应
			{
				m_pClaw->ClawVacCtrl(FALSE);
				//g_MySocket.DoSendMsg(SOCKET_DB2_OUT_CLAW, 0);//2送料爪没有料
				g_UserMsgBox.ShowUserMsgBox(m_pClaw->strUserName + "掉料！", OK_RED);
				g_AllFlag.m_bStop = TRUE;
				SetNextStep(9999);
				break;
			}
		}

		SendClawUpDown(TRUE);// 送料爪下压
		d_run.pOutBit[OUT_SEND_CLAW2_VAC]->Off();// 送料爪松开料爪
		m_pClaw->ClawVacCtrl(FALSE);
		Sleep(g_MachDat.GetPara(MACH_SEND2_CLAW_VAC_DELAY)); 

		if (!SendClawUpDown(FALSE))
		{
			m_pClaw->bClawReady = FALSE;
			g_UserMsgBox.ShowUserMsgBox("B#固晶台上料完成后，送料爪气缸复位失败！", OK_RED);
			g_AllFlag.m_bStop = TRUE;
			SetNextStep(9999);
			break;
		}

		SetNextStep(1200);
	}
	break;
	case 1200:// 等待Part2工作台有料处理结果
		{
		if (g_AllFlag.m_bStop)
		{
			SetNextStep(9999);
			break;
		}
		//int nTimeOut = GetTickCount() - m_iStartTime;
		//if (nTimeOut > 10 * 1000)// 超时
		//{
		//	LogToMain("网络超时：Part2没有收到工作台有料处理消息！");
		//	SetNextStep(9999);
		//	break;
		//}
		d_run.pOutBit[OUT_PART1_READY]->Off(); // part1结束下料

		if (!d_run.pInBit[IN_PART3_READY]->Get())
		{
			//g_AllFlag.m_bBdDnOK = FALSE;
			SetNextStep(1300);
			break;
		}
			//// 接收004的有料回执  004暂时不使用回调
			//if (g_MySocket.IsAcked(SOCKET_BDTAB2_OUT_CLAW_OK))
			//{
			//	SetNextStep(1300);
			//	break;
			//}
			//else
			//{
				//g_MySocket.DoSendMsg(SOCKET_BDTAB2_OUT_CLAW_OK, 1);//  请求Part3工作台有料处理
			//	g_AllFlag.m_bStop = TRUE;
			//	g_UserMsgBox.ShowUserMsgBox("网络超时：Part1没有收到有料处理回执！", OK_RED);
			//	SetNextStep(9999);
			//	break;
			//}
		}
		break;

		case 1300:
		{
			m_pClaw->bClawReady = FALSE;
			//Sleep(2000);
			//m_iStartTime = GetTickCount();

			SendClawLR(0);
			LogToMain("固晶台B下料到后段工作台已完成");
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