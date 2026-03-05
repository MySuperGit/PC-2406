#include "StdAfx.h"
#include "../IC_Bond.h"
#include "../AllWork.h"

CAutoDb_A::CAutoDb_A()
{
	m_bDbWhIsRuning = FALSE;

	m_bSingleBdAlg = FALSE;
	m_bSingleStepBd = FALSE;
	m_bSingleBd = FALSE;
	m_bSingleAutoBd = FALSE;
	m_bSingleBdTabIn = FALSE;
	m_bSingleBdTabOut = FALSE;

	m_iMissDieTimes = 1;
	m_nCurFdBonded = 1;
	m_nCurDieBonded = 1;
	m_nCurGroupBonded = 1;
	m_iBdCycle = 0;
	m_Die_Bd_TT = 0;
	m_tmCycle.Start();

	m_bBdOk = FALSE;
	m_bBdStripReady = FALSE;
	m_bCanBd = FALSE;
	m_bBdAlgOk = FALSE;
	m_bWHTabToReadyPos = FALSE;
	m_bWFDieReady = FALSE;
	m_eBdTabPos = eNone;// B固晶台位置


	m_id = 2;
	m_strName = "DB-A";
	m_pProgData = NULL;// 固晶编程数据
	BA = NULL;
	BZ = NULL;
	EJP = NULL;
	pIn_MissDie = NULL;
	pOut_EjpVac = NULL;		//顶针真空
	pOut_ColletVac = NULL;	//吸嘴真空	
	pOut_ColletBlow = NULL;	//吸嘴吹气
	pOut_CollectWeakBlow = NULL;// 吸嘴弱吹
	m_eDbID = eDbPageA;
}

CAutoDb_A::~CAutoDb_A(){}

void CAutoDb_A::Init(DB_PAGEID eDbID)
{
	m_eDbID = eDbID;
	if (eDbPageA == m_eDbID)
	{
		m_id = 2;
		m_strName = "A#DB";
		pOut_EjpVac = d_run.pOut_EjpVac;//顶针真空
		pOut_ColletVac = d_run.pOut_ColletVac;//吸嘴真空	
		pOut_ColletBlow = d_run.pOut_ColletBlow;//吸嘴强气
		pOut_CollectWeakBlow = d_run.pOut_CollectWeakBlow;// 吸嘴弱吹
		pIn_MissDie = d_run.pIn_MissDie;// 漏晶检测
		m_pProgData = &g_ProgDataBd;// 固晶编程数据
		BA = d_run.pMtrBdR;
		BZ = d_run.pMtrBdZ;
		EJP = d_run.pMtrEjpZ;
	}
	else
	{
		m_id = 5;
		m_strName = "B#DB";
		pOut_EjpVac = d_run.pOut_EjpVac_B;//顶针真空
		pOut_ColletVac = d_run.pOut_ColletVac_B;//吸嘴真空	
		pOut_ColletBlow = d_run.pOut_ColletBlow_B;//吸嘴强气
		pOut_CollectWeakBlow = d_run.pOut_CollectWeakBlow_B;// 吸嘴弱吹
		pIn_MissDie = d_run.pIn_MissDie_B;// 漏晶检测
		m_pProgData = &g_ProgDataBd_B;// 固晶编程数据
		BA = d_run.pMtrBdR_B;
		BZ = d_run.pMtrBdZ_B;
		EJP = d_run.pMtrEjpZ_B;
	}
}

int CAutoDb_A::GetMissdieMode()
{
	if (eDbPageA == m_eDbID)
	{
		return g_MachDat.GetPara(MACH_ENABLE_MISSDIE);
	}
	else
	{
		return g_MachDat.GetPara(MACH_ENABLE_MISSDIE_B);
	}
}

int CAutoDb_A::ShowUserMsgBox(CString text, MsgMode mode)
{
	CString str;
	if (eDbPageA == m_eDbID)
	{
		str = "A#" + text;
	}
	else
	{
		str = "B#" + text;
	}
	return g_UserMsgBox.ShowUserMsgBox(str, mode);
}

void CAutoDb_A::LogShow(CString text)
{
	CString str;
	if (eDbPageA == m_eDbID)
	{
		str = "A#" + text;
	}
	else
	{
		str = "B#" + text;
	}
	g_Log.LogShow(str);
}

void CAutoDb_A::LogShow(const char* strOutput, ...)
{
	char strBuffer[4096] = { 0 };
	va_list vlArgs;
	va_start(vlArgs, strOutput);
	_vsnprintf(strBuffer, sizeof(strBuffer) - 1, strOutput, vlArgs);
	va_end(vlArgs);

	CString str;
	if (eDbPageA == m_eDbID)
	{
		str.Format("A#%s", strBuffer);
	}
	else
	{
		str.Format("B#%s", strBuffer);
	}
	g_Log.LogShow(str);
}

void CAutoDb_A::LogShow2(CString text)
{
	CString str;
	if (eDbPageA == m_eDbID)
	{
		str = "A#" + text;
	}
	else
	{
		str = "B#" + text;
	}
	g_Log.LogShow2(str);
}

void CAutoDb_A::LogShow2(const char* strOutput, ...)
{
	char strBuffer[4096] = { 0 };
	va_list vlArgs;
	va_start(vlArgs, strOutput);
	_vsnprintf(strBuffer, sizeof(strBuffer) - 1, strOutput, vlArgs);
	va_end(vlArgs);

	CString str;
	if (eDbPageA == m_eDbID)
	{
		str.Format("A#%s", strBuffer);
	}
	else
	{
		str.Format("B#%s", strBuffer);
	}
	g_Log.LogShow2(str);
}

void CAutoDb_A::Out_ColletVac_On(BOOL bOn)
{
	if (bOn)
	{
		pOut_ColletVac->On();
		pOut_ColletBlow->Off();
		pOut_CollectWeakBlow->Off();
	}
	else
	{
		pOut_ColletVac->Off();
		pOut_ColletBlow->Off();
		pOut_CollectWeakBlow->Off();
	}
}

void CAutoDb_A::Out_ColletBlow_On(BOOL bOn)
{
	if (bOn)
	{
		pOut_ColletBlow->On();
		pOut_ColletVac->Off();
		pOut_CollectWeakBlow->Off();
	}
	else
	{
		pOut_ColletVac->Off();
		pOut_ColletBlow->Off();
		pOut_CollectWeakBlow->Off();
	}
}

void CAutoDb_A::Out_Collet_WeakBlow_On(BOOL bOn)
{
	if (bOn)
	{
		pOut_ColletBlow->Off();
		pOut_ColletVac->Off();
		pOut_CollectWeakBlow->On();
	}
	else
	{
		pOut_ColletVac->Off();
		pOut_ColletBlow->Off();
		pOut_CollectWeakBlow->Off();
	}
}

int CAutoDb_A::GetPara(enum MachID id)
{
	return g_MachDat.GetPageXPara(id, m_eDbID);
}

void CAutoDb_A::SetPara(enum MachID id, int val)
{
	g_MachDat.SetPageXPara(id, val, m_eDbID);
}

BOOL CAutoDb_A::CanPkWF()
{
	if (m_bBdOk) return FALSE; // 固晶已完成，不能取晶
	CAutoWf_A* pAutoWf = &g_AutoDbWf_A; // 固晶台没有准备好，不能取晶

	if (eDbPageB == m_eDbID) pAutoWf = &g_AutoDbWf_B;

	if (GetPara(MACH_WF_SRH_MODE) == 0) // 不识别模式
	{
		if (pAutoWf->WFAutoInOutIsOpen())
		{
			if (pAutoWf->m_bWfTabReady && !pAutoWf->m_bWfTabOver) return TRUE;
		}
		else return TRUE;
	}
	// 芯片台已准备好
	else if (m_bWFDieReady) return TRUE;

	return FALSE;
}

int CAutoDb_A::Step()
{
	/*static int iStep = -1;
	if (iStep != m_step)
	{
	iStep = m_step;
	CString str;
	str.Format("CAutoDbDb::Step=%d",m_step);
	g_Log.LogShow(str);
	}*/
	int rt = 1;
	switch (m_step)
	{
	case 0:
	{
		m_iMissDieTimes = 1;
		Out_ColletVac_On(TRUE);
		BZ->MoveAbs(0);
		BZ->WaitStop();
		EJP->MoveAbs(GetPara(MACH_EJP_RESET));
		EJP->WaitStop();
		BA->MoveAbs(GetPara(MACH_BA_PICK_PRE));
		BA->WaitStop();
		SetNextStep(100);
	}
	break;
	case 100: // 固晶点到位，固晶台有料片，且固晶没有完成
	{
		if (g_AllFlag.m_bStop)
		{
			SetNextStep(9999);
			break;
		}
		if (m_bBdOk || !m_bBdStripReady || !m_bCanBd)
		{
			SleepExms(10);
			break;
		}
		else
		{
			SetNextStep(200);
			break;
		}
	}
	break;

	case 200:// 取晶前判断吸嘴是否堵塞
	{
		Out_ColletVac_On(TRUE);
		if (GetMissdieMode())
		{
			if (pIn_MissDie->Get())
			{
				SleepExms(1);
				if (pIn_MissDie->Get())
				{
					SleepExms(10);
					if (pIn_MissDie->Get())
					{
						g_AllFlag.m_bStop = TRUE;
						EJP->MoveAbs(GetPara(MACH_EJP_RESET));
						EJP->WaitStop();
						ShowUserMsgBox("吸嘴被堵塞,请立即清洗吸嘴 !", OK_RED);
						SetNextStep(9999);
						break;
					}
				}
			}
		}
		SetNextStep(240);
	}
	break;

	case 240:// 芯片是否准备好
	{
		if (g_AllFlag.m_bStop)
		{
			SetNextStep(9999);
			break;
		}
		// 等待芯片准备好，且固晶没有完成
		//if( (m_bWFDieReady && !m_bBdOk) || (GetPara(MACH_WF_SRH_MODE) == 0))
		if (CanPkWF())
		{
			SetNextStep(250);
			break;
		}
		SleepExms(1, 1);
	}
	break;

	case 250:// BA转动到取晶位置
	{
		WaitStopMtr(BA, 1, TRUE);// 补丁
		int nPos = GetPara(MACH_BA_PICK_POS);
		BA->ChangePosMove(nPos);
		//BA->MoveAbs(nPos);
		//BA->WaitStop();
		pOut_EjpVac->On();	
		WaitStopMtr(BA, 1, TRUE);

		SleepExms(GetPara(MACH_BA_PICK_PRE_DELAY), TRUE); //预取延时
		SetNextStep(300);
	}
	break;

	case 300:// BZ下压到取晶位置，取晶完成后回到预取晶高度
	{
		//Out_ColletVac_On(FALSE);// FOR YAOPAN 下压前关闭真空

		if (m_bSingleStepBd)
		{
			if (IDCANCEL == ShowUserMsgBox("单步固晶中，是否继续...", OK_CAN_YEW))
			{
				g_AllFlag.m_bStop = TRUE;
				SetNextStep(9999);
				break;
			}
		}
		BZ->MoveAbs(GetPara(MACH_BZ_PICK_POS));
		WaitStopMtr(BZ, 1, TRUE);

		//Out_ColletVac_On(TRUE);// FOR YAOPAN 下压后打开真空


		if (m_bSingleStepBd)
		{
			if (IDCANCEL == ShowUserMsgBox("单步固晶中，是否继续...", OK_CAN_YEW))
			{
				BZ->MoveAbs(GetPara(MACH_BZ_PICK_RESET));
				BZ->WaitStop();
				g_AllFlag.m_bStop = TRUE;
				SetNextStep(9999);
				break;
			}
		}
		EJP->MoveAbs(GetPara(MACH_EJP_PICK_POS));//顶针顶起到Z取晶位
		WaitStopMtr(EJP, 1, TRUE);

		// 顶针当前使用次数加1
		int nTimes = GetPara(MACH_CURR_EJP_NUM) + 1;
		SetPara(MACH_CURR_EJP_NUM, nTimes);
		if (nTimes >= GetPara(MACH_EJP_NUM_MAX))
		{
			ShowUserMsgBox("顶针使用次数达到上限!", OK_RED);
			BZ->MoveAbs(GetPara(MACH_BZ_PICK_RESET));
			BZ->WaitStop();
			g_AllFlag.m_bStop = TRUE;
			SetNextStep(9999);
			break;
		}

		// 吸嘴当前使用次数加1
		nTimes = GetPara(MACH_CURR_NZ_NUM) + 1;
		SetPara(MACH_CURR_NZ_NUM, nTimes);
		if (nTimes >= GetPara(MACH_NZ_NUM_MAX))
		{
			ShowUserMsgBox("吸嘴使用次数达到上限.", OK_RED);

			BZ->MoveAbs(GetPara(MACH_BZ_PICK_RESET));
			BZ->WaitStop();
			g_AllFlag.m_bStop = TRUE;
			SetNextStep(9999);
			break;
		}

		if (m_bSingleStepBd)
		{
			if (IDCANCEL == ShowUserMsgBox("单步固晶中，是否继续...", OK_CAN_YEW))
			{
				BZ->MoveAbs(GetPara(MACH_BZ_PICK_RESET));
				EJP->MoveAbs(GetPara(MACH_EJP_RESET));
				EJP->WaitStop();
				BZ->WaitStop();
				g_AllFlag.m_bStop = TRUE;
				SetNextStep(9999);
				break;
			}
		}

		//Out_ColletVac_On(TRUE);// FOR YAOPAN 下压后打开真空

		SleepExms(GetPara(MACH_BA_PICK_DELAY), TRUE); //取晶延时
		BZ->MoveAbs(GetPara(MACH_BZ_PICK_RESET));
		WaitStopMtr(BZ, 1, TRUE);

		if (m_bSingleStepBd)
		{
			if (IDCANCEL == ShowUserMsgBox("单步固晶中，是否继续...", OK_CAN_YEW))
			{
				g_AllFlag.m_bStop = TRUE;
				SetNextStep(9999);
				break;
			}
		}
		SetNextStep(400);
	}
	break;

	case 360:// 漏晶后重新取晶 
	{
		EJP->MoveAbs(GetPara(MACH_EJP_RESET));
		BA->MoveAbs(GetPara(MACH_BA_CLEAR_POS));

		WaitStopMtr(EJP, 1, TRUE);
		WaitStopMtr(BA, 1, TRUE);

		m_bWFDieReady = FALSE;

		pOut_EjpVac->Off();
		Out_ColletBlow_On(TRUE);
		SleepExms(GetPara(MACH_BA_BOND_CEAR_BLOW_DELAY), TRUE);
		Out_ColletBlow_On(FALSE);
		BA->MoveAbs(GetPara(MACH_BA_PICK_PRE));
		SetNextStep(200);
	}
	break;

	case 400:// BA转动到预固位置
	{
		BA->MoveAbs(GetPara(MACH_BA_BOND_PRE));
		BZ->MoveAbs(GetPara(MACH_BZ_BOND_RESET));
		EJP->MoveAbs(GetPara(MACH_EJP_RESET));
		// 固晶方向是正的
		int dir = GetPara(MACH_BA_BOND_POS) > 0 ? 1 : 0;
		while (BA->IsMoving())
		{
			if (dir)
			{
				if (BA->GetEncPos() > GetPara(MACH_BA_PICK_PRE)) break;
			}
			else
			{
				if (BA->GetEncPos() < GetPara(MACH_BA_PICK_PRE)) break;
			}
			SleepExms(1);
		}

		m_bWFDieReady = FALSE;

		WaitStopMtr(EJP, 1, TRUE);
		WaitStopMtr(BZ, 1, TRUE);

		pOut_EjpVac->Off();


		if (m_bSingleStepBd)
		{
			if (IDCANCEL == ShowUserMsgBox("单步固晶中，是否继续...", OK_CAN_YEW))
			{
				g_AllFlag.m_bStop = TRUE;
				SetNextStep(9999);
				break;
			}
		}

		SetNextStep(500);
	}
	break;

	case 500:// BA转动到固晶位置
	{
		//吸起晶片后不能暂停
		//if (g_AllFlag.m_bStop)
		//{
		//	SetNextStep(9999);
		//	break;
		//}

		//吸起晶片后，工作台已经停止了，并且没有准备好，这里要停止，不然会卡死
		if (!m_bDbWhIsRuning && !m_bWHTabToReadyPos)
		{
			SetNextStep(9999);
			break;
		}
		if (!m_bWHTabToReadyPos)
		{
			SleepExms(1, 1);
			break;
		}
		WaitStopMtr(BA, 1, TRUE);// 补丁
		BA->ChangePosMove(GetPara(MACH_BA_BOND_POS));
		//BA->MoveAbs(GetPara(MACH_BA_BOND_POS));
		//BA->WaitStop();
		SetNextStep(600);

	}
	break;

	case 600:// 固晶前漏晶检测并等待BA停稳
	{
		WaitStopMtr(BA, 1, TRUE);

		if (GetMissdieMode())
		{
			if (pIn_MissDie->Get() == 0)
			{
				SleepExms(1);
				if (pIn_MissDie->Get() == 0)
				{
					SleepExms(10);
					if (pIn_MissDie->Get() == 0)
					{
						m_iMissDieTimes++;
						m_iMissDieCounts++;
						SetPara(MACH_MISS_DIE_TIMES, m_iMissDieCounts);
						if (m_iMissDieTimes > GetPara(MACH_BA_MISSDIE_CNT))
						{
							if (ShowUserMsgBox("吸嘴漏晶次数过多！", OK_RED))
							{
								Out_ColletVac_On(FALSE);
								EJP->MoveAbs(GetPara(MACH_EJP_RESET));
								EJP->WaitStop();
								g_AllFlag.m_bStop = TRUE;
								SetNextStep(9999);
								break;
							}
						}
					}
					SetNextStep(360); //去吹
					break;
				}
			}
			m_iMissDieTimes = 1;
		}

		SleepExms(GetPara(MACH_BA_BOND_PRE_DELAY), TRUE);//预固延迟
		if (m_bSingleStepBd)
		{
			if (IDCANCEL == ShowUserMsgBox("单步固晶中，是否继续...", OK_CAN_YEW))
			{
				g_AllFlag.m_bStop = TRUE;
				SetNextStep(9999);
				break;
			}
		}
		SetNextStep(700);
	}
	break;

	case 700:// BZ下压，固晶延时，BZ抬起
	{
		BZ->MoveAbs(GetPara(MACH_BZ_BOND_POS));
		WaitStopMtr(BZ, 1, TRUE);
		if (m_bSingleStepBd)
		{
			if (IDCANCEL == ShowUserMsgBox("单步固晶中，是否继续...", OK_CAN_YEW))
			{
				BZ->MoveAbs(GetPara(MACH_BZ_BOND_RESET));
				BZ->WaitStop();
				g_AllFlag.m_bStop = TRUE;
				SetNextStep(9999);
				break;
			}
		}

		// // 强吹
		g_iBlowMode == 0 ? Out_Collet_WeakBlow_On(TRUE) : Out_ColletVac_On(TRUE);
		if (m_nCurGroupBonded == 1 && m_nCurDieBonded == 1)
		{
			SleepExms(GetPara(MACH_BA_BOND_DELAY) + 10);
		}
		else
		{
			SleepExms(GetPara(MACH_BA_BOND_DELAY), TRUE);
		}

		SleepExms(GetPara(MACH_BA_BOND_POST_DELAY),TRUE);

		BZ->MoveAbs(GetPara(MACH_BZ_BOND_RESET));
		WaitStopMtr(BZ, 1, TRUE);
		Out_ColletVac_On(TRUE);// 打开真空关闭吹气

		//固晶完成后，点位增加
		if (m_pProgData->m_bEnableFd)
		{
			m_nCurFdBonded++;
			if (m_nCurFdBonded > m_pProgData->m_iTTFd)
			{
				m_nCurDieBonded++;
				m_nCurFdBonded = 1;
			}
		}
		else
		{
			m_nCurDieBonded++;
		}
		m_Die_Bd_TT++;
		SetPara(MACH_DIE_BD_TOTAL, m_Die_Bd_TT);
		m_iBdCycle = m_tmCycle.Getms();
		m_tmCycle.Start();


		if (m_pProgData->m_bEnableFd)
		{
			if (m_nCurFdBonded > m_pProgData->m_iTTFd)
			{
				m_nCurDieBonded++;
				m_nCurFdBonded = 1;
			}
		}

		if (m_pProgData->IsDisabledPt(m_nCurGroupBonded, m_nCurDieBonded))
		{
			m_nCurDieBonded = 1;
			m_nCurGroupBonded++;
			m_bBdAlgOk = FALSE;
			if (m_nCurGroupBonded > m_pProgData->GetGroupTotal()) m_bBdOk = TRUE;
		}

		if (m_bSingleStepBd)
		{
			if (IDCANCEL == ShowUserMsgBox("单步固晶中，是否继续...", OK_CAN_YEW))
			{
				g_AllFlag.m_bStop = TRUE;
				SetNextStep(9999);
				break;
			}
		}
		SetNextStep(800);
	}
	break;

	case 800: // 摆臂摆过预备固晶位置，就拍照
	{
		int nPos = GetPara(MACH_BA_PICK_PRE);	// 取预取位置
		if (g_AllFlag.m_bStop || m_bSingleBd || m_bSingleStepBd || (m_bSingleAutoBd && m_bBdOk))
		{
			nPos = GetPara(MACH_BA_CLEAR_POS); // 清洗位
		}
		BA->MoveAbs(nPos);
		while (BA->IsMoving())
		{
			if (GetPara(MACH_BA_PICK_POS) > 0)//吸晶方向是正的
			{
				if (BA->GetEncPos() > GetPara(MACH_BA_BOND_PRE)) break; // 固晶位置
			}
			else
			{
				if (BA->GetEncPos() < GetPara(MACH_BA_BOND_PRE)) break; // 固晶位置
			}
			SleepExms(1, TRUE);
		}

		m_bWHTabToReadyPos = FALSE; // 发动一下个固晶位置

		if (g_AllFlag.m_bStop || m_bSingleBd || m_bSingleStepBd || (m_bSingleAutoBd && m_bBdOk))
		{
			BA->StopMove();
			BA->WaitStop();
			BA->ConstMove(GetPara(MACH_BA_CLEAR_POS), 5);
			BA->WaitStop();
			SetNextStep(9999);
			break;
		}
		//Out_ColletVac_On(TRUE);// 打开吸嘴真空
		SetNextStep(100);
	}
	break;

	case 9999:
	{
		BZ->MoveAbs(0);
		BZ->WaitStop();

		EJP->MoveAbs(GetPara(MACH_EJP_RESET));
		EJP->WaitStop();

		BA->StopMove();
		BA->WaitStop();
		BA->ConstMove(GetPara(MACH_BA_CLEAR_POS), 5);
		BA->WaitStop();

		Out_ColletVac_On(FALSE);
		pOut_EjpVac->Off(); // 顶针真空

		g_AllFlag.m_bStop = TRUE;
		rt = 0;
	}
	}
	return rt;
}