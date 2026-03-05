#include "StdAfx.h"
#include "..\Ic_Bond.h"
#include "AllWork.h"
#include "sdata.h"


CAutoRc::CAutoRc()
{
	m_id = 13;
	m_strName = "贴跳线";
}

CAutoRc::~CAutoRc(){}

DWORD g_dTime = 0;

BOOL CAutoRc::RcBdLockUpDown(BOOL bDwon)
{
	if (!d_run.OutBitIsValid(OUT_BD_RC_LOC_SYN)) return TRUE;
	
	if (!bDwon)
	{
		if (!d_run.pInBit[IN_BD_RC_LOC_TOP]->Get()) //复位信号读取失败
		{
			d_run.pOutBit[OUT_BD_RC_LOC_SYN]->Off();
			Sleep(g_MachDat.GetPara(MACH_BDRC_SYN_LOC_DELAY));
			if (!d_run.pInBit[IN_BD_RC_LOC_TOP]->Get()) return FALSE;
		}
	}
	else
	{
		d_run.pOutBit[OUT_BD_RC_LOC_SYN]->On();
		Sleep(g_MachDat.GetPara(MACH_PK_SYN_DELAY));
	}
	return TRUE;
}


int CAutoRc::Step()
{
	int rt = 1;
	//g_Log.LogShow2(_T("贴跳线Step=%d"), m_step);

	switch (m_step)
	{
	case 0:
	{
		//RcBdLockUpDown(FALSE);
		//d_run.pMtrPkRcZ->MoveAbs(g_MachDat.GetPara(MACH_PK_RC_READY_Z_POS));
		//d_run.pMtrPkRcZ->WaitStop();
		//if (g_MachDat.GetPara(MACH_BDRC_ENABLE_ENC))
		//{
		//	SleepExms(100);
		//	if (d_run.pMtrPkRcZ->CheckPosError(1000))
		//	{
		//		g_AllFlag.m_bStop = TRUE;
		//		g_UserMsgBox.ShowUserMsgBox("贴跳线Z编码器偏差过大");
		//		SetNextStep(9999);
		//		break;
		//	}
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

		if(g_MachDat.GetPara(MACH_JUMP_RC))
		{
			g_AllFlag.m_bBdRcOk = TRUE;
			if (g_AllFlag.m_bContRc || g_AllFlag.m_bSingleRc || g_AllFlag.m_bSingleStepRc)
			{
				SetNextStep(9999);
				break;
			}
			Sleep(10);
			break;
		}

		if (!g_AllFlag.m_bRcTabReady || g_AllFlag.m_bBdRcOk)// 跳线台没料 || 跳线已完成
		{
			Sleep(30);
			break;
		}
		//if (g_AllFlag.m_bPkRcReady)// 吸跳线完成
		//{
		//	SetNextStep(1000);
		//	break;
		//}

		SetNextStep(1000);
	}
	break;
	/*
	case 200:
	{
		if (g_AllFlag.m_iCurBdRcPt > g_ProgBdRc.GetPosTotal() || g_AllFlag.m_iCurBdRcGrp > g_ProgBdRc.GetGroupTotal())
		{
			g_AllFlag.m_iCurBdRcGrp++;
			g_AllFlag.m_iCurBdRcPt = 1;
			if (g_AllFlag.m_iCurBdRcGrp > g_ProgBdRc.GetGroupTotal())
			{
				g_AllFlag.m_iCurBdRcGrp = g_ProgBdRc.GetGroupTotal() + 1;

				// 贴完一个料片后，回到准备位置
				d_run.pMtrPkRcY->MoveAbs(g_MachDat.GetPara(MACH_RC_CLEAR_Y_POS));
				d_run.pMtrPkRcY->WaitStop();

				g_AllFlag.m_bBdRcOk = TRUE;

				if (g_AllFlag.m_bContRc || g_AllFlag.m_bSingleRc || g_AllFlag.m_bSingleStepRc)
				{
					SetNextStep(9999);
					break;
				}
			}
		}

		g_Log.LogShow2("贴跳线 组群= %d,点位= %d", g_AllFlag.m_iCurBdRcGrp, g_AllFlag.m_iCurBdRcPt);


		SetNextStep(210);
	}
	break;

	case 210:
	{
		if (g_AllFlag.m_bStop)
		{
			SetNextStep(9999);
			break;
		}
		if (g_AllFlag.m_bRcTabReady && !g_AllFlag.m_bBdRcOk)
		{
			SetNextStep(220);
		}
	}
	break;

	case 220:
	{
		// 到吸跳线位置
		d_run.pMtrPkRcY->MoveAbs(g_MachDat.GetPara(MACH_RC_PK_Y_POS));
		d_run.pMtrPkRcY->WaitStop();
		

		//SleepExms(g_MachDat.GetPara(MACH_PK_RC_Y_MTR_DELAY));

		if (g_MachDat.GetPara(MACH_BDRC_ENABLE_ENC))
		{
			SleepExms(100);
			if (d_run.pMtrPkRcY->CheckPosError(1000))
			{
				g_AllFlag.m_bStop = TRUE;
				g_UserMsgBox.ShowUserMsgBox("贴跳线取放头Y编码器偏差过大");
				SetNextStep(9999);
				break;
			}
		}


		if (g_AllFlag.m_bSingleStepRc)
		{
			if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox("单步贴跳线中...", OK_CAN_YEW))
			{
				g_AllFlag.m_bStop = TRUE;
				SetNextStep(9999);
				break;
			}
		}
		SetNextStep(300);
	}
	break;

	case 300:
	{
		if (g_AllFlag.m_bStop)
		{
			SetNextStep(9999);
			break;
		}
		if (!g_AllFlag.m_bRcTabReady || g_AllFlag.m_bBdRcOk)// 等待跳线台装备OK
		{
			break;
		}

		if (g_AllFlag.m_bCutRcTabOk)// 等待切线台装备完成
		{
			SetNextStep(400);
			break;
		}
	}
	break;

	case 400:
	{
			// 到吸跳线高度
			d_run.pMtrPkRcZ->MoveAbs(g_MachDat.GetPara(MACH_RC_PK_Z_POS));
			d_run.pMtrPkRcZ->WaitStop();
			//SleepExms(g_MachDat.GetPara(MACH_PK_RC_Z_MTR_DELAY));

			if (g_MachDat.GetPara(MACH_BDRC_ENABLE_ENC))
			{
				SleepExms(100);
				if (d_run.pMtrPkRcZ->CheckPosError(1000))
				{
					g_AllFlag.m_bStop = TRUE;
					g_UserMsgBox.ShowUserMsgBox("贴跳线Z编码器偏差过大");
					SetNextStep(9999);
					break;
				}
			}

			if (g_AllFlag.m_bSingleStepRc)
			{
				if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox("单步贴跳线中...", OK_CAN_YEW))
				{
					d_run.pMtrPkRcZ->MoveAbs(g_MachDat.GetPara(MACH_PK_RC_READY_Z_POS));
					d_run.pMtrPkRcZ->WaitStop();
					g_AllFlag.m_bStop = TRUE;
					SetNextStep(9999);
					break;
				}
			}
			// 打开吸头真空并延时
			d_run.pOutBit[OUT_PK_RC_VAC1]->On();
			d_run.pOutBit[OUT_PK_RC_VAC2]->On();
			

			// 开始冲切
			d_run.pMtrCutRcZ->MoveAbs(g_MachDat.GetPara(MACH_CUT_RC_CUT_Z_POS), g_MachDat.GetPara(MACH_CUT_SPD));
			d_run.pMtrCutRcZ->WaitStop();

			// 等待真空并延时完成
			SleepExms(g_MachDat.GetPara(MACH_PK_VAC_DELAY));

			if (g_MachDat.GetPara(MACH_BDRC_ENABLE_ENC))
			{
				SleepExms(100);
				if (d_run.pMtrCutRcZ->CheckPosError(1000))
				{
					g_AllFlag.m_bStop = TRUE;
					g_UserMsgBox.ShowUserMsgBox("切跳线Z编码器偏差过大");
					SetNextStep(9999);
					break;
				}
			}


			if (g_MachDat.GetPara(MACH_ENALBE_RC_SLOW_MODE))
			{
				d_run.pMtrPkRcZ->ConstMove(g_MachDat.GetPara(MACH_RC_BD_PREP_Z_POS), g_MachDat.GetPara(MACH_RC_SLOW_SPD));
				d_run.pMtrPkRcZ->WaitStop();
			}
			d_run.pMtrPkRcZ->MoveAbs(g_MachDat.GetPara(MACH_PK_RC_READY_Z_POS));
			d_run.pMtrPkRcZ->WaitStop();

			if (g_MachDat.GetPara(MACH_BDRC_ENABLE_ENC))
			{
				SleepExms(100);
				if (d_run.pMtrPkRcZ->CheckPosError(1000))
				{
					g_AllFlag.m_bStop = TRUE;
					g_UserMsgBox.ShowUserMsgBox("贴跳线Z编码器偏差过大");
					SetNextStep(9999);
					break;
				}
			}

		if (g_AllFlag.m_bSingleStepRc)
		{
			if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox("单步贴跳线中...", OK_CAN_YEW))
			{
				g_AllFlag.m_bStop = TRUE;
				SetNextStep(9999);
				break;
			}
		}
		SetNextStep(500);
	}
	break;

	case 500:
	{
		if (!g_AllFlag.m_bDemoMode)
		{
			if (!d_run.pInBit[IN_PK_RC_READY1]->Get() || !d_run.pInBit[IN_PK_RC_READY2]->Get())
			{
				SleepExms(200);
				if (!d_run.pInBit[IN_PK_RC_READY1]->Get() || !d_run.pInBit[IN_PK_RC_READY2]->Get())
				{
					if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox("吸跳线漏吸", OK_CAN_RED))
					{
						d_run.pMtrPkRcY->MoveAbs(g_MachDat.GetPara(MACH_RC_CLEAR_Y_POS));
						d_run.pMtrPkRcY->WaitStop();

						d_run.pOutBit[OUT_PK_RC_VAC1]->Off();
						d_run.pOutBit[OUT_PK_RC_VAC2]->Off();
						SleepExms(g_MachDat.GetPara(MACH_PK_VAC_DELAY));
						g_AllFlag.m_bCutRcTabOk = FALSE;
						g_AllFlag.m_bStop = TRUE;
						SetNextStep(9999);
						break;
					}
				}
			}
		}

		SetNextStep(600);
	}
	break;

	case 600:
	{
		if (g_AllFlag.m_bSingleStepRc)
		{
			if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox("单步贴跳线中...", OK_CAN_YEW))
			{
				g_AllFlag.m_bStop = TRUE;
				SetNextStep(9999);
				break;
			}
		}

		d_run.pMtrCutRcZ->MoveAbs(g_MachDat.GetPara(MACH_CUT_RC_PREP_CUT_Z_POS));
		d_run.pMtrCutRcZ->WaitStop();
		//SleepExms(g_MachDat.GetPara(MACH_CUT_RC_Z_MTR_DELAY));

		if (g_MachDat.GetPara(MACH_BDRC_ENABLE_ENC))
		{
			SleepExms(100);
			if (d_run.pMtrCutRcZ->CheckPosError(1000))
			{
				g_AllFlag.m_bStop = TRUE;
				g_UserMsgBox.ShowUserMsgBox("切跳线Z编码器偏差过大");
				SetNextStep(9999);
				break;
			}
		}


		g_AllFlag.m_bPkRcReady = TRUE;

		g_AllFlag.m_bCutRcTabOk = FALSE;

		g_AllFlag.m_iCutCounts++;
		g_MachDat.SetPara(MACH_CUT_TOTAL, g_AllFlag.m_iCutCounts);
		g_AllFlag.m_iCutCycle = g_AllFlag.m_cutCycle.Getms();
		g_AllFlag.m_cutCycle.Start();

	
		if (g_AllFlag.m_iCutCounts >= g_MachDat.GetPara(MACH_CUT_LIMIT))
		{
			g_UserMsgBox.ShowUserMsgBox("磨具裁切次数已达到上限!", OK_RED);
			g_AllFlag.m_bStop = TRUE;
			SetNextStep(9999);
			break;
		}
		
		
		if (g_AllFlag.m_bSingleStepRc)
		{
			if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox("单步贴跳线中...", OK_CAN_YEW))
			{
				g_AllFlag.m_bStop = TRUE;
				SetNextStep(9999);
				break;
			}
		}
		//d_run.pOutBit[OUT_BD_RC_LOC_SYN]->On();
		SetNextStep(1000);
	}
	break;
	*/
	case 1000:
	{
		if (g_AllFlag.m_bStop)
		{
			SetNextStep(9999);
			break;
		}
		if (g_AllFlag.m_iCurBdRcPt > g_ProgBdRc.GetPosTotal() || g_AllFlag.m_iCurBdRcGrp > g_ProgBdRc.GetGroupTotal())
		{
			g_AllFlag.m_iCurBdRcGrp++;
			g_AllFlag.m_iCurBdRcPt = 1;
			if (g_AllFlag.m_iCurBdRcGrp > g_ProgBdRc.GetGroupTotal())
			{
				g_AllFlag.m_iCurBdRcGrp = g_ProgBdRc.GetGroupTotal() + 1;

				// 贴完一个料片后，回到准备位置
				d_run.pMtrPkRcY->MoveAbs(g_MachDat.GetPara(MACH_RC_CLEAR_Y_POS));
				d_run.pMtrPkRcY->WaitStop();

				g_AllFlag.m_bBdRcOk = TRUE;

				if (g_AllFlag.m_bSingleRc || g_AllFlag.m_bSingleStepRc)
				{
					SetNextStep(9999);
					break;
				}
				SetNextStep(100);
				break;
			}
		}
		SetNextStep(1100);
	}
	break;

	case 1100:
	{
		/*if (!g_AllFlag.m_bDemoMode)
		{
			if (!d_run.pInBit[IN_PK_RC_READY1]->Get() || !d_run.pInBit[IN_PK_RC_READY2]->Get())
			{
				SleepExms(200);
				if (!d_run.pInBit[IN_PK_RC_READY1]->Get() || !d_run.pInBit[IN_PK_RC_READY2]->Get())
				{
					if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox("跳线运输过程中掉料", OK_CAN_RED))
					{
						d_run.pMtrPkRcY->MoveAbs(g_MachDat.GetPara(MACH_RC_CLEAR_Y_POS));
						d_run.pMtrPkRcY->WaitStop();

						d_run.pOutBit[OUT_PK_RC_VAC1]->Off();
						d_run.pOutBit[OUT_PK_RC_VAC2]->Off();
						SleepExms(g_MachDat.GetPara(MACH_PK_VAC_DELAY));

						g_AllFlag.m_bStop = TRUE;
						SetNextStep(9999);
						break;
					}
				}
			}
		}*/

		//d_run.pMtrPkRcY->MoveAbs(g_MachDat.GetPara(MACH_RC_BD_Y_POS));
		int x, y;
		d_run.pMtrRcTabX->WaitStop();
		d_run.pMtrRcTabY->WaitStop();
		d_run.pMtrPkRcY->WaitStop();
		Sleep(10);
		g_ProgBdRc.GetPos(g_AllFlag.m_iCurBdRcGrp, g_AllFlag.m_iCurBdRcPt, x, y);
		d_run.pMtrRcTabX->MoveAbs(x+ g_ProgBdRc.m_iBdOffX);
		d_run.pMtrRcTabY->MoveAbs(y + g_ProgBdRc.m_iBdOffY);
		d_run.pMtrRcTabX->WaitStop();
		d_run.pMtrRcTabY->WaitStop();
		d_run.pMtrPkRcY->WaitStop();

		

		if (g_MachDat.GetPara(MACH_BDRC_ENABLE_ENC))
		{
			SleepExms(100);
			if (d_run.pMtrRcTabX->CheckPosError(1000))
			{
				g_AllFlag.m_bStop = TRUE;
				g_UserMsgBox.ShowUserMsgBox("跳线台X编码器偏差过大");
				SetNextStep(9999);
				break;
			}
			if (d_run.pMtrRcTabY->CheckPosError(1000))
			{
				g_AllFlag.m_bStop = TRUE;
				g_UserMsgBox.ShowUserMsgBox("跳线台Y编码器偏差过大");
				SetNextStep(9999);
				break;
			}
		}


		if (g_AllFlag.m_bSingleStepRc)
		{
			if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox("单步贴跳线中----跳线台移动到贴线位置", OK_CAN_YEW))
			{
				g_AllFlag.m_bStop = TRUE;
				SetNextStep(9999);
				break;
			}
		}

		SetNextStep(1200);
	}
	break;

	case 1200:
	{
		if (g_AllFlag.m_bStop)
		{
			SetNextStep(9999);
			break;
		}

		if (g_AllFlag.m_bPkRcReady)// 吸跳线已完成，去贴跳线
		{
			SetNextStep(1300);
			break;
		}
	}
	break;

	case 1300:
	{
		// 跳线Y到贴跳线
		d_run.pMtrPkRcY->WaitStop();
		d_run.pMtrPkRcY->MoveAbs(g_MachDat.GetPara(MACH_RC_BD_Y_POS));
		d_run.pMtrPkRcY->WaitStop();
	
		if (!g_AllFlag.m_bDemoMode)// 贴跳线前检测漏吸
		{
			if (!d_run.pInBit[IN_PK_RC_READY1]->Get() || !d_run.pInBit[IN_PK_RC_READY2]->Get())
			{
				SleepExms(200);
				if (!d_run.pInBit[IN_PK_RC_READY1]->Get() || !d_run.pInBit[IN_PK_RC_READY2]->Get())
				{
					if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox("跳线运输过程中掉料", OK_CAN_RED))
					{
						d_run.pMtrPkRcY->MoveAbs(g_MachDat.GetPara(MACH_RC_CLEAR_Y_POS));
						d_run.pMtrPkRcY->WaitStop();

						d_run.pOutBit[OUT_PK_RC_VAC1]->Off();
						d_run.pOutBit[OUT_PK_RC_VAC2]->Off();
						SleepExms(g_MachDat.GetPara(MACH_PK_VAC_DELAY));

						g_AllFlag.m_bStop = TRUE;
						SetNextStep(9999);
						break;
					}
				}
			}
		}

		// 跳线头下压
		d_run.pMtrPkRcZ->MoveAbs(g_MachDat.GetPara(MACH_RC_BD_Z_POS));
		d_run.pMtrPkRcZ->WaitStop();
		//SleepExms(g_MachDat.GetPara(MACH_PK_RC_Z_MTR_DELAY));

		// 跳线压料气缸下压
		RcBdLockUpDown(TRUE);

		if (g_MachDat.GetPara(MACH_BDRC_ENABLE_ENC))
		{
			SleepExms(100);
			if (d_run.pMtrPkRcZ->CheckPosError(1000))
			{
				g_AllFlag.m_bStop = TRUE;
				g_UserMsgBox.ShowUserMsgBox("贴跳线Z编码器偏差过大");
				SetNextStep(9999);
				break;
			}
		}


		d_run.pOutBit[OUT_PK_RC_VAC1]->Off();
		d_run.pOutBit[OUT_PK_RC_VAC2]->Off();
		SleepExms(g_MachDat.GetPara(MACH_BDRC_SYN_LOC_DELAY/*MACH_PK_VAC_DELAY*/));// 关真空延时

		if (g_AllFlag.m_bSingleStepRc)
		{
			if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox("单步贴跳线中...", OK_CAN_YEW))
			{
				d_run.pMtrPkRcZ->MoveAbs(g_MachDat.GetPara(MACH_PK_RC_READY_Z_POS));
				d_run.pMtrPkRcZ->WaitStop();
				g_AllFlag.m_bStop = TRUE;
				SetNextStep(9999);
				break;
			}
		}

		// 跳线头复位
		d_run.pMtrPkRcZ->MoveAbs(g_MachDat.GetPara(MACH_PK_RC_READY_Z_POS));
		d_run.pMtrPkRcZ->WaitStop();

		if (g_MachDat.GetPara(MACH_BDRC_ENABLE_ENC))
		{
			SleepExms(100);
			if (d_run.pMtrPkRcZ->CheckPosError(1000))
			{
				g_AllFlag.m_bStop = TRUE;
				g_UserMsgBox.ShowUserMsgBox("贴跳线Z编码器偏差过大");
				SetNextStep(9999);
				break;
			}
		}


		if (g_AllFlag.m_bSingleStepRc)
		{
			if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox("单步贴跳线中...", OK_CAN_YEW))
			{
				g_AllFlag.m_bStop = TRUE;
				SetNextStep(9999);
				break;
			}
		}

		RcBdLockUpDown(FALSE);

		SetNextStep(1400);
	}
	break;

	case 1400:
	{
		
		//d_run.pMtrPkRcY->WaitStop();
		g_AllFlag.m_iCurBdRcPt++;
		//if (g_AllFlag.m_iCurBdRcPt > g_ProgBdRc.GetPosTotal() || g_AllFlag.m_iCurBdRcGrp > g_ProgBdRc.GetGroupTotal())
		//{
		//	g_AllFlag.m_iCurBdRcGrp++;
		//	g_AllFlag.m_iCurBdRcPt = 1;
		//	if (g_AllFlag.m_iCurBdRcGrp > g_ProgBdRc.GetGroupTotal())
		//	{
		//		g_AllFlag.m_iCurBdRcGrp = g_ProgBdRc.GetGroupTotal() + 1;
		//		g_AllFlag.m_bBdRcOk = TRUE;
		//	}
		//}
		
		if (g_AllFlag.m_bSingleStepRc)
		{
			if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox("单步贴跳线中...", OK_CAN_YEW))
			{
				g_AllFlag.m_bStop = TRUE;
				SetNextStep(9999);
				break;
			}
		}

		if (g_MachDat.GetPara(MACH_ENALBE_CLEAR_RC_BLOW))
		{
			d_run.pMtrPkRcY->MoveAbs(g_MachDat.GetPara(MACH_RC_CLEAR_Y_POS));
			d_run.pMtrPkRcY->WaitStop();

			if (g_MachDat.GetPara(MACH_BDRC_ENABLE_ENC))
			{
				SleepExms(100);
				if (d_run.pMtrPkRcY->CheckPosError(1000))
				{
					g_AllFlag.m_bPkRcReady = FALSE;
					g_AllFlag.m_bStop = TRUE;
					g_UserMsgBox.ShowUserMsgBox("贴跳线取放头Y编码器偏差过大");
					SetNextStep(9999);
					break;
				}
			}

			d_run.pOutBit[OUT_PK_RC_BLOW]->On();
			SleepExms(g_MachDat.GetPara(MACH_PK_VAC_DELAY));
			d_run.pOutBit[OUT_PK_RC_BLOW]->Off();
		}

		g_AllFlag.m_bPkRcReady = FALSE;
		//if (g_AllFlag.m_bSingleRc || g_AllFlag.m_bSingleStepRc)
		//{
		//	SetNextStep(9999);
		//	break;
		//}
		//SetNextStep(100);
		
		//SetNextStep(2000); 004未使用跳线检测 240708@YYL
		SetNextStep(3000);
	}
	break;

	case 2000: //跳线检测-----------------------------------------------------------------------------
	{
		d_run.pMtrPkRcY->MoveAbs(g_MachDat.GetPara(MACH_RC_PK_Y_POS));
		g_dTime = GetTickCount();
		if (!g_MachDat.GetPara(MACH_ENABLE_INSPECT3))
		{
			//d_run.pMtrPkRcY->WaitStop();
			SetNextStep(3000);
			break;
		}
		SetNextStep(2100);
	}
	break;
	case 2100:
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
				g_UserMsgBox.ShowUserMsgBox("检测软件未启动", OK_RED);
				g_AllFlag.m_bStop = TRUE;
				SetNextStep(9999);
				break;
			}
		}

		SetNextStep(2200);
	}
	break;
	case 2200:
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
		Sleep(g_MachDat.GetPara(MACH_INSPECT3_CCD_VAL));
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
			if ((DataSwapSys(2, SWAPdATA_CCD3_STS, 0) == 1))
			{
				g_UserMsgBox.ShowUserMsgBox("检测软件正在忙碌！", OK_RED);
				g_AllFlag.m_bStop = TRUE;
				SetNextStep(9999);
				break;
			}
		}
		SetNextStep(2300);
	}
	break;
	case 2300: // 发送开始信号
	{
		/*if (g_AllFlag.m_bStop)
		{
			SetNextStep(9999);
			break;
		}*/
		if (g_Net_Insp_Mode)
		{
		}
		else
		{
			DataSwapSys(1, SWAPdATA_CCD2_STS, 0);

			DataSwapSys(1, SWAPdATA_CCD2_FRST, 1);
			DataSwapSys(1, SWAPdATA_CCD2_LAST, 1);
			DataSwapSys(1, SWAPdATA_CCD2_START, 1);
		}

		SetNextStep(2400);
	}
	break;
	case 2400:
	{
		/*if (g_AllFlag.m_bStop)
		{
			SetNextStep(9999);
			break;
		}*/
		if (g_Net_Insp_Mode)
		{

		}
		else
		{
			if ((DataSwapSys(2, SWAPdATA_CCD2_START, 0) == 1))
			{
				Sleep(10);
				break;
			}
			if (DataSwapSys(2, SWAPdATA_CCD2_STS, 0) == 1)
			{
				Sleep(10);
				break;
			}
		}

		SetNextStep(2500);
	}
	break;
	case 2500:
	{
		/*if (g_AllFlag.m_bStop)
		{
			SetNextStep(9999);
			break;
		}*/
		if (g_Net_Insp_Mode)
		{
			SetNextStep(2600);
		}
		else
		{
			if ((DataSwapSys(2, SWAPdATA_CCD2_STS, 0) == 0))
			{
				SetNextStep(2600);//识别完成
				break;
			}
		}
	}
	break;
	case 2600:
	{
		/*if (g_AllFlag.m_bStop)
		{
			SetNextStep(9999);
			break;
		}*/
		if (g_Net_Insp_Mode)
		{
			int cam1 = 0, cam2 = 1, cam3 = 0, cam4 = 0, rlt = 0;
			Sleep(30);
			Insp_SetStart(cam1, cam2, cam3, cam4);
			Insp_WaitRlt(cam1, cam2, cam3, cam4);
			Sleep(30);
			cam1 = 0, cam2 = 0, cam3 = 0, cam4 = 0, rlt = 0;
			int rt1 = Insp_GetRlt(cam1, cam2, cam3, cam4, rlt);
			Insp_Close();
			if (rlt == 0 || rlt == 2)
			{
				int rt = g_UserMsgBox.ShowUserMsgBox("跳线检测通讯故障！", OK_CAN_RED);
				g_AllFlag.m_bStop = TRUE;
				SetNextStep(9999);
				break;
			}

			if (cam2 == 1)
			{
				//g_Log.LogShow("相机5OK");
			}
			else
			{
				CString  str;
				//if (cam3 != 1)
				{
					str = "相机5 NG ";
				}
				/*if (cam4 != 1)
				{
					str += "相机4 NG";
				}*/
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

			int rt1 = DataSwapSys(2, SWAPdATA_CCD2_RLT, 0);
			//int rt2 = DataSwapSys(2, SWAPdATA_CCD4_RLT, 0);


			if (rt1 == 0)
			{
				sprintf(tmpsStr1, "%s", "相机2 NG");
			}
			/*if (rt2 == 0)
			{
				sprintf(tmpsStr2, "%s", "相机2 NG");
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
			else
			{
				//g_Log.LogShow("跳线检测完成：%d", GetTickCount() - g_dTime);
			}
		}
		
		Sleep(g_MachDat.GetPara(MACH_INS_CAM_DELAY));
		CInspectData::m_bInspecting = FALSE;
		SetNextStep(3000);
	}
	break;
	case 3000:
	{
		if (g_AllFlag.m_iCurBdRcPt > g_ProgBdRc.GetPosTotal() || g_AllFlag.m_iCurBdRcGrp > g_ProgBdRc.GetGroupTotal())
		{
			g_AllFlag.m_iCurBdRcGrp++;
			g_AllFlag.m_iCurBdRcPt = 1;
			if (g_AllFlag.m_iCurBdRcGrp > g_ProgBdRc.GetGroupTotal())
			{
				g_AllFlag.m_iCurBdRcGrp = g_ProgBdRc.GetGroupTotal() + 1;

				g_AllFlag.m_bBdRcOk = TRUE;
				if (g_AllFlag.m_bContRc )
				{
					SetNextStep(9999);
					break;
				}
			}
		}

		if (g_AllFlag.m_bSingleRc || g_AllFlag.m_bSingleStepRc)
		{
			SetNextStep(9999);
			break;
		}
		if (g_AllFlag.m_bContRc)
		{
			SetNextStep(9999);
			break;
		}
		SetNextStep(100);
	}
	break;
	case 9999:
	{
		g_AllFlag.m_bBdRcIsRuning = FALSE;
		if (!g_AllFlag.m_bCutRcIsRuning)// 切跳线没运行
		{
			d_run.pMtrPkRcY->ChangePosMove(g_MachDat.GetPara(MACH_RC_CLEAR_Y_POS));
		}
		CInspectData::m_bInspecting = FALSE;
		rt = 0;
	}
	break;
	}
	return rt;
}