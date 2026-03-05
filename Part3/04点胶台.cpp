
#include "StdAfx.h"
#include "AllWork.h"
#include "IC_Bond.h"

CAutoEpTab::CAutoEpTab()
{
	m_id = 4;
	m_strName = "点胶台位置";
}

CAutoEpTab::~CAutoEpTab() {}

BOOL CAutoEpTab::EpTabToInPosIsSafe()
{
	if (d_run.pMtrWHX->GetEncPos() < g_MachDat.GetPara(MACH_BDTAB_PREP_OUTPUT_X)+100)
	{
		return TRUE;
	}
	return FALSE;
}

BOOL CAutoEpTab::EpTabToOutPosIsSafe()
{
	if (d_run.pMtrRcTabX->GetEncPos() > g_MachDat.GetPara(MACH_RCTAB_PREP_IN_POS_X) - 100)
	{
		return TRUE;
	}
	return FALSE;
}

int CAutoEpTab::Step()
{
	int rt = 1;
	static int iStep = -1;
	if (m_step != iStep)
	{
		iStep = m_step;
		//g_Log.LogShow2(_T("点胶台步骤：%d---g_AllFlag.m_bEpOk=%d---g_AllFlag.m_bSendClaw2Ready=%d"),m_step,g_AllFlag.m_bEpOk,g_AllFlag.m_bSendClaw2Ready);
	}
	switch (m_step)
	{
	case 0: 
	{
		g_AllFlag.m_eEpTabPos = eNone;

		if (g_AllFlag.m_bSingleEpInspect)
		{
			SetNextStep(2000);
			break;
		}
		//if (g_AllFlag.m_bSingleRcInspect)
		//{
		//	SetNextStep(4000);
		//	break;
		//}
		//if (g_AllFlag.m_bSingleRcOutput)
		//{
		//SetNextStep(6000);
		//break;
		//}
		if (g_AllFlag.m_bSingleEpInspect)
		{
			SetNextStep(2000);
			break;
		}
		SetNextStep(100);
	}
	break;

	case 100:
	{
		if (g_AllFlag.m_bEpTabReady) //工作台1有料
		{
			SetNextStep(300);// 等待点胶完成
			//g_MySocket.DoSendMsg(SOCKET_BDTAB2_READY, 1);
			break;
		}
		else
		{
			//g_MySocket.DoSendMsg(SOCKET_BDTAB2_READY, 0);
			g_AutoEp.ResetAdj();
			SetNextStep(220); //去上料
			break;
		}
	}
	break;
	// 004 关闭步骤200 210

	case 200: //去上料位
	{
		d_run.pMtrEpTabX->MoveAbs(g_MachDat.GetPara(MACH_EPTAB_PREP_IN_POS_X));
		d_run.pMtrEpTabY->MoveAbs(g_MachDat.GetPara(MACH_EPTAB_PREP_IN_POS_Y));
		d_run.pMtrEpTabX->WaitStop();
		d_run.pMtrEpTabY->WaitStop();
		SetNextStep(220);
		break;
	}
	case 210:
	{
		if (g_AllFlag.m_bStop)
		{
			SetNextStep(9999);
			break;
		}
		//if (EpTabToInPosIsSafe() && g_AllFlag.m_bSendClawReady)
		//{
		//	SetNextStep(220);
		//}
		//else
		{
			SetNextStep(210);
		}
		break;
	}

	case 220: //去上料位
	{
		if (g_AllFlag.m_bStop)
		{
			SetNextStep(9999);
			break;
		}
		d_run.pMtrEpTabX->MoveAbs(g_MachDat.GetPara(MACH_EPTAB_INPUT_X));
		d_run.pMtrEpTabY->MoveAbs(g_MachDat.GetPara(MACH_EPTAB_INPUT_Y));
		//while (d_run.pMtrEpTabX->IsMoving())
		//{
		//if (d_run.pMtrEpTabX->GetPos() < g_MachDat.GetPara(MACH_EPTAB_PREP_OUT_POS_X))
		//{
		//g_AllFlag.m_bRcTabToEpTabIsSafe = TRUE;
		//break;
		//}
		//Sleep(10);
		//}

		d_run.pMtrEpTabX->WaitStop();
		d_run.pMtrEpTabY->WaitStop();
		Sleep(50);
		g_AllFlag.m_eEpTabPos = eInPos;
		d_run.pOutBit[OUT_PART3_READY]->On();//输出到1号机 —— 3号机上料 004

		//if (g_bCnntAppUseSocket)
		//{
		//	g_MySocket.DoSendMsg(SOCKET_EPTAB_IN_SAFE_POS, 1);
		//}
		//else
		//{
		//	d_run.pOutBit[OUT_PART3_READY]->On();//输出到2号机——3号机上料
		//}
		if (g_AllFlag.m_bEpTabInput)
		{
			SetNextStep(9999);
			break;
		}
		//if (g_AllFlag.m_bPart1DnOk) 
		if (d_run.pInBit[IN_PART1_READY]->Get())
		{
			SetNextStep(230);
		}
	}
	break;

	case 230: 
	{
		if (g_AllFlag.m_bStop)
		{
			SetNextStep(9999);
			break;
		}
		if (!d_run.pInBit[IN_PART1_READY]->Get())
		{
			SetNextStep(250);
		}/*
		else
		{
			SetNextStep(230);
		}*/
	
	}
	break;

	case 250:
	{
		if (g_AllFlag.m_bStop)
		{
			SetNextStep(9999);
			break;
		}

		//if (!g_AllFlag.m_bEpTabReady)
		//{
		//if (!d_run.pInBit[IN_PART1_READY]->Get())
		//{
		if (!d_run.pInBit[IN_SJ_TAB_READY]->Get())
		{
			g_UserMsgBox.ShowUserMsgBox("点胶站上料后，未检测到有料！", OK_RED);
			g_AllFlag.m_bStop = TRUE;
			SetNextStep(9999);
		}
			g_AllFlag.m_bEpTabReady = TRUE;
			g_AllFlag.m_iEpCurGrp = 1;
			g_AllFlag.m_iEpCurPt = 1;
			g_AllFlag.m_iEpCurFd = 1;

			// 下料完成后未感应到有料片
			//break;
		//}
		//else
		//{
		//	Sleep(10);
		//}
		//g_MySocket.DoSendMsg(SOCKET_BDTAB2_OUT_CLAW_OK, 0); // 上料结束

		// 点胶台移动到点胶位置
			g_InsData2.m_bInspectOk = FALSE;
			int x, y;
			g_ProgDataEp.GetPos(g_AllFlag.m_iEpCurGrp, g_AllFlag.m_iEpCurPt, x, y);
			d_run.pMtrEpTabX->MoveAbs(x);
			d_run.pMtrEpTabY->MoveAbs(y);
			d_run.pMtrEpTabX->WaitStop();
			d_run.pMtrEpTabY->WaitStop();
			g_AllFlag.m_eEpTabPos = eEpPos;
			//if (g_bCnntAppUseSocket)
			//{
			//	g_MySocket.DoSendMsg(SOCKET_EPTAB_IN_SAFE_POS, 0);// 发送消息给Part1——Part2不在上料位置
			//}
			//else
			//{
			d_run.pOutBit[OUT_PART3_READY]->Off();//输出到2号机——3号机不在上料
			//}
			SetNextStep(300);
		//}
	}
	break;

	case 300:// 等待点胶完成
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

		if (g_AllFlag.m_bEpOk)
		{
			SetNextStep(2000);
			break;
		}
		else
		{
			Sleep(10);
		}
	}
	break;

	case 2000: //检测
	{
		if (!g_MachDat.GetPara(MACH_ENABLE_INSPECT2) || g_InsData2.m_bInspectOk)
		{
			SetNextStep(3000);
			break;
		}

		if (g_InsData2.GetPosTotal() <= 0)
		{
			g_UserMsgBox.ShowUserMsgBox("点胶检测未设置点位！", OK_RED);
			g_AllFlag.m_bStop = TRUE;
			SetNextStep(9999);
			break;
		}

		g_InsData2.m_iCurInsNum = 1;
		SetNextStep(2050);
	}
	break;

	case 2050: //检测
	{
		if (g_AllFlag.m_bStop)
		{
			SetNextStep(9999);
			break;
		}

		if (g_InsData2.m_iCurInsNum > g_InsData2.GetPosTotal()) //检测完成，去下料位
		{
			g_InsData2.m_iCurInsNum = 1;
			g_InsData2.m_bInspectOk = TRUE;
			LogToMain("点胶胶检测OK！");
			//Sleep(g_MachDat.GetPara(MACH_INS_CAM_DELAY));
			if (g_AllFlag.m_bSingleEpInspect)
			{
				SetNextStep(9999);
				break;
			}
			SetNextStep(3000);
			break;
		}

		SetNextStep(2100);
	}
	break;

	case 2100:
	{
		int posx, posy;
		g_InsData2.GetPos(g_InsData2.m_iCurInsNum, posx, posy);
		d_run.pMtrEpTabX->MoveAbs(posx);
		d_run.pMtrEpTabY->MoveAbs(posy);
		d_run.pMtrEpTabX->WaitStop();
		d_run.pMtrEpTabY->WaitStop();
		Sleep(g_MachDat.GetPara(MACH_INSPECT2_CCD_VAL));
		SetNextStep(3200);
	}
	break;
	case 3200:
	{
		if (g_AllFlag.m_bStop)
		{
			SetNextStep(9999);
			break;
		}
		if (g_Net_Insp_Mode)
		{
		}
		else
		{
			if (DataSwapSys(2, SWAPdATA_PROC_START, 0) == 0)
			{
				g_UserMsgBox.ShowUserMsgBox("检测软件未启动！", OK_RED);
				g_AllFlag.m_bStop = TRUE;
				SetNextStep(9999);
				break;
			}
		}

		SetNextStep(3300);
	}
	break;

	case 3300:
	{
		if (g_AllFlag.m_bStop)
		{
			SetNextStep(9999);
			break;
		}
		if (CInspectData::m_bInspecting)
		{
			break;
		}

		CInspectData::m_bInspecting = TRUE;
		if (g_Net_Insp_Mode)
		{
			int rts = Insp_Init(NULL);
			if (rts <= 0)
			{
				CString str;
				g_Log.LogShow("相机检测软件没有开启运行");

				Sleep(30);
				int rt = g_UserMsgBox.ShowUserMsgBox(str, OK_CAN_RED);
				{
					Insp_Close();
					g_AllFlag.m_bStop = TRUE;
					SetNextStep(9999);
					break;
				}
			}
		}
		else
		{
			if ((DataSwapSys(2, SWAPdATA_CCD1_STS, 0) == 1))
			{
				g_UserMsgBox.ShowUserMsgBox("检测软件正在忙碌", OK_RED);
				g_AllFlag.m_bStop = TRUE;
				SetNextStep(9999);
				break;
			}
		}
		SetNextStep(3400);
	}
	break;
	case 3400: // 发送开始信号
	{
		if (g_AllFlag.m_bStop)
		{
			SetNextStep(9999);
			break;
		}
		if (!g_Net_Insp_Mode)
		{
			DataSwapSys(1, SWAPdATA_CCD1_STS, 0);
			//DataSwapSys(1,SWAPdATA_CCD4_STS,0);
			DataSwapSys(1, SWAPdATA_CCD1_FRST, 1);
			DataSwapSys(1, SWAPdATA_CCD1_LAST, 1);
			DataSwapSys(1, SWAPdATA_CCD1_START, 1);
			/*DataSwapSys(1,SWAPdATA_CCD4_FRST,1);
			DataSwapSys(1,SWAPdATA_CCD4_LAST,1);
			DataSwapSys(1,SWAPdATA_CCD4_START,1);*/
		}

		SetNextStep(3500);
	}
	break;
	case 3500:
	{
		if (g_AllFlag.m_bStop)
		{
			SetNextStep(9999);
			break;
		}
		if (!g_Net_Insp_Mode)
		{
			if ((DataSwapSys(2, SWAPdATA_CCD1_START, 0) == 1))
			{
				Sleep(10);
				break;
			}
			if (DataSwapSys(2, SWAPdATA_CCD1_STS, 0) == 1)
			{
				Sleep(10);
				break;
			}
		}

		SetNextStep(3600);
	}
	break;
	case 3600:
	{
		if (g_AllFlag.m_bStop)
		{
			SetNextStep(9999);
			break;
		}
		if (g_Net_Insp_Mode)
		{
			SetNextStep(3700);
			break;
		}
		else
		{
			if ((DataSwapSys(2, SWAPdATA_CCD1_STS, 0) == 0))
			{
				SetNextStep(3700);//识别完成
				break;
			}
		}
	}
	break;

	case 3700:
	{
		if (g_AllFlag.m_bStop)
		{
			SetNextStep(9999);
			break;
		}
		if (g_Net_Insp_Mode)
		{
			int cam1 = 1, cam2 = 0, cam3 = 0, cam4 = 0, rlt = 0;
			Sleep(30);
			Insp_SetStart(cam1, cam2, cam3, cam4);
			Insp_WaitRlt(cam1, cam2, cam3, cam4);
			Sleep(30);
			cam1 = 0, cam2 = 0, cam3 = 0, cam4 = 0, rlt = 0;
			int rt1 = Insp_GetRlt(cam1, cam2, cam3, cam4, rlt);
			Insp_Close();
			if (rlt == 0 || rlt == 2)
			{
				int rt = g_UserMsgBox.ShowUserMsgBox(MSG_EpInsConnect_Fault, OK_CAN_RED);
				g_AllFlag.m_bStop = TRUE;
				SetNextStep(9999);
				break;
			}

			if (rt1 == 1 && cam1 == 1)
			{
				g_Log.LogShow("点胶相机 OK");
			}
			else
			{
				CString  str;
				//if (cam3 != 1)
				{
					str = "点胶相机 NG ";
				}
				/*if (cam4 != 1)
				{
					str += "相机4 NG";
				}*/
				CInspectData::m_bInspecting = FALSE;
				if (!g_AllFlag.m_bDemoMode)
				{
					int rtn = g_UserMsgBox.ShowUserMsgBox(str, OK_CAN_RED);
					if (rtn != IDOK)
					{
						g_AllFlag.m_bStop = TRUE;
						SetNextStep(9999);
						break;
					}
					d_run.LED_Green();
				}
			}
		}
		else
		{
			char tmpsStr1[MAX_PATH] = { 0 };
			char tmpsStr2[MAX_PATH] = { 0 };
			char tmpsStr3[MAX_PATH] = { 0 };

			int rt1 = DataSwapSys(2, SWAPdATA_CCD1_RLT, 0);
			//int rt2 = DataSwapSys(2,SWAPdATA_CCD4_RLT,0);


			if (rt1 == 0)
			{
				sprintf(tmpsStr1, "%s", "点胶相机 NG");
			}
			/*if (rt2 == 0)
			{
				sprintf(tmpsStr2,"%s","相机2 NG");
			}*/

			if (rt1 == 0)
			{
				sprintf(tmpsStr3, "%s %s", tmpsStr1, tmpsStr2);
				if (!g_AllFlag.m_bDemoMode)
				{
					int rtn = g_UserMsgBox.ShowUserMsgBox(tmpsStr3, OK_CAN_RED);
					if (rtn != IDOK)
					{
						g_AllFlag.m_bStop = TRUE;
						SetNextStep(9999);
						break;
					}
					d_run.LED_Green();
				}
			}
		}

		Sleep(g_MachDat.GetPara(MACH_INS_CAM_DELAY));
		CInspectData::m_bInspecting = FALSE;
		g_InsData2.m_iCurInsNum++; //当前位置检测OK
		SetNextStep(2050);
	}
	break;

	case 3000:
	{
		d_run.pMtrEpTabX->MoveAbs(g_MachDat.GetPara(MACH_EPTAB_PREP_OUT_POS_X));
		d_run.pMtrEpTabY->MoveAbs(g_MachDat.GetPara(MACH_EPTAB_PREP_OUT_POS_Y));
		d_run.pMtrEpTabX->WaitStop();
		d_run.pMtrEpTabY->WaitStop();
		g_AllFlag.m_eEpTabPos = ePreOutPos;
		SetNextStep(6100);
	}
	break;

	case 6100: // 点胶料爪没料
	{
		if (g_AllFlag.m_bStop)
		{
			SetNextStep(9999);
			break;
		}

		if (EpTabToOutPosIsSafe() && !g_AllFlag.m_bSendClawReady_A)
		{
			SetNextStep(6200);
		}
	}
	break;

	case 6200:// 点胶台到出料位置
	{
		//g_AllFlag.m_bRcTabToEpTabIsSafe = FALSE;
		d_run.pMtrEpTabX->MoveAbs(g_MachDat.GetPara(MACH_EPTAB_OUTPUT_X));
		d_run.pMtrEpTabY->WaitStop();
		d_run.pMtrEpTabY->MoveAbs(g_MachDat.GetPara(MACH_EPTAB_OUTPUT_Y));
		d_run.pMtrEpTabX->WaitStop();
		d_run.pMtrEpTabY->WaitStop();

		g_AllFlag.m_eEpTabPos = eOutPos;

		SetNextStep(6300);
	}
	break;

	case 6300:// 等待点胶台料片被取走
	{
		if (g_AllFlag.m_bStop)
		{
			SetNextStep(9999);
			break;
		}

		if (!g_AllFlag.m_bEpTabReady)
		{
			if (g_AllFlag.m_bEpTabOutput)
			{
				d_run.pMtrEpTabX->MoveAbs(g_MachDat.GetPara(MACH_EPTAB_INPUT_X));
				d_run.pMtrEpTabY->MoveAbs(g_MachDat.GetPara(MACH_EPTAB_INPUT_Y));
				d_run.pMtrEpTabX->WaitStop();
				d_run.pMtrEpTabY->WaitStop();
				Sleep(50);
				g_AllFlag.m_eEpTabPos = eInPos;
				//if (g_bCnntAppUseSocket)
				//{
				//	g_MySocket.DoSendMsg(SOCKET_EPTAB_IN_SAFE_POS, 1);// 发送消息给Part1——Part2在上料位置
				//}
				//else
				//{
				//	d_run.pOutBit[OUT_TX_PART2]->On();//输出到2号机——3号机上料
				//}
				SetNextStep(9999);
				break;
			}

			SetNextStep(100);
		}
	}
	break;

	case 9999:
	{
		d_run.pOutBit[OUT_PART3_READY]->Off();
		CInspectData::m_bInspecting = FALSE;
		rt = 0;
	}
	break;
	}
	return rt;
}