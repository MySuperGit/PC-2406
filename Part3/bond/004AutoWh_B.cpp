#include "StdAfx.h"
#include "..\IC_Bond.h"
#include "..\AllWork.h"


CAutoWh_B::CAutoWh_B()
{
	m_id = 4;
	m_strName = "WH-B";

	m_iAlg1RefPosX = 0;
	m_iAlg1RefPosY = 0;
	m_iAlg2RefPosX = 0;
	m_iAlg2RefPosY = 0;
}

CAutoWh_B::~CAutoWh_B()
{

}

int CAutoWh_B::Step()
{
	/*static int iStep = -1;
	if (iStep != m_step)
	{
		iStep = m_step;
		CString str;
		str.Format("CAutoDbWh::Step=%d",m_step);
		g_Log.LogShow(str);
	}*/


	int rt = 1;
	switch (m_step)
	{
	case 0:// 等待固晶可以开始
	{

		if (g_AllFlag.m_bSingleBdAlg_B)
		{
			SetNextStep(100);
			break;
		}

		if (!g_AllFlag.m_bBdStripReady_B || g_AllFlag.m_bBdOk_B || !g_AllFlag.m_bCanBd_B)
		{
			if (g_AllFlag.m_bStop || g_AllFlag.m_bSingleAutoBd_B)
			{
				SetNextStep(9999);
				break;
			}
			Sleep(10);
			break;
		}

		SetNextStep(100);
	}
	break;

	case 100:
	{
		if (g_ProgDataBd_B.m_bEnableFd)
		{
			if (g_AllFlag.CurFdBonded_B > g_ProgDataBd_B.m_iTTFd)
			{
				g_AllFlag.CurDieBonded_B++;
				g_AllFlag.CurFdBonded_B = 1;
			}
		}

		if (g_ProgDataBd_B.IsDisabledPt(g_AllFlag.CurGroupBonded_B, g_AllFlag.CurDieBonded_B))
		{
			g_AllFlag.CurDieBonded_B = 1;
			g_AllFlag.CurGroupBonded_B ++;
			g_AllFlag.m_bBdAlgOk_B = FALSE;
			if (g_AllFlag.CurGroupBonded_B > g_ProgDataBd_B.GetGroupTotal())
			{
				g_AllFlag.m_bBdOk_B = TRUE;
				if (g_AllFlag.m_bSingleAutoBd_B)
				{
					SetNextStep(9999);
					break;
				}
				SetNextStep(0);
				break;
			}
		}

		if (g_MachDat.GetPara(MACH_BD_ALG_MODE_B) == 0)  //不对点
		{
			SetNextStep(3000);
			break;
		}
		else if (g_MachDat.GetPara(MACH_BD_ALG_MODE_B) == 1) //组群对点
		{
			if (!g_AllFlag.m_bBdAlgOk_B || g_AllFlag.m_bSingleBdAlg_B)
			{
				SetNextStep(1000);
				break;
			}
		}
		else  //每次对点
		{
			SetNextStep(2000);
			break;
		}
		SetNextStep(3000);
	}
	break;

	case 1000:  //组群对点
	{
		int AlgPosx1, AlgPosy1;
		g_ProgDataBd_B.GetAlg1(g_AllFlag.CurGroupBonded_B, AlgPosx1, AlgPosy1);
		WHX->MoveAbs(AlgPosx1);
		WHY->MoveAbs(AlgPosy1);
		WaitStopMtr(WHX, 1, FALSE);
		WaitStopMtr(WHY, 1, FALSE);

		SleepExms(g_MachDat.GetPageXPara(MACH_WH_CCD_DELAY,1));
		g_Ins.SoftTrig(eCCD_WH2);
		g_Ins.DoSerach(eCCD_WH2, ePR_ALG1);
		gDlgMainBondWnd->m_pImageView[eCCD_WH2].SetID(eCCD_WH2, ePR_ALG1);
		double score, posx, posy, angle, time;
		g_Ins.GetResult(eCCD_WH2, ePR_ALG1, &score, &posx, &posy, &angle, &time);
		BOOL bFind = TRUE;
		if (score < g_Ins.GetPara(eCCD_WH2, ePR_ALG1, eSCORE) || score < 1)
		{
			bFind = FALSE;
			g_Log.LogShow("固晶台对点1图像识别分数：%d小于设定分数：%d", time, g_Ins.GetPara(eCCD_WH2, ePR_ALG1, eSCORE));
		}
		g_Log.LogShow("固晶台对点1图像识别分数：%.2f,时间：%.2f", score, time);
		if (bFind)
		{
			double ratex = g_Ins.GetParaF(eCCD_WH2, eCAL_RESULT_RX);
			double ratey = g_Ins.GetParaF(eCCD_WH2, eCAL_RESULT_RY);
			double rateXDir = g_Ins.GetParaF(eCCD_WH2, eCAL_RX_DIR) > 0 ? 1.0 : -1.0;
			double rateYDir = g_Ins.GetParaF(eCCD_WH2, eCAL_RY_DIR) > 0 ? 1.0 : -1.0;
			double xx = posx * ratex * rateXDir;
			double yy = posy * ratey * rateYDir;

			m_iAlg1RefPosX = AlgPosx1 + WHX->MmToPulse(xx);
			m_iAlg1RefPosY = AlgPosy1 + WHY->MmToPulse(yy);

			WHX->MoveRelMm(xx);
			WHY->MoveRelMm(yy);
			WaitStopMtr(WHX, 1, FALSE);
			WaitStopMtr(WHY, 1, FALSE);

			SleepExms(g_MachDat.GetPageXPara(MACH_WH_CCD_DELAY,1));
			g_Ins.SoftTrig(eCCD_WH2);
			SleepExms(g_Ins.GetPara(eCCD_WH2, eEXPOUSRE) / 10 + 1);
			SetNextStep(1200);
			break;
		}
		else
		{
			if (g_AllFlag.m_bDemoMode)
			{
				m_iAlg1RefPosX = AlgPosx1;
				m_iAlg1RefPosY = AlgPosy1;
				SetNextStep(1200);
				break;
			}
			SetNextStep(1100);
		}
	}
	break;

	case 1100:
	{
		int rtn = g_UserMsgBox.ShowManualAlgDlg(eCCD_WH2, WHX, WHY);
		if (IDOK == rtn)
		{
			m_iAlg1RefPosX = WHX->GetPos();
			m_iAlg1RefPosY = WHY->GetPos();
			SetNextStep(1200);
		}
		else
		{
			g_AllFlag.m_bStop = TRUE;
			SetNextStep(9999);
			break;
		}
	}
	break;

	case 1200:
	{
		int AlgPosx2, AlgPosy2;
		g_ProgDataBd_B.GetAlg2(g_AllFlag.CurGroupBonded_B, AlgPosx2, AlgPosy2);
		WHX->MoveAbs(AlgPosx2);
		WHY->MoveAbs(AlgPosy2);
		WaitStopMtr(WHX, 1, FALSE);
		WaitStopMtr(WHY, 1, FALSE);
		SleepExms(g_MachDat.GetPageXPara(MACH_WH_CCD_DELAY,1));
		g_Ins.SoftTrig(eCCD_WH2);
		g_Ins.DoSerach(eCCD_WH2, ePR_ALG2);
		gDlgMainBondWnd->m_pImageView[eCCD_WH2].SetID(eCCD_WH2, ePR_ALG2);
		double score, posx, posy, angle, time;
		g_Ins.GetResult(eCCD_WH2, ePR_ALG2, &score, &posx, &posy, &angle, &time);
		BOOL bFind = TRUE;
		if (score < g_Ins.GetPara(eCCD_WH2, ePR_ALG2, eSCORE) || score < 1)
		{
			bFind = FALSE;
			g_Log.LogShow("固晶台对点2图像识别分数：%d小于设定分数：%d", time, g_Ins.GetPara(eCCD_WH2, ePR_ALG2, eSCORE));
		}
		g_Log.LogShow("固晶台对点2图像识别分数：%.2f,时间：%.2f", score, time);
		if (bFind)
		{
			double ratex = g_Ins.GetParaF(eCCD_WH2, eCAL_RESULT_RX);
			double ratey = g_Ins.GetParaF(eCCD_WH2, eCAL_RESULT_RY);
			double rateXDir = g_Ins.GetParaF(eCCD_WH2, eCAL_RX_DIR) > 0 ? 1.0 : -1.0;
			double rateYDir = g_Ins.GetParaF(eCCD_WH2, eCAL_RY_DIR) > 0 ? 1.0 : -1.0;
			double xx = posx * ratex * rateXDir;
			double yy = posy * ratey * rateYDir;

			m_iAlg2RefPosX = AlgPosx2 + WHX->MmToPulse(xx);
			m_iAlg2RefPosY = AlgPosy2 + WHY->MmToPulse(yy);

			WHX->MoveRelMm(xx);
			WHY->MoveRelMm(yy);
			WaitStopMtr(WHX, 1, FALSE);
			WaitStopMtr(WHY, 1, FALSE);
			SleepExms(g_MachDat.GetPageXPara(MACH_WH_CCD_DELAY,1));
			g_Ins.SoftTrig(eCCD_WH2);
			SleepExms(g_Ins.GetPara(eCCD_WH2, eEXPOUSRE) / 10 + 1);
			SetNextStep(1400);
			break;
		}
		else
		{
			if (g_AllFlag.m_bDemoMode)
			{
				m_iAlg2RefPosX = AlgPosx2;
				m_iAlg2RefPosY = AlgPosy2;
				SetNextStep(1400);
				break;
			}
			SetNextStep(1300);
		}
	}
	break;

	case 1300:
	{
		int rtn = g_UserMsgBox.ShowManualAlgDlg(eCCD_WH2, WHX, WHY);
		if (IDOK == rtn)
		{
			m_iAlg2RefPosX = WHX->GetPos();
			m_iAlg2RefPosY = WHY->GetPos();
			SetNextStep(1400);
		}
		else
		{
			g_AllFlag.m_bStop = TRUE;
			SetNextStep(9999);
			break;
		}
	}
	break;

	case 1400: //固晶台对点结束
	{
		g_ProgDataBd_B.SetRefAlg(g_AllFlag.CurGroupBonded_B, m_iAlg1RefPosX, m_iAlg1RefPosY, m_iAlg2RefPosX, m_iAlg2RefPosY);

		g_AllFlag.m_bBdAlgOk_B = TRUE;

		if (g_AllFlag.m_bSingleBdAlg_B)
		{
			SetNextStep(9999);
			break;
		}
		SetNextStep(3000);
		break;
	}
	break;

	case 2000: //单次校正
	{
		g_ProgDataBd_B.GetPos(g_AllFlag.CurGroupBonded_B, g_AllFlag.CurDieBonded_B, m_iCurPosX, m_iCurPosY);
		double mmx, mmy;
		int Fdx = 0, Fdy = 0;
		if (g_ProgDataBd_B.m_bEnableFd)
		{
			g_ProgDataBd_B.GetFdPos(g_AllFlag.CurFdBonded_B, mmx, mmy);
			Fdx = WHX->MmToPulse(mmx);
			Fdy = WHY->MmToPulse(mmy);
		}
		m_iCurPosX += Fdx;
		m_iCurPosY += Fdy;

		WHX->MoveAbs(m_iCurPosX);
		WHY->MoveAbs(m_iCurPosY);
		WaitStopMtr(WHX, 1, FALSE);
		WaitStopMtr(WHY, 1, FALSE);
		SleepExms(g_MachDat.GetPageXPara(MACH_WH_CCD_DELAY,1));
		g_Ins.SoftTrig(eCCD_WH2);
		g_Ins.DoSerach(eCCD_WH2, ePR_PT);
		gDlgMainBondWnd->m_pImageView[eCCD_WH2].SetID(eCCD_WH2, ePR_PT);
		double score, posx, posy, angle, time;
		g_Ins.GetResult(eCCD_WH2, ePR_PT, &score, &posx, &posy, &angle, &time);
		BOOL bFind = TRUE;
		if (score < g_Ins.GetPara(eCCD_WH2, ePR_PT, eSCORE) || score < 1)
		{
			bFind = FALSE;
			g_Log.LogShow("固晶台对点1图像识别分数：%d小于设定分数：%d", time, g_Ins.GetPara(eCCD_WH2, ePR_ALG1, eSCORE));
		}
		//g_Log.LogShow("固晶台对点1图像识别分数：%.2f,时间：%.2f", score, time);
		if (bFind)
		{
			double ratex = g_Ins.GetParaF(eCCD_WH2, eCAL_RESULT_RX);
			double ratey = g_Ins.GetParaF(eCCD_WH2, eCAL_RESULT_RY);
			double rateXDir = g_Ins.GetParaF(eCCD_WH2, eCAL_RX_DIR) > 0 ? 1.0 : -1.0;
			double rateYDir = g_Ins.GetParaF(eCCD_WH2, eCAL_RY_DIR) > 0 ? 1.0 : -1.0;
			double xx = posx * ratex * rateXDir;
			double yy = posy * ratey * rateYDir;
			int posxx = WHX->MmToPulse(xx);
			int posyy = WHY->MmToPulse(yy);
			WHX->MoveAbs(m_iCurPosX + posxx + g_ProgDataBd_B.m_iBdOffX);
			WHY->MoveAbs(m_iCurPosY + posyy + g_ProgDataBd_B.m_iBdOffY);
			WaitStopMtr(WHX, 1, FALSE);
			WaitStopMtr(WHY, 1, FALSE);
			SleepExms(g_MachDat.GetPageXPara(MACH_WH_CCD_DELAY,1));
			g_Ins.SoftTrig(eCCD_WH2);
			SleepExms(g_Ins.GetPara(eCCD_WH2, eEXPOUSRE) / 10 + 1);
			SetNextStep(4000);
			break;
		}
		else
		{
			if (g_AllFlag.m_bDemoMode)
			{
				SetNextStep(2200);
				break;
			}
			SetNextStep(2100);
		}
	}
	break;

	case 2100:
	{
		int rtn = g_UserMsgBox.ShowManualAlgDlg(eCCD_WH2, WHX, WHY);
		if (IDOK == rtn)
		{
			WHX->MoveRel(g_ProgDataBd_B.m_iBdOffX);
			WHY->MoveRel(g_ProgDataBd_B.m_iBdOffY);
			WaitStopMtr(WHX, 1, FALSE);
			WaitStopMtr(WHY, 1, FALSE);
			SetNextStep(4000);
		}
		else
		{
			g_AllFlag.m_bStop = TRUE;
			SetNextStep(9999);
			break;
		}
	}
	break;

	case 3000:  //不对点或者组群对点，到固晶位
	{
		g_AllFlag.m_bWHTabToReadyPos_B = FALSE; //固晶台准备好置0
		if (g_MachDat.GetPara(MACH_BD_ALG_MODE_B) == 1) //组群对点
		{
			g_ProgDataBd_B.GetAdjPos(g_AllFlag.CurGroupBonded_B, g_AllFlag.CurDieBonded_B, m_iCurPosX, m_iCurPosY);
		}
		else
		{
			g_ProgDataBd_B.GetPos(g_AllFlag.CurGroupBonded_B, g_AllFlag.CurDieBonded_B, m_iCurPosX, m_iCurPosY);
		}

		double mmx, mmy;
		int Fdx = 0, Fdy = 0;
		if (g_ProgDataBd_B.m_bEnableFd)
		{
			g_ProgDataBd_B.GetFdPos(g_AllFlag.CurFdBonded_B, mmx, mmy);
			Fdx = WHX->MmToPulse(mmx);
			Fdy = WHY->MmToPulse(mmy);
		}
		m_iCurPosX += Fdx + g_ProgDataBd_B.m_iBdOffX;
		m_iCurPosY += Fdy + g_ProgDataBd_B.m_iBdOffY;

		WHX->ChangePosMove(m_iCurPosX);
		WHY->ChangePosMove(m_iCurPosY);
		WaitStopMtr(WHX, 1, FALSE);
		WaitStopMtr(WHY, 1, FALSE);

		if (g_AllFlag.CurGroupBonded_B == 1 && g_AllFlag.CurDieBonded_B == 1)
		{
			SleepExms(10);
		}
		SetNextStep(4000);
	}
	break;

	case 4000: //到固晶中心位置了，可以下来固晶了
	{
		g_AllFlag.m_bWHTabToReadyPos_B = TRUE;
		if (g_AllFlag.m_bSingleBdAlg_B || (g_AllFlag.m_bSingleAutoBd_B && g_AllFlag.m_bBdOk_B))
		{
			SetNextStep(9999);
			break;
		}
		SetNextStep(4100);
	}
	break;

	case 4100:
	{
		if (g_AllFlag.m_bStop && !g_AllFlag.m_bBdClawPkReady_B)
		{
			SetNextStep(9999);
			break;
		}
		if (g_AllFlag.m_bSingleAutoBd_B && g_AllFlag.m_bBdOk_B)
		{
			SetNextStep(9999);
			break;
		}

		if (g_AllFlag.m_bWHTabToReadyPos_B) //晶片抓走以后, 摆臂过了预固位置
		{
			SleepExms(1, TRUE);
			break;
		}

		SetNextStep(4200);
	}
	break;

	case 4200://固好的芯片拍张照显示出来
	{
		//不是每次对点，要给固好的芯片拍张照显示出来
		if (g_MachDat.GetPara(MACH_BD_ALG_MODE_B) != 2)
		{
			g_Ins.SoftTrig(eCCD_WH2);
			g_Ins.WaitImageOk(eCCD_WH2);// 等待拍照完成
			//SleepExms(g_MachDat.GetPageXPara(MACH_BA_BOND_POST_DELAY, 1), TRUE);
		}

		if (g_AllFlag.m_bSingleStepBd_B || g_AllFlag.m_bSingleBd_B || g_AllFlag.m_bStop)
		{
			SetNextStep(9999);
			break;
		}
		SetNextStep(0);
	}
	break;

	//	//换料
	//case 6000:
	//	{
	//		d_run.pMtrWHX->MoveAbs(g_MachDat.GetPara(MACH_BDTAB_INPUT_X));
	//		d_run.pMtrWHY->MoveAbs(g_MachDat.GetPara(MACH_BDTAB_INPUT_Y));
	//		d_run.pMtrWHX->WaitStop();
	//		d_run.pMtrWHY->WaitStop();
	//		if (IDOK == g_UserMsgBox.ShowUserMsgBox("请更换固晶台料盘",OK_CAN_RED))
	//		{
	//			g_AllFlag.m_bBdTabReady = TRUE;
	//			g_AllFlag.CurGroupBonded = 1;
	//			g_AllFlag.CurDieBonded = 1;
	//			g_AllFlag.CurFdBonded = 1;
	//			g_AllFlag.m_bBdOk = FALSE;
	//			SetNextStep(0);
	//		}
	//		else
	//		{
	//			g_AllFlag.m_bStop = TRUE;
	//			SetNextStep(9999);
	//			break;
	//		}
	//	}
	//	break;

	case 9999:
	{
		rt = 0;
	}
	}
	return rt;
}
