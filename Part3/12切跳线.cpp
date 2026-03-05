#include "StdAfx.h"
#include "..\Ic_Bond.h"
#include "AllWork.h"
#include "sdata.h"

BOOL g_bClipCawIsRnning = FALSE;
UINT ThreadClipClawToStartPos(LPVOID para)
{
	g_bClipCawIsRnning = TRUE;

	CAutoCutRc* pAutoCutRc = (CAutoCutRc*)para;
	if (pAutoCutRc) pAutoCutRc->ClipClawToStartPos(); 

	g_bClipCawIsRnning = FALSE;
	return 0;
}

CAutoCutRc::CAutoCutRc()
{
	m_id = 12;
	m_strName = "切跳线";

	m_bNeedZero = FALSE;
}

CAutoCutRc::~CAutoCutRc() {}

void CAutoCutRc::ClipClawToStartPos()
{
	// 起来
	if (!ClipClawUpDown(FALSE) && g_AllFlag.m_bDemoMode)
	{
		g_AllFlag.m_bStop = TRUE;
		g_UserMsgBox.ShowUserMsgBox("料带送料爪气缸复位失败！", OK_RED);
		SetNextStep(9999);
		return;
	}
	// Y#取起始位置
	d_run.pMtrCutRcY->MoveAbs(g_MachDat.GetPara(MACH_SEND_RC_START_X_POS));
	d_run.pMtrCutRcY->WaitStop();

	SleepExms(100);
	if (d_run.pMtrCutRcY->CheckPosError(1000))
	{
		g_AllFlag.m_bStop = TRUE;
		g_UserMsgBox.ShowUserMsgBox("切跳线X编码器偏差过大");
		SetNextStep(9999);
		return;
	}

	ClipClawUpDown(TRUE);
	if (g_AllFlag.m_bSingleSendRc)
	{
		if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox("单步送跳线", OK_CAN_YEW))
		{
			g_AllFlag.m_bStop = TRUE;
			SetNextStep(9999);
			return;
		}
	}
}

// 送跳线气缸：FALSE: 降(解跳线), TRUE: 升(锁跳线)
BOOL CAutoCutRc::ClipClawUpDown(BOOL bDwon)
{
	if (!bDwon)
	{
		d_run.pOutBit[OUT_CLIP_CLAW_SYN]->Off();
		if (!d_run.pInBit[IN_CLIP_CLAW_TOP]->Get()) //复位信号读取失败
		{
			d_run.pOutBit[OUT_CLIP_CLAW_SYN]->Off();
			Sleep(g_MachDat.GetPara(MACH_PK_SYN_DELAY));
			if (!d_run.pInBit[IN_CLIP_CLAW_TOP]->Get()) return FALSE; 
		}
	}
	else
	{
		d_run.pOutBit[OUT_CLIP_CLAW_SYN]->On();
		Sleep(g_MachDat.GetPara(MACH_PK_SYN_DELAY));
	}
	return TRUE;
}

int CAutoCutRc::Step()
{
	int rt = 1;

	switch (m_step)
	{
	case 0:
	{
		if (g_MachDat.GetPara(MACH_JUMP_RC))
		{
			g_AllFlag.m_bCutRcTabOk = TRUE;
			g_AllFlag.m_bPkRcReady = TRUE;
			if (g_AllFlag.m_bSingleRc || g_AllFlag.m_bSingleStepRc || g_AllFlag.m_bPkRcReady)
			{
				if (g_AllFlag.m_bPkRcReady)
				{
					SetNextStep(9999);
					break;
				}
			}
			SetNextStep(9999);
			break;
		}
		SetNextStep(100);
	}
	break;

	case 100:
	{
		// 跳线台准备好 -- 单步---送跳线
		if (!g_AllFlag.m_bCutRcTabOk || g_AllFlag.m_bSingleSendRc)
		{
			SetNextStep(200);
			break;
		}
		else
		{
			if (!g_AllFlag.m_bPkRcReady)// 吸嘴上没料，去裁切
			{
				SetNextStep(1000);
				break;
			}
		}

		//if (g_AllFlag.m_bContRc && !g_AllFlag.m_bBdRcIsRuning)
		{
			SetNextStep(200);
			break;
		}
	}
	break;

	case 200: // 有跳线带
	{
		g_AllFlag.m_bCutRcTabOk = FALSE;

		if (!g_AllFlag.m_bDemoMode && !d_run.pInBit[IN_CLIP_TRIP_READY]->Get())
		{
			g_AllFlag.m_bStop = TRUE;
			g_UserMsgBox.ShowUserMsgBox("切跳线台没有料！", OK_RED);
			SetNextStep(9999);
			break;
		}
		SetNextStep(300);
	}
	break;

	case 300:// 送跳线, 准备冲切跳线
	{
		int pos = 0;
		//if (g_AllFlag.m_iCutRcTabNum >= (g_MachDat.GetPara(MACH_SEND_RC_NUMS) - 1))
		{
			// 假设手动放跳线时，位置已经对好，气缸锁位跳线
			// 再次把送跳线爪升锁跳线
			ClipClawUpDown(TRUE); 
			// 切跳线Z#下准备位置 -- 松开料带
			d_run.pMtrCutRcZ->MoveAbs(g_MachDat.GetPara(MACH_CUT_RC_READY_Z_POS));
			d_run.pMtrCutRcZ->WaitStop();
			SleepExms(20);

			// 送跳线Y#送跳线 -- 冲切跳线
			d_run.pMtrCutRcY->MoveAbs(g_MachDat.GetPara(MACH_SEND_RC_END_X_POS));
			d_run.pMtrCutRcY->WaitStop();
			SleepExms(20);
			//g_AllFlag.m_iCutRcTabNum++;

			Sleep(200);
			if (!g_AllFlag.m_bDemoMode && d_run.InBitReady(IN_CLIP_POS_READY))
			{
				g_AllFlag.m_bStop = TRUE;
				g_UserMsgBox.ShowUserMsgBox("冲切跳线, 料带定位失败！", OK_RED);
				SetNextStep(9999);
				break;
			}

			// 切跳线Z#上预切高度 -- 固定料带
			d_run.pMtrCutRcZ->MoveAbs(g_MachDat.GetPara(MACH_CUT_RC_PREP_CUT_Z_POS));
			d_run.pMtrCutRcZ->WaitStop();
			SleepExms(20);

			if (!ClipClawUpDown(FALSE) && g_AllFlag.m_bDemoMode)
			{
				g_AllFlag.m_bStop = TRUE;
				g_UserMsgBox.ShowUserMsgBox("送跳线时，跳线带送料爪气缸下位失败！", OK_RED);
				SetNextStep(9999);
				break;
			}

			//// 往前送1个间距
			//pos = g_MachDat.GetPara(MACH_SEND_RC_DIST);
			//d_run.pMtrCutRcY->MoveRel(pos);
			//d_run.pMtrCutRcY->WaitStop();
			//SleepExms(20);
			
			// Z#到预切高度——固定料带
			d_run.pMtrCutRcZ->MoveAbs(g_MachDat.GetPara(MACH_CUT_RC_PREP_CUT_Z_POS));
			d_run.pMtrCutRcZ->WaitStop();
			SleepExms(20);

			// Y#取起始位置
			d_run.pMtrCutRcY->MoveAbs(g_MachDat.GetPara(MACH_SEND_RC_START_X_POS));
			d_run.pMtrCutRcY->WaitStop();

			ClipClawUpDown(TRUE);
			if (g_AllFlag.m_bSingleSendRc)
			{
				//if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox("单步送跳线", OK_CAN_YEW))
				{
					g_AllFlag.m_bStop = TRUE;
					SetNextStep(9999);
					break;
				}
			}
		}
		//else {
		//	g_AllFlag.m_bStop = TRUE;
		//	g_UserMsgBox.ShowUserMsgBox("切跳线“刀具”达使用次数！\n 请更换刀具，或更新使用次数！", OK_RED);
		//	SetNextStep(9999);
		//	break;
		//}



		/*if (g_AllFlag.m_iCutRcTabNum >= (g_MachDat.GetPara(MACH_SEND_RC_NUMS) - 1))
		{
			// 送料爪下压
			ClipClawUpDown(TRUE);
			g_AllFlag.m_iCutRcTabNum = 0;

			// Z#回准备位置——松开料带
			d_run.pMtrCutRcZ->MoveAbs(g_MachDat.GetPara(MACH_CUT_RC_READY_Z_POS));
			d_run.pMtrCutRcZ->WaitStop();
			SleepExms(20);

			// 将料带往前送1个大段-----走2位置的绝对位置
			pos = g_MachDat.GetPara(MACH_SEND_RC_END_X_POS2);
			d_run.pMtrCutRcY->MoveAbs(pos);
			d_run.pMtrCutRcY->WaitStop();
			SleepExms(20);

			// Z#到预切高度——固定料带
			d_run.pMtrCutRcZ->MoveAbs(g_MachDat.GetPara(MACH_CUT_RC_PREP_CUT_Z_POS));
			d_run.pMtrCutRcZ->WaitStop();
			SleepExms(20);

			if (!g_bClipCawIsRnning)
				AfxBeginThread(ThreadClipClawToStartPos, this);
			//
			//// 起来
			//if (!ClipClawUpDown(FALSE) && g_AllFlag.m_bDemoMode)
			//{
			//	g_AllFlag.m_bStop = TRUE;
			//	g_UserMsgBox.ShowUserMsgBox("料带送料爪气缸复位失败！", OK_RED);
			//	SetNextStep(9999);
			//	break;
			//}
			//// Y#取起始位置
			//d_run.pMtrCutRcY->MoveAbs(g_MachDat.GetPara(MACH_SEND_RC_START_X_POS));
			//d_run.pMtrCutRcY->WaitStop();

			//SleepExms(100);
			//if (d_run.pMtrCutRcY->CheckPosError(1000))
			//{
			//	g_AllFlag.m_bStop = TRUE;
			//	g_UserMsgBox.ShowUserMsgBox("切跳线X编码器偏差过大");
			//	SetNextStep(9999);
			//	break;
			//}

			//ClipClawUpDown(TRUE);
			//if (g_AllFlag.m_bSingleSendRc)
			//{
			//	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox("单步送跳线", OK_CAN_YEW))
			//	{
			//		g_AllFlag.m_bStop = TRUE;
			//		SetNextStep(9999);
			//		break;
			//	}
			//}
			//
		}
		else// 往前送1个间距，走相对位置
		{
			ClipClawUpDown(TRUE);

			// 切料Z轴 松开料带
			d_run.pMtrCutRcZ->MoveAbs(g_MachDat.GetPara(MACH_CUT_RC_READY_Z_POS));
			d_run.pMtrCutRcZ->WaitStop();
			SleepExms(20);

			pos = g_MachDat.GetPara(MACH_SEND_RC_DIST);
			g_AllFlag.m_iCutRcTabNum++;
			// 往前送1个间距
			d_run.pMtrCutRcY->MoveRel(pos);
			d_run.pMtrCutRcY->WaitStop();
			SleepExms(20);

			if (!g_AllFlag.m_bDemoMode && d_run.InBitReady(IN_CLIP_POS_READY))
			{
				g_AllFlag.m_bStop = TRUE;
				g_UserMsgBox.ShowUserMsgBox("料带定位失败！", OK_RED);
				SetNextStep(9999);
				break;
			}

			// Z#到预切高度——固定料带
			d_run.pMtrCutRcZ->MoveAbs(g_MachDat.GetPara(MACH_CUT_RC_PREP_CUT_Z_POS));
			d_run.pMtrCutRcZ->WaitStop();
			SleepExms(20);
		}*/

		SetNextStep(400);
	}
	break;

	case 400:
	{
		/*if (!g_AllFlag.m_bDemoMode)
		{
			if (d_run.pInBit[IN_CLIP_POS_READY]->Get())
			{
				SleepExms(200);
				if (d_run.pInBit[IN_CLIP_POS_READY]->Get())
				{
					SleepExms(500);
					if (d_run.pInBit[IN_CLIP_POS_READY]->Get())
					{
						g_AllFlag.m_bStop = TRUE;
						g_UserMsgBox.ShowUserMsgBox("送跳线失败", OK_RED);
						SetNextStep(9999);
						break;
					}
				}
			}
		}*/


		g_AllFlag.m_bCutRcTabOk = TRUE;
		//LogToMain("送跳线完成");

		if (g_AllFlag.m_bSingleSendRc)
		{
			SetNextStep(9999);
			break;
		}

		SetNextStep(1000);
	}
	break;

	case 1000:// 等待可以切料
	{
		if (g_AllFlag.m_bStop)
		{
			SetNextStep(9999);
			break;
		}

		int iCurBdRcGrp = g_AllFlag.m_iCurBdRcGrp;
		if (g_AllFlag.m_iCurBdRcPt > g_ProgBdRc.GetPosTotal() || iCurBdRcGrp > g_ProgBdRc.GetGroupTotal())
		{
			iCurBdRcGrp++;
			if (iCurBdRcGrp > g_ProgBdRc.GetGroupTotal())
			{
				break;
			}
		}

		if (g_AllFlag.m_bRcTabReady && !g_AllFlag.m_bBdRcOk && !g_AllFlag.m_bPkRcReady)
		{
			SetNextStep(1100);
		}
	}
	break;

	case 1100:
	{
		d_run.pMtrPkRcZ->MoveAbs(g_MachDat.GetPara(MACH_PK_RC_READY_Z_POS));// 准备高度
		d_run.pMtrPkRcZ->WaitStop();

		if (g_MachDat.GetPara(MACH_BDRC_ENABLE_ENC))
		{
			SleepExms(50);
			if (d_run.pMtrPkRcZ->CheckPosError(1000))
			{
				g_AllFlag.m_bStop = TRUE;
				g_UserMsgBox.ShowUserMsgBox("贴跳线取放头Z编码器偏差过大");
				SetNextStep(9999);
				break;
			}
		}

		// 到吸跳线位置
		d_run.pMtrPkRcY->WaitStop();
		d_run.pMtrPkRcY->MoveAbs(g_MachDat.GetPara(MACH_RC_PK_Y_POS));
		d_run.pMtrPkRcY->WaitStop();

		//SleepExms(g_MachDat.GetPara(MACH_PK_RC_Y_MTR_DELAY));

		if (g_MachDat.GetPara(MACH_BDRC_ENABLE_ENC))
		{
			SleepExms(50);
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
		SetNextStep(1200);
	}
	break;

	case 1200:// 开始裁切
	{
		// 到吸跳线高度
		d_run.pMtrPkRcZ->MoveAbs(g_MachDat.GetPara(MACH_RC_PK_Z_POS));
		d_run.pMtrPkRcZ->WaitStop();
		//SleepExms(g_MachDat.GetPara(MACH_PK_RC_Z_MTR_DELAY));

		if (g_MachDat.GetPara(MACH_BDRC_ENABLE_ENC))
		{
			SleepExms(50);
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


		// 开始冲切，用冲切速度
		d_run.pMtrCutRcZ->MoveAbs(g_MachDat.GetPara(MACH_CUT_RC_CUT_Z_POS), g_MachDat.GetPara(MACH_CUT_SPD));
		d_run.pMtrCutRcZ->WaitStop();

		// 等待真空并延时完成
		SleepExms(g_MachDat.GetPara(MACH_PK_VAC_DELAY));

		if (g_MachDat.GetPara(MACH_BDRC_ENABLE_ENC))
		{
			SleepExms(50);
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
			d_run.pMtrPkRcZ->ConstMove(g_MachDat.GetPara(MACH_RC_BD_PREP_Z_POS), g_MachDat.GetPara(MACH_RC_SLOW_SPD));// 跳线慢速升起高度
			d_run.pMtrPkRcZ->WaitStop();
		}
		d_run.pMtrPkRcZ->MoveAbs(g_MachDat.GetPara(MACH_PK_RC_READY_Z_POS));// 准备高度
		d_run.pMtrPkRcZ->WaitStop();

		if (g_MachDat.GetPara(MACH_BDRC_ENABLE_ENC))
		{
			SleepExms(50);
			if (d_run.pMtrPkRcZ->CheckPosError(1000))
			{
				g_AllFlag.m_bStop = TRUE;
				g_UserMsgBox.ShowUserMsgBox("贴跳线取放头Z编码器偏差过大");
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

	case 500:// 检测是否漏吸
	{
		if (!g_AllFlag.m_bDemoMode)
		{
			if (!d_run.pInBit[IN_PK_RC_READY1]->Get() || !d_run.pInBit[IN_PK_RC_READY2]->Get())
			{
				SleepExms(200);
				if (!d_run.pInBit[IN_PK_RC_READY1]->Get() || !d_run.pInBit[IN_PK_RC_READY2]->Get())
				{
					if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox("取跳线漏吸,！\n\n按确认后继续放跳线, 按取消退出并清理跳线头!", OK_CAN_RED))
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

	case 600:// 切线已完成
	{
		if (CInspectData::m_bInspecting)
		{
			d_run.pMtrPkRcY->MoveAbs(g_MachDat.GetPara(MACH_RC_READY_Y_POS));
		}
		else
		{
			d_run.pMtrPkRcY->MoveAbs(g_MachDat.GetPara(MACH_RC_BD_Y_POS));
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
		d_run.pMtrCutRcZ->WaitStop();
		d_run.pMtrCutRcZ->MoveAbs(g_MachDat.GetPara(MACH_CUT_RC_READY_Z_POS/*MACH_CUT_RC_PREP_CUT_Z_POS*/));
		d_run.pMtrCutRcZ->WaitStop();
		//SleepExms(g_MachDat.GetPara(MACH_CUT_RC_Z_MTR_DELAY));

		if (g_MachDat.GetPara(MACH_BDRC_ENABLE_ENC))
		{
			SleepExms(50);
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

		//LogToMain("吸跳线完成");

		if (g_AllFlag.m_bSingleSendRc || g_AllFlag.m_bSingleRc || g_AllFlag.m_bSingleStepRc)
		{
			SetNextStep(9999);
			break;
		}

		SetNextStep(100);
	}
	break;
	case 9999:
	{
		g_AllFlag.m_bCutRcIsRuning = FALSE;
		if (!g_AllFlag.m_bBdRcIsRuning)// 贴跳线没运行
		{
			d_run.pMtrPkRcY->ChangePosMove(g_MachDat.GetPara(MACH_RC_CLEAR_Y_POS));
		}

		rt = 0;
	}
	break;
	}
	return rt;
}