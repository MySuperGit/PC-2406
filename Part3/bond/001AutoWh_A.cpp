#include "StdAfx.h"
#include "..\IC_Bond.h"
#include "..\AllWork.h"


CAutoWh_A::CAutoWh_A()
{
	m_id = 1;
	m_strName = "WH-A";

	m_iAlg1RefPosX = 0;
	m_iAlg1RefPosY = 0;
	m_iAlg2RefPosX = 0;
	m_iAlg2RefPosY = 0;
}

CAutoWh_A::~CAutoWh_A()
{

}

int CAutoWh_A::Step()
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

			if (g_AllFlag.m_bSingleBdAlg_A)
			{
				SetNextStep(100);
				break;
			}

			if (!g_AllFlag.m_bBdStripReady_A || g_AllFlag.m_bBdOk_A || !g_AllFlag.m_bCanBd_A)
			{
				if (g_AllFlag.m_bStop || g_AllFlag.m_bSingleAutoBd_A)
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
			if (g_ProgDataBd.m_bEnableFd)
			{
				if (g_AllFlag.CurFdBonded_A > g_ProgDataBd.m_iTTFd)
				{
					g_AllFlag.CurDieBonded_A++;
					g_AllFlag.CurFdBonded_A = 1;
				}
			}

			if (g_ProgDataBd.IsDisabledPt(g_AllFlag.CurGroupBonded_A, g_AllFlag.CurDieBonded_A))
			{
				g_AllFlag.CurDieBonded_A=1;
				g_AllFlag.CurGroupBonded_A++;
				g_AllFlag.m_bBdAlgOk_A = FALSE;
				if (g_AllFlag.CurGroupBonded_A > g_ProgDataBd.GetGroupTotal())
				{
					g_AllFlag.m_bBdOk_A = TRUE;
					if (g_AllFlag.m_bSingleAutoBd_A)
					{
						SetNextStep(9999);
						break;
					}
					SetNextStep(0);
					break;
				}
			}

			if (g_MachDat.GetPara(MACH_BD_ALG_MODE) == 0)  //不对点
			{
				SetNextStep(3000);
				break;
			}
			else if (g_MachDat.GetPara(MACH_BD_ALG_MODE) == 1) //组群对点
			{
				if (!g_AllFlag.m_bBdAlgOk_A ||g_AllFlag.m_bSingleBdAlg_A)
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
			g_ProgDataBd.GetAlg1(g_AllFlag.CurGroupBonded_A,AlgPosx1, AlgPosy1);
			WHX->MoveAbs(AlgPosx1);
			WHY->MoveAbs(AlgPosy1);
			WaitStopMtr(WHX,1,FALSE);
			WaitStopMtr(WHY,1,FALSE);
		
			SleepExms(g_MachDat.GetPara(MACH_WH_CCD_DELAY));			
			g_Ins.SoftTrig(eCCD_WH1);
			g_Ins.DoSerach(eCCD_WH1,ePR_ALG1);
			gDlgMainBondWnd->m_pImageView[eCCD_WH1].SetID(eCCD_WH1, ePR_ALG1);
			double score, posx, posy, angle, time;
			g_Ins.GetResult(eCCD_WH1, ePR_ALG1, &score, &posx, &posy, &angle, &time);
			BOOL bFind = TRUE;
			if (score < g_Ins.GetPara(eCCD_WH1, ePR_ALG1, eSCORE) || score < 1)
			{
				bFind = FALSE;
				g_Log.LogShow("固晶台对点1图像识别分数：%d小于设定分数：%d", time, g_Ins.GetPara(eCCD_WH1, ePR_ALG1, eSCORE));
			}
			g_Log.LogShow("固晶台对点1图像识别分数：%.2f,时间：%.2f", score, time);
			if (bFind)
			{
				double ratex = g_Ins.GetParaF(eCCD_WH1, eCAL_RESULT_RX);
				double ratey = g_Ins.GetParaF(eCCD_WH1, eCAL_RESULT_RY);
				double rateXDir = g_Ins.GetParaF(eCCD_WH1, eCAL_RX_DIR) > 0 ? 1.0 : -1.0;
				double rateYDir = g_Ins.GetParaF(eCCD_WH1, eCAL_RY_DIR) > 0 ? 1.0 : -1.0;
				double xx = posx * ratex * rateXDir;
				double yy = posy * ratey * rateYDir;

				m_iAlg1RefPosX = AlgPosx1 + WHX->MmToPulse(xx);
				m_iAlg1RefPosY = AlgPosy1 + WHY->MmToPulse(yy);

				WHX->MoveRelMm(xx);
				WHY->MoveRelMm(yy);
				WaitStopMtr(WHX,1,FALSE);
				WaitStopMtr(WHY,1,FALSE);

				SleepExms(g_MachDat.GetPara(MACH_WH_CCD_DELAY));
				g_Ins.SoftTrig(eCCD_WH1);	
				SleepExms(g_Ins.GetPara(eCCD_WH1, eEXPOUSRE) / 10+1);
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
			int rtn = g_UserMsgBox.ShowManualAlgDlg(eCCD_WH1, WHX, WHY);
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
			g_ProgDataBd.GetAlg2(g_AllFlag.CurGroupBonded_A,AlgPosx2, AlgPosy2);
			WHX->MoveAbs(AlgPosx2);
			WHY->MoveAbs(AlgPosy2);
			WaitStopMtr(WHX,1,FALSE);
			WaitStopMtr(WHY,1,FALSE);
			SleepExms(g_MachDat.GetPara(MACH_WH_CCD_DELAY));			
			g_Ins.SoftTrig(eCCD_WH1);
			g_Ins.DoSerach(eCCD_WH1,ePR_ALG2);
			gDlgMainBondWnd->m_pImageView[eCCD_WH1].SetID(eCCD_WH1, ePR_ALG2);
			double score, posx, posy, angle, time;
			g_Ins.GetResult(eCCD_WH1, ePR_ALG2, &score, &posx, &posy, &angle, &time);
			BOOL bFind = TRUE;
			if (score < g_Ins.GetPara(eCCD_WH1, ePR_ALG2, eSCORE) || score < 1)
			{
				bFind = FALSE;
				g_Log.LogShow("固晶台对点2图像识别分数：%d小于设定分数：%d", time, g_Ins.GetPara(eCCD_WH1, ePR_ALG2, eSCORE));
			}
			g_Log.LogShow("固晶台对点2图像识别分数：%.2f,时间：%.2f", score, time);
			if (bFind)
			{
				double ratex = g_Ins.GetParaF(eCCD_WH1, eCAL_RESULT_RX);
				double ratey = g_Ins.GetParaF(eCCD_WH1,  eCAL_RESULT_RY);
				double rateXDir = g_Ins.GetParaF(eCCD_WH1, eCAL_RX_DIR) > 0 ? 1.0 : -1.0;
				double rateYDir = g_Ins.GetParaF(eCCD_WH1, eCAL_RY_DIR) > 0 ? 1.0 : -1.0;
				double xx = posx * ratex * rateXDir;
				double yy = posy * ratey * rateYDir;

				m_iAlg2RefPosX = AlgPosx2 + WHX->MmToPulse(xx);
				m_iAlg2RefPosY = AlgPosy2 + WHY->MmToPulse(yy);

				WHX->MoveRelMm(xx);
				WHY->MoveRelMm(yy);
				WaitStopMtr(WHX,1,FALSE);
				WaitStopMtr(WHY,1,FALSE);
				SleepExms(g_MachDat.GetPara(MACH_WH_CCD_DELAY));
				g_Ins.SoftTrig(eCCD_WH1);	
				SleepExms(g_Ins.GetPara(eCCD_WH1, eEXPOUSRE) / 10+1);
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
			int rtn = g_UserMsgBox.ShowManualAlgDlg(eCCD_WH1, WHX, WHY);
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
			g_ProgDataBd.SetRefAlg(g_AllFlag.CurGroupBonded_A, m_iAlg1RefPosX,m_iAlg1RefPosY, m_iAlg2RefPosX,m_iAlg2RefPosY);

			g_AllFlag.m_bBdAlgOk_A = TRUE;

			if (g_AllFlag.m_bSingleBdAlg_A)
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
			g_ProgDataBd.GetPos(g_AllFlag.CurGroupBonded_A,g_AllFlag.CurDieBonded_A,m_iCurPosX,m_iCurPosY);
			double mmx,mmy;
			int Fdx=0,Fdy=0;
			if (g_ProgDataBd.m_bEnableFd)
			{
				g_ProgDataBd.GetFdPos(g_AllFlag.CurFdBonded_A,mmx,mmy);
				Fdx = WHX->MmToPulse(mmx);
				Fdy = WHY->MmToPulse(mmy);
			}
			m_iCurPosX += Fdx;
			m_iCurPosY += Fdy;

			WHX->MoveAbs(m_iCurPosX);
			WHY->MoveAbs(m_iCurPosY);
			WaitStopMtr(WHX,1,FALSE);
			WaitStopMtr(WHY,1,FALSE);
			SleepExms(g_MachDat.GetPara(MACH_WH_CCD_DELAY));			
			g_Ins.SoftTrig(eCCD_WH1);
			g_Ins.DoSerach(eCCD_WH1,ePR_PT);
			gDlgMainBondWnd->m_pImageView[eCCD_WH1].SetID(eCCD_WH1, ePR_PT);
			double score, posx, posy, angle, time;
			g_Ins.GetResult(eCCD_WH1, ePR_PT, &score, &posx, &posy, &angle, &time);
			BOOL bFind = TRUE;
			if (score < g_Ins.GetPara(eCCD_WH1, ePR_PT, eSCORE) || score < 1)
			{
				bFind = FALSE;
				g_Log.LogShow("固晶台对点1图像识别分数：%d小于设定分数：%d", time, g_Ins.GetPara(eCCD_WH1, ePR_ALG1, eSCORE));
			}
			//g_Log.LogShow("固晶台对点1图像识别分数：%.2f,时间：%.2f", score, time);
			if (bFind)
			{
				double ratex = g_Ins.GetParaF(eCCD_WH1, eCAL_RESULT_RX);
				double ratey = g_Ins.GetParaF(eCCD_WH1, eCAL_RESULT_RY);
				double rateXDir = g_Ins.GetParaF(eCCD_WH1, eCAL_RX_DIR) > 0 ? 1.0 : -1.0;
				double rateYDir = g_Ins.GetParaF(eCCD_WH1, eCAL_RY_DIR) > 0 ? 1.0 : -1.0;
				double xx = posx * ratex * rateXDir;
				double yy = posy * ratey * rateYDir;
				int posxx = WHX->MmToPulse(xx);
				int posyy = WHY->MmToPulse(yy);
				WHX->MoveAbs(m_iCurPosX + posxx + g_ProgDataBd.m_iBdOffX);
				WHY->MoveAbs(m_iCurPosY + posyy + g_ProgDataBd.m_iBdOffY);
				WaitStopMtr(WHX,1,FALSE);
				WaitStopMtr(WHY,1,FALSE);
				SleepExms(g_MachDat.GetPara(MACH_WH_CCD_DELAY));
				g_Ins.SoftTrig(eCCD_WH1);	
				SleepExms(g_Ins.GetPara(eCCD_WH1, eEXPOUSRE) / 10+1);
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
			int rtn = g_UserMsgBox.ShowManualAlgDlg(eCCD_WH1, WHX, WHY);
			if (IDOK == rtn)
			{
				WHX->MoveRel( g_ProgDataBd.m_iBdOffX);
				WHY->MoveRel( g_ProgDataBd.m_iBdOffY);
				WaitStopMtr(WHX,1,FALSE);
				WaitStopMtr(WHY,1,FALSE);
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
			g_AllFlag.m_bWHTabToReadyPos_A = FALSE; //固晶台准备好置0
			if (g_MachDat.GetPara(MACH_BD_ALG_MODE) == 1) //组群对点
			{
				g_ProgDataBd.GetAdjPos(g_AllFlag.CurGroupBonded_A,g_AllFlag.CurDieBonded_A,m_iCurPosX,m_iCurPosY);
			}
			else
			{
				g_ProgDataBd.GetPos(g_AllFlag.CurGroupBonded_A,g_AllFlag.CurDieBonded_A,m_iCurPosX,m_iCurPosY);
			}
			
			double mmx,mmy;
			int Fdx=0,Fdy=0;
			if (g_ProgDataBd.m_bEnableFd)
			{
				g_ProgDataBd.GetFdPos(g_AllFlag.CurFdBonded_A,mmx,mmy);
				Fdx = WHX->MmToPulse(mmx);
				Fdy = WHY->MmToPulse(mmy);
			}
			m_iCurPosX += Fdx + g_ProgDataBd.m_iBdOffX;
			m_iCurPosY += Fdy + g_ProgDataBd.m_iBdOffY;

			WHX->ChangePosMove(m_iCurPosX);
			WHY->ChangePosMove(m_iCurPosY);
			WaitStopMtr(WHX,1,FALSE);
			WaitStopMtr(WHY,1,FALSE);

			if (g_AllFlag.CurGroupBonded_A == 1 && g_AllFlag.CurDieBonded_A == 1)
			{
				SleepExms(10);
			}
			SetNextStep(4000);
		}
		break;

	case 4000: //固晶台到固晶中心位置了，可以下来固晶了
		{
			g_AllFlag.m_bWHTabToReadyPos_A = TRUE;
			if ( g_AllFlag.m_bSingleBdAlg_A|| (g_AllFlag.m_bSingleAutoBd_A && g_AllFlag.m_bBdOk_A))
			{
				SetNextStep(9999);
				break;
			}
			SetNextStep(4100);
		}
		break;

	case 4100:
		{
			if (g_AllFlag.m_bStop && !g_AllFlag.m_bBdClawPkReady_A)
			{
				SetNextStep(9999);
				break;
			}
			if (g_AllFlag.m_bSingleAutoBd_A && g_AllFlag.m_bBdOk_A)
			{
				SetNextStep(9999);
				break;
			}
			
			if (g_AllFlag.m_bWHTabToReadyPos_A) //晶片抓走以后, 摆臂过了预固位置
			{
				SleepExms(1,TRUE);
				break;
			}

			SetNextStep(4200);
		}
		break;

	case 4200://固好的芯片拍张照显示出来
		{
			//不是每次对点，要给固好的芯片拍张照显示出来
			if (g_MachDat.GetPara(MACH_BD_ALG_MODE) != 2) 
			{
				g_Ins.SoftTrig(eCCD_WH1);
				g_Ins.WaitImageOk(eCCD_WH1);// 等待拍照完成
				//SleepExms(g_MachDat.GetPara(MACH_BA_BOND_POST_DELAY), TRUE);
			}

			if (g_AllFlag.m_bSingleStepBd_A || g_AllFlag.m_bSingleBd_A ||g_AllFlag.m_bStop)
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
