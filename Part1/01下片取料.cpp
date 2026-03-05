#include "stdafx.h"
#include "AllWork.h"
#include "IC_Bond.h"

CAutoPkDn::CAutoPkDn(void)
{
	m_id = 1;
	m_strName = "下片取料";
	m_pClaw = NULL;
}

CAutoPkDn::~CAutoPkDn(void){}

// 料槽取料气缸上下，bDwon：TRUE：下降，FALSE：上升。
BOOL CAutoPkDn::PkClawUpDown(BOOL bDwon)
{
	BOOL bRet = TRUE;
	//if (!m_pClaw) return FALSE; 
	if (m_pClaw->pSynClawZ = NULL) return FALSE;

	if (!bDwon)
	{
		if (!d_run.pInBit[IN_DN_PK_CLAW_TOP]->Get()) //料爪不在上位
		{
			m_pClaw->ClawZSynCtrl(FALSE); // 关，上升
			Sleep(g_MachDat.GetPara(MACH_PK_FULL_DELAY));
			if (!d_run.pInBit[IN_DN_PK_CLAW_TOP]->Get()) bRet = FALSE;
		}
	}
	else// 下降
	{
		if (d_run.pInBit[IN_DN_PK_CLAW_TOP]->Get()) // 料爪在上位
		{
			m_pClaw->ClawZSynCtrl(TRUE); // 开，下降
			Sleep(g_MachDat.GetPara(MACH_PK_FULL_DELAY));
			if (d_run.pInBit[IN_DN_PK_CLAW_TOP]->Get()) bRet = FALSE;
		}
	}
	if (g_bOffLineWork) return TRUE;
	
	return bRet;
}

int CAutoPkDn::Step()
{
	int rt = 1;
	switch (m_step)
	{
	case 0:
		{	
			//d_run.pMtrDnPkZ->MoveAbs(g_MachDat.GetPara(MACH_DN_PK_Z_READY_POS ));
			d_run.pMtrDnSjZ->MoveAbs(g_MachDat.GetPara(MACH_DN_SJ_READY_Z_POS));
			if (!PkClawUpDown(FALSE))// 取料爪气缸复位
			{
				g_UserMsgBox.ShowUserMsgBox("取料片气缸复位失败！", OK_RED);
				g_AllFlag.m_bStop = TRUE;
				SetNextStep(9999);
				break;
			}
			d_run.pMtrDnSjZ->WaitStop();
			//d_run.pMtrDnPkZ->WaitStop();
			SetNextStep(100);
		}
		break;

	case 100://Z#回准备位
		{
			if (g_AutoDbDb_A.m_bSingleBdTabIn)
			{
				SetNextStep(5100);
				break;
			}
			if (g_AllFlag.m_bSingleSjTabOut)
			{
				SetNextStep(4000);
				break;
			}
			if (g_AllFlag.m_bSingleDnSjInspect)
			{
				SetNextStep(3000);
				break;
			}

			if (m_pClaw->bClawReady) //有料，直接去放
			{
				if (g_AllFlag.m_bDnSjOk)
				{
					m_pClaw->pMtrClawX->MoveAbs(g_MachDat.GetPara(MACH_DN_BDTAB_PUT_Y_POS));
					m_pClaw->pMtrClawX->WaitStop();
					SetNextStep(5000);
					break;
				}
				else
				{
					SetNextStep(1000);
					break;
				}			
			}				
			else
			{
				if (g_AllFlag.m_bDnSjTabReady)
				{
					if (g_AllFlag.m_bDnSjOk)
					{
						if (g_MachDat.GetPara(MACH_ENABLE_INSPECT) && !g_InsData1.m_bInspectOk)
						{
							SetNextStep(3000);
							break;
						}
						SetNextStep(4000);
						break;
					}
					else
					{
						SetNextStep(2000);
						break;
					}
				}
			}

			SetNextStep(200);			
		}
		break;


	case 200://Y#至取料位
		{
			m_pClaw->pMtrClawX->MoveAbs(g_MachDat.GetPara(MACH_DN_SJTAB_PK_Y_POS));
			m_pClaw->pMtrClawX->WaitStop();
			//m_iCnt = 1; // 对取料次数计数重11置
			SetNextStep(300);
		}
		break;

	case 300://检测料片槽是否为空
		{
			if (g_AllFlag.m_bStop)
			{
				SetNextStep(9999);
				break;
			}

			if (g_AllFlag.m_bLastOne)
			{
				break;
			}
			if (!g_AllFlag.m_bDemoMode && !d_run.InBitReady(IN_DN_PK_LC_REAY))
			{
				g_UserMsgBox.ShowUserMsgBox("取料料槽没有感应到料片!", OK_RED);
				g_AllFlag.m_bStop = TRUE;
				SetNextStep(9999);
				break;
			}
			SetNextStep(400);		
		}
		break;


	case 400://Z#向下探测
		{
			PkClawUpDown(TRUE);
			Sleep(g_MachDat.GetPara(MACH_PK_FULL_DELAY));
			m_pClaw->ClawVacCtrl(TRUE);// 打开料爪真空
			Sleep(g_MachDat.GetPara(MACH_PK_VAC_DELAY));

			//d_run.pOutBit[OUT_PK_CLAW_VAC]->On();
			/*if (g_AllFlag.m_bDemoMode)
			{
				d_run.pMtrDnPkZ->MoveAbs(5000);
				g_Log.LogShow("演示模式 下片取料Z探测马达位置= %d",5000);
				d_run.pMtrDnPkZ->WaitStop();
			}
			else
			{
				int  iMaxZPos =  d_run.pMtrDnPkZ->GetLimitP(); 	
				int iOffZPos = g_MachDat.GetPara(MACH_DN_PK_Z_OFF_POS);
				d_run.pMtrDnPkZ->MoveAbs(iMaxZPos);

				while (d_run.pMtrDnPkZ->IsMoving())
				{
					if(d_run.pInBit[m_pClaw->pInBitVac]->Get())
					{
						d_run.pMtrDnPkZ->StopMove();
						Sleep(10);
						d_run.pMtrDnPkZ->StopMove();
					}
					Sleep(100);
				}	
				iMaxZPos = d_run.pMtrDnPkZ->GetPos()+iOffZPos;
				d_run.pMtrDnPkZ->MoveAbs(iMaxZPos);
				d_run.pMtrDnPkZ->WaitStop();
			}*/
			SetNextStep(500);		
		}
		break;

	case 500://Z#起
		{
			/*int Zmove2 = g_MachDat.GetPara(MACH_DN_PK_Z_READY_POS);	
			d_run.pMtrDnPkZ->MoveAbs(Zmove2);
			d_run.pMtrDnPkZ->WaitStop();*/
			if (!PkClawUpDown(FALSE))// 取料爪气缸复位
			{
				g_UserMsgBox.ShowUserMsgBox("A#取料爪没有上升到位！", OK_RED);
				g_AllFlag.m_bStop = TRUE;
				SetNextStep(9999);
				break;
			}

			SetNextStep(600);
		}
		break;

	case 600:
		{
			if (!g_AllFlag.m_bDemoMode && !d_run.InBitReady(m_pClaw->pInBitVac))
			{
				m_pClaw->ClawVacCtrl(FALSE);
				if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox("料槽取料失败！\n按下“确定”再次取料，按下“取消”暂停设备！", OK_CAN_YEW))
				{
					//g_UserMsgBox.ShowUserMsgBox("料槽取料失败！", OK_RED);
					g_AllFlag.m_bStop = TRUE;
					SetNextStep(9999);
					break;
				}
				SetNextStep(300);
				break;
			}

			m_pClaw->bClawReady = TRUE;
			if (g_AllFlag.m_bStop)
			{
				SetNextStep(9999);
				break;
			}

			SetNextStep(1000); //吸好了，有料
		}
		break;	

	case 1000:
		{
			if (g_AllFlag.m_bStop)
			{
				SetNextStep(9999);
				break;
			}
			
			m_pClaw->pMtrClawX->MoveAbs(g_MachDat.GetPara(MACH_DN_SJTAB_PUT_Y_POS));
			d_run.pMtrDnSjTabY->MoveAbs(g_MachDat.GetPara(MACH_DN_SJTAB_IN_Y_POS));
			d_run.pMtrDnSjTabX->MoveAbs(g_MachDat.GetPara(MACH_DN_SJTAB_IN_X_POS));
			m_pClaw->pMtrClawX->WaitStop();
			d_run.pMtrDnSjTabY->WaitStop();
			d_run.pMtrDnSjTabX->WaitStop();

			if (!g_AllFlag.m_bDemoMode && !d_run.InBitReady(m_pClaw->pInBitVac))
			{
				m_pClaw->ClawVacCtrl(FALSE);
				m_pClaw->bClawReady = FALSE;
				g_UserMsgBox.ShowUserMsgBox("料槽取料后料爪掉料！", OK_RED);
				g_AllFlag.m_bStop = TRUE;
				SetNextStep(9999);
				break;
			}
			SetNextStep(1100);			
		}
		break;

	case 1100:
		{
			PkClawUpDown(TRUE);
			//d_run.pMtrDnPkZ->MoveAbs(g_MachDat.GetPara(MACH_DN_PK_PREP_PUT_Z_POS));			
			//d_run.pMtrDnPkZ->WaitStop();
			m_pClaw->ClawVacCtrl(FALSE);
			//Sleep(g_MachDat.GetPara(MACH_PK_VAC_DELAY));
			/*d_run.pMtrDnPkZ->MoveAbs(g_MachDat.GetPara(MACH_DN_PK_PUT_Z_POS));
			d_run.pMtrDnPkZ->WaitStop();*/
			if (!PkClawUpDown(FALSE))// 取料爪气缸复位
			{
				g_UserMsgBox.ShowUserMsgBox("料槽取料料爪没有上升到位！", OK_RED);
				g_AllFlag.m_bStop = TRUE;
				SetNextStep(9999);
				break;
			}
			//d_run.pOutBit[OUT_SJ_TAB_VAC]->On();
			//Sleep(g_MachDat.GetPara(MACH_SJ_TAB_VAC_DELAY));
			SetNextStep(1200);	
		}
		break;

	case 1200:
		{
			/*d_run.pMtrDnPkZ->MoveAbs(g_MachDat.GetPara(MACH_DN_PK_Z_READY_POS));
			d_run.pMtrDnPkZ->WaitStop();*/
			if (!g_AllFlag.m_bDemoMode && !d_run.InBitReady(IN_SJ_TAB_READY))
			{
				g_UserMsgBox.ShowUserMsgBox("刷胶台没有感应到料片！", OK_RED);
				g_AllFlag.m_bStop = TRUE;
				SetNextStep(9999);
			}


			g_AllFlag.m_bDnSjTabReady = TRUE;
			m_pClaw->bClawReady = FALSE;
			g_AllFlag.m_bDnSjOk = FALSE;
			g_InsData1.m_bInspectOk = FALSE;
			g_AllFlag.m_iDnSjTimes = 0;

			LogToMain("料槽取料完成!");

			if (!PkClawUpDown(FALSE))// 取料爪气缸复位
			{
				g_UserMsgBox.ShowUserMsgBox("A#取料完成后，取料爪没有上升到位！", OK_RED);
				g_AllFlag.m_bStop = TRUE;
				SetNextStep(9999);
				break;
			}

			m_pClaw->pMtrClawX->MoveAbs(g_MachDat.GetPara(MACH_PRPE_INS_PK_Y_POS));
			m_pClaw->pMtrClawX->WaitStop();

			if (g_AllFlag.m_bSingleDnPk || g_AllFlag.m_bStop)
			{
				SetNextStep(9999);
				break;
			}
			SetNextStep(2000);
		}
		break;		

	case 2000:
		{
			d_run.pMtrDnSjTabX->MoveAbs(g_MachDat.GetPara(MACH_DN_SJTAB_SJ_X_POS));
			//if (!d_run.pOutBit[OUT_SJ_TAB_VAC]->Get())
			//{
			//	Sleep(g_MachDat.GetPara(MACH_SJ_TAB_VAC_DELAY));
			//	d_run.pOutBit[OUT_SJ_TAB_VAC]->On();
			//}
			d_run.pMtrDnSjTabX->WaitStop();
			d_run.pMtrDnSjTabY->MoveAbs(g_MachDat.GetPara(MACH_DN_SJTAB_SJ_Y_POS));
			d_run.pMtrDnSjTabY->WaitStop();

			d_run.pMtrDnSjZ->MoveAbs(g_MachDat.GetPara(MACH_DN_SJ_SJ_Z_POS));
			d_run.pMtrDnSjZ->WaitStop();
			Sleep(g_MachDat.GetPara(MACH_INSPECT1_CCD_VAL));// 相机拍照前延时
			

			if (d_run.pOutBit[OUT_SJ_SYN1]->Get() || d_run.pOutBit[OUT_SJ_SYN2]->Get())
			{
				d_run.pOutBit[OUT_SJ_SYN1]->Off();
				d_run.pOutBit[OUT_SJ_SYN2]->Off();

				
			}

			LogToMain("A#开始刷胶...");
			g_AllFlag.m_iDnSjTimes = 0;
			SetNextStep(2050);
		}
		break;

	case 2050:
		{

		//if (g_MachDat.GetPara(MACH_SJ_MODE) == 0)
		//{
		//	if (g_AllFlag.m_iSjATimes > g_MachDat.GetPara(MACH_WB_A_MAX_TIMES))
		//	{
		//		g_AllFlag.m_bStop = TRUE;
		//		g_UserMsgBox.ShowUserMsgBox("网版A已达到最大寿命，请更换",OK_RED);
		//		SetNextStep(9999);
		//		break;
		//	}
		//}
		//else
		//{
		//	if (g_AllFlag.m_iSjBTimes > g_MachDat.GetPara(MACH_WB_B_MAX_TIMES))
		//	{
		//		g_AllFlag.m_bStop = TRUE;
		//		g_UserMsgBox.ShowUserMsgBox("网版B已达到最大寿命，请更换", OK_RED);
		//		SetNextStep(9999);
		//		break;
		//	}
		//}
			//刷胶胶量计数
			{
				int cnt = g_MachDat.GetPara(MACH_DN_SJ_CUR_TIMES);
				if (cnt>=g_MachDat.GetPara(MACH_DN_SJ_MAX_TIMES))
				{
					Sleep(200);
					if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_UpSolderRunOut, OK_CAN_RED))
					{
						g_AllFlag.m_bStop = TRUE;
						SetNextStep(9999);
						break;
					}
					g_MachDat.SetPara(MACH_DN_SJ_CUR_TIMES,0);
				}
			}
			SetNextStep(2100);
		}
		break;

	case 2100://刷胶Z下至刷胶位
		{
			if (g_AllFlag.m_iDnSjTimes >= g_MachDat.GetPara(MACH_DN_SJ_TIMES))
			{
				SetNextStep(2600);
				break;
			}
			SetNextStep(2200);			
		}
		break;

	case 2200://刷胶次数判断
		{
			if (g_AllFlag.m_bDnCurForSj)
			{
				d_run.pMtrDnSjX->MoveAbs(g_MachDat.GetPara(MACH_DN_SJ_START_X_POS));
			}
			else
			{
				d_run.pMtrDnSjX->MoveAbs(g_MachDat.GetPara(MACH_DN_SJ_END_X_POS));
			}
			d_run.pMtrDnSjX->WaitStop();
			SetNextStep(2300);			
		}
		break;

	case 2300://刷胶气缸1开启
		{
			if (g_AllFlag.m_bDnCurForSj)
			{
				d_run.pOutBit[OUT_SJ_SYN1]->On();
				Sleep(g_MachDat.GetPara(MACH_SJ_SYN1_DELAY));
			}
			else
			{
				d_run.pOutBit[OUT_SJ_SYN2]->On();
				Sleep(g_MachDat.GetPara(MACH_SJ_SYN2_DELAY));
			}
			SetNextStep(2400);		
		}
		break;

	case 2400://气缸1起
		{
			if (g_AllFlag.m_bDnCurForSj)
			{
				d_run.pMtrDnSjX->MoveAbs(g_MachDat.GetPara(MACH_DN_SJ_END_X_POS));
			}
			else
			{
				d_run.pMtrDnSjX->MoveAbs(g_MachDat.GetPara(MACH_DN_SJ_START_X_POS));
			}
			d_run.pMtrDnSjX->WaitStop();
			SetNextStep(2500);
		}
		break;

	case 2500://气缸2 下
		{
			g_AllFlag.m_iDnSjTimes++;

			if (g_AllFlag.m_iDnSjTimes < g_MachDat.GetPara(MACH_DN_SJ_TIMES))
			{
				if (g_AllFlag.m_bDnCurForSj)
				{
					d_run.pOutBit[OUT_SJ_SYN1]->Off();
					Sleep(g_MachDat.GetPara(MACH_SJ_SYN1_DELAY));
				}
				else
				{
					d_run.pOutBit[OUT_SJ_SYN2]->Off();
					Sleep(g_MachDat.GetPara(MACH_SJ_SYN2_DELAY));
				}
			}

			
			{
				int cnt = g_MachDat.GetPara(MACH_DN_SJ_CUR_TIMES);
				cnt+=1;
				g_MachDat.SetPara(MACH_DN_SJ_CUR_TIMES, cnt);
			}
			g_AllFlag.m_bDnCurForSj = !g_AllFlag.m_bDnCurForSj;
			SetNextStep(2100);
		}
		break;

	case 2600: // 刷胶X#结束
		{

			// 速度ID, 脱胶位置, 脱胶高度, 等待时间, 位置
			int iMoveSpeed = g_MachDat.GetPara(MACH_PRPE_SJ_ROLLBACK_SPEED), 
			iRollbackPOs = g_MachDat.GetPara(MACH_PRPE_SJ_ROLLBACK_POS),
			iGoalsPos = g_MachDat.GetPara(MACH_DN_SJ_SJ_Z_POS) - iRollbackPOs,
			iWaitTime = 0, iAtPos = 0;

			if(iMoveSpeed > 0) // 小于0时，不运行脱胶动作
			{
				BOOL  bRet = TRUE;
				CCpuTimer tm;
				tm.Start();
				while (bRet)
				{
					tm.Start();
					iAtPos = d_run.pMtrDnSjZ->GetPos();
					d_run.pMtrDnSjZ->MoveAbs(iAtPos - 20);		// 毎次回退 -20Pulse
					//d_run.pMtrDnSjZ->ConstMove(iAtPos - 20);	// 毎次回退 -20Pulse
					d_run.pMtrDnSjZ->WaitStop();
					iWaitTime  = 100 + 100 * iMoveSpeed;
					Sleep(iWaitTime);							// 根据ID计算等待Z#升起的延时

					//if (iAtPos  ) bRet = FALSE;
					if (iAtPos < iGoalsPos) bRet = FALSE;		// 当前位置小于(刷胶高度 - 脱胶高度)时，退出循环
					if (tm.Getms() > 2 * iWaitTime) bRet = FALSE;	// 超时退出
				}
			}

			// 刷胶Z#到绝对准备位置
			d_run.pMtrDnSjZ->MoveAbs(g_MachDat.GetPara(MACH_DN_SJ_READY_Z_POS));
			d_run.pMtrDnSjZ->WaitStop();	

			g_AllFlag.m_bDnSjOk = TRUE;
			d_run.pMtrDnSjTabY->MoveAbs(g_MachDat.GetPara(MACH_DN_SJTAB_IN_Y_POS));
			d_run.pMtrDnSjTabY->WaitStop();
			d_run.pMtrDnSjTabX->MoveAbs(g_MachDat.GetPara(MACH_DN_SJTAB_IN_X_POS));
			d_run.pMtrDnSjTabX->WaitStop();

			if (g_MachDat.GetPara(MACH_SJ_MODE) == 0)  // 0:刷胶A#网版, 1:刷胶B#网版
			{
				g_AllFlag.m_iSjATimes++;
				g_MachDat.SetPara(MACH_SJ_A_TIMES, g_AllFlag.m_iSjATimes);
			}
			else
			{
				g_AllFlag.m_iSjBTimes++;
				g_MachDat.SetPara(MACH_SJ_B_TIMES, g_AllFlag.m_iSjBTimes);
			}

			LogToMain("刷胶完成...");

			if (g_AllFlag.m_bSingleDnSj)
			{
				SetNextStep(9999);
				break;
			}

			if (g_MachDat.GetPara(MACH_ENABLE_INSPECT))// 等待刷胶台挺稳
			{
				//Sleep(g_MachDat.GetPara(MACH_INSPECT1_CCD_VAL));
			}
			// 下片刷胶检测
			SetNextStep(3000);//SetNextStep(4000);
		}
		break;

	case 3000: //检测
		{	
			g_Log.LogShow("A#刷胶检测step:%d-----------------", 3000);
			// 下片刷胶检测
			/*SetNextStep(4000);
			break;*/
			if (g_AllFlag.m_bStop)
			{
				SetNextStep(9999);
				break;
			}

			// 待优化
			// 在单步使用检测功能，且检测开启时. 如未设置检测点位时, 会直接跳过检测，并重复在刷胶台取料的错误动作
			// 

			if (!g_MachDat.GetPara(MACH_ENABLE_INSPECT) || g_InsData1.m_bInspectOk)
			{
				SetNextStep(4000);
				break;
			} 
			if (g_InsData1.GetPosTotal() <= 0)
			{
				SetNextStep(4000);
				break;
			}
	
			g_InsData1.m_iCurInsNum = 1;

			//m_pClaw->pMtrClawX->MoveAbs(g_MachDat.GetPara(MACH_DN_SJTAB_PK_Y_POS));
			//m_pClaw->pMtrClawX->WaitStop();

			SetNextStep(3050);
		}
		break;

	case 3050:
		{
			if (g_AllFlag.m_bStop)
			{
				SetNextStep(9999);
				break;
			}
			if (g_InsData1.m_iCurInsNum > g_InsData1.GetPosTotal()) //检测完成，去下料位
			{
				g_InsData1.m_bInspectOk = TRUE;
				LogToMain("刷胶检测完成");
				Sleep(g_MachDat.GetPara(MACH_INS_CAM_DELAY));
				CInspectData::m_bInspecting = FALSE;
				if (g_AllFlag.m_bSingleDnSjInspect)
				{
					SetNextStep(9999);
					break;
				}
				SetNextStep(4000);
				break;
			}
			SetNextStep(3100);
		}
		break;

	case 3100:
		{
			int posx,posy;
			g_InsData1.GetPos(g_InsData1.m_iCurInsNum,posx,posy);			
			d_run.pMtrDnSjTabY->MoveAbs(posy);		
			d_run.pMtrDnSjTabY->WaitStop();
			d_run.pMtrDnSjTabX->MoveAbs(posx);
			d_run.pMtrDnSjTabX->WaitStop();
			Sleep(g_MachDat.GetPara(MACH_INSPECT1_CCD_VAL));// 刷胶台停稳延时
			//Sleep(g_MachDat.GetPara(MACH_INS_CAM_DELAY));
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
				if (rts<=0)
				{
					g_Log.LogShow("A#检测相机链接失败");

					Sleep(30);
					int rt=g_UserMsgBox.ShowUserMsgBox("A#刷胶检测相机链接失败", OK_CAN_RED);
					{
						Insp_Close();
						g_AllFlag.m_bStop=TRUE;			
						SetNextStep(9999);
						break;
					}
				}
			}
			else
			{
				if (DataSwapSys(2,SWAPdATA_PROC_START,0)==0) 			
				{
					g_UserMsgBox.ShowUserMsgBox("相机检测软件没有开启运行!",OK_RED);
					g_AllFlag.m_bStop = TRUE;
					SetNextStep(9999);
					break;
				}

				DataSwapSys(1,SWAPdATA_CCD1_STS,0);
				DataSwapSys(1,SWAPdATA_CCD2_STS,0);
				DataSwapSys(1,SWAPdATA_CCD1_FRST,1);
				DataSwapSys(1,SWAPdATA_CCD1_LAST,1);	
				DataSwapSys(1,SWAPdATA_CCD1_START,1);
				DataSwapSys(1,SWAPdATA_CCD2_FRST,1);
				DataSwapSys(1,SWAPdATA_CCD2_LAST,1);	
				DataSwapSys(1,SWAPdATA_CCD2_START,1);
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
			if (g_Net_Insp_Mode==1)
			{

			}
			else
			{
				if (DataSwapSys(2, SWAPdATA_CCD1_START, 0) == 1)
				{
					Sleep(10);
					break;
				}
				if (DataSwapSys(2,SWAPdATA_CCD1_STS,0)==1)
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
				if ((DataSwapSys(2,SWAPdATA_CCD1_STS,0) == 0) && (DataSwapSys(2, SWAPdATA_CCD2_STS, 0) == 0))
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
				int cam1 = 1, cam2 = 1, cam3 = 0, cam4 = 0, nRetStatus = 0;
				Sleep(30);
				Insp_SetStart(cam1,cam2,cam3,cam4);
				Insp_WaitRlt(cam1,cam2,cam3,cam4);
				Sleep(30);
				cam1=0,cam2=0,cam3=0,cam4=0,nRetStatus =0;
				int nRet = Insp_GetRlt(cam1,cam2,cam3,cam4,nRetStatus);
				Insp_Close();
				if(nRetStatus==0  || nRetStatus == 2)
				{
					Sleep(300);
					int rt =g_UserMsgBox.ShowUserMsgBox(MSG_UpGInspectFailed,OK_CAN_RED);
					if (rt!=IDOK)
					{
						g_AllFlag.m_bStop = TRUE;
						SetNextStep(9999);
						break;
					}
				}

				if (nRet && cam1 == 1&& cam2 == 1)
				{
					g_Log.LogShow("1和2相机OK");
				}
				else
				{
					CString  str;
					if (cam1 !=1)
					{
						str = "相机1 NG ";
					}

					if (cam2 != 1)
					{
						str += "相机2 NG";
					}

					if (!g_AllFlag.m_bDemoMode)
					{
						int rtn = g_UserMsgBox.ShowUserMsgBox(str,OK_CAN_RED);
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
				int rt1 = DataSwapSys(2,SWAPdATA_CCD1_RLT,0);
				int rt2 = DataSwapSys(2,SWAPdATA_CCD2_RLT,0);
				
				if (rt1==0 || rt2 == 0)
				{
					CString str;
					if (rt1 == 0)
					{
						str = "相机1 NG ";
					}
					if (rt2 == 0)
					{
						str += "相机2 NG ";
					}
					if (!g_AllFlag.m_bDemoMode)
					{
						int rtn = g_UserMsgBox.ShowUserMsgBox(str,OK_CAN_RED);
						if (rtn != IDOK)
						{
							CInspectData::m_bInspecting = FALSE;
							g_InsData1.m_iCurInsNum = 1;
							g_AllFlag.m_bStop = TRUE;
							SetNextStep(9999);
							break;
						}
						d_run.LED_Green();
					}
				}
			}
			CInspectData::m_bInspecting = FALSE;
			g_InsData1.m_iCurInsNum++; //当前位置检测OK
			SetNextStep(3050);
		}
		break;

	case 4000:
		{
			m_pClaw->pMtrClawX->WaitStop();
			m_pClaw->pMtrClawX->MoveAbs(g_MachDat.GetPara(MACH_DN_SJTAB_PUT_Y_POS));	
			d_run.pMtrDnSjTabY->MoveAbs(g_MachDat.GetPara(MACH_DN_SJTAB_IN_Y_POS));
			d_run.pMtrDnSjTabX->MoveAbs(g_MachDat.GetPara(MACH_DN_SJTAB_IN_X_POS));
			d_run.pMtrDnSjTabX->WaitStop();
			m_pClaw->pMtrClawX->WaitStop();
			d_run.pMtrDnSjTabY->WaitStop();
			SetNextStep(4100);
		}
		break;

	case 4100:// 从刷胶台取料
		{
			/*d_run.pMtrDnPkZ->MoveAbs(g_MachDat.GetPara(MACH_DN_SJTAB_GET_Z_POS));
			d_run.pMtrDnPkZ->WaitStop();*/
			PkClawUpDown(TRUE);
			//d_run.pOutBit[OUT_SJ_TAB_VAC]->Off();
			m_pClaw->ClawVacCtrl(TRUE);
			//d_run.pOutBit[OUT_PK_CLAW_VAC]->On();
			Sleep(g_MachDat.GetPara(MACH_PK_VAC_DELAY));

			/*d_run.pMtrDnPkZ->MoveAbs(g_MachDat.GetPara(MACH_DN_PK_Z_READY_POS));
			d_run.pMtrDnPkZ->WaitStop();*/
			if (!PkClawUpDown(FALSE))// 取料爪气缸复位
			{
				m_pClaw->ClawVacCtrl(FALSE);
				//d_run.pOutBit[OUT_SJ_TAB_VAC]->Off();
				g_UserMsgBox.ShowUserMsgBox("A#取料爪从刷胶台取料后没有上升到位！", OK_RED);
				g_AllFlag.m_bStop = TRUE;
				SetNextStep(9999);
				break;
			}
			SetNextStep(4200);
		}
		break;

	case 4200:
		{
			if (!g_AllFlag.m_bDemoMode && !d_run.InBitReady(m_pClaw->pInBitVac))
			{
					m_pClaw->bClawReady = FALSE;
					m_pClaw->ClawVacCtrl(FALSE);
					//d_run.pOutBit[OUT_SJ_TAB_VAC]->Off();
					//d_run.pOutBit[OUT_PK_CLAW_VAC]->Off();
					g_UserMsgBox.ShowUserMsgBox("从刷胶台取料失败！",OK_RED);
					g_AllFlag.m_bStop = TRUE;
					SetNextStep(9999);
					break;
			}

			g_AllFlag.m_bDnSjTabReady = FALSE;
			m_pClaw->bClawReady = TRUE;

			m_pClaw->pMtrClawX->MoveAbs(g_MachDat.GetPara(MACH_DN_BDTAB_PUT_Y_POS));
			m_pClaw->pMtrClawX->WaitStop();

			if (!g_AllFlag.m_bDemoMode && !d_run.InBitReady(m_pClaw->pInBitVac))
			{
				m_pClaw->bClawReady = FALSE;
				m_pClaw->ClawVacCtrl(FALSE);
				g_UserMsgBox.ShowUserMsgBox("刷胶台取料掉料！", OK_RED);
				g_AllFlag.m_bStop = TRUE;
				SetNextStep(9999);
				break;
			}

			LogToMain("A#刷胶台取料完成");
			if (g_AllFlag.m_bSingleSjTabOut || g_AllFlag.m_bStop)
			{
				SetNextStep(9999);
				break;
			}
			SetNextStep(5000);
		}
		break;

	case 5000:
		{
			if (g_AllFlag.m_bStop)
			{
				SetNextStep(9999);
				break;
			}

			if (g_AutoDbDb_A.m_eBdTabPos == eInPos && g_AllFlag.m_bDnSjOk && m_pClaw->bClawReady)
			{
				SetNextStep(5100);
			}
		}
		break;

	case 5100:
		{
			if (!g_AllFlag.m_bDemoMode && !d_run.InBitReady(m_pClaw->pInBitVac))
			{
				m_pClaw->bClawReady = FALSE;
				g_UserMsgBox.ShowUserMsgBox(MSG_UpPkOutDrop, OK_RED);
				g_AllFlag.m_bStop = TRUE;
				SetNextStep(9999);
				break;
			}

			d_run.pMtrWHX->MoveAbs(g_MachDat.GetPara(MACH_BDTAB_INPUT_X));
			d_run.pMtrWHY->MoveAbs(g_MachDat.GetPara(MACH_BDTAB_INPUT_Y));
			
			d_run.pMtrWHX->WaitStop();
			d_run.pMtrWHY->WaitStop();
			Sleep(200);
			SetNextStep(5200);
		}
		break;

	case 5200:
		{
			if (!g_AllFlag.m_bDemoMode && !d_run.InBitReady(m_pClaw->pInBitVac))
			{
				m_pClaw->bClawReady = FALSE;
				g_UserMsgBox.ShowUserMsgBox(MSG_To_WH_Drop_Aterial, OK_RED);
				g_AllFlag.m_bStop = TRUE;
				SetNextStep(9999);
				break;
			}
			SetNextStep(5300);
		}
		break;

	case 5300:
		{
			/*d_run.pMtrDnPkZ->MoveAbs(g_MachDat.GetPara(MACH_DN_BD_PREP_PUT_Z_POS));
			d_run.pMtrDnPkZ->WaitStop();*/
			PkClawUpDown(TRUE);
			m_pClaw->ClawVacCtrl(FALSE);
			//Sleep(g_MachDat.GetPara(MACH_PK_VAC_DELAY));
			/*d_run.pMtrDnPkZ->MoveAbs(g_MachDat.GetPara(MACH_DN_BD_PUT_Z_POS));
			d_run.pMtrDnPkZ->WaitStop();*/
			if (!PkClawUpDown(FALSE))
			{
				g_UserMsgBox.ShowUserMsgBox("A#固晶台上料完成后，取料爪气缸复位失败！", OK_RED);
				g_AllFlag.m_bStop = TRUE;
				SetNextStep(9999);
				break;
			}
			
			//d_run.pMtrDnPkZ->MoveAbs(g_MachDat.GetPara(MACH_DN_PK_Z_READY_POS));
			//d_run.pMtrDnPkZ->WaitStop();

			if (!g_AllFlag.m_bDemoMode && !d_run.InBitReady(IN_BD_TAB1_REDAY))
			{
				m_pClaw->bClawReady = FALSE;
				g_AllFlag.m_bDnSjOk = FALSE;
				g_InsData1.m_bInspectOk = FALSE;
				g_UserMsgBox.ShowUserMsgBox("A#固晶台没有感应到料片", OK_RED);
				g_AllFlag.m_bStop = TRUE;
				SetNextStep(9999);
				break;
			}
			SetNextStep(5400);
		}
		break;

	case 5400:
		{
			g_AutoDbDb_A.m_bBdStripReady = TRUE;
			m_pClaw->bClawReady = FALSE;
			g_AllFlag.m_bDnSjOk = FALSE;
			g_InsData1.m_bInspectOk = FALSE;

			g_AutoDbDb_A.m_bBdOk = FALSE;
			g_AutoDbDb_A.m_nCurGroupBonded = 1;
			g_AutoDbDb_A.m_nCurDieBonded = 1;
			g_AutoDbDb_A.m_nCurFdBonded = 1;
			g_AutoDbDb_A.m_bWHTabToReadyPos = FALSE;

			if (g_ProgDataBd.GetPosTotal() > 0) 
			{
				int x,y;
				g_ProgDataBd.GetPos(1, 1, x, y);
				d_run.pMtrWHX->MoveAbs(x);
				d_run.pMtrWHY->MoveAbs(y);
			}

			Sleep(g_MachDat.GetPara(MACH_BD_TAB_VAC_DELAY));
			d_run.pOutBit[OUT_BD_TAB_VAC]->On();

			LogToMain("A#固晶台上料完成");

			if (g_AutoDbDb_A.m_bSingleBdTabIn || g_AllFlag.m_bStop)
			{
				SetNextStep(9999);
				break;
			}
			SetNextStep(0);
		}
		break;

	case 9999:
		{
			CInspectData::m_bInspecting = FALSE;
			rt = 0;
		}
	}
	return rt ;
}

