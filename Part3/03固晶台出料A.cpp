#include "StdAfx.h"
#include "IC_Bond.h"
#include "AllWork.h"

CAutoBdTab1Out::CAutoBdTab1Out()
{
	m_id = 3;
	m_strName = "A固晶台出料";
}

CAutoBdTab1Out::~CAutoBdTab1Out()
{

}

BOOL CAutoBdTab1Out::SendClawUpDown(BOOL bDwon)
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
		//if (d_run.pInBit[OUT_SEND1_UD_SYN]->Get()) // 送料爪气缸关闭状态
		{
			d_run.pOutBit[OUT_SEND1_UD_SYN]->On();
			Sleep(g_MachDat.GetPara(MACH_SEND_CLAW_UD_SYN_DELAY));
		}
	}
	return TRUE;
}

int CAutoBdTab1Out::Step()
{
	int rt = 1;

	switch (m_step)
	{
	case 0:
		{
			if (!SendClawUpDown(FALSE))// 
			{
				g_UserMsgBox.ShowUserMsgBox("送料爪气缸复位失败！", OK_RED);
				g_AllFlag.m_bStop = TRUE;
				SetNextStep(9999);
				break;
			}

			SetNextStep(100);
		}
		break;

	case 100:
		{
			if (g_AllFlag.m_bSendClawReady_A || g_AllFlag.m_bSingleBdTabIn_B)
			{
				SetNextStep(1000);// 送料爪有料去出料 [9/6/2023 Pillers]
			}
			else
			{
				SetNextStep(200);// 送料爪取料
			}
		}
		break;

	case 200: // 等待工作台到出料位置，送料爪取料
		{	
			if (g_AllFlag.m_bStop)
			{
				SetNextStep(9999);
				break;
			}	
			if (g_MachDat.GetPara(MACH_JUMP_BD))
			{
				if (g_AllFlag.m_bBdStripReady_A && g_AllFlag.m_eBdTabPos_A == eOutPos) //工作台到出料位了
				{
					SetNextStep(300);
				}	
			}
			else
			{
				if (g_AllFlag.m_bBdStripReady_A && g_AllFlag.m_bBdOk_A && g_AllFlag.m_eBdTabPos_A == eOutPos) //工作台到出料位了
				{
					SetNextStep(300);
				}	
			}
		}
		break;

	case 300:
		{
			SendClawUpDown(TRUE);
			SetNextStep(400);
		}
		break;

	case 400: //平台关真空+延时
		{
			d_run.pOutBit[OUT_BD_TAB_VAC]->Off();
			d_run.pOutBit[OUT_SEND_CLAW1_VAC]->On();
			Sleep(g_MachDat.GetPara(MACH_SEND_CLAW_VAC_DELAY));
	
			SetNextStep(500);
		}
		break;

	case 500: //
		{
			if (!SendClawUpDown(FALSE))// 
			{
				g_UserMsgBox.ShowUserMsgBox("送料爪取料后，没有上升到位！", OK_RED);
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
				if (!d_run.InBitReady(IN_SEND_CLAW_READY))//出料料爪感应
				{
					d_run.pOutBit[OUT_SEND_CLAW1_VAC]->Off();
					g_UserMsgBox.ShowUserMsgBox(MSG_SendClawInFailed,OK_RED);	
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
			g_AllFlag.m_bBdStripReady_A = FALSE;
			g_AllFlag.m_bSendClawReady_A = TRUE;
			g_AllFlag.m_bBdOk_A = FALSE;
			g_AllFlag.CurGroupBonded_A = 1;
			g_AllFlag.CurDieBonded_A = 1;
			g_AllFlag.CurFdBonded_A = 1;
			LogToMain("送料爪1取料完成");
			if (g_AllFlag.m_bSingleBdTabOut)
			{
				SetNextStep(9999);
				break;
			}
			SetNextStep(1000);
		}
		break;

	case 1000:// 开始下料
		{
			if (g_AllFlag.m_bStop)
			{
				SetNextStep(9999);
				break;
			}
			if (!g_AllFlag.m_bDemoMode)
			{
				if (!d_run.InBitReady(IN_SEND_CLAW_READY))//出料料爪感应
				{
					g_AllFlag.m_bStop = TRUE;
					d_run.pOutBit[OUT_SEND_CLAW1_VAC]->Off();
					g_UserMsgBox.ShowUserMsgBox(MSG_SendClawInDrop,OK_RED);											
					SetNextStep(9999);
					break;
				}
			}

			if (eInPos == g_AllFlag.m_eBdTabPos_B && !g_AllFlag.m_bBdStripReady_B)
			{

				SetNextStep(1100);
			}	
		}
		break;

	case 1100:
		{
			SendClawUpDown(TRUE);// 送料爪下压 [2023-2-20 Pizhufan]
		
			d_run.pOutBit[OUT_SEND_CLAW1_VAC]->Off();// 送料爪真空关闭
			Sleep(g_MachDat.GetPara(MACH_SEND_CLAW_VAC_DELAY));

			if (!SendClawUpDown(FALSE))
			{
				g_UserMsgBox.ShowUserMsgBox("B固晶台上料完成后，送料爪气缸复位失败！", OK_RED);
				g_AllFlag.m_bStop = TRUE;
				SetNextStep(9999);
				break;
			}

			if (!g_AllFlag.m_bDemoMode)
			{
				if (!d_run.InBitReady(IN_BD_TAB2_REDAY))
				{
					g_AllFlag.m_bSendClawReady_A = FALSE;
					g_UserMsgBox.ShowUserMsgBox("B固晶台没有感应到料片", OK_RED);
					g_AllFlag.m_bStop = TRUE;
					SetNextStep(9999);
					break;
				}
			}

			// B固晶台移动到预进料位置
			d_run.pMtrWHX_B->MoveAbs(g_MachDat.GetPageXPara(MACH_BDTAB_PREP_INPUT_X, 1), g_MachDat.GetPageXPara(MACH_BDTAB_INOUT_X_VEL,1));
			d_run.pMtrWHY_B->MoveAbs(g_MachDat.GetPageXPara(MACH_BDTAB_PREP_OUTPUT_Y,1), g_MachDat.GetPageXPara(MACH_BDTAB_INOUT_Y_VEL,1));

			Sleep(g_MachDat.GetPara(MACH_BD_TAB_B_VAC_DELAY));
			d_run.pOutBit[OUT_BDTAB_B_VAC]->On();// 打开B固晶台真空

			d_run.pMtrWHX_B->WaitStop();
			d_run.pMtrWHY_B->WaitStop();

			g_AllFlag.m_eBdTabPos_B = eBdPos;
			g_AllFlag.m_bSendClawReady_A = FALSE;
			g_AllFlag.m_bBdStripReady_B = TRUE;

			LogToMain("B固晶台上料完成后");

			g_AllFlag.m_bBdOk_B = FALSE;
			g_AllFlag.CurGroupBonded_B = 1;
			g_AllFlag.CurDieBonded_B = 1;
			g_AllFlag.CurFdBonded_B = 1;
			g_AllFlag.m_bWHTabToReadyPos_B = FALSE;

			if (g_AllFlag.m_bSingleBdTabIn_B)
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