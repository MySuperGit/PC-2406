#include "StdAfx.h"
#include "IC_Bond.h"
#include "AllWork.h"
#include "sdata.h"

CAutoWfInOut::CAutoWfInOut()
{
	m_id = 9;
	m_strName = "晶圆上下料";
}

CAutoWfInOut::~CAutoWfInOut(){}

int CAutoWfInOut::Step()
{
	int rt = 1;

	switch (m_step)
	{
	case 0:
	{
		if (g_AllFlag.m_bSingleWfInPut1)
		{
			SetNextStep(1000);// A#晶圆台进料
			break;
		}
		if (g_AllFlag.m_bSingleWfInPut2)
		{
			SetNextStep(3000);// B#晶圆台进料
			break;
		}
		if (g_AllFlag.m_bSingleWfOutPut1)
		{
			SetNextStep(5000);// A#晶圆台出料
			break;
		}
		if (g_AllFlag.m_bSingleWfOutPut2)
		{
			SetNextStep(7000);// B#晶圆台进料
			break;
		}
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

		// 自动上下料关闭
		if (!g_MachDat.GetPara(MACH_ENABLE_AUTO_WF_INOUT))
		{
			Sleep(100);
			break;
		}

		if (!g_MachDat.GetPara(MACH_JUMP_BD))
		{
			if (!g_AutoDbWf_A.m_bWfTabReady)// A#没有晶圆盘，需进料
			{
				SetNextStep(1000);
				break;
			}
			else
			{
				if (g_AutoDbWf_A.m_bWfTabOver)// A#有晶圆盘用完，需出料
				{
					SetNextStep(5000);
					break;
				}
			}
		}

		if (!g_MachDat.GetPageXPara(MACH_JUMP_BD, 1))
		{
			if (!g_AutoDbWf_B.m_bWfTabReady)// B#没有晶圆盘，需进料
			{
				SetNextStep(3000);
				break;
			}
			else
			{
				if (g_AutoDbWf_B.m_bWfTabOver)// B#有晶圆盘用完，需出料
				{
					SetNextStep(7000);
					break;
				}
			}
		}

		Sleep(20);
	}
	break;
	// A#晶圆进料----------------------------------------------------------------------------------------------------------------
	case 1000:
	{
		if (!g_AllFlag.m_bDemoMode)
		{
			d_run.pOutBit[OUT_BLUETAPE_LC_Y_SYN]->Off();
			Sleep(g_MachDat.GetPara(ACH_BLUERAPE_LC_Y_SYN_DELAY));
			if (!d_run.InBitReady(IN_BLUE_TAPE_LC_READY))
			{
				g_AllFlag.m_bStop = TRUE;
				g_UserMsgBox.ShowUserMsgBox("蓝膜料槽没料！", OK_RED);
				SetNextStep(9999);
				break;
			}
		}

		if (!BluerapeLCYInOut(FALSE))
		{
			g_AllFlag.m_bStop = TRUE;
			g_UserMsgBox.ShowUserMsgBox("蓝膜料槽Y#气缸，到上料位失败！", OK_RED);
			SetNextStep(9999);
			break;
		}

		if (!WFTabThimble(FALSE, eDbPageA))
		{
			g_AllFlag.m_bStop = TRUE;
			g_UserMsgBox.ShowUserMsgBox("A#晶圆台:顶针Z气缸下安全位失败！", OK_RED);
			SetNextStep(9999);
			break;
		}

		if (!WFTabOpen(FALSE, eDbPageA))
		{
			g_AllFlag.m_bStop = TRUE;
			g_UserMsgBox.ShowUserMsgBox("A#晶圆环锁定气缸夹紧失败！", OK_RED);
			SetNextStep(9999);
			break;
		}
		
		if (!BluerapeClawUpDwon(FALSE))
		{
			g_AllFlag.m_bStop = TRUE;
			g_UserMsgBox.ShowUserMsgBox("蓝膜料爪气缸上到位信号未感应到位！", OK_RED);
			SetNextStep(9999);
			break;
		}

		/*d_run.pMtrBLueTapeLcZ->MoveAbs(g_MachDat.GetPara(MACH_WF_CHANGE_Z_READY_POS));
		d_run.pMtrBLueTapeLcZ->WaitStop();*/

		d_run.pMtrBdR->ChangePosMove(g_MachDat.GetPara(MACH_BA_CLEAR_POS));
		d_run.pMtrBdR->WaitStop();

		// 在中心位置将R转完成，防止碰撞周边
		d_run.MtrGoHome(d_run.pMtrWFR);
		d_run.pMtrWFR->MoveAbs(g_MachDat.GetPara(MACH_WF_JL_R_POS));
		d_run.pMtrWFR->WaitStop();

		d_run.pMtrWFX->MoveAbs(g_MachDat.GetPara(MACH_WF_CHANGE_X));
		d_run.pMtrWFY->MoveAbs(g_MachDat.GetPara(MACH_WF_CHANGE_Y));
		d_run.pMtrBLueTapePkR->MoveAbs(g_MachDat.GetPara(MACH_WF_CHANGE_R_PK_POS));

		d_run.pMtrBLueTapePkR->WaitStop();
		d_run.pMtrWFX->WaitStop();
		d_run.pMtrWFY->WaitStop();

		if (!WFTabOpen(TRUE, eDbPageA)) // 张开: TRUE
		{
			g_AllFlag.m_bStop = TRUE;
			g_UserMsgBox.ShowUserMsgBox("A#晶圆环锁定气缸张开失败！", OK_RED);
			SetNextStep(9999);
			break;
		}

		Sleep(200);
		SetNextStep(1100);
	}
	break;

	case 1100:
	{
		BluerapeClawUpDwon(TRUE); // 下降，吸附晶圆

		d_run.pOutBit[OUT_DN_SJ_TAB_SYN]->On();
		Sleep(g_MachDat.GetPara(MACH_BLUERAPE_CLAW_VAC_DELAY));


		//BOOL bDect = FALSE;
		//d_run.pMtrBLueTapeLcZ->MoveAbs(d_run.pMtrBLueTapeLcZ->GetLimitP());
		//while (d_run.pMtrBLueTapeLcZ->IsMoving())
		//{
		//	if (d_run.InBitReady(IN_BLUE_TAPE_CLAW_READY))
		//	{
		//		bDect = TRUE;
		//		d_run.pMtrBLueTapeLcZ->StopMove();
		//		Sleep(5);
		//		d_run.pMtrBLueTapeLcZ->StopMove();
		//	}
		//	Sleep(5);
		//}
		//if (g_AllFlag.m_bDemoMode)
		//{
		//	bDect = TRUE;
		//}
		//if (!bDect)
		//{
		//	g_AllFlag.m_bStop = TRUE;
		//	d_run.pOutBit[OUT_DN_SJ_TAB_SYN]->Off();
		//	BluerapeClawUpDwon(FALSE);
		//	g_UserMsgBox.ShowUserMsgBox("没有探测到晶圆盘！", OK_RED);
		//	d_run.pMtrBLueTapeLcZ->MoveAbs(g_MachDat.GetPara(MACH_WF_CHANGE_Z_READY_POS));
		//	SetNextStep(9999);
		//	break;
		//}

		//d_run.pMtrBLueTapeLcZ->MoveRel(g_MachDat.GetPara(MACH_WF_CHANGE_Z_DECT_OFF_POS));
		//d_run.pMtrBLueTapeLcZ->WaitStop();
		//Sleep(100);
		SetNextStep(1200);
	}
	break;

	case 1200:
	{
		//d_run.pMtrBLueTapeLcZ->MoveAbs(g_MachDat.GetPara(MACH_WF_CHANGE_Z_READY_POS));
		if (!BluerapeClawUpDwon(FALSE))
		{
			g_AllFlag.m_bStop = TRUE;
			g_UserMsgBox.ShowUserMsgBox("蓝膜料爪气缸上到位信号未感应到位！", OK_RED);
			SetNextStep(9999);
			break;
		}

		if (!g_AllFlag.m_bDemoMode)
		{
			if (!d_run.InBitReady(IN_BLUE_TAPE_CLAW_READY))
			{
				d_run.pOutBit[OUT_DN_SJ_TAB_SYN]->Off();
				g_AllFlag.m_bStop = TRUE;
				g_UserMsgBox.ShowUserMsgBox("没有感应到晶圆盘！", OK_RED);
				SetNextStep(9999);
				break;
			}
		}
		SetNextStep(1300);
	}
	break;

	case 1300:
	{
		d_run.pMtrBLueTapePkR->MoveAbs(g_MachDat.GetPara(MACH_WF_CHANGE_R_PUT1_POS));
		d_run.pMtrBLueTapePkR->WaitStop();

		if (!g_AllFlag.m_bDemoMode)
		{
			if (!d_run.InBitReady(IN_BLUE_TAPE_CLAW_READY))
			{
				d_run.pOutBit[OUT_DN_SJ_TAB_SYN]->Off();
				g_AllFlag.m_bStop = TRUE;
				g_UserMsgBox.ShowUserMsgBox("晶圆盘掉料！", OK_RED);
				SetNextStep(9999);
				break;
			}
		}
		BluerapeClawUpDwon(TRUE);

		if (!WFTabOpen(FALSE, eDbPageA))// 夹紧
		{
			g_AllFlag.m_bStop = TRUE;
			g_UserMsgBox.ShowUserMsgBox("A#晶圆环锁定气缸夹紧失败！", OK_RED);
			SetNextStep(9999);
			break;
		}

		d_run.pOutBit[OUT_DN_SJ_TAB_SYN]->Off();
		Sleep(g_MachDat.GetPara(MACH_BLUERAPE_CLAW_VAC_DELAY));


		if (!BluerapeClawUpDwon(FALSE))
		{
			g_AllFlag.m_bStop = TRUE;
			g_UserMsgBox.ShowUserMsgBox("蓝膜料爪气缸上到位信号未感应到位！", OK_RED);
			SetNextStep(9999);
			break;
		}

		SetNextStep(1400);
	}
	break;

	case 1400:// 蓝膜检测
	{
		if (g_AllFlag.m_bStop)
		{
			SetNextStep(9999);
			break;
		}

		d_run.pMtrBLueTapePkR->MoveAbs(g_MachDat.GetPara(MACH_WF_CHANGE_R_READY_POS));
		d_run.pMtrBLueTapePkR->WaitStop();

		// 先回到中心位置，再转动
		d_run.pMtrWFX->MoveAbs(g_MachDat.GetWfPara(MACH_F_WF_CEN_X, 0));
		d_run.pMtrWFY->MoveAbs(g_MachDat.GetWfPara(MACH_F_WF_CEN_Y, 0));
		d_run.pMtrWFX->WaitStop();
		d_run.pMtrWFY->WaitStop();

		g_AutoDbWf_A.m_bWfTabOver = FALSE;
		g_AutoDbWf_A.m_iWfInsTimes = 1;
		g_AutoDbWf_A.Reset();

		if (!WFTabThimble(TRUE, eDbPageA))
		{
			g_AllFlag.m_bStop = TRUE;
			g_UserMsgBox.ShowUserMsgBox("A#晶圆台:顶针Z气缸上升失败！\n", OK_RED);
			SetNextStep(9999);
			break;
		}

		if (!d_run.WfTabIsReady(0))
		{
			g_AllFlag.m_bStop = TRUE;
			g_UserMsgBox.ShowUserMsgBox("A#晶圆台上料后没有感应到蓝膜！", OK_RED);
			SetNextStep(9999);
			break;
		}

		d_run.pMtrWFR->MoveRel(360 * g_MachDat.GetPageXPara(MACH_WF_R_PULSE_PER_DEG, 0));

		BOOL bError = FALSE;
		DWORD dStartTime = GetTickCount();
		while (d_run.pMtrWFR->IsMoving()) // 转动检测卡料，有信号则停止
		{
			Sleep(5);
			if (/*!d_run.InBitReady(IN_WF_TAB1_REDAY)*/ d_run.pInBit[IN_WF_TAB1_REDAY]->Get())
			{
				d_run.pMtrWFR->StopMove();
				bError = TRUE;
				break;
			}

			if (GetTickCount() - dStartTime > 15 * 1000)
			{
				d_run.pMtrWFR->StopMove();
				break;
			}
		}
		d_run.pMtrWFR->WaitStop();
		
		if (bError || /*!d_run.InBitReady(IN_WF_TAB1_REDAY)*/d_run.pInBit[IN_WF_TAB1_REDAY]->Get()) // 异常处理
		{
			if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox("A#晶圆台上料后检测到卡料,手动放好蓝膜，点‘确定’继续，点‘取消’暂停运行！", OK_CAN_RED))
			{
				g_AllFlag.m_bStop = TRUE;
				Sleep(200);
				g_AutoDbWf_A.m_bWfTabReady = TRUE;
				SetNextStep(9999);
				break;
			}
			Sleep(2000);
			SetNextStep(1400);
			break;
		}

		d_run.pMtrWFR->MoveAbs(g_MachDat.GetPageXPara(MACH_WF_JL_R_POS, 0));
		d_run.pMtrWFR->WaitStop();

		g_AutoDbWf_A.m_bWfTabReady = TRUE;

		LogToMain("A#晶圆台上料完成");
		if (g_AllFlag.m_bSingleWfInPut1)
		{
			SetNextStep(9999);
			break;
		}
		
		SetNextStep(100);
	}
	break;

	case 3000:// B#晶圆台进料----------------------------------------------------------------------------------------------
	{
		if (!g_AllFlag.m_bDemoMode)
		{
			d_run.pOutBit[OUT_BLUETAPE_LC_Y_SYN]->Off();
			Sleep(g_MachDat.GetPara(ACH_BLUERAPE_LC_Y_SYN_DELAY));
			if (!d_run.InBitReady(IN_BLUE_TAPE_LC_READY))
			{
				g_AllFlag.m_bStop = TRUE;
				g_UserMsgBox.ShowUserMsgBox("蓝膜料槽没料！", OK_RED);
				SetNextStep(9999);
				break;
			}
		}

		if (!BluerapeLCYInOut(FALSE))
		{
			g_AllFlag.m_bStop = TRUE;
			g_UserMsgBox.ShowUserMsgBox("蓝膜料槽Y#气缸到上料位失败！", OK_RED);
			SetNextStep(9999);
			break;
		}

		if (!WFTabThimble(FALSE, eDbPageB))
		{
			g_AllFlag.m_bStop = TRUE;
			g_UserMsgBox.ShowUserMsgBox("B#晶圆台:顶针Z#气缸下安全位失败！", OK_RED);
			SetNextStep(9999);
			break;
		}

		if (!WFTabOpen(FALSE, eDbPageB))
		{
			g_AllFlag.m_bStop = TRUE;
			g_UserMsgBox.ShowUserMsgBox("B#晶圆环锁定气缸夹紧失败！", OK_RED);
			SetNextStep(9999);
			break;
		}

		if (!BluerapeClawUpDwon(FALSE))
		{
			g_AllFlag.m_bStop = TRUE;
			g_UserMsgBox.ShowUserMsgBox("蓝膜料爪气缸上到位信号未感应到位！", OK_RED);
			SetNextStep(9999);
			break;
		}
		d_run.pMtrBdR_B->ChangePosMove(g_MachDat.GetPageXPara(MACH_BA_CLEAR_POS, 1));
		d_run.pMtrBdR_B->WaitStop();

		//d_run.pMtrBLueTapeLcZ->MoveAbs(g_MachDat.GetPara(MACH_WF_CHANGE_Z_READY_POS));
		//d_run.pMtrBLueTapeLcZ->WaitStop();

		// 在中心位置将R转完成，防止碰撞周边
		d_run.MtrGoHome(d_run.pMtrWFR_B);
		d_run.pMtrWFR_B->MoveAbs(g_MachDat.GetPageXPara(MACH_WF_JL_R_POS, 1));
		d_run.pMtrWFR_B->WaitStop();

		d_run.pMtrBLueTapePkR->MoveAbs(g_MachDat.GetPara(MACH_WF_CHANGE_R_PK_POS));
		d_run.pMtrWFX_B->MoveAbs(g_MachDat.GetPageXPara(MACH_WF_CHANGE_X,1));
		d_run.pMtrWFY_B->MoveAbs(g_MachDat.GetPageXPara(MACH_WF_CHANGE_Y, 1));

		d_run.pMtrBLueTapePkR->WaitStop();
		d_run.pMtrWFX_B->WaitStop();
		d_run.pMtrWFY_B->WaitStop();

		if (!WFTabOpen(TRUE, eDbPageB))//张开
		{
			g_AllFlag.m_bStop = TRUE;
			g_UserMsgBox.ShowUserMsgBox("B#晶圆环锁定气缸张开失败！", OK_RED);
			SetNextStep(9999);
			break;
		}
		SetNextStep(3100);
	}
	break;

	case 3100:
	{
		BluerapeClawUpDwon(TRUE);

		d_run.pOutBit[OUT_DN_SJ_TAB_SYN]->On();
		Sleep(g_MachDat.GetPara(MACH_BLUERAPE_CLAW_VAC_DELAY));

		/*BOOL bDect = FALSE;
		d_run.pMtrBLueTapeLcZ->MoveAbs(d_run.pMtrBLueTapeLcZ->GetLimitP());
		while (d_run.pMtrBLueTapeLcZ->IsMoving())
		{
			if (d_run.InBitReady(IN_BLUE_TAPE_CLAW_READY))
			{
				bDect = TRUE;
				d_run.pMtrBLueTapeLcZ->StopMove();
				Sleep(5);
				d_run.pMtrBLueTapeLcZ->StopMove();
			}
			Sleep(5);
		}

		if (g_AllFlag.m_bDemoMode)
		{
			bDect = TRUE;
		}
		if (!bDect)
		{
			d_run.pOutBit[OUT_DN_SJ_TAB_SYN]->Off();
			BluerapeClawUpDwon(FALSE);
			g_AllFlag.m_bStop = TRUE;
			g_UserMsgBox.ShowUserMsgBox("没有探测到晶圆盘！", OK_RED);
			d_run.pMtrBLueTapeLcZ->MoveAbs(g_MachDat.GetPara(MACH_WF_CHANGE_Z_READY_POS));
			SetNextStep(9999);
			break;
		}

		d_run.pMtrBLueTapeLcZ->MoveRel(g_MachDat.GetPara(MACH_WF_CHANGE_Z_DECT_OFF_POS));
		d_run.pMtrBLueTapeLcZ->WaitStop();
		Sleep(100);*/
		SetNextStep(3200);
	}
	break;

	case 3200:
	{
		//d_run.pMtrBLueTapeLcZ->MoveAbs(g_MachDat.GetPara(MACH_WF_CHANGE_Z_READY_POS));

		if (!BluerapeClawUpDwon(FALSE))
		{
			g_AllFlag.m_bStop = TRUE;
			g_UserMsgBox.ShowUserMsgBox("蓝膜料爪气缸上到位信号未感应到位！", OK_RED);
			SetNextStep(9999);
			break;
		}


		if (!g_AllFlag.m_bDemoMode)
		{
			if (!d_run.InBitReady(IN_BLUE_TAPE_CLAW_READY))
			{
				d_run.pOutBit[OUT_DN_SJ_TAB_SYN]->Off();
				g_AllFlag.m_bStop = TRUE;
				g_UserMsgBox.ShowUserMsgBox("没有感应到晶圆盘！", OK_RED);
				SetNextStep(9999);
				break;
			}
		}
		SetNextStep(3300);
	}
	break;

	case 3300:
	{
		d_run.pMtrBLueTapePkR->MoveAbs(g_MachDat.GetPara(MACH_WF_CHANGE_R_PUT2_POS));
		d_run.pMtrBLueTapePkR->WaitStop();


		if (!g_AllFlag.m_bDemoMode)
		{
			if (!d_run.InBitReady(IN_BLUE_TAPE_CLAW_READY))
			{
				d_run.pOutBit[OUT_DN_SJ_TAB_SYN]->Off();
				g_AllFlag.m_bStop = TRUE;
				g_UserMsgBox.ShowUserMsgBox("晶圆盘掉料！", OK_RED);
				SetNextStep(9999);
				break;
				
			}
		}

		BluerapeClawUpDwon(TRUE);

		if (!WFTabOpen(FALSE, eDbPageB))//
		{
			g_AllFlag.m_bStop = TRUE;
			g_UserMsgBox.ShowUserMsgBox("B#晶圆环锁定气缸夹紧失败！", OK_RED);
			SetNextStep(9999);
			break;
		}

		d_run.pOutBit[OUT_DN_SJ_TAB_SYN]->Off();
		Sleep(g_MachDat.GetPara(MACH_BLUERAPE_CLAW_VAC_DELAY));

		if (!BluerapeClawUpDwon(FALSE) && (!g_AllFlag.m_bDemoMode))
		{
			g_AllFlag.m_bStop = TRUE;
			g_UserMsgBox.ShowUserMsgBox("蓝膜料爪气缸上到位信号未感应到位！", OK_RED);
			SetNextStep(9999);
			break;
		}
		SetNextStep(3400);
	}
	break;

	case 3400:
	{
		d_run.pMtrBLueTapePkR->MoveAbs(g_MachDat.GetPara(MACH_WF_CHANGE_R_READY_POS));
		d_run.pMtrBLueTapePkR->WaitStop();

		d_run.pMtrWFR_B->MoveAbs(g_MachDat.GetPageXPara(MACH_WF_JL_R_POS, 1));
		d_run.pMtrWFR_B->WaitStop();

		d_run.pMtrWFX_B->MoveAbs(g_MachDat.GetWfPara(MACH_F_WF_CEN_X, 1));
		d_run.pMtrWFY_B->MoveAbs(g_MachDat.GetWfPara(MACH_F_WF_CEN_Y, 1));
		d_run.pMtrWFX_B->WaitStop();
		d_run.pMtrWFY_B->WaitStop();

		g_AutoDbWf_B.m_bWfTabOver = FALSE;
		g_AutoDbWf_B.m_iWfInsTimes = 1;
		g_AutoDbWf_B.Reset();

		// 顶针气缸上升
		if (!WFTabThimble(TRUE, eDbPageB)) {}

		if (!d_run.WfTabIsReady(1))
		{
			g_AllFlag.m_bStop = TRUE;
			g_UserMsgBox.ShowUserMsgBox("B#晶圆台上料后没有感应到蓝膜！", OK_RED);
			SetNextStep(9999);
			break;
		}

		d_run.pMtrWFR_B->MoveRel(360* g_MachDat.GetPageXPara(MACH_WF_R_PULSE_PER_DEG,1));
		BOOL bError = FALSE;
		DWORD dStartTime = GetTickCount();
		while(d_run.pMtrWFR_B->IsMoving())
		{
			Sleep(5);
			//if (d_run.InBitReady(IN_WF_TAB2_REDAY))
			if (/*!d_run.InBitReady(IN_WF_TAB2_REDAY)*/d_run.pInBit[IN_WF_TAB2_REDAY]->Get())
			{
				d_run.pMtrWFR_B->StopMove();
				bError = TRUE;
				break;
			}

			if (GetTickCount() - dStartTime > 15 * 1000)
			{
				d_run.pMtrWFR_B->StopMove();
				break;
			}
		}
		d_run.pMtrWFR_B->WaitStop();

		if (bError || /*!d_run.InBitReady(IN_WF_TAB2_REDAY)*/d_run.pInBit[IN_WF_TAB2_REDAY]->Get())
		{
			if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox("B#晶圆台上料后检测到卡料,手动放好蓝膜，点‘确定’继续，点‘取消’暂停运行！", OK_CAN_RED))
			{
				d_run.pMtrWFR_B->MoveAbs(g_MachDat.GetPageXPara(MACH_WF_JL_R_POS, 1));
				d_run.pMtrWFR_B->WaitStop();

				g_AllFlag.m_bStop = TRUE;
				Sleep(200);
				g_AutoDbWf_B.m_bWfTabReady = TRUE;
				SetNextStep(9999);
				break;
			}
			Sleep(2000);
			SetNextStep(3400);
			break;
		}

		d_run.pMtrWFR_B->MoveAbs(g_MachDat.GetPageXPara(MACH_WF_JL_R_POS, 1));
		d_run.pMtrWFR_B->WaitStop();
		g_AutoDbWf_B.m_bWfTabReady = TRUE;

		LogToMain("B#晶圆台上料完成");
		if (g_AllFlag.m_bSingleWfInPut2)
		{
			SetNextStep(9999);
			break;
		}
		SetNextStep(100);
		break;
	}
	break;

	// A#晶圆台出料----------------------------------------------------------------------------------------------------------------
	case 5000:// A#晶圆台出料
	{
		if (g_AllFlag.m_bStop)
		{
			SetNextStep(9999);
			break;
		}

		if (!WFTabOpen(FALSE, eDbPageA))//
		{
			g_AllFlag.m_bStop = TRUE;
			g_UserMsgBox.ShowUserMsgBox("A#晶圆环锁定气缸夹紧失败！", OK_RED);
			SetNextStep(9999);
			break;
		}

		if (!WFTabThimble(FALSE, eDbPageA))
		{
			g_AllFlag.m_bStop = TRUE;
			g_UserMsgBox.ShowUserMsgBox("A#晶圆台:顶针Z气缸下到安全位失败！\n\n", OK_RED);
			SetNextStep(9999);
			break;
		}

		if (!BluerapeClawUpDwon(FALSE))
		{
			g_AllFlag.m_bStop = TRUE;
			g_UserMsgBox.ShowUserMsgBox("蓝膜料爪气缸上到位信号未感应到位！", OK_RED);
			SetNextStep(9999);
			break;
		}

		if (!BluerapeLCYInOut(TRUE))
		{
			g_AllFlag.m_bStop = TRUE;
			g_UserMsgBox.ShowUserMsgBox("蓝膜料槽Y气缸到下料位失败！", OK_RED);
			SetNextStep(9999);
			break;
		}

		d_run.pMtrBdR->MoveAbs(g_MachDat.GetPageXPara(MACH_BA_CLEAR_POS, 0));
		d_run.pMtrBdR->WaitStop();

		d_run.pMtrWFR->MoveAbs(g_MachDat.GetPageXPara(MACH_WF_JL_R_POS, 0));
		d_run.pMtrWFR->WaitStop();

		d_run.pMtrWFX->MoveAbs(g_MachDat.GetPageXPara(MACH_WF_CHANGE_X, 0));
		d_run.pMtrWFY->MoveAbs(g_MachDat.GetPageXPara(MACH_WF_CHANGE_Y, 0));
		d_run.pMtrBLueTapePkR->MoveAbs(g_MachDat.GetPara(MACH_WF_CHANGE_R_PUT1_POS));

		

		d_run.pMtrBLueTapePkR->WaitStop();
		d_run.pMtrWFX->WaitStop();
		d_run.pMtrWFY->WaitStop();

		if (!WFTabOpen(TRUE, eDbPageA))//张开
		{
			g_AllFlag.m_bStop = TRUE;
			g_UserMsgBox.ShowUserMsgBox("A#晶圆环锁定气缸张开失败！", OK_RED);
			SetNextStep(9999);
			break;
		}

		SetNextStep(5050);
	}
	break;

	case 5050:
	{
		//d_run.pMtrBLueTapePkR->MoveAbs(g_MachDat.GetPara(MACH_WF_CHANGE_R_PUT1_POS));
		//d_run.pMtrWFR->MoveAbs(g_MachDat.GetPara(MACH_WF_JL_R_POS));

		//d_run.pMtrWFR->WaitStop();
		//d_run.pMtrBLueTapePkR->WaitStop();

		SetNextStep(5100);
	}
	break;

	case 5100:
	{
		BluerapeClawUpDwon(TRUE);

		d_run.pOutBit[OUT_DN_SJ_TAB_SYN]->On();
		Sleep(g_MachDat.GetPara(MACH_BLUERAPE_CLAW_VAC_DELAY));

		if (!BluerapeClawUpDwon(FALSE))
		{
			g_AllFlag.m_bStop = TRUE;
			g_UserMsgBox.ShowUserMsgBox("蓝膜料爪气缸上到位信号未感应到位！", OK_RED);
			SetNextStep(9999);
			break;
		}
		SetNextStep(5200);
	}
	break;

	case 5200:
	{
		if (!g_AllFlag.m_bDemoMode)
		{
			if (!d_run.InBitReady(IN_BLUE_TAPE_CLAW_READY))
			{
				d_run.pOutBit[OUT_DN_SJ_TAB_SYN]->Off();
				g_AllFlag.m_bStop = TRUE;
				g_UserMsgBox.ShowUserMsgBox("没有感应到晶圆盘！", OK_RED);
				SetNextStep(9999);
				break;
			}
		}
		SetNextStep(5300);
	}
	break;

	case 5300:
	{
		d_run.pMtrBLueTapePkR->MoveAbs(g_MachDat.GetPara(MACH_WF_CHANGE_R_RECYCLE_POS));
		d_run.pMtrBLueTapePkR->WaitStop();

		if (!g_AllFlag.m_bDemoMode)
		{
			if (!d_run.InBitReady(IN_BLUE_TAPE_CLAW_READY))
			{
				d_run.pOutBit[OUT_DN_SJ_TAB_SYN]->Off();
				g_AllFlag.m_bStop = TRUE;
				g_UserMsgBox.ShowUserMsgBox("晶圆盘掉料！", OK_RED);
				SetNextStep(9999);
				break;
			}
		}
		SetNextStep(5400);
	}
	break;

	case 5400:
	{
		//BluerapeClawUpDwon(TRUE);

		d_run.pOutBit[OUT_DN_SJ_TAB_SYN]->Off();
		Sleep(g_MachDat.GetPara(MACH_BLUERAPE_CLAW_VAC_DELAY));

		if (!BluerapeClawUpDwon(FALSE))
		{
			g_AllFlag.m_bStop = TRUE;
			g_UserMsgBox.ShowUserMsgBox("蓝膜料爪气缸上到位信号未感应到位！", OK_RED);
			SetNextStep(9999);
			break;
		}
		SetNextStep(5500);
	}
	break;

	case 5500:
	{
		d_run.pMtrBLueTapePkR->MoveAbs(g_MachDat.GetPara(MACH_WF_CHANGE_R_READY_POS));
		d_run.pMtrBLueTapePkR->WaitStop();

		WFTabOpen(FALSE, eDbPageA);// 夹紧
	
		g_AutoDbWf_A.m_bWfTabReady = FALSE;
		g_AutoDbWf_A.m_bWfTabOver = FALSE;
		g_AutoDbWf_A.m_iWfInsTimes = 1;

		
		LogToMain("A#晶圆台下料完成");
		if (g_AllFlag.m_bSingleWfOutPut1)
		{
			SetNextStep(9999);
			break;
		}
		SetNextStep(100);
	}
	break;
	// B#晶圆台出料----------------------------------------------------------------------------------------------------------------
	case 7000:
	{
		//d_run.pMtrWFR->Home();
		//Sleep(3);
		//d_run.pMtrWFR->Home_Wait();
		//if (!d_run.pMtrWFR->IsHomeOk())
		//{
		//	g_AllFlag.m_bStop = TRUE;
		//	g_UserMsgBox.ShowUserMsgBox("晶圆台R轴归位失败", OK_RED);
		//	SetNextStep(9999);
		//	break;
		//}

		if (!WFTabOpen(FALSE, eDbPageB))//
		{
			g_AllFlag.m_bStop = TRUE;
			g_UserMsgBox.ShowUserMsgBox("B#晶圆环锁定气缸夹紧失败！", OK_RED);
			SetNextStep(9999);
			break;
		}

		if (!WFTabThimble(FALSE, eDbPageB))
		{
			g_AllFlag.m_bStop = TRUE;
			g_UserMsgBox.ShowUserMsgBox("B#晶圆台:顶针Z气缸到下安全位失败！\n\n", OK_RED);
			SetNextStep(9999);
			break;
		}

		if (!BluerapeClawUpDwon(FALSE))
		{
			g_AllFlag.m_bStop = TRUE;
			g_UserMsgBox.ShowUserMsgBox("蓝膜料爪气缸上到位信号未感应到位！", OK_RED);
			SetNextStep(9999);
			break;
		}

		if (!BluerapeLCYInOut(TRUE))
		{
			g_AllFlag.m_bStop = TRUE;
			g_UserMsgBox.ShowUserMsgBox("蓝膜料槽Y气缸到下料位失败！", OK_RED);
			SetNextStep(9999);
			break;
		}

		d_run.pMtrBdR_B->MoveAbs(g_MachDat.GetPageXPara(MACH_BA_CLEAR_POS, 1));
		d_run.pMtrBdR_B->WaitStop();

		d_run.pMtrWFR_B->MoveAbs(g_MachDat.GetPageXPara(MACH_WF_JL_R_POS, 1));
		d_run.pMtrWFR_B->WaitStop();

		d_run.pMtrWFX_B->MoveAbs(g_MachDat.GetPageXPara(MACH_WF_CHANGE_X,1));
		d_run.pMtrWFY_B->MoveAbs(g_MachDat.GetPageXPara(MACH_WF_CHANGE_Y,1));
		d_run.pMtrBLueTapePkR->MoveAbs(g_MachDat.GetPara(MACH_WF_CHANGE_R_PUT2_POS));

		d_run.pMtrBLueTapePkR->WaitStop();
		d_run.pMtrWFX_B->WaitStop();
		d_run.pMtrWFY_B->WaitStop();

		if (!WFTabOpen(TRUE, eDbPageB))// 张开
		{
			g_AllFlag.m_bStop = TRUE;
			g_UserMsgBox.ShowUserMsgBox("B#晶圆环锁定气缸张开失败！", OK_RED);
			SetNextStep(9999);
			break;
		}

		SetNextStep(7100);
	}
	break;

	case 7100:
	{
		BluerapeClawUpDwon(TRUE);

		d_run.pOutBit[OUT_DN_SJ_TAB_SYN]->On();
		Sleep(g_MachDat.GetPara(MACH_BLUERAPE_CLAW_VAC_DELAY));

		if (!BluerapeClawUpDwon(FALSE))
		{
			g_AllFlag.m_bStop = TRUE;
			g_UserMsgBox.ShowUserMsgBox("蓝膜料爪气缸上到位信号未感应到位！", OK_RED);
			SetNextStep(9999);
			break;
		}

		SetNextStep(7200);
	}
	break;

	case 7200:
	{
		if (!g_AllFlag.m_bDemoMode)
		{
			if (!d_run.InBitReady(IN_BLUE_TAPE_CLAW_READY))
			{
					g_AllFlag.m_bStop = TRUE;
					d_run.pOutBit[OUT_DN_SJ_TAB_SYN]->Off();
					g_UserMsgBox.ShowUserMsgBox("蓝膜料爪没有感应到晶圆盘！", OK_RED);
					SetNextStep(9999);
					break;
			}
		}
		SetNextStep(7300);
	}
	break;

	case 7300:// 放入收料位置
	{
		d_run.pMtrBLueTapePkR->MoveAbs(g_MachDat.GetPara(MACH_WF_CHANGE_R_RECYCLE_POS));
		d_run.pMtrBLueTapePkR->WaitStop();

		if (!g_AllFlag.m_bDemoMode)
		{
			if (!d_run.InBitReady(IN_BLUE_TAPE_CLAW_READY))
			{
				g_AllFlag.m_bStop = TRUE;
				d_run.pOutBit[OUT_DN_SJ_TAB_SYN]->Off();
				g_UserMsgBox.ShowUserMsgBox("晶圆盘掉料！", OK_RED);
				SetNextStep(9999);
				break;
			}
		}
		SetNextStep(7400);
	}
	break;

	case 7400:
	{
		//BluerapeClawUpDwon(TRUE);

		d_run.pOutBit[OUT_DN_SJ_TAB_SYN]->Off();
		Sleep(g_MachDat.GetPara(MACH_BLUERAPE_CLAW_VAC_DELAY));

		if (!BluerapeClawUpDwon(FALSE))
		{
			g_AllFlag.m_bStop = TRUE;
			g_UserMsgBox.ShowUserMsgBox("蓝膜料爪气缸上到位信号未感应到位！", OK_RED);
			SetNextStep(9999);
			break;
		}

		SetNextStep(7500);
	}
	break;
	case 7500:
	{
		d_run.pMtrBLueTapePkR->MoveAbs(g_MachDat.GetPara(MACH_WF_CHANGE_R_READY_POS));
		d_run.pMtrBLueTapePkR->WaitStop();

		if (!WFTabOpen(FALSE, eDbPageB))//
		{
			g_AllFlag.m_bStop = TRUE;
			g_UserMsgBox.ShowUserMsgBox("B#晶圆环锁定气缸夹紧失败！", OK_RED);
			SetNextStep(9999);
			break;
		}

		g_AutoDbWf_B.m_bWfTabReady = FALSE;
		g_AutoDbWf_B.m_bWfTabOver = FALSE;
		g_AutoDbWf_B.m_iWfInsTimes = 1;

		LogToMain("B#晶圆台下料完成");

		if (g_AllFlag.m_bSingleWfOutPut2)
		{
			SetNextStep(9999);
			break;
		}
		SetNextStep(100);
	}
	break;

	case 9999:
	{
		BluerapeClawUpDwon(FALSE);
		d_run.pMtrBLueTapePkR->MoveAbs(g_MachDat.GetPara(MACH_WF_CHANGE_R_READY_POS));
		d_run.pMtrBLueTapePkR->WaitStop();
		//if (!BluerapeClawUpDwon(FALSE))
		//{
		//	g_AllFlag.m_bStop = TRUE;
		//}
		//else
		//{
		//	d_run.pMtrBLueTapePkR->MoveAbs(g_MachDat.GetPara(MACH_WF_CHANGE_R_READY_POS));
		//	d_run.pMtrBLueTapePkR->WaitStop();
		//}
		rt = 0;
	}
	break;
	}

	return rt;
}


// Y#轴: 料槽
BOOL CAutoWfInOut::BluerapeLCYInOut(BOOL bOut)
{
	BOOL bRet = TRUE;

	if (!bOut) // 进料，上料
	{
		if (!d_run.pInBit[IN_BLUE_TAPE_LC_IN]->Get())// 不在上料位
		{
			d_run.pOutBit[OUT_BLUETAPE_LC_Y_SYN]->On();
		}

		Sleep(g_MachDat.GetPara(ACH_BLUERAPE_LC_Y_SYN_DELAY));
		if (!d_run.pInBit[IN_BLUE_TAPE_LC_IN]->Get())
		{
			bRet = FALSE;
		}
	}
	else // 出料，下料
	{
		if (!d_run.pInBit[IN_BLUE_TAPE_LC_OUT]->Get()) // 不在下料位
		{
			d_run.pOutBit[OUT_BLUETAPE_LC_Y_SYN]->Off();
		}

		Sleep(g_MachDat.GetPara(ACH_BLUERAPE_LC_Y_SYN_DELAY));
		if (!d_run.pInBit[IN_BLUE_TAPE_LC_OUT]->Get())
		{
			bRet = FALSE;
		}
	}

	if (g_bOffLineWork) return TRUE;
	return bRet;
}

// 蓝膜料爪上下气缸：True打开在下位，False关闭在上位
BOOL CAutoWfInOut::BluerapeClawUpDwon(BOOL bDwon)
{
	BOOL bRet = TRUE;

	if (!bDwon)
	{
		if (!d_run.pInBit[IN_BLUE_TAPE_CLAW_TOP]->Get()) // 复位信号读取失败
		{
			d_run.pOutBit[OUT_BLUERAPE_CLAW_UD_SYN]->Off();
			Sleep(g_MachDat.GetPara(MACH_BLUERAPE_CLAW_UD_SYN_DELAY));
			if (!d_run.pInBit[IN_BLUE_TAPE_CLAW_TOP]->Get())
			{
				bRet = FALSE;
			}
		}
	}
	else
	{
		if (d_run.pInBit[IN_BLUE_TAPE_CLAW_TOP]->Get())
		{
			d_run.pOutBit[OUT_BLUERAPE_CLAW_UD_SYN]->On();
			Sleep(g_MachDat.GetPara(MACH_BLUERAPE_CLAW_UD_SYN_DELAY));
		}
		if (d_run.pInBit[IN_BLUE_TAPE_CLAW_TOP]->Get())
		{
			bRet = FALSE;
		}
	}

	if (g_bOffLineWork) return TRUE;

	return bRet;
}


// 圆晶工作台夹环气缸
// @param TRUE:  
BOOL CAutoWfInOut::WFTabOpen(BOOL bOpen, int nTabID)
{
	//eDbPageA == nTabID ? d_run.pOutBit[OUT_WFTAB_A_LOCK_SYN]->Off() : d_run.pOutBit[OUT_WFTAB_B_LOCK_SYN]->Off();
	COutBit* pOutBit = d_run.pOutBit[OUT_WFTAB_A_LOCK_SYN];
	//CAxisInBit* pInBit = d_run.pInBit[IN_WF_TAB1_LOCK_RESET]; // 关闭复位信号

	if (eDbPageB == nTabID)
	{
		pOutBit = d_run.pOutBit[OUT_WFTAB_B_LOCK_SYN];
		//pInBit = d_run.pInBit[IN_WF_TAB2_LOCK_RESET]; // 关闭复位信号
	}

	BOOL bRet = TRUE;

	if (!bOpen)// 夹紧
	{
		//if (!pInBit->Get()) // 复位信号读取失败
		{
			pOutBit->Off();
			Sleep(g_MachDat.GetPara(MACH_WF_KJ_SYN_DELAY));
			//if (!pInBit->Get()) bRet = FALSE;
		}
	}
	else// 张开
	{
		//if (pInBit->Get())
		{
			pOutBit->On();
			Sleep(g_MachDat.GetPara(MACH_WF_KJ_SYN_DELAY));
		}

		//if (pInBit->Get()) bRet = FALSE; 
	}
	return bRet;
}

// 顶针防撞，气缸感应在下。
// @param TRUE: 升
// @param FALSE: 降
BOOL CAutoWfInOut::WFTabThimble(BOOL bOpen, int nTabID)
{
	BOOL bRet = TRUE;
	COutBit* pOutBit;
	CAxisInBit* pInBit;

	if (eDbPageA == nTabID) // A#晶圆
	{ 
		pInBit = d_run.pInBit[IN_EJP1_SYN_RESET];
		pOutBit = d_run.pOutBit[OUT_EJP_SYN];
	}
	else // B#晶圆
	{
		pInBit = d_run.pInBit[IN_EJP2_SYN_RESET];
		pOutBit = d_run.pOutBit[OUT_EJP_B_SYN];
	}


	// 感应在气缸下部分，下部分为安全位
	if (bOpen) 
	{
		// 在感应器，气缸上升
		if (pInBit->Get()) pOutBit->On();
		Sleep(600);
		if (pInBit->Get()) bRet = FALSE;
	}
	else { 
		// 不在感应器，气缸下降
		if (!pInBit->Get()) pOutBit->Off();
		Sleep(600);
		if (!pInBit->Get()) bRet = FALSE;
	}

	if (g_bOffLineWork) return TRUE;

	return bRet;
}