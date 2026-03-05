#include "StdAfx.h"
#include "..\IC_Bond.h"
#include "..\AllWork.h"


CAutoWh_A::CAutoWh_A()
{
	m_id = 1;
	m_strName = "WH-A";
	m_eCcdid = eCCD_WH1;
	m_eDbID = eDbPageA;
	m_pAutoDb = NULL;
	m_iAlg1RefPosX = 0;
	m_iAlg1RefPosY = 0;
	m_iAlg2RefPosX = 0;
	m_iAlg2RefPosY = 0;
}

CAutoWh_A::~CAutoWh_A(){}

void CAutoWh_A::Init(DB_PAGEID eDbID)
{
	m_eDbID = eDbID;
	if (eDbPageA == m_eDbID)
	{
		m_id = 1;
		m_strName = "A#WH";
		m_eCcdid = eCCD_WH1;
		WHX = d_run.pMtrWHX;
		WHY = d_run.pMtrWHY;
		m_pAutoDb = &g_AutoDbDb_A;
	}
	else
	{
		m_id = 4;
		m_strName = "B#WH";
		m_eCcdid = eCCD_WH2;
		WHX = d_run.pMtrWHX_B;
		WHY = d_run.pMtrWHY_B;
		m_pAutoDb = &g_AutoDbDb_B;
	}
}

int CAutoWh_A::GetAlgMode()
{
	if (eDbPageA == m_eDbID)
		return g_MachDat.GetPara(MACH_BD_ALG_MODE); 
	else
		return g_MachDat.GetPara(MACH_BD_ALG_MODE_B);
}

int CAutoWh_A::Step()
{
	//static int iStep = -1;
	//if (iStep != m_step)
	//{
	//	iStep = m_step;
	//	CString str;
	//	str.Format("CAutoDbWh::Step=%d",m_step);
	//	g_Log.LogShow(str);
	//}
	int rt = 1;
	switch (m_step)
	{
	case 0:// 等待固晶可以开始
		{

			if (m_pAutoDb->m_bSingleBdAlg)
			{
				SetNextStep(100);
				break;
			}

			if (!m_pAutoDb->m_bBdStripReady || m_pAutoDb->m_bBdOk || !m_pAutoDb->m_bCanBd)
			{
				if (g_AllFlag.m_bStop || m_pAutoDb->m_bSingleAutoBd)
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
			if (m_pAutoDb->m_pProgData->m_bEnableFd)
			{
				if (m_pAutoDb->m_nCurFdBonded > m_pAutoDb->m_pProgData->m_iTTFd)
				{
					m_pAutoDb->m_nCurDieBonded++;
					m_pAutoDb->m_nCurFdBonded = 1;
				}
			}

			if (m_pAutoDb->m_pProgData->IsDisabledPt(m_pAutoDb->m_nCurGroupBonded, m_pAutoDb->m_nCurDieBonded))
			{
				m_pAutoDb->m_nCurDieBonded=1;
				m_pAutoDb->m_nCurGroupBonded++;
				m_pAutoDb->m_bBdAlgOk = FALSE;
				if (m_pAutoDb->m_nCurGroupBonded > m_pAutoDb->m_pProgData->GetGroupTotal())
				{
					m_pAutoDb->m_bBdOk = TRUE;
					if (m_pAutoDb->m_bSingleAutoBd)
					{
						SetNextStep(9999);
						break;
					}
					SetNextStep(0);
					break;
				}
			}

			if (GetAlgMode() == 0)  //不对点
			{
				SetNextStep(3000);
				break;
			}
			else if (GetAlgMode() == 1) //组群对点
			{
				if (!m_pAutoDb->m_bBdAlgOk || m_pAutoDb->m_bSingleBdAlg)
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
			m_pAutoDb->m_pProgData->GetAlg1(m_pAutoDb->m_nCurGroupBonded,AlgPosx1, AlgPosy1);
			WHX->MoveAbs(AlgPosx1);
			WHY->MoveAbs(AlgPosy1);
			WaitStopMtr(WHX,1,FALSE);
			WaitStopMtr(WHY,1,FALSE);
		
			SleepExms(m_pAutoDb->GetPara(MACH_WH_CCD_DELAY));
			g_Ins.SoftTrig(m_eCcdid);
			//g_Ins.WaitImageOk(m_eCcdid);
			g_Ins.DoSerach(m_eCcdid,ePR_ALG1);
			gDlgMainBondWnd->m_pImageView[m_eCcdid].SetID(m_eCcdid, ePR_ALG1);
			double score, posx, posy, angle, time;
			g_Ins.GetResult(m_eCcdid, ePR_ALG1, &score, &posx, &posy, &angle, &time);
			BOOL bFind = TRUE;
			if (score < g_Ins.GetPara(m_eCcdid, ePR_ALG1, eSCORE) || score < 1)
			{
				bFind = FALSE;
				g_Log.LogShow("固晶台对点1图像识别分数：%d小于设定分数：%d", time, g_Ins.GetPara(m_eCcdid, ePR_ALG1, eSCORE));
			}
			g_Log.LogShow("固晶台对点1图像识别分数：%.2f,时间：%.2f", score, time);
			if (bFind)
			{
				double ratex = g_Ins.GetParaF(m_eCcdid, eCAL_RESULT_RX);
				double ratey = g_Ins.GetParaF(m_eCcdid, eCAL_RESULT_RY);
				double rateXDir = g_Ins.GetParaF(m_eCcdid, eCAL_RX_DIR) > 0 ? 1.0 : -1.0;
				double rateYDir = g_Ins.GetParaF(m_eCcdid, eCAL_RY_DIR) > 0 ? 1.0 : -1.0;
				double xx = posx * ratex * rateXDir;
				double yy = posy * ratey * rateYDir;

				m_iAlg1RefPosX = AlgPosx1 + WHX->MmToPulse(xx);
				m_iAlg1RefPosY = AlgPosy1 + WHY->MmToPulse(yy);

				WHX->MoveRelMm(xx);
				WHY->MoveRelMm(yy);
				WaitStopMtr(WHX,1,FALSE);
				WaitStopMtr(WHY,1,FALSE);
				//SleepExms(m_pAutoDb->GetPara(MACH_WH_CCD_DELAY));
				//SleepExms(g_Ins.GetPara(m_eCcdid, eEXPOUSRE) / 10 + 1);
				SleepExms(2);
				g_Ins.SoftTrig(m_eCcdid);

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
			int rtn = g_UserMsgBox.ShowManualAlgDlg(m_eCcdid, WHX, WHY);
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
			m_pAutoDb->m_pProgData->GetAlg2(m_pAutoDb->m_nCurGroupBonded,AlgPosx2, AlgPosy2);
			WHX->MoveAbs(AlgPosx2);
			WHY->MoveAbs(AlgPosy2);
			WaitStopMtr(WHX,1,FALSE);
			WaitStopMtr(WHY,1,FALSE);
			SleepExms(m_pAutoDb->GetPara(MACH_WH_CCD_DELAY));
			g_Ins.SoftTrig(m_eCcdid);
			//g_Ins.WaitImageOk(m_eCcdid);
			g_Ins.DoSerach(m_eCcdid,ePR_ALG2);
			gDlgMainBondWnd->m_pImageView[m_eCcdid].SetID(m_eCcdid, ePR_ALG2);
			double score, posx, posy, angle, time;
			g_Ins.GetResult(m_eCcdid, ePR_ALG2, &score, &posx, &posy, &angle, &time);
			BOOL bFind = TRUE;
			if (score < g_Ins.GetPara(m_eCcdid, ePR_ALG2, eSCORE) || score < 1)
			{
				bFind = FALSE;
				g_Log.LogShow("固晶台对点2图像识别分数：%d小于设定分数：%d", time, g_Ins.GetPara(m_eCcdid, ePR_ALG2, eSCORE));
			}
			g_Log.LogShow("固晶台对点2图像识别分数：%.2f,时间：%.2f", score, time);
			if (bFind)
			{
				double ratex = g_Ins.GetParaF(m_eCcdid, eCAL_RESULT_RX);
				double ratey = g_Ins.GetParaF(m_eCcdid,  eCAL_RESULT_RY);
				double rateXDir = g_Ins.GetParaF(m_eCcdid, eCAL_RX_DIR) > 0 ? 1.0 : -1.0;
				double rateYDir = g_Ins.GetParaF(m_eCcdid, eCAL_RY_DIR) > 0 ? 1.0 : -1.0;
				double xx = posx * ratex * rateXDir;
				double yy = posy * ratey * rateYDir;

				m_iAlg2RefPosX = AlgPosx2 + WHX->MmToPulse(xx);
				m_iAlg2RefPosY = AlgPosy2 + WHY->MmToPulse(yy);

				WHX->MoveRelMm(xx);
				WHY->MoveRelMm(yy);
				WaitStopMtr(WHX,1,FALSE);
				WaitStopMtr(WHY, 1, FALSE);	
				SleepExms(m_pAutoDb->GetPara(MACH_WH_CCD_DELAY));
				SleepExms(g_Ins.GetPara(m_eCcdid, eEXPOUSRE) / 10+1);
				SleepExms(2);
				g_Ins.SoftTrig(m_eCcdid);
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
			int rtn = g_UserMsgBox.ShowManualAlgDlg(m_eCcdid, WHX, WHY);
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
			m_pAutoDb->m_pProgData->SetRefAlg(m_pAutoDb->m_nCurGroupBonded, m_iAlg1RefPosX,m_iAlg1RefPosY, m_iAlg2RefPosX,m_iAlg2RefPosY);

			m_pAutoDb->m_bBdAlgOk = TRUE;

			if (m_pAutoDb->m_bSingleBdAlg)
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
			m_pAutoDb->m_pProgData->GetPos(m_pAutoDb->m_nCurGroupBonded,m_pAutoDb->m_nCurDieBonded,m_iCurPosX,m_iCurPosY);
			double mmx,mmy;
			int Fdx=0,Fdy=0;
			if (m_pAutoDb->m_pProgData->m_bEnableFd)
			{
				m_pAutoDb->m_pProgData->GetFdPos(m_pAutoDb->m_nCurFdBonded,mmx,mmy);
				Fdx = WHX->MmToPulse(mmx);
				Fdy = WHY->MmToPulse(mmy);
			}
			m_iCurPosX += Fdx;
			m_iCurPosY += Fdy;

			WHX->MoveAbs(m_iCurPosX);
			WHY->MoveAbs(m_iCurPosY);
			WaitStopMtr(WHX,1,FALSE);
			WaitStopMtr(WHY,1,FALSE);
			SleepExms(m_pAutoDb->GetPara(MACH_WH_CCD_DELAY));
			g_Ins.SoftTrig(m_eCcdid);
			//g_Ins.WaitImageOk(m_eCcdid);
			g_Ins.DoSerach(m_eCcdid,ePR_PT);
			gDlgMainBondWnd->m_pImageView[m_eCcdid].SetID(m_eCcdid, ePR_PT);
			double score, posx, posy, angle, time;
			g_Ins.GetResult(m_eCcdid, ePR_PT, &score, &posx, &posy, &angle, &time);
			BOOL bFind = TRUE;
			if (score < g_Ins.GetPara(m_eCcdid, ePR_PT, eSCORE) || score < 1)
			{
				bFind = FALSE;
				g_Log.LogShow("固晶台对点1图像识别分数：%d小于设定分数：%d", time, g_Ins.GetPara(m_eCcdid, ePR_ALG1, eSCORE));
			}
			//g_Log.LogShow("固晶台对点1图像识别分数：%.2f,时间：%.2f", score, time);
			if (bFind)
			{
				double ratex = g_Ins.GetParaF(m_eCcdid, eCAL_RESULT_RX);
				double ratey = g_Ins.GetParaF(m_eCcdid, eCAL_RESULT_RY);
				double rateXDir = g_Ins.GetParaF(m_eCcdid, eCAL_RX_DIR) > 0 ? 1.0 : -1.0;
				double rateYDir = g_Ins.GetParaF(m_eCcdid, eCAL_RY_DIR) > 0 ? 1.0 : -1.0;
				double xx = posx * ratex * rateXDir;
				double yy = posy * ratey * rateYDir;
				int posxx = WHX->MmToPulse(xx);
				int posyy = WHY->MmToPulse(yy);
				WHX->MoveAbs(m_iCurPosX + posxx + m_pAutoDb->m_pProgData->m_iBdOffX);
				WHY->MoveAbs(m_iCurPosY + posyy + m_pAutoDb->m_pProgData->m_iBdOffY);
				WaitStopMtr(WHX,1,FALSE);
				WaitStopMtr(WHY,1,FALSE);
				g_Ins.SoftTrig(m_eCcdid);	
				g_Ins.WaitImageOk(m_eCcdid);
				//SleepExms(m_pAutoDb->GetPara(MACH_WH_CCD_DELAY) / 2);
				//SleepExms(g_Ins.GetPara(m_eCcdid, eEXPOUSRE) / 10 + 1);
				SleepExms(2);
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
			int rtn = g_UserMsgBox.ShowManualAlgDlg(m_eCcdid, WHX, WHY);
			if (IDOK == rtn)
			{
				WHX->MoveRel(m_pAutoDb->m_pProgData->m_iBdOffX);
				WHY->MoveRel(m_pAutoDb->m_pProgData->m_iBdOffY);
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
			m_pAutoDb->m_bWHTabToReadyPos = FALSE; //固晶台准备好置0
			if (GetAlgMode() == 1) //组群对点
			{
				m_pAutoDb->m_pProgData->GetAdjPos(m_pAutoDb->m_nCurGroupBonded,m_pAutoDb->m_nCurDieBonded,m_iCurPosX,m_iCurPosY);
			}
			else
			{
				m_pAutoDb->m_pProgData->GetPos(m_pAutoDb->m_nCurGroupBonded,m_pAutoDb->m_nCurDieBonded,m_iCurPosX,m_iCurPosY);
			}
			
			double mmx,mmy;
			int Fdx=0,Fdy=0;
			if (m_pAutoDb->m_pProgData->m_bEnableFd)
			{
				m_pAutoDb->m_pProgData->GetFdPos(m_pAutoDb->m_nCurFdBonded,mmx,mmy);
				Fdx = WHX->MmToPulse(mmx);
				Fdy = WHY->MmToPulse(mmy);
			}
			m_iCurPosX += Fdx + m_pAutoDb->m_pProgData->m_iBdOffX;
			m_iCurPosY += Fdy + m_pAutoDb->m_pProgData->m_iBdOffY;

			WHX->ChangePosMove(m_iCurPosX);
			WHY->ChangePosMove(m_iCurPosY);
			WaitStopMtr(WHX,1,FALSE);
			WaitStopMtr(WHY,1,FALSE);

			if (m_pAutoDb->m_nCurGroupBonded == 1 && m_pAutoDb->m_nCurDieBonded == 1) SleepExms(10);
			SetNextStep(4000);
		}
		break;

	case 4000: //固晶台到固晶中心位置了，可以下来固晶了
		{
			m_pAutoDb->m_bWHTabToReadyPos = TRUE;
			if (m_pAutoDb->m_bSingleBdAlg|| (m_pAutoDb->m_bSingleAutoBd && m_pAutoDb->m_bBdOk))
			{
				SetNextStep(9999);
				break;
			}
			SetNextStep(4100);
		}
		break;

	case 4100:
		{
			if (g_AllFlag.m_bStop && !m_pAutoDb->m_bBdClawPkReady)
			{
				SetNextStep(9999);
				break;
			}

			//if (m_pAutoDb->m_bSingleAutoBd && m_pAutoDb->m_bBdOk)
			//{
			//	SetNextStep(9999);
			//	break;
			//}
			
			if (m_pAutoDb->m_bWHTabToReadyPos) //固晶完成后, 摆臂过了预固位置
			{
				SleepExms(1, TRUE);
				break;
			}

			SetNextStep(4200);
		}
		break;

	case 4200://固好的芯片拍张照显示出来
		{
			//非每次对点模式或者所有点位固晶完成后，要给固好的芯片拍张照显示出来，
			if (GetAlgMode() != 2 || m_pAutoDb->m_bBdOk)
			{
				g_Ins.SoftTrig(m_eCcdid);
				//g_Ins.WaitImageOk(m_eCcdid);// 等待拍照完成
				SleepExms(2, TRUE);
			}

			// 连续固晶模式，所有点位固晶完成后退出
			if (m_pAutoDb->m_bSingleAutoBd && m_pAutoDb->m_bBdOk)
			{
				SetNextStep(9999);
				break;
			}

			if (m_pAutoDb->m_bSingleStepBd || m_pAutoDb->m_bSingleBd ||g_AllFlag.m_bStop)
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
	}
	return rt;
}
