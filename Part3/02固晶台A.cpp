#include "StdAfx.h"
#include "IC_Bond.h"
#include "AllWork.h"
#include "sdata.h"

CAutoBdTab1::CAutoBdTab1()
{
	m_id = 2;
	m_strName = "A固晶台";
}

CAutoBdTab1::~CAutoBdTab1()
{

}

int CAutoBdTab1::Step()
{
	int rt = 1;

	switch (m_step)
	{
	case 0:
		{
			g_AllFlag.m_eBdTabPos_A = eNone;
			SetNextStep(100);
		}
		break;

	case 100:
		{
			if (g_AllFlag.m_bSingleBdTabOut)
			{
				SetNextStep(800);
				break;
			}

			if (g_AllFlag.m_bBdStripReady_A)//固晶工作台有料	
			{
				if (g_AllFlag.m_bBdOk_A || g_MachDat.GetPara(MACH_JUMP_BD)) //去预备下料位
				{
					if (d_run.BdTabOutIsSafe() && !g_AllFlag.m_bSendClawReady_A)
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

	case 200:// 固晶台去进料位置 [2022-11-10 Pizhufan]
		{
			d_run.pMtrWHX->MoveAbs(g_MachDat.GetPara(MACH_BDTAB_INPUT_X),g_MachDat.GetPara(MACH_BDTAB_INOUT_X_VEL));
			d_run.pMtrWHY->MoveAbs(g_MachDat.GetPara(MACH_BDTAB_INPUT_Y),g_MachDat.GetPara(MACH_BDTAB_INOUT_Y_VEL));
			d_run.pMtrWHX->WaitStop();
			d_run.pMtrWHY->WaitStop();

			g_AllFlag.m_eBdTabPos_A = eInPos;
			g_AllFlag.m_bCanBd_A = FALSE;

			if (g_AllFlag.m_bSingleBdTabIn)
			{
				SetNextStep(9999);
				break;
			}

			SetNextStep(300);
			break;
		}
		break;

	case 300:// 等待固晶台有料
		{
			if (g_AllFlag.m_bStop)
			{
				SetNextStep(9999);
				break;
			}
			if (g_AllFlag.m_bBdStripReady_A)
			{
				if (g_MachDat.GetPara(MACH_JUMP_BD))
				{
					SetNextStep(600);
				}
				else
				{

					int x, y;
					g_ProgDataBd.GetPos(1, 1, x, y);

					d_run.pMtrWHX->MoveAbs(x, g_MachDat.GetPara(MACH_BDTAB_INOUT_X_VEL));
					d_run.pMtrWHY->MoveAbs(y, g_MachDat.GetPara(MACH_BDTAB_INOUT_Y_VEL));
					d_run.pMtrWHX->WaitStop();
					d_run.pMtrWHY->WaitStop();

					g_AllFlag.m_bCanBd_A = TRUE;

					SetNextStep(400);
				}		
			}	
		}
		break;
		
	case 400:  //工作台在固晶位
		{
			g_AllFlag.m_eBdTabPos_A = eBdPos;
			g_AllFlag.m_bCanBd_A = TRUE;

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
			if (g_AllFlag.m_bBdOk_A)
			{
				SetNextStep(600);
			}	
		}
		break;

	case 600: 
		{
			d_run.pMtrWHX->MoveAbs(g_MachDat.GetPara(MACH_BDTAB_PREP_OUTPUT_X),g_MachDat.GetPara(MACH_BDTAB_INOUT_X_VEL));
			d_run.pMtrWHY->MoveAbs(g_MachDat.GetPara(MACH_BDTAB_PREP_OUTPUT_Y),g_MachDat.GetPara(MACH_BDTAB_INOUT_Y_VEL));
			
			d_run.pMtrWHX->WaitStop();
			d_run.pMtrWHY->WaitStop();
			g_AllFlag.m_eBdTabPos_A = ePreOutPos;

			SetNextStep(700);
		}
		break;

	case 700:// 等待送料爪1没料
		{
			if (g_AllFlag.m_bStop)
			{
				SetNextStep(9999);
				break;
			}
			if (d_run.BdTabOutIsSafe() && !g_AllFlag.m_bSendClawReady_A)
			{
				SetNextStep(800);
			}
		}
		break;


	case 800:// 固晶台1到出料位置
		{
			if (g_AllFlag.m_bStop)
			{
				SetNextStep(9999);
				break;
			}

			if (g_AllFlag.m_bSendClawReady_A)// 等待送料爪1料片送走
			{
				Sleep(10);
				break;
			}

			d_run.pMtrWHX->MoveAbs(g_MachDat.GetPara(MACH_BDTAB_OUTPUT_X),g_MachDat.GetPara(MACH_BDTAB_INOUT_X_VEL));
			d_run.pMtrWHY->MoveAbs(g_MachDat.GetPara(MACH_BDTAB_OUTPUT_Y),g_MachDat.GetPara(MACH_BDTAB_INOUT_Y_VEL));
			d_run.pMtrWHX->WaitStop();
			d_run.pMtrWHY->WaitStop();

			g_AllFlag.m_eBdTabPos_A = eOutPos;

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
			if (!g_AllFlag.m_bBdStripReady_A)// 等待固晶台料片被取走
			{
				SetNextStep(1000);
			}
		}
		break;

	case 1000:// 固晶台到进料位
		{
			d_run.pMtrWHX->MoveAbs(g_MachDat.GetPara(MACH_BDTAB_INPUT_X),g_MachDat.GetPara(MACH_BDTAB_INOUT_X_VEL));
			d_run.pMtrWHY->MoveAbs(g_MachDat.GetPara(MACH_BDTAB_INPUT_Y),g_MachDat.GetPara(MACH_BDTAB_INOUT_Y_VEL));
			d_run.pMtrWHX->WaitStop();
			d_run.pMtrWHY->WaitStop();

			if (g_AllFlag.m_bSingleBdTabOut)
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