#include "StdAfx.h"
#include "allwork.h"

CAutoEp::CAutoEp()
{
	m_CurDropPt = 1;
	m_id = 5;
	m_strName = "点胶";
	ResetAdj();
}

CAutoEp::~CAutoEp()
{

}

int CAutoEp::Step()
{
	/*g_Log.LogShow2(_T("点胶步骤：%d---%d"),m_step,g_AllFlag.m_bEpOk);*/
	int rt = 1;

	switch (m_step)
	{
	case EP_READY:
		{
			d_run.EpzMvSafePos();
			SetNextStep(WAIT_EPTAB_REDAY);
		}
		break;

	case WAIT_EPTAB_REDAY:
		{
			if (g_AllFlag.m_bStop)
			{
				SetNextStep(END_EP);
				break;
			}
			if (g_MachDat.GetPara(MACH_JUMP_EP))
			{
				g_AllFlag.m_bEpOk = TRUE;
				if (g_AllFlag.m_bSingleEp || g_AllFlag.m_bContEp)// 非自动模式退出 [2022-11-22 Pizhufan]
				{
					SetNextStep(END_EP);
					break;
				}
			}

			if (!g_AllFlag.m_bEpTabReady || g_AllFlag.m_bEpOk )
			{
				Sleep(30);
				break;
			}
			else
			{
				// 预滴胶排胶
				EpoxyDropClean(FALSE);
			}

			SetNextStep(START_EP_CURR_PT);
		}
		break;

	case START_EP_CURR_PT:
		{
			if (g_ProgDataEp.m_bEnableFd)
			{
				if (g_AllFlag.m_iEpCurFd > g_ProgDataEp.m_iTTFd )
				{
					g_AllFlag.m_iEpCurPt ++;
					g_AllFlag.m_iEpCurFd = 1;
				}
			}

			if (g_AllFlag.m_iEpCurPt > g_ProgDataEp.GetPosTotal() || g_AllFlag.m_iEpCurGrp > g_ProgDataEp.GetGroupTotal())
			{
				g_AllFlag.m_iEpCurGrp ++;
				g_AllFlag.m_iEpCurPt = 1;
				g_AllFlag.m_iEpCurFd = 1;
				g_AllFlag.m_bEpAlgOk = FALSE;
				
				if (g_AllFlag.m_iEpCurGrp > g_ProgDataEp.GetGroupTotal()) //点胶完成，去固晶
				{
					g_AllFlag.m_iEpCurGrp = g_ProgDataEp.GetGroupTotal()+1;
					g_AllFlag.m_bEpOk = TRUE;
					LogToMain("点胶完成");
					if (g_AllFlag.m_bContEp || g_AllFlag.m_bSingleEp)
					{
						SetNextStep(END_EP);
						break;
					}
					SetNextStep(WAIT_EPTAB_REDAY);
					break;
				}
			}

			SetNextStep(EPTAB_TO_CURRPT); //去点胶位置
			break;

			// 对点
			if (!g_AllFlag.m_bEpAlgOk)
			{
				// 对点失败
				if (!GroupAlg())
				{
					g_AllFlag.m_bStop = TRUE;
					SetNextStep(END_EP);
					break;
				}
				g_AllFlag.m_bEpAlgOk = TRUE;
			}

			// 点胶开关打开，且当前点位没有校正
			if (g_MachDat.GetPara(MACH_EP_PREPT_SWITCH) && !m_bIsPtAdjPasstedN1[g_AllFlag.m_iEpCurGrp][g_AllFlag.m_iEpCurPt])
			{
				SetNextStep(ADJ_PREPT); //滴胶位置校正
				break;
			}
			else
			{
				SetNextStep(EPXY_OFFSET); //去点胶位置
				break;
			}
		}
		break;

	case ADJ_PREPT: //查找预点胶位置
		{
			if (!AutoSearchEpt())//查找所有点位置
			{
				LogToMain("点胶位置校正失败！");
				SetNextStep(END_EP);
			}
			else
			{
				SetNextStep(EPXY_OFFSET);
			}
		}
		break;
	case EPXY_OFFSET:
		{
			EpxyOffset(TRUE);
			
			SetNextStep(EPTAB_TO_CURRPT);
		}
		break;
	case EPTAB_TO_CURRPT:
		{
			d_run.pMtrEPZ1->MoveAbs(g_MachDat.GetPara(MACH_EP_Z_PREP_EP_POS));
			WaitStopMtr(d_run.pMtrEPZ1);

			int x,y;
			g_ProgDataEp.GetPos(g_AllFlag.m_iEpCurGrp,g_AllFlag.m_iEpCurPt,x,y);

			x += d_run.pMtrEpTabX->MmToPulse(g_Ins.GetParaF(eCCD_EP1, eOFFSETX));// 载台点胶补偿
			y += d_run.pMtrEpTabY->MmToPulse(g_Ins.GetParaF(eCCD_EP1, eOFFSETY));

			//g_Log.LogShow2("点胶补偿:x = %d, y = %d\n",d_run.pMtrEpTabX->MmToPulse(g_Ins.GetParaF(eCCD_EP1, eOFFSETX)),d_run.pMtrEpTabY->MmToPulse(g_Ins.GetParaF(eCCD_EP1, eOFFSETY)));

			double mmx,mmy;
			int Fdx=0,Fdy=0;
			if (g_ProgDataEp.m_bEnableFd)
			{
				g_ProgDataEp.GetFdPos(g_AllFlag.m_iEpCurFd,mmx,mmy);
				Fdx = d_run.pMtrEpTabX->MmToPulse(mmx);
				Fdy = d_run.pMtrEpTabY->MmToPulse(mmy);
			}

			d_run.pMtrEpTabX->ChangePosMove(x+Fdx + g_ProgDataEp.m_iBdOffX);//载台偏移——相机和点胶头位置补偿  [2022-11-29 Pizhufan]
			d_run.pMtrEpTabY->ChangePosMove(y+Fdy + g_ProgDataEp.m_iBdOffY);
			WaitStopMtr(d_run.pMtrEpTabX);
			WaitStopMtr(d_run.pMtrEpTabY);
			/*d_run.pMtrEpTabX->WaitStop();
			d_run.pMtrEpTabY->WaitStop();*/
#if 0// for test
			Sleep(g_MachDat.GetPara(MACH_EP_PREP_EP_DELAY));
			g_Ins.SoftTrig(eCCD_EP1);
			g_Ins.SoftTrig(eCCD_EP2);
			
#endif
			SleepExms(g_MachDat.GetPara(MACH_EP_PREP_EP_DELAY));
			SetNextStep(EZ_TO_EPPOS);
		}
		break;

	case EZ_TO_EPPOS:
		{
			/*if (!IsEP1JumpPt(g_AllFlag.m_iEpCurGrp, g_AllFlag.m_iEpCurPt))
			{
				d_run.pMtrEPZ1->MoveAbs(g_MachDat.GetPara(MACH_EP_Z_EP_POS));
			}
			
			if (!g_ProgDataEp.IsDisabledPt(g_AllFlag.m_iEpCurGrp, g_AllFlag.m_iEpCurPt) && !IsEP2JumpPt(g_AllFlag.m_iEpCurGrp, g_AllFlag.m_iEpCurPt))
			{
				d_run.pMtrEPZ2->MoveAbs(g_MachDat.GetPara(MACH_EP_Z2_EP_POS));
			}*/
			d_run.pMtrEPZ1->MoveAbs(g_MachDat.GetPara(MACH_EP_Z_EP_POS));
			//d_run.pMtrEPZ2->MoveAbs(g_MachDat.GetPara(MACH_EP_Z2_EP_POS));
			WaitStopMtr(d_run.pMtrEPZ1);
			//WaitStopMtr(d_run.pMtrEPZ2);
			SetNextStep(TRIG_EP);
		}
		break;

	case TRIG_EP: //点胶
		{
		/*if (g_ProgDataEp.IsDisabledPt(g_AllFlag.m_iEpCurGrp, g_AllFlag.m_iEpCurPt))
		{
			SetNextStep(EZ_TO_REDAY);
			break;
		}*/
			//if (!IsEP1JumpPt(g_AllFlag.m_iEpCurGrp, g_AllFlag.m_iEpCurPt))
			//{
			//	d_run.pOutBit[OUT_EP1_TRIG]->On();//...点胶ON
			//}
		

			d_run.pOutBit[OUT_EP1_TRIG]->On();//...点胶ON
			d_run.pOutBit[OUT_EP2_TRIG]->On();//...点胶ON
			// 判断是否被删除
			if (!g_ProgDataEp.IsDisabledPt(g_AllFlag.m_iEpCurGrp, g_AllFlag.m_iEpCurPt))
			{
				d_run.pOutBit[OUT_EP3_TRIG]->On();//...点胶ON
			}

			SleepExms(g_MachDat.GetPara(MACH_EP_EP_DELAY),TRUE);

			d_run.pOutBit[OUT_EP1_TRIG]->Off();
			d_run.pOutBit[OUT_EP2_TRIG]->Off();
			d_run.pOutBit[OUT_EP3_TRIG]->Off();

			SleepExms(g_MachDat.GetPara(MACH_EP_AFTER_EP_DELAY),TRUE);
			SetNextStep(EZ_TO_REDAY);
		}
		break;

	case EZ_TO_REDAY:
		{
			d_run.pMtrEPZ1->MoveAbs(g_MachDat.GetPara(MACH_EP_Z_PREP_EP_POS));
			WaitStopMtr(d_run.pMtrEPZ1);

			//临时查看位置
			/*Sleep(g_MachDat.GetPara(MACH_WH_CCD_DELAY));
			g_Ins.SoftTrig(eCCD_EP1);
			g_Ins.SoftTrig(eCCD_EP2);
			SleepExms(g_Ins.GetPara(eCCD_WH, eEXPOUSRE) / 10+1);*/
			SetNextStep(CAL_NEXT_PT);
		}
		break;

	case CAL_NEXT_PT: //点胶完成,计算下一个点位
		{
			if (g_ProgDataEp.m_bEnableFd)
			{
				g_AllFlag.m_iEpCurFd++;
			}
			else
			{
				g_AllFlag.m_iEpCurPt++;
			}
			SetTimerClean();// 点胶完成，重新计时

			SetNextStep(JUDGE_CONTINUE);
		}
		break;

	case JUDGE_CONTINUE:
		{
			if (g_AllFlag.m_bStop || g_AllFlag.m_bSingleEp)
			{
				if (g_ProgDataEp.m_bEnableFd)
				{
					if (g_AllFlag.m_iEpCurFd > g_ProgDataEp.m_iTTFd )
					{
						g_AllFlag.m_iEpCurPt ++;
						g_AllFlag.m_iEpCurFd = 1;
					}
				}

				if (g_AllFlag.m_iEpCurPt > g_ProgDataEp.GetPosTotal() || g_AllFlag.m_iEpCurGrp > g_ProgDataEp.GetGroupTotal())
				{
					g_AllFlag.m_iEpCurGrp ++;
					g_AllFlag.m_iEpCurPt = 1;
					{
						if (g_ProgDataEp.m_bEnableFd)		//2019-11-28
						{
							g_AllFlag.m_iEpCurFd = 1;
						}
					}
					if (g_AllFlag.m_iEpCurGrp > g_ProgDataEp.GetGroupTotal()) //点胶完成，去贴跳线
					{
						g_AllFlag.m_iEpCurGrp = g_ProgDataEp.GetGroupTotal()+1;
						g_AllFlag.m_bEpOk = TRUE;
					}
				}
				SetNextStep(END_EP);
				break;
			}
			SetNextStep(START_EP_CURR_PT);
		}
		break;


	case END_EP:
		{
			rt = 0;
		}
	}
	return rt;
}


int CAutoEp::GroupAlg()
{
	if (g_ProgDataEp.GetPosTotal() == 0) 
	{
		LogToMain("点胶位置数据为空!");
		return 0;
	}

	int x,y;	
	int algx1,algy1;
	int algx2,algy2;

	g_ProgDataEp.GetAlg1(g_AllFlag.m_iEpCurGrp,x, y);
	algx1=x;
	algy1=y;

	g_ProgDataEp.GetAlg2(g_AllFlag.m_iEpCurGrp,x, y);	
	algx2=x;
	algy2=y;

	// 演习模式或者对点关闭情况
	if (g_AllFlag.m_bDemoMode || g_MachDat.GetPara(MACH_EP_ALG_MODE) == 0)
	{
		g_ProgDataEp.SetRefAlg(g_AllFlag.m_iEpCurGrp, algx1,algy1, algx2,algy2);
		return 1;
	}

	d_run.EpxyMoveToBasePos();//保证相机在基准位置


	// 对点1
	d_run.pMtrEpTabX->MoveAbs(algx1);
	d_run.pMtrEpTabY->MoveAbs(algy1);
	d_run.pMtrEpTabX->WaitStop();
	d_run.pMtrEpTabY->WaitStop();

	SleepExms(g_MachDat.GetPara(MACH_WH_CCD_DELAY));
	g_Ins.SoftTrig(eCCD_EP1);
	g_Ins.DoSerach(eCCD_EP1,ePR_ALG1);

	gDlgMainBondWnd->m_pImageView[2].SetID(eCCD_EP1, ePR_ALG1);
	double score, posx, posy, angle, time;
	g_Ins.GetResult(eCCD_EP1, ePR_ALG1, &score, &posx, &posy, &angle, &time);
	BOOL bFind = TRUE;
	if (score < g_Ins.GetPara(eCCD_EP1, ePR_ALG1, eSCORE) || score < 1)
	{
		bFind = FALSE;
		g_Log.LogShow("点胶台对点1图像识别分数：%d小于设定分数：%d", time, g_Ins.GetPara(eCCD_WF1, ePR_ALG1, eSCORE));
	}
	g_Log.LogShow("点胶台对点1图像识别分数：%.2f,时间：%.2f", score, time);

	if (bFind)
	{
		double ratex = g_Ins.GetParaF(eCCD_EP1, eCAL_RESULT_RX);
		double ratey = g_Ins.GetParaF(eCCD_EP1, eCAL_RESULT_RY);
		double rateXDir = g_Ins.GetParaF(eCCD_EP1, eCAL_RX_DIR) > 0 ? 1.0 : -1.0;
		double rateYDir = g_Ins.GetParaF(eCCD_EP1, eCAL_RY_DIR) > 0 ? 1.0 : -1.0;
		double xx = posx * ratex * rateXDir;
		double yy = posy * ratey * rateYDir;

		algx1 = algx1 + d_run.pMtrEpTabX->MmToPulse(xx);
		algy1 = algy1 + d_run.pMtrEpTabY->MmToPulse(yy);

		d_run.pMtrEpTabX->MoveRelMm(xx);
		d_run.pMtrEpTabY->MoveRelMm(yy);
		d_run.pMtrEpTabX->WaitStop();
		d_run.pMtrEpTabY->WaitStop();
	}
	else
	{
		int rtn = g_UserMsgBox.ShowManualAlgDlg(eCCD_EP1, d_run.pMtrEpTabX, d_run.pMtrEpTabY);
		if (IDOK == rtn)
		{
			algx1 = d_run.pMtrEpTabX->GetPos();
			algy1 = d_run.pMtrEpTabY->GetPos();
		}
		else
		{
			return 0;
		}
	}

	SleepExms(g_MachDat.GetPara(MACH_WH_CCD_DELAY));
	g_Ins.SoftTrig(eCCD_EP1);	
	SleepExms(g_Ins.GetPara(eCCD_EP1, eEXPOUSRE) / 10+1);
	

	// 对点2
	d_run.pMtrEpTabX->MoveAbs(algx2);
	d_run.pMtrEpTabY->MoveAbs(algy2);
	d_run.pMtrEpTabX->WaitStop();
	d_run.pMtrEpTabY->WaitStop();

	SleepExms(g_MachDat.GetPara(MACH_WH_CCD_DELAY));
	g_Ins.SoftTrig(eCCD_EP1);
	g_Ins.DoSerach(eCCD_EP1,ePR_ALG2);

	gDlgMainBondWnd->m_pImageView[2].SetID(eCCD_EP1, ePR_ALG2);
	//double score, posx, posy, angle, time;
	g_Ins.GetResult(eCCD_EP1, ePR_ALG2, &score, &posx, &posy, &angle, &time);
	bFind = TRUE;
	if (score < g_Ins.GetPara(eCCD_EP1, ePR_ALG2, eSCORE) || score < 1)
	{
		bFind = FALSE;
		g_Log.LogShow("点胶台对点1图像识别分数：%d小于设定分数：%d", time, g_Ins.GetPara(eCCD_WF1, ePR_ALG2, eSCORE));
	}
	g_Log.LogShow("点胶台对点1图像识别分数：%.2f,时间：%.2f", score, time);

	if (bFind)
	{
		double ratex = g_Ins.GetParaF(eCCD_EP1, eCAL_RESULT_RX);
		double ratey = g_Ins.GetParaF(eCCD_EP1, eCAL_RESULT_RY);
		double rateXDir = g_Ins.GetParaF(eCCD_EP1, eCAL_RX_DIR) > 0 ? 1.0 : -1.0;
		double rateYDir = g_Ins.GetParaF(eCCD_EP1, eCAL_RY_DIR) > 0 ? 1.0 : -1.0;
		double xx = posx * ratex * rateXDir;
		double yy = posy * ratey * rateYDir;

		algx1 = algx1 + d_run.pMtrEpTabX->MmToPulse(xx);
		algy1 = algy1 + d_run.pMtrEpTabY->MmToPulse(yy);

		d_run.pMtrEpTabX->MoveRelMm(xx);
		d_run.pMtrEpTabY->MoveRelMm(yy);
		d_run.pMtrEpTabX->WaitStop();
		d_run.pMtrEpTabY->WaitStop();
	}
	else
	{
		int rtn = g_UserMsgBox.ShowManualAlgDlg(eCCD_EP1, d_run.pMtrEpTabX, d_run.pMtrEpTabY);
		if (IDOK == rtn)
		{
			algx1 = d_run.pMtrEpTabX->GetPos();
			algy1 = d_run.pMtrEpTabY->GetPos();
		}
		else
		{
			return 0;
		}
	}

	SleepExms(g_MachDat.GetPara(MACH_WH_CCD_DELAY));
	g_Ins.SoftTrig(eCCD_EP1);	
	SleepExms(10);

	g_ProgDataEp.SetRefAlg(g_AllFlag.m_iEpCurGrp, algx1,algy1, algx2,algy2);

	return 1;
}

BOOL CAutoEp::EpxyOffset(BOOL bAddEPOffset)
{
	return TRUE;
	// 点胶头1
	int xpos = g_MachDat.GetPara(MACH_F_EP1_X_READY_POS);
	int ypos = g_MachDat.GetPara(MACH_F_EP1_Y_READY_POS);
	if (bAddEPOffset)
	{
		xpos += g_MachDat.GetPara(MACH_EP1_X_OFFSET);
		ypos += g_MachDat.GetPara(MACH_EP1_Y_OFFSET);
	}

	if (m_bIsPtAdjReadyN1[g_AllFlag.m_iEpCurGrp][g_AllFlag.m_iEpCurPt] && g_MachDat.GetPara(MACH_EP_PREPT_SWITCH))
	{
		xpos += m_pAdjStepN1[g_AllFlag.m_iEpCurGrp][g_AllFlag.m_iEpCurPt].x;	
		ypos += m_pAdjStepN1[g_AllFlag.m_iEpCurGrp][g_AllFlag.m_iEpCurPt].y;
	}
	
	d_run.pMtrEPX1->MoveAbs(xpos);
	d_run.pMtrEPY1->MoveAbs(ypos);


	// 点胶头2
	xpos = g_MachDat.GetPara(MACH_F_EP2_X_READY_POS);
	ypos = g_MachDat.GetPara(MACH_F_EP2_Y_READY_POS);
	if (bAddEPOffset)
	{
		xpos += g_MachDat.GetPara(MACH_EP2_X_OFFSET);
		ypos += g_MachDat.GetPara(MACH_EP2_Y_OFFSET);
	}

	if (m_bIsPtAdjReadyN2[g_AllFlag.m_iEpCurGrp][g_AllFlag.m_iEpCurPt] && g_MachDat.GetPara(MACH_EP_PREPT_SWITCH))
	{

		xpos += m_pAdjStepN2[g_AllFlag.m_iEpCurGrp][g_AllFlag.m_iEpCurPt].x;	
		ypos += m_pAdjStepN2[g_AllFlag.m_iEpCurGrp][g_AllFlag.m_iEpCurPt].y;
	}

	//g_Log.LogShow2("计算最终移动位置 xx = %d, yy = %d",xpos,ypos);
	if (!g_ProgDataEp.IsDisabledPt(g_AllFlag.m_iEpCurGrp, g_AllFlag.m_iEpCurPt))
	{
		d_run.pMtrEPX2->MoveAbs(xpos);
		d_run.pMtrEPY2->MoveAbs(ypos);
	}

	d_run.pMtrEPX1->WaitStop();
	d_run.pMtrEPY1->WaitStop();
	d_run.pMtrEPX2->WaitStop();
	d_run.pMtrEPY2->WaitStop();

	return TRUE;
}

void CAutoEp::ResetAdj()
{
	int nTotalePt = g_ProgDataEp.GetPosTotal()+1;
	int nGroup = g_ProgDataEp.GetGroupTotal()+1;
	for (int j=0;j<=nGroup;j++)
	{
		for (int i=0; i < nTotalePt; i++)
		{
			m_pAdjStepN1[j][i].x=0;
			m_pAdjStepN1[j][i].y=0;
			m_pAdjStepN2[j][i].x=0;
			m_pAdjStepN2[j][i].y=0;

			m_bIsPtAdjReadyN1[j][i]=false;
			m_bIsPtAdjReadyN2[j][i]=false;		

			m_bIsPtAdjPasstedN1[j][i]=false;	
			m_bIsPtAdjPasstedN2[j][i]=false;	
		}
	}
}

BOOL CAutoEp::IsEP1JumpPt(int nGroup, int nPt)
{
	if (g_MachDat.GetPara(MACH_EP_PREPT_SWITCH))
	{
		if (m_bIsPtAdjPasstedN1[nGroup][nPt] && !m_bIsPtAdjReadyN1[nGroup][nPt])
		{
			return TRUE;
		}
	}
	return FALSE;
}

BOOL CAutoEp::IsEP2JumpPt(int nGroup, int nPt)
{
	if (g_MachDat.GetPara(MACH_EP_PREPT_SWITCH))
	{
		if (m_bIsPtAdjPasstedN2[nGroup][nPt] && !m_bIsPtAdjReadyN2[nGroup][nPt])// 已检测，但是没有通过
		{
			return TRUE;
		}
	}
	return FALSE;
}

BOOL CAutoEp::IsAdjPassedPt(int nGroup, int nPt)
{
	if (g_MachDat.GetPara(MACH_EP_PREPT_SWITCH) && !m_bIsPtAdjPasstedN1[nGroup][nPt])
		return FALSE;

	return TRUE;
}

BOOL CAutoEp::AutoSearchEpt()
{
	if (IsAdjPassedPt(g_AllFlag.m_iEpCurGrp,g_AllFlag.m_iEpCurPt))
	{
		return TRUE;
	}
	
	m_iPtArrayNumbs = g_MachDat.GetPara(MACH_EPO_PREPT_PCS);
	if(m_iPtArrayNumbs < 2)
	{	
		g_UserMsgBox.ShowUserMsgBox("设定单元校正点数量不得少于2个！",OK_RED);
		return FALSE;
	}

	d_run.EpzMvSafePos();
	d_run.EpxyMoveToBasePos();//保证相机在基准位置


	int tempJumpPt = 0;
	int tempGroup = g_AllFlag.m_iEpCurGrp;
	int tempCurPt = g_AllFlag.m_iEpCurPt;

	CPoint ptBasePosEpo1( g_MachDat.GetPara(MACH_F_EP1_X_READY_POS),g_MachDat.GetPara(MACH_F_EP1_Y_READY_POS));
	CPoint ptBasePosEpo2( g_MachDat.GetPara(MACH_F_EP2_X_READY_POS),g_MachDat.GetPara(MACH_F_EP2_Y_READY_POS));

	

	int rtn=0;
	int x=0,y=0;
	int x2=0,y2=0;

	// 点胶头校准参数
	double ratex1 = g_Ins.GetParaF(eCCD_EP1, eCAL_RESULT_RX_EP);
	double ratey1 = g_Ins.GetParaF(eCCD_EP1, eCAL_RESULT_RY_EP);
	double rateXDir1 = g_Ins.GetParaF(eCCD_EP1, eCAL_RX_DIR_EP) > 0 ? 1.0 : -1.0;
	double rateYDir1 = g_Ins.GetParaF(eCCD_EP1, eCAL_RY_DIR_EP) > 0 ? 1.0 : -1.0;

	double ratex2 = g_Ins.GetParaF(eCCD_EP2, eCAL_RESULT_RX_EP);
	double ratey2 = g_Ins.GetParaF(eCCD_EP2, eCAL_RESULT_RY_EP);
	double rateXDir2 = g_Ins.GetParaF(eCCD_EP2, eCAL_RX_DIR_EP) > 0 ? 1.0 : -1.0;
	double rateYDir2 = g_Ins.GetParaF(eCCD_EP2, eCAL_RY_DIR_EP) > 0 ? 1.0 : -1.0;

	for (tempCurPt; tempCurPt <= g_ProgDataEp.GetPosTotal(); tempCurPt++ )
	{
		if (m_bIsPtAdjPasstedN1[tempGroup][tempCurPt])
		{
			// 已经扫描过的不处理，便于处理手动时 [2021/6/8 PJJ]
			continue;
		}
		m_bIsPtAdjPasstedN1[tempGroup][tempCurPt]=true;//预定位过后的标识
		m_bIsPtAdjPasstedN2[tempGroup][tempCurPt]=true;//预定位过后的标识

		g_ProgDataEp.GetPos(tempGroup, tempCurPt, x, y);

		d_run.pMtrEpTabX->MoveAbs(x);
		d_run.pMtrEpTabY->MoveAbs(y);
		d_run.pMtrEpTabX->WaitStop();
		d_run.pMtrEpTabY->WaitStop();

		Sleep(g_MachDat.GetPara(MACH_EP_PREP_CAL_DELAY));

		g_Ins.SoftTrig(eCCD_EP2);
		g_Ins.DoSerach(eCCD_EP2,ePR_PT);
	
		double score, x, y, angle, time;

		if (!g_ProgDataEp.IsDisabledPt(g_AllFlag.m_iEpCurGrp, g_AllFlag.m_iEpCurPt))
		{
			g_Ins.GetResult(eCCD_EP2, ePR_PT, &score, &x, &y, &angle, &time);
			if (score < g_Ins.GetPara(eCCD_EP2, ePR_PT, eSCORE) || score < 1)// 查找失败 [2022-12-9 Pizhufan]
			{
				int rtn = g_UserMsgBox.ShowManualAlgDlg(eCCD_EP2, d_run.pMtrEPX2, d_run.pMtrEPY2);
				if (IDOK == rtn)
				{
					m_pAdjStepN2[tempGroup][tempCurPt].x = d_run.pMtrEPX2->GetPos()-ptBasePosEpo2.x;
					m_pAdjStepN2[tempGroup][tempCurPt].y = d_run.pMtrEPY2->GetPos()-ptBasePosEpo2.y;
					m_bIsPtAdjReadyN2[tempGroup][tempCurPt]=true;
					d_run.EpxyMoveToBasePos();//手动完成对焦后，点胶头回到基准位置
				}
				else if (IDIGNORE == rtn) // 跳过
				{
					m_pAdjStepN2[tempGroup][tempCurPt].x = 0;
					m_pAdjStepN2[tempGroup][tempCurPt].y = 0;
					m_bIsPtAdjReadyN2[tempGroup][tempCurPt] = false;
				}
				else
				{
					return FALSE;
				}
			}
			else
			{
				m_pAdjStepN2[tempGroup][tempCurPt].x = d_run.pMtrEPX2->MmToPulse(x * ratex2 * rateXDir2);
				m_pAdjStepN2[tempGroup][tempCurPt].y = d_run.pMtrEPY2->MmToPulse(y * ratey2 * rateYDir2);

				m_bIsPtAdjReadyN2[tempGroup][tempCurPt]=true;

				// 记录2号头校正成功的胶点位置 [2021/6/18 PJJ]
				m_pCheckPostPtN2[tempGroup][tempCurPt].x = m_pAdjStepN2[tempGroup][tempCurPt].x + ptBasePosEpo2.x;
				m_pCheckPostPtN2[tempGroup][tempCurPt].y = m_pAdjStepN2[tempGroup][tempCurPt].y + ptBasePosEpo2.y;
			}
		}

		g_Ins.SoftTrig(eCCD_EP1);
		g_Ins.DoSerach(eCCD_EP1,ePR_PT);
		g_Ins.GetResult(eCCD_EP1, ePR_PT, &score, &x, &y, &angle, &time);
		if (score < g_Ins.GetPara(eCCD_EP1, ePR_PT, eSCORE) || score < 1)// 查找失败 [2022-12-9 Pizhufan]
		{
			int rtn = g_UserMsgBox.ShowManualAlgDlg(eCCD_EP1, d_run.pMtrEPX1, d_run.pMtrEPY1);
			if (IDOK == rtn)
			{
				m_pAdjStepN1[tempGroup][tempCurPt].x = d_run.pMtrEPX1->GetPos()-ptBasePosEpo1.x;
				m_pAdjStepN1[tempGroup][tempCurPt].y = d_run.pMtrEPY1->GetPos()-ptBasePosEpo1.y;
				m_bIsPtAdjReadyN1[tempGroup][tempCurPt] = true;
				d_run.EpxyMoveToBasePos();//手动完成对焦后，点胶头回到基准位置
			}
			else if (IDIGNORE == rtn) // 跳过
			{
				m_pAdjStepN1[tempGroup][tempCurPt].x = 0;
				m_pAdjStepN1[tempGroup][tempCurPt].y = 0;
				m_bIsPtAdjReadyN1[tempGroup][tempCurPt] = false;
			}
			else
			{
				return FALSE;
			}
		}
		else
		{
			m_pAdjStepN1[tempGroup][tempCurPt].x = d_run.pMtrEPX1->MmToPulse(x * ratex1 * rateXDir1);
			m_pAdjStepN1[tempGroup][tempCurPt].y = d_run.pMtrEPY1->MmToPulse(y * ratey1 * rateYDir1);

			m_bIsPtAdjReadyN1[tempGroup][tempCurPt] = true;

			// 记录2号头校正成功的胶点位置 [2021/6/18 PJJ]
			m_pCheckPostPtN1[tempGroup][tempCurPt].x = m_pAdjStepN1[tempGroup][tempCurPt].x + ptBasePosEpo1.x;
			m_pCheckPostPtN1[tempGroup][tempCurPt].y = m_pAdjStepN1[tempGroup][tempCurPt].y + ptBasePosEpo1.y;
		}
		
		// 完成一个单元数量退出 [2022-11-29 Pizhufan]
		if (tempCurPt % m_iPtArrayNumbs == 0)
		{
			break;
		}
	}

	return TRUE;
}


int CAutoEp::SetTimerClean()
{
	if (0 == g_MachDat.GetPara(MACH_EPC_NUM))
	{
		return 0;
	}

	int tm=g_MachDat.GetPara(MACH_EPC_AFTIMER);
	if(tm < 10)
	{
		tm=10;
		g_MachDat.SetPara(MACH_EPC_AFTIMER, tm);
	}

	m_tmDorpClen.SetTimer(tm*1000);

	return tm;
}

int CAutoEp::GetTimerClean()
{
	if (0 == g_MachDat.GetPara(MACH_EPC_NUM))
	{
		return 0;
	}

	static BOOL bFirst = TRUE;
	if (bFirst)
	{
		bFirst = FALSE;
		return 1;
	}

	return(m_tmDorpClen.IsArrived());
}

int CAutoEp::EpoxyDropClean(BOOL bForce)
{
	if (0 == GetTimerClean() && !bForce)
	{
		return 0;
	}

	if (g_ProgDataEp.GetPosTotalEpc() <= 0)
	{
		g_UserMsgBox.ShowUserMsgBox("排胶点错误，请重新编程！",OK_RED);
		return 1;
	}

	int nDir = g_MachDat.GetPara(MACH_EPC_Z1) - g_MachDat.GetPara(MACH_EP1_Z_READY_POS);
	int zBack = 0;
	if (nDir > 0)// 向下是正方向，回退距离为负数，否则为正数
	{
		zBack = 0 - g_MachDat.GetPara(MACH_EPC_Z_BACK);
	}
	else
	{
		zBack = g_MachDat.GetPara(MACH_EPC_Z_BACK);
	}

	d_run.EpzMvSafePos();
	d_run.EpxyMoveToBasePos();

	d_run.pMtrEpTabX->StopMove();
	d_run.pMtrEpTabY->StopMove();

	if (m_CurDropPt > g_ProgDataEp.GetPosTotalEpc())
	{
		d_run.pMtrEpTabX->MoveAbs(g_MachDat.GetPara(MACH_EPTAB_CLEAN_POS_X));
		d_run.pMtrEpTabY->MoveAbs(g_MachDat.GetPara(MACH_EPTAB_CLEAN_POS_Y));
		d_run.pMtrEpTabX->WaitStop();
		d_run.pMtrEpTabY->WaitStop();
		g_UserMsgBox.ShowUserMsgBox("滴胶排胶位置已满，请即时清洁！",OK_RED);
		m_CurDropPt = 1;
	}

	int tempDroPt = m_CurDropPt + g_MachDat.GetPara(MACH_EPC_NUM);
	BOOL bFirstPt = TRUE;
	int xpos=0,ypos=0;
	while(1)
	{
		if (m_CurDropPt >= tempDroPt)
		{
			break;
		}

		xpos=0;
		ypos=0;
		g_ProgDataEp.GetPosEpc(m_CurDropPt, xpos, ypos);

		d_run.pMtrEpTabX->MoveAbs(xpos);
		d_run.pMtrEpTabY->MoveAbs(ypos);
		d_run.pMtrEpTabX->WaitStop();
		d_run.pMtrEpTabY->WaitStop();
		if (bFirstPt)
		{
			bFirstPt = FALSE;
			Sleep(1000);
		}
		else
		{ 
			Sleep(20);
		}
		

		d_run.pMtrEPZ1->MoveAbs(g_MachDat.GetPara(MACH_EPC_Z1));
		d_run.pMtrEPZ1->WaitStop();
		Sleep(1);

		d_run.pOutBit[OUT_EP1_TRIG]->On();
		d_run.pOutBit[OUT_EP2_TRIG]->On();
		d_run.pOutBit[OUT_EP3_TRIG]->Off();
		Sleep(g_MachDat.GetPara(MACH_EP_EP_DELAY));
		d_run.pOutBit[OUT_EP1_TRIG]->Off();
		d_run.pOutBit[OUT_EP2_TRIG]->Off();
		d_run.pOutBit[OUT_EP3_TRIG]->Off();
		Sleep(g_MachDat.GetPara(MACH_EP_AFTER_EP_DELAY));

		d_run.pMtrEPZ1->MoveRel(zBack);// 抬起
		d_run.pMtrEPZ1->WaitStop();

		m_CurDropPt++;
	}

	d_run.EpzMvSafePos();

	return 0;
}