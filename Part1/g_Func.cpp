#include "StdAfx.h"
#include "g_Func.h"
#include "allwork.h"

void DoEvent()
{
	MSG s_msg;
	if(PeekMessage(&s_msg, NULL, 0, 0,PM_NOREMOVE))
	{
		if (GetMessage(&s_msg, NULL, 0, 0))
		{
			TranslateMessage(&s_msg);
			DispatchMessage(&s_msg);
		}
	}
}

int SleepExms(int ms,BOOL bCpu)
{
	if (ms <= 0) return 1;

	if (!bCpu || ms > 15)
	{
		Sleep(ms);
		return 1;
	}

	LARGE_INTEGER t1, t2, tc; 
	double dftemp = 0;
	double time = 0;

	QueryPerformanceFrequency(&tc); 
	QueryPerformanceCounter(&t1); 
	while(1)
	{
		QueryPerformanceCounter(&t2); 
		dftemp = (t2.QuadPart- t1.QuadPart);
		time = dftemp*1000000.0/(tc.QuadPart);
		//if((time <= timeus)&&((ifswitchthread > 0)))
		if(time/1000 >= ms)
		{  
			break;
		}
	}
	return(1);
}

int WaitStopMtr(CBaseMotor* pMtr,int ms,BOOL bCpu)
{
	if (NULL == pMtr)
	{
		return 0;
	}
	while (pMtr->IsMoving())
	{
		SleepExms(ms,bCpu);
	}
	return 1;
}


CExCute_Run::CExCute_Run()
{
	for (int i = 0; i < MAX_CLAW; i++)
	{
		m_pClawList[i] = new ClawInfo;
	}

	m_bFirstHome = TRUE;
	for (int i = 0; i < CAN_1_CARD_MAX; i++)
	{
		m_JotCtrlCard.InitCardNo(CAN_1_ID, i);
	}
	for (int i = 0; i < CAN_2_CARD_MAX; i++)
	{
		m_JotCtrlCard.InitCardNo(CAN_2_ID, i);
	}

	// 创建马达对象------------------------------------------------------------------------------------------
	CBaseMotor* pMotor;
	int nCan1AxisMax = CAN_1_CARD_MAX * MAX_AXIS;
	for (int i=0;i< nCan1AxisMax;i++)
	{
		pMotor = new CJotMotor8(CAN_1_ID, i);// 指定Can号和轴号
		pMotor->SetCardInitOK(m_JotCtrlCard.m_bCardInit[CAN_1_ID][i % MAX_AXIS]);
		m_VecAllMtr.push_back(pMotor);
	}

	int nCan2AxisMax = (CAN_2_CARD_MAX + 1) * MAX_AXIS;
	for (int i = 0; i < nCan2AxisMax; i++)
	{
		pMotor = new CJotMotor8(CAN_2_ID, i);
		pMotor->SetCardInitOK(m_JotCtrlCard.m_bCardInit[CAN_2_ID][i % MAX_AXIS]);
		m_VecAllMtr.push_back(pMotor);
	}
	//----------------------------------------------------------------------------------------------------------

	// 创建输入输出------------------------------------------------------------------
	int nIOMaxCan1 = 16 * CAN_1_CARD_MAX;
	int nIOMaxCan2 = 16 * CAN_2_CARD_MAX;
	for (int i=0;i< nIOMaxCan1;i++)
	{
		pInBit[i] = new CAxisInBit(CAN_1_ID, i / 16, i % 16);
		m_VecAllOut.push_back(new COutBit(CAN_1_ID, i / 16, i % 16));
		pOutBit[i] = m_VecAllOut[i];
		pOutBit[i]->Off();
	}
	
	for (int i = 0; i < nIOMaxCan2; i++)
	{
		pInBit[nIOMaxCan1+i] = new CAxisInBit(CAN_2_ID, i / 16, i % 16);
		m_VecAllOut.push_back(new COutBit(CAN_2_ID, i / 16, i % 16));
		pOutBit[nIOMaxCan1 +i] = NULL;
	}
	//--------------------------------------------------------------------------------

	// 创建Pwm-----------------------------------------------------------------------------------------------
	for (size_t i=0;i< 6 * CAN_1_CARD_MAX;i++)
	{
		m_VecAllPwm.push_back(new COutPWM(CAN_1_ID,i/6,i%6));
	}
	for (size_t i = 0; i < 6 * CAN_2_CARD_MAX; i++)
	{
		m_VecAllPwm.push_back(new COutPWM(CAN_2_ID, i / 6, i % 6));
	}
	//创建Pwm结束----------------------------------------------------------------------------------------------
	//pIn_MissDie = new CInBit(CUR_CAN_NO,1,0);
	pIn_MissDie = pInBit[IN_MISS_DIE];
	pIn_MissDie_B = pInBit[IN_MISS_DIE2];

	pwm_SjLight		= NULL;	//刷胶检测光源
	pwm_BdLight		= NULL;	//A#固晶台光源
	pwm_WfLight		= NULL;	//A#晶圆台光源
	pwm_WfLight2	= NULL; //A#晶圆台测灯
	pwm_BdLight_B	= NULL;	//B#固晶台光源
	pwm_WfLight_B	= NULL;	//B#晶圆台光源
	pwm_WfLight2_B	= NULL; //B#晶圆台测灯
	pwm_EpCalLight	= NULL;
	pwm_EpLight1	= NULL;
	pwm_EpLight2	= NULL;

	Init_MtrLib();
}

CExCute_Run::~CExCute_Run()
{
	for (int i = 0; i < MAX_CLAW; i++)
	{
		if (m_pClawList[i] != NULL)
		{
			delete m_pClawList[i];
			m_pClawList[i] = NULL;
		}
	}

	for (size_t i=0;i< m_VecAllMtr.size();i++)
	{
		if (m_VecAllMtr[i] != NULL)
		{
			delete (CJotMotor8*)m_VecAllMtr[i];
			m_VecAllMtr[i] = NULL;
		}
	}

	for (size_t i=0;i< m_VecAllOut.size();i++)
	{
		if (pInBit[i] != NULL)
		{
			delete pInBit[i];
			pInBit[i] = NULL;
		}
		
		if (m_VecAllOut[i] != NULL)
		{
			delete m_VecAllOut[i];
			m_VecAllOut[i] = NULL;
		}
	}

	for (size_t i = 0; i < m_VecAllPwm.size(); i++)
	{
		if (m_VecAllPwm[i] != NULL)
		{
			delete m_VecAllPwm[i];
			m_VecAllPwm[i] = NULL;
		}
	}
	/*if (pIn_MissDie)
	{
		delete pIn_MissDie;
		pIn_MissDie = NULL;
	}*/
}

void CExCute_Run::UpDateText()
{
	//--1卡
	pMtrDnPkY->SetMtrName("A#取料Y轴"); // 取料Y轴
	pMtrDnSjTabX->SetMtrName("A#刷胶台X轴"); // 刷胶台X轴
	pMtrDnSjTabY->SetMtrName("A#刷胶台Y轴"); // 刷胶台Y轴
	pMtrDnSjZ->SetMtrName("A#刷胶Z轴"); // 刷胶Z轴
	pMtrDnSjX->SetMtrName("A#刷胶X轴"); // 刷胶X轴
	pMtrBLueTapePkR->SetMtrName("蓝膜料爪R轴"); // 蓝膜取料爪R轴
	//pMtrBLueTapeLcZ->SetMtrName("蓝膜料槽Z轴"); // 蓝膜料槽Z轴
	pMtrWFR->SetMtrName("A#晶圆台R轴"); // A晶圆台R轴
	//--2卡
	pMtrWHX->SetMtrName("A#固晶台X轴"); // 固晶台X轴
	pMtrWHY->SetMtrName("A#固晶台Y轴"); // 固晶台Y轴
	pMtrWFX->SetMtrName("A#晶圆台X轴"); // 晶圆台X轴
	pMtrWFY->SetMtrName("A#晶圆台Y轴"); // 晶圆台Y轴
	pMtrBdR->SetMtrName("A#大摆臂R轴"); // 大摆臂X轴
	pMtrBdZ->SetMtrName("A#大摆臂Z轴"); // 大摆臂Z轴
	pMtrEjpZ->SetMtrName("A#顶针Z轴"); // 顶针Z轴
	pMtrSend1X->SetMtrName("1#送料爪X轴"); // 送料爪1X轴
	//--3卡
	pMtrWHX_B->SetMtrName("B#固晶台X轴"); // 固晶台X轴
	pMtrWHY_B->SetMtrName("B#固晶台Y轴"); // 固晶台Y轴
	pMtrWFX_B->SetMtrName("B#晶圆台X轴"); // 晶圆台X轴
	pMtrWFY_B->SetMtrName("B#晶圆台Y轴"); // 晶圆台Y轴
	pMtrBdR_B->SetMtrName("B#大摆臂R轴"); // 大摆臂X轴
	pMtrBdZ_B->SetMtrName("B#大摆臂Z轴"); // 大摆臂Z轴
	pMtrEjpZ_B->SetMtrName("B#顶针Z轴"); // 顶针Z轴
	pMtrWFR_B->SetMtrName("B#晶圆台R轴"); // B晶圆台R轴
	//--4卡
	pMtrSend2X->SetMtrName("2#送料爪X轴"); // 送料爪2X轴
    //------------弃用------------------------------------------
	pMtrEPX1->SetMtrName("1点胶头X轴"); // 1点胶头X轴
	pMtrEPY1->SetMtrName("1点胶头Y轴"); // 1点胶头Y轴
	pMtrEPZ1->SetMtrName("1点胶头Z轴"); // 1点胶头Z轴
	pMtrEPX2->SetMtrName("2点胶头X轴"); // 2点胶头X轴
	pMtrEPY2->SetMtrName("2点胶头Y轴"); // 2点胶头Y轴
	pMtrEPZ2->SetMtrName("2点胶头Z轴"); // 2点胶头Z轴
	pMtrEpTabX->SetMtrName("点胶台X轴"); // 点胶台X轴
	pMtrEpTabY->SetMtrName("点胶台Y轴"); // 点胶台Y轴
	pMtrDnPkZ->SetMtrName("取料Z轴"); // 取料Z轴
}

int CExCute_Run::Init_MtrLib()
{
	pMtrDnPkY		= m_VecAllMtr[0]; //--1卡
	pMtrDnSjX		= m_VecAllMtr[1];
	pMtrDnSjZ		= m_VecAllMtr[2];
	pMtrDnSjTabY	= m_VecAllMtr[3];
	pMtrDnSjTabX	= m_VecAllMtr[4];
	pMtrBLueTapePkR = m_VecAllMtr[5]; 
	pMtrSend2X		= m_VecAllMtr[6];
	pMtrWFR			= m_VecAllMtr[7]; 
	pMtrWFX			= m_VecAllMtr[8]; //--2卡
	pMtrWFY			= m_VecAllMtr[9];
	pMtrEjpZ		= m_VecAllMtr[10];
	pMtrWHX			= m_VecAllMtr[11];
	pMtrWHY			= m_VecAllMtr[12];
	pMtrBdR			= m_VecAllMtr[13];
	pMtrBdZ			= m_VecAllMtr[14];
	pMtrSend1X		= m_VecAllMtr[15];
	pMtrBdR_B		= m_VecAllMtr[16]; //--3卡
	pMtrBdZ_B		= m_VecAllMtr[17];
	pMtrEjpZ_B		= m_VecAllMtr[18];
	pMtrWHX_B		= m_VecAllMtr[19];
	pMtrWHY_B		= m_VecAllMtr[20];
	pMtrWFX_B		= m_VecAllMtr[21];
	pMtrWFY_B		= m_VecAllMtr[22];
	pMtrWFR_B		= m_VecAllMtr[23];
	
	//------------弃用------------------------------------------
	{
		int i = 24;
		pMtrDnPkZ	= m_VecAllMtr[i++];
		pMtrEpTabX	= m_VecAllMtr[i++];
		pMtrEpTabY	= m_VecAllMtr[i++];
		pMtrEPX1	= m_VecAllMtr[i++];
		pMtrEPY1	= m_VecAllMtr[i++];
		pMtrEPX2	= m_VecAllMtr[i++];
		pMtrEPY2	= m_VecAllMtr[i++];
		pMtrEPZ1	= m_VecAllMtr[i++];
		pMtrEPZ2	= m_VecAllMtr[i++];
		UpDateText();

		//Z#轴
		m_VecHomeMtr.push_back(pMtrBdZ);
		m_VecHomeMtr.push_back(pMtrEjpZ);
		m_VecHomeMtr.push_back(pMtrBdZ_B);
		m_VecHomeMtr.push_back(pMtrEjpZ_B);
		//m_VecHomeMtr.push_back(pMtrBLueTapeLcZ);
		m_VecHomeMtr.push_back(pMtrDnSjZ);

		m_VecHomeMtr.push_back(pMtrDnPkY);
		m_VecHomeMtr.push_back(pMtrDnSjTabY);
		m_VecHomeMtr.push_back(pMtrDnSjTabX);
		m_VecHomeMtr.push_back(pMtrDnSjX);
		m_VecHomeMtr.push_back(pMtrBLueTapePkR);

		m_VecHomeMtr.push_back(pMtrWFX);
		m_VecHomeMtr.push_back(pMtrWFY);
		m_VecHomeMtr.push_back(pMtrWFR);
		m_VecHomeMtr.push_back(pMtrBdR);
		m_VecHomeMtr.push_back(pMtrWHY);
		m_VecHomeMtr.push_back(pMtrWHX);

		m_VecHomeMtr.push_back(pMtrWFX_B);
		m_VecHomeMtr.push_back(pMtrWFY_B);
		m_VecHomeMtr.push_back(pMtrWFR_B);
		m_VecHomeMtr.push_back(pMtrBdR_B);
		m_VecHomeMtr.push_back(pMtrWHY_B);
		m_VecHomeMtr.push_back(pMtrWHX_B);
		m_VecHomeMtr.push_back(pMtrSend2X);
		m_VecHomeMtr.push_back(pMtrSend1X);
	}
	/*for (size_t i = 0; i < m_VecAllOut.size(); i++)
	{ 
		pOutBit[i] = m_VecAllOut[i];	
	}*/

	pOut_EjpVac = pOutBit[OUT_EJP_VAC];
	pOut_ColletVac = pOutBit[OUT_NZ_VAC];
	pOut_ColletBlow = pOutBit[OUT_NZ_BLOW];
	pOut_CollectWeakBlow = pOutBit[OUT_NZ_WEAK_BLOW];

	pOut_EjpVac_B = pOutBit[OUT_EJP_B_VAC];
	pOut_ColletVac_B = pOutBit[OUT_NZ_B_VAC];
	pOut_ColletBlow_B = pOutBit[OUT_NZ_B_BLOW];
	pOut_CollectWeakBlow_B = pOutBit[OUT_NZ_B_WEAK_BLOW];

	//1
	pwm_SjLight = m_VecAllPwm[0];		//刷胶检测光源
	pwm_EpLight1 = m_VecAllPwm[1];		//1点胶光源--NULL
	pwm_EpLight2 = m_VecAllPwm[2];		//2点胶光源---NULL
	pwm_EpCalLight = m_VecAllPwm[3];	//点胶检测光源---NULL

	// 2
	pwm_WfLight = m_VecAllPwm[6];		//A#晶圆台光源
	pwm_BdLight = m_VecAllPwm[7];		//A#固晶台光源

	// 3
	pwm_WfLight_B = m_VecAllPwm[12];	//B#晶圆台光源
	pwm_BdLight_B = m_VecAllPwm[13];	//B#固晶台光源

	pwm_WfLight2 = m_VecAllPwm[18];		//A#晶圆台测灯
	pwm_WfLight2_B = m_VecAllPwm[19];	//B#晶圆台测灯
	
	LoadIOSetting();
	UpdatePwmValue();
	LED_Yellow();

	return 0;
}

// 初始化料爪：不能放构造函数中调用，运行对象可能还没有创建
void CExCute_Run::InitClawList()
{
	// Claw1
	m_pClawList[0]->strUserName	= "料槽取料爪";
	m_pClawList[0]->pMtrClawX	= pMtrDnPkY;
	m_pClawList[0]->pSynClawX	= NULL;// 左右气缸
	m_pClawList[0]->pMtrClawZ	= NULL;
	m_pClawList[0]->pSynClawZ	= pOutBit[OUT_PK_CLAW_UD_SYN];// 上下气缸
	m_pClawList[0]->pOutBitVac	= pOutBit[OUT_PK_CLAW_VAC];// 料爪真空
	m_pClawList[0]->pInBitVac	= pInBit[IN_DN_PK_CLAW_READY];// 有料感应

	// Claw2
	m_pClawList[1]->strUserName = "1#送料爪";
	m_pClawList[1]->pMtrClawX	= pMtrSend1X;
	m_pClawList[1]->pSynClawX	= NULL/*pOutBit[OUT_SEND1_LR_SYN]*/;// 左右气缸
	m_pClawList[1]->pMtrClawZ	= NULL;
	m_pClawList[1]->pSynClawZ	= pOutBit[OUT_SEND1_UD_SYN];// 上下气缸
	m_pClawList[1]->pOutBitVac	= pOutBit[OUT_SEND_CLAW1_VAC];// 料爪真空
	m_pClawList[1]->pInBitVac	= pInBit[IN_SEND_CLAW_READY];// 有料感应

	// Claw3
	m_pClawList[2]->strUserName = "2#送料爪";
	m_pClawList[2]->pMtrClawX	= pMtrSend2X;
	m_pClawList[2]->pSynClawX	= NULL/*d_run.pOutBit[OUT_SEND2_LR_SYN]*/; // 左右气缸
	m_pClawList[2]->pMtrClawZ	= NULL;
	m_pClawList[2]->pSynClawZ	= pOutBit[OUT_SEND2_UD_SYN];// 上下气缸
	m_pClawList[2]->pOutBitVac	= pOutBit[OUT_SEND_CLAW2_VAC];// 料爪真空
	m_pClawList[2]->pInBitVac	= pInBit[IN_SEND_CLAW2_READY];// 有料感应

	g_AutoPkDn.m_pClaw		= m_pClawList[0];		// --料槽取料爪
	g_AutoBdTab1Out.m_pClaw = m_pClawList[1];	// --A#固晶料爪
	g_AutoBdTab2Out.m_pClaw = m_pClawList[2];	// --B#固晶料爪
}

void CExCute_Run::LoadIOSetting()
{
	CString strPath, strKeyName;
	strPath.Format("%sConfig\\IOSetting.ini", GetAppFolder());

	for (size_t i = 0; i < INBIT_INDEX_END; i++)
	{
		strKeyName.Format(_T("IN_%02d"), i);
		int nRet = CIniFile::GetLong(strPath, "INReverse", strKeyName, 0, TRUE);
		pInBit[i]->SetReverse(nRet); // 取反
	}
}


void CExCute_Run::UpdatePwmValue()
{
	if (pwm_SjLight)
	{
		pwm_SjLight->Out(g_MachDat.GetPara(MACH_SJ_LIGHT));
	}
	if (pwm_BdLight)
	{
		pwm_BdLight->Out(g_Ins.GetPara(eCCD_WH1,eLIGHT));
	}
	if (pwm_WfLight)
	{
		pwm_WfLight->Out(g_Ins.GetPara(eCCD_WF1,eLIGHT));
	}
	if (pwm_WfLight2)
	{
		pwm_WfLight2->Out(g_MachDat.GetPara(MACH_WF_LIGHT2));
	}

	if (pwm_BdLight_B)
	{
		pwm_BdLight_B->Out(g_Ins.GetPara(eCCD_WH2, eLIGHT));
	}
	if (pwm_WfLight_B)
	{
		pwm_WfLight_B->Out(g_Ins.GetPara(eCCD_WF2, eLIGHT));
	}
	if (pwm_WfLight2_B)
	{
		pwm_WfLight2_B->Out(g_MachDat.GetPara(MACH_WF_LIGHT2_B));
	}

	if (pwm_EpCalLight)
	{
		pwm_EpCalLight->Out(g_MachDat.GetPara(MACH_EPCAL_LIGHT));
	}

	if (pwm_EpLight1)
	{
		pwm_EpLight1->Out(g_MachDat.GetPara(MACH_EP_LIGHT1));
	}

	if (pwm_EpLight2)
	{
		pwm_EpLight2->Out(g_MachDat.GetPara(MACH_EP_LIGHT2));
	}

	//if (pwm_PkRcLight)
	//{
	//	pwm_PkRcLight->Out(g_MachDat.GetPara(MACH_PK_RC_LIGHT));
	//}
	//if (pwm_RcLight)
	//{
	//	pwm_RcLight->Out(g_MachDat.GetPara(MACH_RC_LIGHT));
	//}
}

BOOL CExCute_Run::BdTabOutIsSafe()
{
	//return g_AllFlag.m_bBdTab2InSafePos;
	// B#固晶台X轴大于预进料位置, A#固晶台可以安全出料
	if (pMtrWHX_B->GetEncPos() > g_MachDat.GetPageXPara(MACH_BDTAB_PREP_INPUT_X, 1) - 100)
	{
		return TRUE;
	}
	return FALSE;
}

BOOL CExCute_Run::BdTabOutIsSafe_B()
{
	return g_AllFlag.m_bPart2TabInSafePos;
}

BOOL CExCute_Run::EpzMvSafePos()
{
	int nZ1 = g_MachDat.GetPara(MACH_EP1_Z_READY_POS);
	//int nZ2 = g_MachDat.GetPara(MACH_EP2_Z_READY_POS) ;

	if (pMtrEPZ1->GetPos() == nZ1 /*&& pMtrEPZ2->GetPos() == nZ2*/) return TRUE;

	pMtrEPZ1->MoveAbs(nZ1);
	//pMtrEPZ2->MoveAbs(nZ2);

	pMtrEPZ1->WaitStop();
	//pMtrEPZ2->WaitStop();

	Sleep(100);

	return TRUE;
	
}

void CExCute_Run::EpxyMoveToBasePos()
{
	return;
	//if (!Get_AllReadOk()) return ;

	int xpos=0,ypos=0;
	bool bFlagMv=false;
	xpos = g_MachDat.GetPara(MACH_F_EP1_X_READY_POS);
	ypos = g_MachDat.GetPara(MACH_F_EP1_Y_READY_POS);
	if (xpos != pMtrEPX1->GetPos() || ypos != pMtrEPY1->GetPos())
	{
		pMtrEPX1->MoveAbs(xpos);
		pMtrEPY1->MoveAbs(ypos);
		bFlagMv=true;
	}

	xpos = g_MachDat.GetPara(MACH_F_EP2_X_READY_POS);
	ypos = g_MachDat.GetPara(MACH_F_EP2_Y_READY_POS);
	if (xpos != pMtrEPX2->GetPos() || ypos != pMtrEPY2->GetPos())
	{
		pMtrEPX2->MoveAbs(xpos);
		pMtrEPY2->MoveAbs(ypos);
		bFlagMv=true;
	}		
	pMtrEPX1->WaitStop();
	pMtrEPX2->WaitStop();
	pMtrEPY1->WaitStop();
	pMtrEPY2->WaitStop();

	if (bFlagMv)
	{
		//Sleep(500);
	}
}


int CExCute_Run::Exit_MtrSys()
{
	m_JotCtrlCard.ExitMotionSystem();
	return 1;
}

void CExCute_Run::AbortAllMtr()
{
	for (vector<CBaseMotor*>::const_iterator iter = m_VecAllMtr.cbegin();
		iter != m_VecAllMtr.cend();++iter)
	{
		(*iter)->StopMove();
	}
}

BOOL CExCute_Run::Get_AllReadOk()
{
	if (g_bOffLineWork) return TRUE;

	if (g_UserMsgBox.GetUserMsgFlag())
	{
		return FALSE;
	}

	if (pInBit[IN_ABORT]->Get())
	{
		g_UserMsgBox.ShowUserMsgBox("急停保护信号触发！", OK_RED);
		return FALSE;
	}

	if (pInBit[IN_ALL_SYN]->Get())
	{
		g_UserMsgBox.ShowUserMsgBox("正压保护信号报警！", OK_RED);
		return FALSE;
	}

	/*if (d_run.pInBit[IN_ALL_VAC]->Get())
	{
		g_UserMsgBox.ShowUserMsgBox("负压保护信号报警！", OK_RED);
		return FALSE;
	}*/

	if (!IsAllMtrHomeOK())
	{
		g_UserMsgBox.ShowUserMsgBox("电机没有全部归零!", OK_RED);
		return FALSE;
	}

	if (m_bAbortError)
	{
		g_UserMsgBox.ShowUserMsgBox("机台断电急停后要重新归位！", OK_RED);
		return FALSE;
	}

	return TRUE;
}

BOOL CExCute_Run::IsAllMtrHomeOK()
{
	for (vector<CBaseMotor*>::const_iterator iter = m_VecHomeMtr.cbegin();
		iter != m_VecHomeMtr.cend();++iter)
	{
		if (!((*iter)->IsHomeOk())) return FALSE;
	}
	
	return TRUE;
}

BOOL CExCute_Run::AllMotorHome()
{
	BOOL homeOk = FALSE;
	if (g_UserMsgBox.GetUserMsgFlag()) return homeOk;

	if (!g_bOffLineWork)
	{
		if (pInBit[IN_ABORT]->Get())
		{
			g_UserMsgBox.ShowUserMsgBox("急停保护信号触发!", OK_ABORT);
			return homeOk;
		}

		if (pInBit[IN_ALL_SYN]->Get())
		{
			g_UserMsgBox.ShowUserMsgBox("正压保护信号报警，无法归位!");
			return homeOk;
		}
	}

	//先归零Z // 电机二次归零失败后提示失败
	for (vector<CBaseMotor*>::const_iterator iter = m_VecHomeMtr.cbegin();
		iter != m_VecHomeMtr.cend(); ++iter)
	{
		homeOk = MtrGoHome((*iter));
		if (!homeOk)
		{
			Sleep(100);
			return FALSE;
		}
		Sleep(100);
		for (int i = 0; i < 10; i++) DoEvent();
	}

	if (homeOk)
	{
		Sleep(100);
		g_Log.LogShow("全部电机归零成功！！！！！");
		m_bAbortError = FALSE;		    //急停信号触发
		m_bAllSynError = FALSE;			//总气压不足
		m_iAbortErrorCount = 0;
		m_iAllSynErrorCount = 0;

		pMtrBLueTapePkR->MoveAbs(g_MachDat.GetPara(MACH_WF_CHANGE_R_READY_POS));
		pOutBit[OUT_EJP_SYN]->On(); // 升起取晶#A顶针, 如果没有蓝模就放下去
		Sleep(500);
		if(!WfTabIsReady(0)) pOutBit[OUT_EJP_SYN]->Off();

		pOutBit[OUT_EJP_B_SYN]->On(); // 升起取晶#B顶针, 如果没有蓝模就放下去
		Sleep(500);
		if (!WfTabIsReady(1)) pOutBit[OUT_EJP_B_SYN]->Off();
		pMtrBLueTapePkR->WaitStop();

		// EpzMvSafePos(); // 点胶Z轴移动到安全位置
		// EpxyMoveToBasePos();
	}
	return homeOk;
}


void CExCute_Run::CloseAllOutPut()
{
	int nCardMax = 16 * (CAN_1_CARD_MAX + CAN_2_CARD_MAX);
	for (int i=0;i<nCardMax;i++)
	{
		if (pOutBit[i])
			pOutBit[i]->Off();
	}
}



void CExCute_Run::CloseAllSyn()
{
	pOutBit[OUT_SJ_SYN1]->Off();	
	pOutBit[OUT_SJ_SYN2]->Off();
	pOutBit[OUT_DN_SJ_TAB_SYN]->Off();
	pOutBit[OUT_BD_TAB1_SYN]->Off();
	pOutBit[OUT_SEND1_UD_SYN]->Off();

}

void CExCute_Run::LED_Red()
{
	pOutBit[OUT_LED_RED]->On();
	pOutBit[OUT_LED_GREEN]->Off();
	pOutBit[OUT_LED_YELLOW]->Off();
	ledStatus = LED_RED;
}

void CExCute_Run::LED_Green()
{
	pOutBit[OUT_LED_RED]->Off();
	pOutBit[OUT_LED_GREEN]->On();
	pOutBit[OUT_LED_YELLOW]->Off();
	ledStatus = LED_GREEN;
}

void CExCute_Run::LED_Yellow()
{
	pOutBit[OUT_LED_RED]->Off();
	pOutBit[OUT_LED_GREEN]->Off();
	pOutBit[OUT_LED_YELLOW]->On();
	ledStatus = LED_YEW;
}

void CExCute_Run::LED_SetSts( Led_Status sts )
{
	if (sts == LED_GREEN) LED_Green(); 
	else if (sts == LED_RED) LED_Red();
	else LED_Yellow();
}


// 马达归零 
BOOL CExCute_Run::MtrGoHome(CBaseMotor* pMtr)
{
	if (!pMtr) return FALSE; // 电机不存在

	BOOL bRet = TRUE;
	pMtr->Home();
	Sleep(1);
	pMtr->WaitHome();
	if (!pMtr->IsHomeOk())
	{
		pMtr->WaitStop();
		Sleep(1000);

		pMtr->Home();// 失败后二次归零，确保归零成功率
		Sleep(1);
		pMtr->WaitHome();

		if (pMtr->IsHomeOk())
		{
			g_Log.LogShow("%s电机归零成功-----------------", pMtr->GetMtrName());
		}
		else
		{
			g_Log.LogShow("%s电机归零失败-----------------", pMtr->GetMtrName());
			bRet = FALSE;
		}
	}
	else
	{
		g_Log.LogShow("%s电机归零成功-----------------", pMtr->GetMtrName());
	}

	return bRet;
}

// 感应起有信号读取
BOOL CExCute_Run::InBitReady(In_BitID eID)
{
	if (pInBit[eID] == NULL) return FALSE;

	if (!pInBit[eID]->Get()) // 没有信号
	{
		Sleep(200);
		if (!pInBit[eID]->Get()) // 没有信号
		{
			Sleep(400);
			if (!pInBit[eID]->Get()) return FALSE;
		}
	}
	return TRUE;
}


// 感应信号读取
BOOL CExCute_Run::InBitReady(CAxisInBit* pAxisInBit)
{
	if (pAxisInBit == NULL)
	{
		return FALSE;
	}
	if (!pAxisInBit->Get()) // 没有信号
	{
		Sleep(200);
		if (!pAxisInBit->Get()) // 没有信号
		{
			Sleep(400);
			if (!pAxisInBit->Get())
			{
				return FALSE;
			}
		}
	}
	return TRUE;
}

BOOL CExCute_Run::InBitIsValid(In_BitID eID)
{
	return (eID < INBIT_INDEX_END ? TRUE : FALSE);
}

BOOL CExCute_Run::OutBitIsValid(Out_BitID eID)
{
	return (eID < OutBitEnd ? TRUE : FALSE);
}

// 芯片台有蓝膜
BOOL CExCute_Run::WfTabIsReady(int TabId)
{
	BOOL bRet = FALSE;

	if (0 == TabId) // 晶圆#A
	{
		pOutBit[OUT_EJP_VAC]->On();
		SleepExms(g_MachDat.GetPara(MACH_EJP_VAC_DELAY), TRUE);
		g_AutoDbWf_A.m_bWfTabReady = TRUE;
		if (InBitReady(IN_EJP1_READY)) {
			bRet = TRUE;
			g_AutoDbWf_A.m_bWfTabReady = TRUE;
		}
		pOutBit[OUT_EJP_VAC]->Off();
		SleepExms(g_MachDat.GetPara(MACH_EJP_VAC_DELAY), TRUE);
	}
	else // 晶圆#B
	{
		pOutBit[OUT_EJP_B_VAC]->On();
		SleepExms(g_MachDat.GetPageXPara(MACH_EJP_VAC_DELAY, TabId), TRUE);
		if (InBitReady(IN_EJP2_READY))
		{
			bRet = TRUE;
			g_AutoDbWf_B.m_bWfTabReady = TRUE;
		}
		pOutBit[OUT_EJP_B_VAC]->Off();
		SleepExms(g_MachDat.GetPara(MACH_EJP_VAC_DELAY), TRUE);
	}

	return bRet;
}
