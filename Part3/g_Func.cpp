#include "StdAfx.h"
#include "g_Func.h"

BOOL g_bOffLineWork = FALSE;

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
int SleepExms(int ms, BOOL bCpu)
{
    if (ms <= 0) return 1;

    // 使用 Sleep 函数
    if (!bCpu || ms > 15)
    {
        Sleep(ms);
        return 1;
    }

    // 定义计时器相关变量
    LARGE_INTEGER t1, t2, tc; 
    double dftemp = 0;
    double time = 0;

    // 获取高精度计时器的频率
    QueryPerformanceFrequency(&tc); 
    // 获取当前计时器的值
    QueryPerformanceCounter(&t1); 
    while (1)
    {
        // 获取当前计时器的值
        QueryPerformanceCounter(&t2); 
        // 计算经过的时间
        dftemp = (t2.QuadPart - t1.QuadPart);
        time = dftemp * 1000000.0 / (tc.QuadPart);
        // 如果经过的时间大于等于指定的毫秒数，跳出循环
        if (time / 1000 >= ms)
        {  
            break;
        }
    }
    return 1;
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
	m_bFirstHome = TRUE;
	for (int i = 0; i < MAX_CARD; i++)
	{
		m_JotCtrlCard.InitCardNo(CUR_CAN_NO, i);
	}

	CBaseMotor* pMotor;
	for (int i = 0; i < ACT_AXIS * 2; i++)
	{
		pMotor = new CJotMotor8(CUR_CAN_NO, i);
		pMotor->SetCardInitOK(m_JotCtrlCard.m_bCardInit[CUR_CAN_NO][i%8]);
		m_VecAllMtr.push_back(pMotor);
	}

	for (int i = 0; i < 16 * (MAX_CARD + 2); i++)
	{
		pInBit[i] = new CAxisInBit(CUR_CAN_NO, i / 16, i % 16);
		m_VecAllOut.push_back(new COutBit(CUR_CAN_NO, i / 16, i % 16));
		pOutBit[i] = m_VecAllOut[i];
		pOutBit[i]->Off();
	}

	for (int i=0;i<6*MAX_CARD;i++)
	{
		m_VecAllPwm.push_back(new COutPWM(CUR_CAN_NO,i/6,i%6));
	}
	//pIn_MissDie = new CInBit(CUR_CAN_NO,1,0);
	pIn_MissDie = pInBit[IN_MISS_DIE];
	pIn_MissDie_B = pInBit[IN_MISS_DIE2];

	pwm_SjLight = NULL;	//刷胶检测光源
	pwm_BdLight = NULL;	//A固晶台光源
	pwm_WfLight = NULL;	//A晶圆台光源
	pwm_WfLight2 = NULL;//A晶圆台测灯
	pwm_BdLight_B = NULL;	//B固晶台光源
	pwm_WfLight_B = NULL;	//B晶圆台光源
	pwm_WfLight2_B = NULL;//B晶圆台测灯
	pwm_EpCalLight = NULL;
	pwm_EpLight1 = NULL;
	pwm_EpLight2 = NULL;

	Init_MtrLib();
}

CExCute_Run::~CExCute_Run()
{
	for (size_t i=0;i< m_VecAllMtr.size();i++)
	{
		delete (CJotMotor8*)m_VecAllMtr[i];
		m_VecAllMtr[i] = NULL;
	}

	for (size_t i=0;i< m_VecAllOut.size();i++)
	{
		delete pInBit[i];
		pInBit[i] = NULL;
		delete m_VecAllOut[i];
		m_VecAllOut[i] = NULL;
	}
	for (size_t i=0;i< m_VecAllPwm.size();i++)
	{
		delete m_VecAllPwm[i];
		m_VecAllPwm[i] = NULL;
	}
	/*if (pIn_MissDie)
	{
		delete pIn_MissDie;
		pIn_MissDie = NULL;
	}*/
}

void CExCute_Run::UpDateText()
{
	pMtrRcTabX->SetMtrName("跳线台X轴"); // 跳线台X轴
	pMtrRcTabY->SetMtrName("跳线台Y轴"); // 跳线台Y轴
	pMtrPkRcY->SetMtrName("跳线取放头Y轴"); // 跳线台Y轴
	pMtrPkRcZ->SetMtrName("跳线取放头Z轴"); // 跳线台Z轴

	pMtrCutRcY->SetMtrName("切跳线Y轴"); // 切跳线Y轴
	pMtrCutRcZ->SetMtrName("切跳线Z轴"); // 切跳线Z轴
	pMtrCilpR->SetMtrName("进跳线R轴"); // 进跳线R轴

	pMtrOvenPkClaw->SetMtrName("进烤炉X轴"); // 进烤炉X轴
	pMtrOvenOutClaw->SetMtrName("出烤炉X轴"); // 出烤炉X轴
	pMtrOvenTabY->SetMtrName("烤炉Y轴"); // 烤炉Y轴
	pMtrOvenTabZ->SetMtrName("烤炉Z轴"); // 烤炉Z轴
	pMtrSmSeparateClaw->SetMtrName("石墨分离爪Y轴"); // 石墨分离爪

	pMtrRMagOutY->SetMtrName("料盒排出Y轴(上)"); // 料盒排出Y轴
	pMtrRMagLoadY->SetMtrName("料盒加载Y轴(下)"); // 料盒加载Y轴
	pMtrRMagZ->SetMtrName("料盒Z轴"); // 料盒Z轴
	pMtrRPushX->SetMtrName("推料X轴"); // 推料X轴
	pMtrPkClawX->SetMtrName(" 取料X轴"); // 取料Y轴
	pMtrDnSjTabX->SetMtrName("刷胶台X轴"); // 刷胶台X轴
	pMtrDnSjTabY->SetMtrName("刷胶台Y轴"); // 刷胶台Y轴
	pMtrDnSjZ->SetMtrName(" 刷胶Z轴"); // 刷胶Z轴
	pMtrDnSjX->SetMtrName("刷胶X轴"); // 刷胶X轴
	pMtrBLueTapePkR->SetMtrName("蓝膜料爪R轴"); // 蓝膜取料爪R轴
	pMtrBLueTapeLcZ->SetMtrName("蓝膜料槽Z轴"); // 蓝膜料槽Z轴
	pMtrWFR->SetMtrName("A晶圆台R轴"); // A晶圆台R轴
	pMtrWHX->SetMtrName("A固晶台X轴"); // 固晶台X轴
	pMtrWHY->SetMtrName("A固晶台Y轴"); // 固晶台Y轴
	pMtrWFX->SetMtrName("A晶圆台X轴"); // 晶圆台X轴
	pMtrWFY->SetMtrName("A晶圆台Y轴"); // 晶圆台Y轴
	pMtrBdR->SetMtrName("A大摆臂X轴"); // 大摆臂X轴
	pMtrBdZ->SetMtrName("A大摆臂Z轴"); // 大摆臂Z轴
	pMtrEjpZ->SetMtrName("A顶针Z轴"); // 顶针Z轴
	pMtrSendX2->SetMtrName("出料爪X轴"); // 出料爪轴

	pMtrWHX_B->SetMtrName("B固晶台X轴"); // 固晶台X轴
	pMtrWHY_B->SetMtrName("B固晶台Y轴"); // 固晶台Y轴
	pMtrWFX_B->SetMtrName("B晶圆台X轴"); // 晶圆台X轴
	pMtrWFY_B->SetMtrName("B晶圆台Y轴"); // 晶圆台Y轴
	pMtrBdR_B->SetMtrName("B大摆臂X轴"); // 大摆臂X轴
	pMtrBdZ_B->SetMtrName("B大摆臂Z轴"); // 大摆臂Z轴
	pMtrEjpZ_B->SetMtrName("B顶针Z轴"); // 顶针Z轴
	pMtrWFR_B->SetMtrName("B晶圆台R轴"); // A晶圆台R轴

	pMtrEPX1->SetMtrName("1点胶头X轴"); // 1点胶头X轴
	pMtrEPY1->SetMtrName("1点胶头Y轴"); // 1点胶头Y轴
	pMtrEPZ1->SetMtrName("点胶头Z轴"); // 1点胶头Z轴
	pMtrEPX2->SetMtrName("2点胶头X轴"); // 2点胶头X轴
	pMtrEPY2->SetMtrName("2点胶头Y轴"); // 2点胶头Y轴
	pMtrEPZ2->SetMtrName("2点胶头Z轴"); // 2点胶头Z轴
	pMtrEpTabX->SetMtrName("点胶台X轴"); // 点胶台X轴
	pMtrEpTabY->SetMtrName("点胶台Y轴"); // 点胶台Y轴
	pMtrDnPkZ->SetMtrName("取料Z轴"); // 取料Z轴
}

int CExCute_Run::Init_MtrLib()
{
	//--1卡
	pMtrEPZ1			= m_VecAllMtr[1];
	pMtrEpTabX			= m_VecAllMtr[2];
	pMtrEpTabY			= m_VecAllMtr[3];
	pMtrRcTabX			= m_VecAllMtr[4];
	pMtrRcTabY			= m_VecAllMtr[5];
	pMtrPkRcY			= m_VecAllMtr[6];
	pMtrPkRcZ			= m_VecAllMtr[7];
	 
	//--2卡
	pMtrCutRcY			= m_VecAllMtr[8];
	pMtrCutRcZ			= m_VecAllMtr[9];
	pMtrCilpR			= m_VecAllMtr[10];
	
	//--3卡
	pMtrOvenTabY		= m_VecAllMtr[16];
	pMtrOvenTabZ		= m_VecAllMtr[17];
	pMtrRMagLoadY		= m_VecAllMtr[18];
	/////////// [19]
	pMtrRMagOutY		= m_VecAllMtr[20];
	pMtrOvenOutClaw		= m_VecAllMtr[21];
	pMtrRMagZ			= m_VecAllMtr[22];
	pMtrOvenPkClaw		= m_VecAllMtr[23];

	//------------预留------------------------------------------
	int i = 24;
	pMtrDnPkZ = m_VecAllMtr[i++];
	pMtrDnSjTabY = m_VecAllMtr[i++];
	pMtrDnSjTabX = m_VecAllMtr[i++];
	pMtrEPX1 = m_VecAllMtr[i++];
	pMtrEPY1 = m_VecAllMtr[i++];
	pMtrEPX2 = m_VecAllMtr[i++];
	pMtrEPY2 = m_VecAllMtr[i++];
	pMtrEPZ2 = m_VecAllMtr[i++];
	pMtrDnSjX = m_VecAllMtr[i++];
	pMtrDnSjZ = m_VecAllMtr[i++];
	pMtrPkClawX = m_VecAllMtr[i++];
	pMtrWHX = m_VecAllMtr[i++];
	pMtrWHY = m_VecAllMtr[i++];
	pMtrWFX = m_VecAllMtr[i++];
	pMtrWFY = m_VecAllMtr[i++];
	pMtrWFR = m_VecAllMtr[i++];
	pMtrEjpZ = m_VecAllMtr[i++];
	pMtrBdR = m_VecAllMtr[i++];
	pMtrBdZ = m_VecAllMtr[i++];
	pMtrBLueTapePkR = m_VecAllMtr[i++];
	pMtrBLueTapeLcZ = m_VecAllMtr[i++];
	pMtrWHX_B = m_VecAllMtr[i++];
	pMtrWHY_B = m_VecAllMtr[i++];
	pMtrWFX_B = m_VecAllMtr[i++];
	pMtrWFY_B = m_VecAllMtr[i++];
	pMtrWFR_B = m_VecAllMtr[i++];
	pMtrEjpZ_B = m_VecAllMtr[i++];
	pMtrBdR_B = m_VecAllMtr[i++];
	pMtrBdZ_B = m_VecAllMtr[i++];
	pMtrSmSeparateClaw = m_VecAllMtr[i++];
	pMtrSendX2 = m_VecAllMtr[i++];
	pMtrRPushX = m_VecAllMtr[i++];
	
	
	UpDateText();

	//Z轴
	m_VecHomeMtr.push_back(pMtrEPZ1);
	m_VecHomeMtr.push_back(pMtrPkRcZ);
	m_VecHomeMtr.push_back(pMtrCutRcZ);
	m_VecHomeMtr.push_back(pMtrOvenTabZ);
	m_VecHomeMtr.push_back(pMtrRMagZ);

	m_VecHomeMtr.push_back(pMtrEpTabX);
	m_VecHomeMtr.push_back(pMtrEpTabY);
	m_VecHomeMtr.push_back(pMtrRcTabX);
	m_VecHomeMtr.push_back(pMtrRcTabY);
	m_VecHomeMtr.push_back(pMtrPkRcY);
	m_VecHomeMtr.push_back(pMtrCutRcY);
	//m_VecHomeMtr.push_back(pMtrCilpR);
	m_VecHomeMtr.push_back(pMtrOvenPkClaw);
	m_VecHomeMtr.push_back(pMtrOvenTabY);
	m_VecHomeMtr.push_back(pMtrOvenOutClaw);
	m_VecHomeMtr.push_back(pMtrRMagOutY);
	m_VecHomeMtr.push_back(pMtrRMagLoadY);


	//for (size_t i = 0; i < m_VecAllOut.size(); i++)
	//{ 
	//	pOutBit[i] = m_VecAllOut[i];	
	//	pOutBit[i]->Off();
	//}

	pOut_EjpVac = pOutBit[OUT_EJP_VAC];
	pOut_ColletVac = pOutBit[OUT_NZ_VAC];
	pOut_ColletBlow = pOutBit[OUT_NZ_BLOW];
	pOut_CollectWeakBlow = pOutBit[OUT_NZ_WEAK_BLOW];

	pOut_EjpVac_B = pOutBit[OUT_EJP_B_VAC];
	pOut_ColletVac_B = pOutBit[OUT_NZ_B_VAC];
	pOut_ColletBlow_B = pOutBit[OUT_NZ_B_BLOW];
	pOut_CollectWeakBlow_B = pOutBit[OUT_NZ_B_WEAK_BLOW];

	// 以下输入信号取反
	//pInBit[IN_ABORT]->SetReverse(1);
	//pInBit[IN_OVEN_NITROGEN]->SetReverse(1);
	//pInBit[IN_BLUE_TAPE_CLAW_TOP]->SetReverse(1);
	//pInBit[IN_WF_TAB1_REDAY]->SetReverse(1);
	//pInBit[IN_WF_TAB2_REDAY]->SetReverse(1);
	// 1
	pwm_EpLight1 = m_VecAllPwm[1];		// 1点胶光源--NULL
	pwm_EpLight2 = m_VecAllPwm[2];		// 2点胶光源---NULL
	pwm_SjLight = m_VecAllPwm[3];		// 刷胶检测光源---NULL
	pwm_BdLight = m_VecAllPwm[4];		// A#固晶台光源--NULL
	// 2
	pwm_EpCalLight = m_VecAllPwm[6];	// 下片点胶检测光源
	pwm_WfLight = m_VecAllPwm[7];		// A#晶圆台光源--NULL
	pwm_RcLight = m_VecAllPwm[8];		// 跳线检测光源
	pwm_WfLight2 = m_VecAllPwm[9];		// A#晶圆台测灯--NULL
	// 3
	pwm_WfLight_B = m_VecAllPwm[12];	// B#晶圆台光源--NULL
	pwm_BdLight_B = m_VecAllPwm[13];	// B#固晶台光源--NULL
	pwm_WfLight2_B = m_VecAllPwm[14];	// B#晶圆台测灯--NULL
	
	LoadIOSetting();
	UpdatePwmValue();
	LED_Yellow();
	return 0;
}

void CExCute_Run::LoadIOSetting()
{
	// 以下输入信号取反
	CString strPath, strKeyName;
	strPath.Format("%sConfig\\IOSetting.ini", GetAppFolder());

	for (size_t i = 0; i < INBIT_INDEX_END; i++)
	{
		strKeyName.Format(_T("IN_%02d"), i);
		int nRet = CIniFile::GetLong(strPath, "INReverse", strKeyName, 0, TRUE);
		pInBit[i]->SetReverse(nRet);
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

	/*if (pwm_PkRcLight)
	{
		pwm_PkRcLight->Out(g_MachDat.GetPara(MACH_PK_RC_LIGHT));
	}*/

	if (pwm_RcLight)
	{
		pwm_RcLight->Out(g_MachDat.GetPara(MACH_RC_LIGHT));
	}
}

BOOL CExCute_Run::BdTabOutIsSafe()
{
	//return g_AllFlag.m_bBdTab2InSafePos;
	// B固晶台X 大于预进料位置----A固晶台可以安全出料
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

	if (pMtrEPZ1->GetPos() == nZ1 /*&& pMtrEPZ2->GetPos() == nZ2*/)
	{
		return TRUE;
	}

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
	//if (!Get_AllReadOk()) return;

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
	if (g_bOffLineWork)
	{
		return TRUE;
	}

	BOOL bRtn = TRUE;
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
		g_UserMsgBox.ShowUserMsgBox("正压保护信号报警！",OK_RED);
		return FALSE;
	}

	if (pInBit[IN_ALL_VAC]->Get() )
	{
		g_UserMsgBox.ShowUserMsgBox("负压保护信号报警！", OK_RED);
		return FALSE;
	}

	if (pInBit[IN_WATER_REDAY]->Get() && g_AllFlag.m_bWaterListenFlag)
	{
		g_UserMsgBox.ShowUserMsgBox("水流量报警！", OK_RED);
		return FALSE;
	}

	if (pInBit[IN_WATER_T_READY]->Get() && g_AllFlag.m_bWaterTListenFlag)
	{
		g_UserMsgBox.ShowUserMsgBox("水温报警！", OK_RED);
		return FALSE;
	}

	if (!pInBit[IN_OVEN_NITROGEN]->Get() && g_AllFlag.m_bNitrogenListenFlag)
	{
		g_UserMsgBox.ShowUserMsgBox("氮气异常报警！", OK_RED);
		return FALSE;
	}

	if (g_OvenData.IsAllAram() && g_AllFlag.m_bOvenTListenFlag)
	{
		g_UserMsgBox.ShowUserMsgBox("炉温异常！", OK_RED);
		return FALSE;
	}

	if (!IsAllMtrHomeOK())
	{
		g_UserMsgBox.ShowUserMsgBox("电机没有全部归零!",OK_RED);
		return FALSE;
	}

	if (m_bAbortError)
	{
		g_UserMsgBox.ShowUserMsgBox("机台断电急停后要重新归位！", OK_RED);
		return FALSE;
	}

	return bRtn;
}

BOOL CExCute_Run::IsAllMtrHomeOK()
{
	for (vector<CBaseMotor*>::const_iterator iter = m_VecHomeMtr.cbegin(); iter != m_VecHomeMtr.cend();++iter)
	{
		if ( !((*iter)->IsHomeOk()) )
		{
			return FALSE;
		}		
	}
	
	return TRUE;
}

BOOL CExCute_Run::AllMotorHome()
{
	pOutBit[OUT_RMAG_LOCK_SYN]->Off();// 固定气缸锁定

	BOOL homeOk = FALSE;
	if (g_UserMsgBox.GetUserMsgFlag())
	{
		return homeOk;
	}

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
				// 无法归位!
			return homeOk;
		}
	}

	//先归零Z // 电机二次归零失败后提示失败 [2022-10-16 Pizhufan]
	for (vector<CBaseMotor*>::const_iterator iter = m_VecHomeMtr.cbegin();
		iter != m_VecHomeMtr.cend(); ++iter)
	{
		homeOk = MtrGoHome((*iter));
		if (!homeOk)
		{
			Sleep(10);
			return FALSE;
		}
		for (int i = 0; i < 10; i++)
		{
			DoEvent();
		}
	}

	pMtrCilpR->HomeZero();

	if (homeOk)
	{
		Sleep(10);
		g_Log.LogShow("%s:全部电机归零成功！！！！！", g_bOffLineWork ? "离线模式" : "在线模式");
		m_bAbortError = FALSE;		    // 急停信号触发
		m_bAllSynError = FALSE;			// 总气压不足

		m_iAbortErrorCount = 0;
		m_iAllSynErrorCount = 0;

		
		pMtrPkRcY->MoveAbs(g_MachDat.GetPara(MACH_RC_CLEAR_Y_POS));
		pMtrPkRcY->WaitStop();

		//d_run.EpzMvSafePos();
		//d_run.EpxyMoveToBasePos();
	}
	return homeOk;
}


void CExCute_Run::CloseAllOutPut()
{
	for (int i=0;i< OutBitEnd;i++)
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
	pOutBit[OUT_PK_CLAW_UD_SYN]->Off();//1送料爪上下气缸
	pOutBit[OUT_SEND1_UD_SYN]->Off();//1送料爪上下气缸
	pOutBit[OUT_SEND_CLAW2_SYN]->Off();//2送料爪上下气缸
	pOutBit[OUT_CLIP_CLAW_SYN]->Off();//料带爪上下气缸
	pOutBit[OUT_SM_CLAW_UD_SYN]->Off();//石墨料爪上下气缸
	pOutBit[OUT_SEPARATE_CALW_SM_UD_SYN]->Off();//分离爪取盘气缸
	pOutBit[OUT_SEPARATE_CALW_TRIP_UD_SYN]->Off();//分离爪取料气缸
	pOutBit[OUT_BD_RC_LOC_SYN]->Off();//贴跳线压料气缸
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
	if (sts == LED_GREEN)
	{
		LED_Green();
	}
	else if (sts == LED_RED)
	{
		LED_Red();
	}
	else
	{
		LED_Yellow();
	}
}

void CExCute_Run::Out_ColletBlow_On()
{
	pOut_ColletBlow->On();
	pOut_ColletVac->Off();
	pOut_CollectWeakBlow->Off();
}

void CExCute_Run::Out_ColletBlow_Off()
{
	pOut_ColletVac->Off();
	pOut_ColletBlow->Off();
	pOut_CollectWeakBlow->Off();
}

void CExCute_Run::Out_ColletBlow_On_B()
{
	pOut_ColletBlow_B->On();
	pOut_ColletVac_B->Off();
	pOut_CollectWeakBlow_B->Off();
}

void CExCute_Run::Out_ColletBlow_Off_B()
{
	pOut_ColletVac_B->Off();
	pOut_ColletBlow_B->Off();
	pOut_CollectWeakBlow_B->Off();
}


void CExCute_Run::Out_ColletVac_On()
{
	pOut_ColletVac->On();
	pOut_ColletBlow->Off();
	pOut_CollectWeakBlow->Off();
}

void CExCute_Run::Out_ColletVac_On_B()
{
	pOut_ColletVac_B->On();
	pOut_ColletBlow_B->Off();
	pOut_CollectWeakBlow_B->Off();
}

void CExCute_Run::Out_ColletVac_Off()
{
	pOut_ColletVac->Off();
	pOut_ColletBlow->Off();
	pOut_CollectWeakBlow->Off();
}

void CExCute_Run::Out_ColletVac_Off_B()
{
	pOut_ColletVac_B->Off();
	pOut_ColletBlow_B->Off();
	pOut_CollectWeakBlow_B->Off();
}

void CExCute_Run::Out_Collet_WeakBlow_On()
{
	pOut_ColletVac->Off();
	pOut_ColletBlow->Off();
	pOut_CollectWeakBlow->On();
}

void CExCute_Run::Out_Collet_WeakBlow_Off()
{
	pOut_ColletVac->Off();
	pOut_ColletBlow->Off();
	pOut_CollectWeakBlow->Off();
}

void CExCute_Run::Out_Collet_WeakBlow_On_B()
{
	pOut_ColletVac_B->Off();
	pOut_ColletBlow_B->Off();
	pOut_CollectWeakBlow_B->On();
}

void CExCute_Run::Out_Collet_WeakBlow_Off_B()
{
	pOut_ColletVac_B->Off();
	pOut_ColletBlow_B->Off();
	pOut_CollectWeakBlow_B->Off();
}


// 马达归零 
BOOL CExCute_Run::MtrGoHome(CBaseMotor* pMtr)
{
	if (!pMtr)
	{
		return FALSE;
	}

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
	if (pInBit[eID] == NULL)
	{
		return FALSE;
	}
	if (!pInBit[eID]->Get()) // 没有信号
	{
		Sleep(200);
		if (!pInBit[eID]->Get()) // 没有信号
		{
			Sleep(400);
			if (!pInBit[eID]->Get())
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