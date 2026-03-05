
#include "StdAfx.h"
#include "AllWork.h"
#include "IC_Bond.h"

CAutoEpTab::CAutoEpTab()
{
	m_id = 4;
	m_strName = "点胶台位置";
}

CAutoEpTab::~CAutoEpTab(){}


// 点胶台X#与跳线台X#的防撞保护
BOOL CAutoEpTab::EpTabToInPosIsSafe()
{
	if (d_run.pMtrWHX->GetEncPos() < g_MachDat.GetPara(MACH_RCTAB_PREP_IN_POS_X) + 100) return TRUE;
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
		/*if (g_AllFlag.m_bSingleRcOutput)
		{
		SetNextStep(6000);
		break;
		}*/
		SetNextStep(100);
	}
	break;

	case 100:
	{
		if (g_AllFlag.m_bEpTabReady) //工作台1有料
		{
			SetNextStep(300);// 等待点胶完成
			break;
		}
		else  //工作台1没料
		{
			g_AutoEp.ResetAdj();
			SetNextStep(200); //去上料
			break;
		}
	}
	break;

	case 200:
		{
			g_AllFlag.m_eEpTabPos = ePreInPos;
			d_run.pMtrEpTabX->MoveAbs(g_MachDat.GetPara(MACH_EPTAB_PREP_IN_POS_X));
			d_run.pMtrEpTabY->MoveAbs(g_MachDat.GetPara(MACH_EPTAB_PREP_IN_POS_Y));
			d_run.pMtrEpTabX->WaitStop();
			d_run.pMtrEpTabY->WaitStop();
			SetNextStep(220); // 等待固晶台在安全位置且送料爪1有料
			break;
		}
	case 210:
		{
			if (g_AllFlag.m_bStop)
			{
				SetNextStep(9999);
				break;
			}
			/*if (EpTabToInPosIsSafe() && g_AllFlag.m_bSendClawReady)
			{
				SetNextStep(220);
			}
			else*/
			{
				SetNextStep(210);
			}
			break;
		}

	case 220: //去上料位
	{
		d_run.pMtrEpTabX->MoveAbs(g_MachDat.GetPara(MACH_EPTAB_INPUT_X));
		d_run.pMtrEpTabY->MoveAbs(g_MachDat.GetPara(MACH_EPTAB_INPUT_Y));

		/*while (d_run.pMtrEpTabX->IsMoving())
		{
		if (d_run.pMtrEpTabX->GetPos() < g_MachDat.GetPara(MACH_EPTAB_PREP_OUT_POS_X))
		{
		g_AllFlag.m_bRcTabToEpTabIsSafe = TRUE;
		break;
		}
		Sleep(10);
		}*/

		
		d_run.pMtrEpTabX->WaitStop();
		d_run.pMtrEpTabY->WaitStop();

		Sleep(50);
		g_AllFlag.m_eEpTabPos = eInPos;

		if (g_AllFlag.m_bEpTabInput)
		{
			SetNextStep(9999);
			break;
		}

		SetNextStep(250);
	}
	break;

	case 250:
	{
		if (g_AllFlag.m_bStop)
		{
			SetNextStep(9999);
			break;
		}
		if (g_AllFlag.m_bEpTabReady)
		{
			g_InsData2.m_bInspectOk = FALSE;
			SetNextStep(300);
		}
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
			//Sleep(g_MachDat.GetPara(MACH_INSPECT2_CCD_VAL));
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
		//g_AllFlag.m_eEpTabPos = eInsPos;

		//if (d_run.pMtrSendX2->GetPos() ==  g_MachDat.GetPara(MACH_F_SEND_CLAW2_OUT_POS))
		//{
		//	d_run.pMtrSendX2->MoveAbs(g_MachDat.GetPara(MACH_F_SEND_CLAW2_PK_POS));
		//	d_run.pMtrSendX2->WaitStop();
		//}


		int posx, posy;
		g_InsData2.GetPos(g_InsData2.m_iCurInsNum, posx, posy);
		d_run.pMtrEpTabX->MoveAbs(posx);
		d_run.pMtrEpTabY->MoveAbs(posy);
		d_run.pMtrEpTabX->WaitStop();
		d_run.pMtrEpTabY->WaitStop();
		Sleep(g_MachDat.GetPara(MACH_INSPECT2_CCD_VAL));
		//Sleep(g_MachDat.GetPara(MACH_INS_CAM_DELAY));// pause-pizhufan
		SetNextStep(3300);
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
				if (DataSwapSys(2,SWAPdATA_PROC_START,0)==0) 			
				{
					g_UserMsgBox.ShowUserMsgBox(MSG_EPInspectIsOff,OK_RED);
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
				Sleep(30);
				int rt = g_UserMsgBox.ShowUserMsgBox("相机检测软件没有开启运行", OK_CAN_RED);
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
			if ((DataSwapSys(2,SWAPdATA_CCD3_STS,0) == 1))
			{
				g_UserMsgBox.ShowUserMsgBox(MSG_InsApp_Busying,OK_RED);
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
			if (g_Net_Insp_Mode)
			{
			}
			else
			{
				DataSwapSys(1,SWAPdATA_CCD3_STS,0);
				DataSwapSys(1,SWAPdATA_CCD4_STS,0);

				DataSwapSys(1,SWAPdATA_CCD3_FRST,1);
				DataSwapSys(1,SWAPdATA_CCD3_LAST,1);	
				DataSwapSys(1,SWAPdATA_CCD3_START,1);
				DataSwapSys(1,SWAPdATA_CCD4_FRST,1);
				DataSwapSys(1,SWAPdATA_CCD4_LAST,1);	
				DataSwapSys(1,SWAPdATA_CCD4_START,1);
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
			if (g_Net_Insp_Mode)
			{

			}
			else
			{
				if ((DataSwapSys(2,SWAPdATA_CCD3_START,0)== 1))
				{
					Sleep(10);
					break;
				}
				if (DataSwapSys(2,SWAPdATA_CCD3_STS,0)==1)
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
			}
			else
			{
				if ((DataSwapSys(2,SWAPdATA_CCD3_STS,0) == 0))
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
			int cam1 = 0, cam2 = 0, cam3 = 1, cam4 = 1, rlt = 0;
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

			if (rt1 == 1 && cam3 == 1 && cam4 == 1)
			{
				g_Log.LogShow("3和4 相机OK");
			}
			else
			{
				CString  str;
				if (cam3 != 1)
				{
					str = "相机3 NG ";
				}
				if (cam4 != 1)
				{
					str += "相机4 NG";
				}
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
			char tmpsStr1[MAX_PATH]={0};
			char tmpsStr2[MAX_PATH]={0};
			char tmpsStr3[MAX_PATH]={0};

			int rt1 = DataSwapSys(2,SWAPdATA_CCD3_RLT,0);
			int rt2 = DataSwapSys(2,SWAPdATA_CCD4_RLT,0);


			if (rt1 == 0)
			{
				sprintf(tmpsStr1,"%s","相机1 NG");
			}
			if (rt2 == 0)
			{
				sprintf(tmpsStr2,"%s","相机2 NG");
			}

			if (rt1==0)
			{
				sprintf(tmpsStr3,"%s %s",tmpsStr1, tmpsStr2);
				if (!g_AllFlag.m_bDemoMode)
				{
					int rtn = g_UserMsgBox.ShowUserMsgBox(tmpsStr3,OK_CAN_RED);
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
		//if (g_AllFlag.m_bStop)
		//{
		//	SetNextStep(9999);
		//	break;
		//}
		//if (g_AllFlag.m_bRcOk)
		//{
			SetNextStep(6000);
		//}
	}
	break;

	case 6000:
	{
		d_run.pMtrEpTabX->MoveAbs(g_MachDat.GetPara(MACH_EPTAB_PREP_OUT_POS_X));
		d_run.pMtrEpTabY->MoveAbs(g_MachDat.GetPara(MACH_EPTAB_PREP_OUT_POS_Y));
		d_run.pMtrEpTabX->WaitStop();
		d_run.pMtrEpTabY->WaitStop();
		//g_AllFlag.m_bRcTabToEpTabIsSafe = TRUE;// pause-pizhufan
		//DataSwapSys(1,SWAPdATA_BDTAB1_IN_SAFE_POS,1);
		g_MySocket.DoSendMsg(SOCKET_REQ_BDTAB2_MOVE,2);//请求固晶台2移动到出料位置
		g_AllFlag.m_eEpTabPos = ePreOutPos;
		SetNextStep(6100);
	}
	break;

	case 6100: // 固晶台是否在安全位置
	{
		if (g_AllFlag.m_bStop)
		{
			SetNextStep(9999);
			break;
		}
		if (g_AllFlag.m_bPart2TabInSafePos && !g_AutoBdTab2Out.m_pClaw->bClawReady/*!g_AllFlag.m_bEpOutClawOK*/)//
		{
			SetNextStep(6200);
		}
	}
	break;

	case 6200:// 点胶台到出料位置 [2022-11-10 Pizhufan]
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

	case 6300:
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
				d_run.pMtrEpTabX->MoveAbs(g_MachDat.GetPara(MACH_EPTAB_PREP_OUT_POS_X));
				d_run.pMtrEpTabY->MoveAbs(g_MachDat.GetPara(MACH_EPTAB_PREP_OUT_POS_Y));
				d_run.pMtrEpTabX->WaitStop();
				d_run.pMtrEpTabY->WaitStop();
				g_AllFlag.m_eEpTabPos = ePreOutPos;
				SetNextStep(9999);
				break;
			}

			SetNextStep(100);
		}
	}
	break;

	case 9999:
		{
			CInspectData::m_bInspecting = FALSE;
			rt = 0;
		}
	}
	return rt;
}