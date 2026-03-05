#include "StdAfx.h"
#include "allwork.h"

CAutoEpTabOut::CAutoEpTabOut()
{
	m_id = 6;
	m_strName = "点胶台出料";
}

CAutoEpTabOut::~CAutoEpTabOut() {}

// 复位感应器上位，TRUE: 下降，FALSE: 上升
BOOL CAutoEpTabOut::SendClawUpDown(BOOL bDwon)
{
	if (!bDwon)
	{
		if (!d_run.pInBit[IN_SEND_CLAW_TOP]->Get()) //送料爪复位信号读取失败
		{
			d_run.pOutBit[OUT_SEND1_UD_SYN]->Off();
			Sleep(g_MachDat.GetPara(MACH_SEND_CLAW_UD_SYN_DELAY));
			if (!d_run.pInBit[IN_SEND_CLAW_TOP]->Get())
			{
				return FALSE;
			}
		}
	}
	else
	{
		{
			d_run.pOutBit[OUT_SEND1_UD_SYN]->On();
			Sleep(g_MachDat.GetPara(MACH_SEND_CLAW_UD_SYN_DELAY));
		}
	}
	return TRUE;
}

// 复位送料爪左右移动，TRUE: 进料，FALSE: 出料
void CAutoEpTabOut::SendClawLR(BOOL bIsLeft)
{
	return;
	int pos = 0;
	if (bIsLeft)
	{
		pos = g_MachDat.GetPara(MACH_PK_CLAW_PK_POS);
	}
	else
	{
		pos = g_MachDat.GetPara(MACH_PK_CLAW_PUT_POS);
	}
	d_run.pMtrPkClawX->MoveAbs(pos);
	d_run.pMtrPkClawX->WaitStop();
}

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
	case 0:// 关闭送料爪气缸
	{
		if (!SendClawUpDown(FALSE))// 
		{
			g_UserMsgBox.ShowUserMsgBox("1送料爪气缸复位失败！", OK_RED);
			g_AllFlag.m_bStop = TRUE;
			SetNextStep(9999);
			break;
		}
		SetNextStep(100);
	}
	break;

	case 100:
	{
		if (g_AllFlag.m_bSendClawReady_A || g_AllFlag.m_bSingleRcTabIn)
		{
			SetNextStep(5000); //去下料
			break;
		}
		SetNextStep(200);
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

	case 300://取料
	{
		//送料爪X去取料位
		//SendClawLR(TRUE);

		SendClawUpDown(TRUE);

		//d_run.pOutBit[OUT_EPTABLE_VAC]->Off();// 关闭工作台真空
		//Sleep(g_MachDat.GetPara(MACH_SJ_TAB_VAC_DELAY));

		d_run.pOutBit[OUT_SEND_CLAW1_VAC]->On();// 打开吸嘴真空
		Sleep(g_MachDat.GetPara(MACH_SEND_CLAW_VAC_DELAY));
		SetNextStep(400);
	}
	break;

	case 400://取料---料抓抬起
	{
		if (!SendClawUpDown(FALSE))// 
		{
			g_UserMsgBox.ShowUserMsgBox("1送料爪没有上升到位！", OK_RED);
			g_AllFlag.m_bStop = TRUE;
			SetNextStep(9999);
			break;
		}
		SetNextStep(500);
	}
	break;

	case 500://取料---料抓1料片检测
	{
		if (!g_AllFlag.m_bDemoMode)
		{
			if (!d_run.InBitReady(IN_SEND_CLAW_READY))
			{
				g_AllFlag.m_bStop = TRUE;
				d_run.pOutBit[OUT_SEND_CLAW1_VAC]->Off();
				g_UserMsgBox.ShowUserMsgBox("取料抓没有感应到料片", OK_RED);
				SetNextStep(9999);
				break;
			}
		}
		SetNextStep(700);
	}
	break;

	case 700:  ////取料---完成
	{

		g_AllFlag.m_bEpTabReady = FALSE;
		g_AllFlag.m_bSendClawReady_A = TRUE;
		g_MachDat.GetPara(MACH_JUMP_EP)
			? (g_AllFlag.m_bEpOk = TRUE) : (g_AllFlag.m_bEpOk = FALSE);

		g_AllFlag.m_iEpCurGrp = 1;
		g_AllFlag.m_iEpCurPt = 1;
		g_AllFlag.m_iEpCurFd = 1;
		g_InsData2.m_bInspectOk = FALSE;
		g_MySocket.DoSendMsg(SOCKET_BDTAB2_READY, g_AllFlag.m_bEpTabReady);
		LogToMain("点胶料爪取料完成！");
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
			if (!d_run.InBitReady(IN_SEND_CLAW_READY))
			{
				g_AllFlag.m_bStop = TRUE;
				d_run.pOutBit[OUT_SEND_CLAW1_VAC]->Off();
				g_UserMsgBox.ShowUserMsgBox("点胶料爪没有感应到料片", OK_RED);
				SetNextStep(9999);
				break;
			}
		}
		if (eInPos == g_AllFlag.m_eRcTabPos && !g_AllFlag.m_bRcTabReady)//跳线台·到进料位置，且没有料片
		{
			SetNextStep(5300);
		}
	}
	break;

	case 5300:
	{
		//SendClawLR(FALSE);

		//if (g_MachDat.GetPara(MACH_SEND2_VAC_OFF))
		//{
		//	d_run.pOutBit[OUT_SEND_CLAW2_VAC]->Off();// 料爪真空关闭
		//	Sleep(g_MachDat.GetPara(MACH_SEND2_CLAW_VAC_DELAY));
		//}

		SendClawUpDown(TRUE);

		d_run.pOutBit[OUT_SEND_CLAW1_VAC]->Off();// 料爪真空关闭
		Sleep(g_MachDat.GetPara(MACH_PK_VAC_DELAY));

		if (!SendClawUpDown(FALSE))
		{
			g_UserMsgBox.ShowUserMsgBox("点胶料爪放料后没有上升到位！", OK_RED);
			g_AllFlag.m_bStop = TRUE;
			SetNextStep(9999);
			break;
		}

		if (!g_AllFlag.m_bDemoMode)
		{
			if (!d_run.InBitReady(IN_RC_TAB_READY))
			{
				g_AllFlag.m_bSendClawReady_A = FALSE;
				g_UserMsgBox.ShowUserMsgBox("跳线台没有感应到料片", OK_RED);
				g_AllFlag.m_bStop = TRUE;
				SetNextStep(9999);
				break;
			}
		}

		if (g_ProgBdRc.GetPosTotal() > 0)
		{
			int x, y;
			g_ProgBdRc.GetPos(1, 1, x, y);
			d_run.pMtrRcTabX->MoveAbs(x);
			d_run.pMtrRcTabX->WaitStop();
			d_run.pMtrRcTabY->MoveAbs(y);
		}
		g_AllFlag.m_bSendClawReady_A = FALSE;
		g_AllFlag.m_bRcTabReady = TRUE;

		g_AllFlag.m_bBdRcOk = FALSE;
		g_AllFlag.m_iCurBdRcGrp = 1;
		g_AllFlag.m_iCurBdRcPt = 1;
		//Sleep(g_MachDat.GetPara(MACH_RC_TAB_VAC_DELAY));
		//d_run.pOutBit[OUT_RCTABLE_VAC]->On();

		if (g_AllFlag.m_bEpTabOutput || g_AllFlag.m_bSingleRcTabIn)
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