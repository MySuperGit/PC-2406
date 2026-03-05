#include "StdAfx.h"
#include "..\Ic_Bond.h"
#include "AllWork.h"
#include "sdata.h"


CAutoRcTab::CAutoRcTab()
{
	m_id = 11;
	m_strName = "跳线台";
}

CAutoRcTab::~CAutoRcTab() {}

BOOL CAutoRcTab::RcTabInIsSafe()
{
	if (d_run.pMtrEpTabX->GetEncPos() < g_MachDat.GetPara(MACH_EPTAB_PREP_OUT_POS_X) + 100)
	{
		return TRUE;
	}
	return FALSE;
}

int CAutoRcTab::Step()
{
	int rt = 1;

	switch (m_step)
	{
	case 0:
	{
		g_AllFlag.m_eRcTabPos = eNone;
		if (g_AllFlag.m_bSingleRcTabIn)
		{
			SetNextStep(200);
			break;
		}
		if (g_AllFlag.m_bSingleRcTabOut)
		{
			SetNextStep(1000);
			break;
		}

		// 004 无跳线检测
		//if (g_AllFlag.m_bSingleRcInspect)
		//{
		//	SetNextStep(750);
		//	break;
		//}

		SetNextStep(100);
	}
	break;

	case 100:
	{
		if (g_AllFlag.m_bStop)
		{
			SetNextStep(9999);
			break;
		}
		if (!g_AllFlag.m_bRcTabReady)
		{
			SetNextStep(200);
		}
		else
		{
			SetNextStep(700);
		}
	}
	break;

	case 200:// 预上料位
	{
		if (g_AllFlag.m_bStop)
		{
			SetNextStep(9999);
			break;
		}
		d_run.pMtrRcTabX->MoveAbs(g_MachDat.GetPara(MACH_RCTAB_PREP_IN_POS_X));
		d_run.pMtrRcTabY->MoveAbs(g_MachDat.GetPara(MACH_RCTAB_PREP_IN_POS_Y));
		d_run.pMtrRcTabX->WaitStop();
		d_run.pMtrRcTabY->WaitStop();

		//SleepExms(100);
		//if (d_run.pMtrRcTabX->CheckPosError(1000))
		//{
		//	g_AllFlag.m_bStop = TRUE;
		//	g_UserMsgBox.ShowUserMsgBox("跳线台X编码器偏差过大");
		//	SetNextStep(9999);
		//	break;
		//}

		g_AllFlag.m_eRcTabPos = ePreInPos;

		SetNextStep(210);
	}
	break;

	case 210:// 等待送料爪1有料，且点胶台在安全位置
	{
		if (g_AllFlag.m_bStop)
		{
			SetNextStep(9999);
			break;
		}

		if (g_AllFlag.m_bSendClawReady_A && RcTabInIsSafe())
		{
			SetNextStep(220);
			break;
		}
	}
	break;

	case 220:// 上料
	{
		if (g_AllFlag.m_bStop)
		{
			SetNextStep(9999);
			break;
		}

		d_run.pMtrRcTabX->MoveAbs(g_MachDat.GetPara(MACH_RCTAB_X_IN_POS));
		d_run.pMtrRcTabY->MoveAbs(g_MachDat.GetPara(MACH_RCTAB_Y_IN_POS));
		d_run.pMtrRcTabX->WaitStop();
		d_run.pMtrRcTabY->WaitStop();

		SleepExms(100);
		if (d_run.pMtrRcTabX->CheckPosError(1000))
		{
			g_AllFlag.m_bStop = TRUE;
			g_UserMsgBox.ShowUserMsgBox("跳线台X编码器偏差过大");
			SetNextStep(9999);
			break;
		}


		if (!g_AllFlag.m_bDemoMode)
		{
			if (d_run.pInBit[IN_RC_TAB_READY]->Get())
			{
				SleepExms(200);
				if (d_run.pInBit[IN_RC_TAB_READY]->Get())
				{
					g_AllFlag.m_bStop = TRUE;
					g_UserMsgBox.ShowUserMsgBox("跳线台到上料位，但感应到料片...", OK_RED);
					g_AllFlag.m_bStop = TRUE;
					SetNextStep(9999);
					break;
				}
			}
		}
		g_AllFlag.m_eRcTabPos = eInPos;

		if (g_AllFlag.m_bSingleRcTabIn)
		{
			SetNextStep(9999);
			break;
		}

		SetNextStep(500);
	}
	break;

	case 500: // 跳线台预备准备位
	{
		if (g_AllFlag.m_bStop)
		{
			SetNextStep(9999);
			break;
		}

		if (g_MachDat.GetPara(MACH_JUMP_EP))
		{
			g_AllFlag.m_bEpOk = TRUE;
		}

		if (g_AllFlag.m_bRcTabReady)
		{
			SetNextStep(600);
			break;
		}
	}
	break;

	case 600:
	{
		g_AllFlag.m_eRcTabPos = eBdPos;

		SetNextStep(700);
	}
	break;

	case 700:
	{
		if (g_AllFlag.m_bStop)
		{
			SetNextStep(9999);
			break;
		}
		if (g_AllFlag.m_bBdRcOk)
		{
			SetNextStep(800);
		}
	}
	break;

	case 800:// 跳线台预备下料位
	{
		d_run.pMtrRcTabX->MoveAbs(g_MachDat.GetPara(MACH_RCTAB_X_PREP_OUT_POS));
		d_run.pMtrRcTabY->MoveAbs(g_MachDat.GetPara(MACH_RCTAB_Y_PREP_OUT_POS));
		d_run.pMtrRcTabX->WaitStop();
		d_run.pMtrRcTabY->WaitStop();
		g_AllFlag.m_eRcTabPos = ePreOutPos;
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
		if (g_AllFlag.m_bSendClawReady_B)// 等待料爪没有料
		{
			break;
		}
		SetNextStep(1000);

	}
	break;

	case 1000:// 跳线台下料位
	{
		d_run.pMtrRcTabX->ChangePosMove(g_MachDat.GetPara(MACH_RCTAB_X_OUT_POS));
		d_run.pMtrRcTabY->ChangePosMove(g_MachDat.GetPara(MACH_RCTAB_Y_OUT_POS));
		d_run.pMtrRcTabX->WaitStop();
		d_run.pMtrRcTabY->WaitStop();
		//SleepExms(100);
		//if (d_run.pMtrRcTabX->CheckPosError(1000))
		//{
		//	g_AllFlag.m_bStop = TRUE;
		//	g_UserMsgBox.ShowUserMsgBox("跳线台X编码器偏差过大");
		//	SetNextStep(9999);
		//	break;
		//}
		g_AllFlag.m_eRcTabPos = eOutPos;

		SetNextStep(1100);
	}
	break;

	case 1100:
	{
		if (g_AllFlag.m_bStop)
		{
			SetNextStep(9999);
			break;
		}


		if (!g_AllFlag.m_bRcTabReady)
		{
			SetNextStep(200);
			break;
		}
	}
	break;

	case 9999:
	{
		//g_AllFlag.m_bBdRcOk = FALSE;
		//g_AllFlag.m_iCurBdRcPt = 1;
		//g_AllFlag.m_iCurBdRcGrp = 1;
		//CInspectData::m_bInspecting = FALSE;
		rt = 0;

	}
	break;
	}
	return rt;
}