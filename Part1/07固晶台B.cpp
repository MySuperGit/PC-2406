#include "StdAfx.h"
#include "IC_Bond.h"
#include "AllWork.h"
#include "sdata.h"

CAutoBdTab2::CAutoBdTab2()
{
	m_id = 7;
	m_strName = "B#固晶台";
}

CAutoBdTab2::~CAutoBdTab2(){}

BOOL CAutoBdTab2::BdTabInIsSafe()
{
	if (d_run.pMtrWHX->GetEncPos() < g_MachDat.GetPageXPara(MACH_BDTAB_PREP_OUTPUT_X, 0) +100)
	{
		return TRUE;
	}
	return FALSE;
}

int CAutoBdTab2::Step()
{
	int rt = 1;

	switch (m_step)
	{
	case 0:
		{
			g_AutoDbDb_B.m_eBdTabPos = eNone;
			SetNextStep(100);
		}
		break;

	case 100:
		{
			if (g_AutoDbDb_B.m_bSingleBdTabOut)
			{
				SetNextStep(800);
				break;
			}

			if (g_AutoDbDb_B.m_bBdStripReady)//固晶工作台有料	
			{
				if (g_AutoDbDb_B.m_bBdOk || g_MachDat.GetPageXPara(MACH_JUMP_BD,1)) //去预备下料位
				{
					if (d_run.BdTabOutIsSafe_B() && !g_AutoBdTab2Out.m_pClaw->bClawReady)
					{
						SetNextStep(800);// 固晶完成下料位
					}
					else
					{
						SetNextStep(600);// 固晶完成去预下料位置
					}
				}
				else //去固晶
				{
					SetNextStep(400);
				}
			}
			else //去上料位
			{
				SetNextStep(200);
			}
		}
		break;

	case 200:// 固晶台去预进料位置
		{
			d_run.pMtrWHX_B->MoveAbs(g_MachDat.GetPageXPara(MACH_BDTAB_PREP_INPUT_X,1),g_MachDat.GetPageXPara(MACH_BDTAB_INOUT_X_VEL,1));
			d_run.pMtrWHY_B->MoveAbs(g_MachDat.GetPageXPara(MACH_BDTAB_PREP_INPUT_Y,1),g_MachDat.GetPageXPara(MACH_BDTAB_INOUT_Y_VEL,1));
			d_run.pMtrWHX_B->WaitStop();
			d_run.pMtrWHY_B->WaitStop();
			//g_MySocket.DoSendMsg(SOCKET_EPTAB_IN_SAFE_POS, 1);

			g_AutoDbDb_B.m_eBdTabPos = ePreInPos;
			g_AutoDbDb_B.m_bCanBd = FALSE;

			SetNextStep(250);
			break;
		}
		break;
	case 250:// 去上料位置
	{
		if (g_AllFlag.m_bStop)
		{
			SetNextStep(9999);
			break;
		}

		//出料爪有料 且可以安全进料
		if (BdTabInIsSafe() && g_AutoBdTab1Out.m_pClaw->bClawReady && !g_AutoDbDb_B.m_bBdStripReady)
		{
			d_run.pMtrWHX_B->MoveAbs(g_MachDat.GetPageXPara(MACH_BDTAB_INPUT_X, 1), g_MachDat.GetPageXPara(MACH_BDTAB_INOUT_X_VEL, 1));
			d_run.pMtrWHY_B->MoveAbs(g_MachDat.GetPageXPara(MACH_BDTAB_INPUT_Y, 1), g_MachDat.GetPageXPara(MACH_BDTAB_INOUT_Y_VEL, 1));
			d_run.pMtrWHX_B->WaitStop();
			d_run.pMtrWHY_B->WaitStop();
			g_AutoDbDb_B.m_eBdTabPos = eInPos;

			if (g_AutoDbDb_B.m_bSingleBdTabIn)
			{
				SetNextStep(9999);
				break;
			}

			SetNextStep(300);
		}
	}
	break;
	case 300:// 等待固晶台有料
		{
			if (g_AllFlag.m_bStop)
			{
				SetNextStep(9999);
				break;
			}

			if (g_AutoDbDb_B.m_bBdStripReady)
			{
				if (g_MachDat.GetPageXPara(MACH_JUMP_BD,1))
				{
					SetNextStep(600);
				}
				else
				{

					int x, y;
					g_ProgDataBd_B.GetPos(1, 1, x, y);

					d_run.pMtrWHX_B->MoveAbs(x, g_MachDat.GetPageXPara(MACH_BDTAB_INOUT_X_VEL, 1));
					d_run.pMtrWHY_B->MoveAbs(y, g_MachDat.GetPageXPara(MACH_BDTAB_INOUT_Y_VEL, 1));
					d_run.pMtrWHX_B->WaitStop();
					d_run.pMtrWHY_B->WaitStop();
					SetNextStep(400);
				}		
			}	
		}
		break;
		
	case 400:  //工作台在固晶位
		{
			g_AutoDbDb_B.m_eBdTabPos = eBdPos;
			g_AutoDbDb_B.m_bCanBd = TRUE;
			SetNextStep(500);
		}
		break;

	case 500:// 等待固晶台完成
		{
			if (g_AllFlag.m_bStop)
			{
				SetNextStep(9999);
				break;
			}
			if (g_AutoDbDb_B.m_bBdOk)
			{
				SetNextStep(600);
			}	
		}
		break;

	case 600: 
		{
			d_run.pMtrWHX_B->MoveAbs(g_MachDat.GetPageXPara(MACH_BDTAB_PREP_OUTPUT_X,1),g_MachDat.GetPageXPara(MACH_BDTAB_INOUT_X_VEL,1));
			d_run.pMtrWHY_B->MoveAbs(g_MachDat.GetPageXPara(MACH_BDTAB_PREP_OUTPUT_Y,1),g_MachDat.GetPageXPara(MACH_BDTAB_INOUT_Y_VEL,1));
			d_run.pMtrWHX_B->WaitStop();
			d_run.pMtrWHY_B->WaitStop();
			g_AutoDbDb_B.m_eBdTabPos = ePreOutPos;

			SetNextStep(700);
		}
		break;

	case 700:// 等待送料抓2没料
		{
			if (g_AllFlag.m_bStop)
			{
				SetNextStep(9999);
				break;
			}
			if (/*d_run.BdTabOutIsSafe_B() && */!g_AutoBdTab2Out.m_pClaw->bClawReady)
			{
				SetNextStep(800);
			}
		}
		break;


	case 800:// 固晶台到出料位置
		{
			if (g_AllFlag.m_bStop)
			{
				SetNextStep(9999);
				break;
			}

			if (g_AutoBdTab2Out.m_pClaw->bClawReady)// 等待送料爪2料片送走
			{
				Sleep(10);
				break;
			}

			d_run.pMtrWHX_B->MoveAbs(g_MachDat.GetPageXPara(MACH_BDTAB_OUTPUT_X, 1), g_MachDat.GetPageXPara(MACH_BDTAB_INOUT_X_VEL, 1));
			d_run.pMtrWHY_B->MoveAbs(g_MachDat.GetPageXPara(MACH_BDTAB_OUTPUT_Y, 1), g_MachDat.GetPageXPara(MACH_BDTAB_INOUT_Y_VEL, 1));
			d_run.pMtrWHX_B->WaitStop();
			d_run.pMtrWHY_B->WaitStop();

			//g_MySocket.DoSendMsg(SOCKET_EPTAB_IN_SAFE_POS, 0);

			g_AutoDbDb_B.m_eBdTabPos = eOutPos;

			SetNextStep(900);
		}
		break;

	case 900:// 固晶台在出料位置等待料片被取走
		{
			if (g_AllFlag.m_bStop)
			{
				SetNextStep(9999);
				break;
			}

			if (!g_AutoDbDb_B.m_bBdStripReady)// 等待固晶台料片被取走
			{
				SetNextStep(1000);
			}
		}
		break;

	case 1000:// 固晶台到预进料位
	{
		d_run.pMtrWHX_B->MoveAbs(g_MachDat.GetPageXPara(MACH_BDTAB_PREP_INPUT_X, 1), g_MachDat.GetPageXPara(MACH_BDTAB_INOUT_X_VEL, 1));
		d_run.pMtrWHY_B->MoveAbs(g_MachDat.GetPageXPara(MACH_BDTAB_PREP_INPUT_Y, 1), g_MachDat.GetPageXPara(MACH_BDTAB_INOUT_Y_VEL, 1));
		d_run.pMtrWHX_B->WaitStop();
		d_run.pMtrWHY_B->WaitStop();

		if (g_AutoDbDb_B.m_bSingleBdTabOut)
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