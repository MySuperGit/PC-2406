#include "StdAfx.h"
#include "IC_Bond.h"
#include "AllWork.h"

CAutoBdTab1Out::CAutoBdTab1Out()
{
	m_id = 3;
	m_strName = "A#固晶台出料";
	m_pClaw = NULL;
}

CAutoBdTab1Out::~CAutoBdTab1Out(){}

// 0: 进料位置，1：出料位置，2：安全位置
void CAutoBdTab1Out::SendClawLR(int nPos)
{
	//if (m_pClaw->pMtrClawX != NULL) return;
	int nMovePos = 0;
	
	if (nPos == 0)		// 进
		nMovePos = g_MachDat.GetPara(MACH_F_SEND_CLAW1_PK_POS);
	else if(nPos == 1)	// 出
		nMovePos = g_MachDat.GetPara(MACH_F_SEND_CLAW1_OUT_POS);
	else if(nPos == 2)	// 安全位
		nMovePos = g_MachDat.GetPara(MACH_F_SEND_CLAW1_SATE_POS);

	d_run.pMtrSend1X->MoveAbs(nMovePos);
	d_run.pMtrSend1X->WaitStop();
}

BOOL CAutoBdTab1Out::SendClawUpDown(BOOL bDwon)
{
	BOOL bRet = TRUE;

	if (m_pClaw->pMtrClawX != NULL)
	{
		if (!bDwon)
		{
			if (!d_run.pInBit[IN_SEND_CLAW_TOP]->Get()) // 料爪不在上位
			{
				m_pClaw->ClawZSynCtrl(FALSE);
				Sleep(g_MachDat.GetPara(MACH_SEND_CLAW_UD_SYN_DELAY));
				if (!d_run.pInBit[IN_SEND_CLAW_TOP]->Get()) bRet = FALSE;
			}
		}
		else
		{
			//if (d_run.pInBit[IN_SEND_CLAW_TOP]->Get()) // 料爪在上位
			{
				m_pClaw->ClawZSynCtrl(TRUE);
				//Sleep(g_MachDat.GetPara(MACH_SEND_CLAW_UD_SYN_DELAY));
				//if (d_run.pInBit[IN_SEND_CLAW_TOP]->Get()) bRet = FALSE;
			}
		}
	}

	if (g_bOffLineWork) return TRUE;

	return bRet;
	
}

int CAutoBdTab1Out::Step()
{
	int rt = 1;

	switch (m_step)
	{
	case 0:
		{
			if (!SendClawUpDown(FALSE))
			{
				g_UserMsgBox.ShowUserMsgBox(m_pClaw->strUserName + "气缸复位失败！", OK_RED);
				g_AllFlag.m_bStop = TRUE;
				SetNextStep(9999);
				break;
			}

			int iPos = m_pClaw->bClawReady ? 1 : 0;
			SendClawLR(iPos);

			SetNextStep(100);
		}
		break;

	case 100:
		{
			if (m_pClaw->bClawReady || g_AutoDbDb_B.m_bSingleBdTabIn)
			{
				SetNextStep(1000);// 送料爪有料去出料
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
				if (g_AutoDbDb_A.m_bBdStripReady && g_AutoDbDb_A.m_eBdTabPos == eOutPos) //工作台到出料位了
				{
					SetNextStep(300);
				}	
			}
			else
			{
				if (g_AutoDbDb_A.m_bBdStripReady && g_AutoDbDb_A.m_bBdOk && g_AutoDbDb_A.m_eBdTabPos == eOutPos) //工作台到出料位了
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
			//d_run.pOutBit[OUT_BD_TAB_VAC]->Off();
			//d_run.pOutBit[OUT_SEND_CLAW1_VAC]->On();
			m_pClaw->ClawVacCtrl(TRUE);
			Sleep(g_MachDat.GetPara(MACH_SEND_CLAW_VAC_DELAY));
	
			SetNextStep(500);
		}
		break;

	case 500: //
		{
			if (!SendClawUpDown(FALSE))// 
			{
				g_UserMsgBox.ShowUserMsgBox("1#送料爪取料后，没有上升到位！", OK_RED);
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
				if (!d_run.InBitReady(m_pClaw->pInBitVac))//出料料爪感应
				{
					d_run.pOutBit[OUT_SEND_CLAW1_VAC]->Off();
					m_pClaw->ClawVacCtrl(FALSE);
					g_UserMsgBox.ShowUserMsgBox(m_pClaw->strUserName+"取料失败！", OK_RED);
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
			SendClawLR(1);
			g_AutoDbDb_A.m_bBdStripReady = FALSE;
			m_pClaw->bClawReady = TRUE;
			g_AutoDbDb_A.m_bBdOk = FALSE;
			g_AutoDbDb_A.m_nCurGroupBonded = 1;
			g_AutoDbDb_A.m_nCurDieBonded = 1;
			g_AutoDbDb_A.m_nCurFdBonded = 1;
			LogToMain("1#送料爪取料完成");
			if (g_AutoDbDb_A.m_bSingleBdTabOut)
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

			//SendClawLR(1);

			if (eInPos == g_AutoDbDb_B.m_eBdTabPos && !g_AutoDbDb_B.m_bBdStripReady)// b#固晶到进料位置，且没有料片
			{
				SetNextStep(1100);
			}	
		}
		break;

	case 1100:
		{
			SendClawLR(1);
	
			if (!g_AllFlag.m_bDemoMode)
			{
				if (!d_run.InBitReady(m_pClaw->pInBitVac))//出料料爪感应
				{
					d_run.pOutBit[OUT_SEND_CLAW1_VAC]->Off();
					m_pClaw->ClawVacCtrl(FALSE);
					g_UserMsgBox.ShowUserMsgBox(m_pClaw->strUserName + "掉料！", OK_RED);
					g_AllFlag.m_bStop = TRUE;
					SetNextStep(9999);
					break;
				}
			}

			SendClawUpDown(TRUE);// 送料爪下压
		
			//d_run.pOutBit[OUT_SEND_CLAW1_VAC]->Off();// 送料爪真空关闭
			m_pClaw->ClawVacCtrl(FALSE);
			Sleep(g_MachDat.GetPara(MACH_SEND_CLAW_VAC_DELAY));

			if (!SendClawUpDown(FALSE))
			{
				g_UserMsgBox.ShowUserMsgBox("B#固晶台上料完成后，"+ m_pClaw->strUserName +"复位失败！", OK_RED);
				g_AllFlag.m_bStop = TRUE;
				SetNextStep(9999);
				break;
			}

			SendClawLR(0);// 料爪回安全位置

			if (!g_AllFlag.m_bDemoMode)
			{
				if (!d_run.InBitReady(IN_BD_TAB2_REDAY))
				{
					g_AutoBdTab1Out.m_pClaw->bClawReady = FALSE;
					g_UserMsgBox.ShowUserMsgBox("B#固晶台没有感应到料片", OK_RED);
					g_AllFlag.m_bStop = TRUE;
					SetNextStep(9999);
					break;
				}
			}

			// B#固晶台移动到预进料位置
			d_run.pMtrWHX_B->MoveAbs(g_MachDat.GetPageXPara(MACH_BDTAB_PREP_INPUT_X, 1), g_MachDat.GetPageXPara(MACH_BDTAB_INOUT_X_VEL,1));
			d_run.pMtrWHY_B->MoveAbs(g_MachDat.GetPageXPara(MACH_BDTAB_PREP_OUTPUT_Y,1), g_MachDat.GetPageXPara(MACH_BDTAB_INOUT_Y_VEL,1));

			Sleep(g_MachDat.GetPara(MACH_BD_TAB_B_VAC_DELAY));
			d_run.pOutBit[OUT_BDTAB_B_VAC]->On();// 打开B固晶台真空

			d_run.pMtrWHX_B->WaitStop();
			d_run.pMtrWHY_B->WaitStop();

			g_AutoDbDb_B.m_eBdTabPos = eBdPos;
			g_AutoBdTab1Out.m_pClaw->bClawReady = FALSE;
			g_AutoDbDb_B.m_bBdStripReady = TRUE;

			LogToMain("B#固晶台上料完成");

			g_AutoDbDb_B.m_bBdOk = FALSE;
			g_AutoDbDb_B.m_nCurGroupBonded = 1;
			g_AutoDbDb_B.m_nCurDieBonded = 1;
			g_AutoDbDb_B.m_nCurFdBonded = 1;
			g_AutoDbDb_B.m_bWHTabToReadyPos = FALSE;

			if (g_AutoDbDb_B.m_bSingleBdTabIn)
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