#include "StdAfx.h"
#include "allWork.h"
#include "IC_Bond.h"

//--01 固晶台进料——刷胶完成后出料到固晶台
UINT ThreadAutoPkDn(LPVOID para)
{
	g_AllFlag.m_bPkDnIsRunning = TRUE;
	g_AutoPkDn.SetNextStep(0);
	int rt = 1;
	while (rt)
	{
		rt = g_AutoPkDn.Step();
		Sleep(g_AllFlag.m_iSleepTime);
		if (g_AllFlag.m_bAbort)
		{
			break;
		}
	}
	g_AllFlag.m_bPkDnIsRunning = FALSE;
	return 0;
}

//--02 A#固晶台控制
UINT ThreadAutoBdTab1(LPVOID para)
{
	g_AllFlag.m_bBdTabIsRunning_A = TRUE;
	g_AutoBdTab1.SetNextStep(0);
	int rt = 1;
	while (rt)
	{
		rt = g_AutoBdTab1.Step();
		Sleep(g_AllFlag.m_iSleepTime);
		if (g_AllFlag.m_bAbort)
		{
			break;
		}
	}
	g_AllFlag.m_bBdTabIsRunning_A = FALSE;
	return 0;
}

//--03 固晶台出料
UINT ThreadAutoBdTab1Out(LPVOID para)
{
	g_AllFlag.m_bBdTabOutIsRuning_A = TRUE;
	g_AutoBdTab1Out.SetNextStep(0);
	int rt = 1;
	while (rt)
	{
		rt = g_AutoBdTab1Out.Step();
		Sleep(g_AllFlag.m_iSleepTime);
		if (g_AllFlag.m_bAbort)
		{
			break;
		}
	}
	g_AllFlag.m_bBdTabOutIsRuning_A = FALSE;
	return 0;
}

//--07 B#固晶台控制
UINT ThreadAutoBdTab2(LPVOID para)
{
	g_AllFlag.m_bBdTabIsRunning_B = TRUE;
	g_AutoBdTab2.SetNextStep(0);
	int rt = 1;
	while (rt)
	{
		rt = g_AutoBdTab2.Step();
		Sleep(g_AllFlag.m_iSleepTime);
		if (g_AllFlag.m_bAbort)
		{
			break;
		}
	}
	g_AllFlag.m_bBdTabIsRunning_B = FALSE;
	return 0;
}

//--08 固晶台出料
UINT ThreadAutoBdTab2Out(LPVOID para)
{
	g_AllFlag.m_bBdTabOutIsRuning_B = TRUE;
	g_AutoBdTab2Out.SetNextStep(0);
	int rt = 1;
	while (rt)
	{
		rt = g_AutoBdTab2Out.Step();
		Sleep(g_AllFlag.m_iSleepTime);
		if (g_AllFlag.m_bAbort)
		{
			break;
		}
	}
	g_AllFlag.m_bBdTabOutIsRuning_B = FALSE;
	return 0;
}

//01-固晶
UINT ThreadAutoDbWh_A(LPVOID para)
{
	g_AllFlag.m_bDbWhIsRuning_A = TRUE;
	g_AutoDbWh_A.SetNextStep(0);
	int rt = 1;
	while (rt)
	{
		rt = g_AutoDbWh_A.Step();
		if (g_AllFlag.m_bAbort)
		{
			break;
		}
	}
	g_AllFlag.m_bDbWhIsRuning_A = FALSE;
	return 0;
}

//04-固晶
UINT ThreadAutoDbWh_B(LPVOID para)
{
	g_AllFlag.m_bDbWhIsRuning_B = TRUE;
	g_AutoDbWh_B.SetNextStep(0);
	int rt = 1;
	while (rt)
	{
		rt = g_AutoDbWh_B.Step();
		if (g_AllFlag.m_bAbort)
		{
			break;
		}
	}
	g_AllFlag.m_bDbWhIsRuning_B = FALSE;
	return 0;
}


//02-固晶
UINT ThreadAutoDbDb_A(LPVOID para)
{
	g_AllFlag.m_bDbDbIsRuning_A = TRUE;
	g_AutoDbDb_A.SetNextStep(0);

	g_AllFlag.m_tmCycle.Start();

	int rt = 1;
	while (rt)
	{
		rt = g_AutoDbDb_A.Step();
		if (g_AllFlag.m_bAbort)
		{
			break;
		}
	}
	g_AllFlag.m_bDbDbIsRuning_A = FALSE;
	return 0;
}

//05-固晶
UINT ThreadAutoDbDb_B(LPVOID para)
{
	g_AllFlag.m_bDbDbIsRuning_B = TRUE;
	g_AutoDbDb_B.SetNextStep(0);

	g_AllFlag.m_tmCycle_B.Start();

	int rt = 1;
	while (rt)
	{
		rt = g_AutoDbDb_B.Step();
		if (g_AllFlag.m_bAbort)
		{
			break;
		}
	}
	g_AllFlag.m_bDbDbIsRuning_B = FALSE;
	return 0;
}

//03-晶圆
UINT ThreadAutoDbWf_A(LPVOID para)
{
	g_AllFlag.m_bDbWfIsRuning_A = TRUE;
	gDlgMainBondWnd->m_pImageView[eCCD_WF1].SetContShow(FALSE);
	g_AutoDbWf_A.SetNextStep(0);
	int rt = 1;
	while (rt)
	{
		rt = g_AutoDbWf_A.Step();
		if (g_AllFlag.m_bAbort)
		{
			break;
		}
	}
	gDlgMainBondWnd->m_pImageView[eCCD_WF1].SetContShow(TRUE);
	g_AllFlag.m_bDbWfIsRuning_A = FALSE;
	return 0;
}


//06-B晶圆
UINT ThreadAutoDbWf_B(LPVOID para)
{
	g_AllFlag.m_bDbWfIsRuning_B = TRUE;
	gDlgMainBondWnd->m_pImageView[eCCD_WF2].SetContShow(FALSE);
	g_AutoDbWf_B.SetNextStep(0);
	int rt = 1;
	while (rt)
	{
		rt = g_AutoDbWf_B.Step();
		if (g_AllFlag.m_bAbort)
		{
			break;
		}
	}
	gDlgMainBondWnd->m_pImageView[eCCD_WF2].SetContShow(TRUE);
	g_AllFlag.m_bDbWfIsRuning_B = FALSE;
	return 0;
}

//-01 --点胶台位置
UINT ThreadEpTab(LPVOID para)
{
	int rt = 1;
	g_AllFlag.m_bEpTabIsRuning = TRUE;
	g_AutoEpTab.SetNextStep(0);
	while (rt)
	{
		rt = g_AutoEpTab.Step();
		Sleep(g_AllFlag.m_iSleepTime);
		if (g_AllFlag.m_bAbort)
		{
			break;
		}
	}
	g_AllFlag.m_bEpTabIsRuning = FALSE;
	return 0;
}

//-02 --点胶
UINT ThreadAutoEp(LPVOID para)
{
	int rt = 1;
	g_AllFlag.m_bEpIsRuning = TRUE;
	g_AutoEp.SetNextStep(0);
	while (rt)
	{
		rt = g_AutoEp.Step();
		Sleep(g_AllFlag.m_iSleepTime);
		if (g_AllFlag.m_bAbort)
		{
			break;
		}
	}
	g_AllFlag.m_bEpIsRuning = FALSE;
	return 0;
}

//-05 --点胶台出料
UINT ThreadEpTabOut(LPVOID para)
{
	int rt = 1;
	g_AllFlag.m_bEpTabOutIsRuning = TRUE;
	g_AutoEpTabOut.SetNextStep(0);
	while (rt)
	{
		rt = g_AutoEpTabOut.Step();
		Sleep(g_AllFlag.m_iSleepTime);
		if (g_AllFlag.m_bAbort)
		{
			break;
		}
	}
	g_AllFlag.m_bEpTabOutIsRuning = FALSE;
	return 0;
}



UINT ThreadAllAuto(LPVOID para)
{
	DlgMainUiBond* dlg = (DlgMainUiBond*)para;

	// 004关闭
	// 只开启预热功能
	//if (g_AllFlag.m_bOvenSmLoopTest && dlg)
	//{
	//	dlg->OnBnClickedBtnSingleOvenLoop();
	//	return 0;
	//}
	
	HWND hwnd = dlg->GetSafeHwnd();
	g_AllFlag.m_bOvenStop = FALSE;
	g_AllFlag.m_bAbort = FALSE;
	g_AllFlag.m_bStop = FALSE;
	g_AllFlag.m_bRunFlag = TRUE;
	g_AllFlag.m_bOvenRunFlag = TRUE;
	g_AllFlag.m_bEpTabOutput = FALSE;

	d_run.LED_Green();
	::PostMessage(hwnd, WM_USER_NOTIFY_MAIN, ENABLE_ALL_BTN, 0);

	//AfxBeginThread(ThreadAutoPkDn, para);
	//AfxBeginThread(ThreadAutoBdTab1, para);
	//AfxBeginThread(ThreadAutoBdTab1Out, para);
	//AfxBeginThread(ThreadAutoBdTab2, para);
	//AfxBeginThread(ThreadAutoBdTab2Out, para);
	para = hwnd;
	// 点胶台
	if (!g_AllFlag.m_bEpTabIsRuning)
		AfxBeginThread(ThreadEpTab,para);
	// 点胶台出料
	if (!g_AllFlag.m_bEpTabOutIsRuning)
		AfxBeginThread(ThreadEpTabOut, para);
	// 点胶
	if (!g_AllFlag.m_bEpIsRuning)
		AfxBeginThread(ThreadAutoEp, para);
	// 跳线台
	if (!g_AllFlag.m_bRcTabIsRuning)
		AfxBeginThread(ThreadAutoRcTab, para);
	// 切跳线
	if (!g_AllFlag.m_bCutRcIsRuning)
		AfxBeginThread(ThreadAutoCutRc, para);
	// 取放跳线
	if (!g_AllFlag.m_bBdRcIsRuning)
		AfxBeginThread(ThreadAutoBdRc, para);
	// 跳线台出料 -- 包含进炉膛料爪取到炉子
	if (!g_AllFlag.m_bRcTabOutIsRuning)
		AfxBeginThread(ThreadRcTabOut, para);


	// 出料到料盒
	if (!g_AllFlag.m_bMagOutIsRuning)
		AfxBeginThread(ThreadAutoMagOut, para);
	//// 烤炉进料 004关闭
	//if (!g_AllFlag.m_bPkSmIsRuning)
	//	AfxBeginThread(ThreadAutoPkSm, para);
	//// 烤炉循环 004关闭
	if (!g_AllFlag.m_bOvenLoopIsRuning)
		AfxBeginThread(ThreadAutoOvenLoop, para);
	//// 烤炉出料 004关闭
	//if (!g_AllFlag.m_bOvenOutIsRuning)
	//	AfxBeginThread(ThreadAutoOvenOut, para);


	//if (!g_MachDat.GetPara(MACH_JUMP_BD))
	//{
	//	AfxBeginThread(ThreadAutoDbWh_A, para);
	//	AfxBeginThread(ThreadAutoDbDb_A, para);
	//	AfxBeginThread(ThreadAutoDbWf_A, para);
	//}
	//if (!g_MachDat.GetPageXPara(MACH_JUMP_BD,1))
	//{
	//	AfxBeginThread(ThreadAutoDbWh_B, para);
	//	AfxBeginThread(ThreadAutoDbDb_B, para);
	//	AfxBeginThread(ThreadAutoDbWf_B, para);
	//}

	Sleep(100);
	int rt =1;
	while (rt)
	{
		rt = 0;
		//rt += g_AllFlag.m_bPkDnIsRunning;
		//rt += g_AllFlag.m_bBdTabIsRunning_A;
		//rt += g_AllFlag.m_bBdTabOutIsRuning_A;
		//rt += g_AllFlag.m_bBdTabIsRunning_B;
		//rt += g_AllFlag.m_bBdTabOutIsRuning_B;
		//rt += g_AllFlag.m_bDbWhIsRuning_A;
		//rt += g_AllFlag.m_bDbDbIsRuning_A;
		//rt += g_AllFlag.m_bDbWfIsRuning_A;
		//rt += g_AllFlag.m_bDbWhIsRuning_B;
		//rt += g_AllFlag.m_bDbDbIsRuning_B;
		//rt += g_AllFlag.m_bDbWfIsRuning_B;
		rt += g_AllFlag.m_bEpIsRuning;
		rt += g_AllFlag.m_bEpTabOutIsRuning;
		rt += g_AllFlag.m_bEpTabIsRuning;
		rt += g_AllFlag.m_bRcTabIsRuning;
		rt += g_AllFlag.m_bCutRcIsRuning;
		rt += g_AllFlag.m_bBdRcIsRuning;
		rt += g_AllFlag.m_bRcTabOutIsRuning;

		Sleep(300);
		if (g_AllFlag.m_bAbort) break;
	}
	
	d_run.LED_Yellow();
	g_AllFlag.m_bRunFlag = FALSE;
	::PostMessage(hwnd, WM_USER_NOTIFY_MAIN, ENABLE_ALL_BTN, 1);

#pragma region 等烤炉循环结束
	Sleep(100);
	rt = 1;
	while (rt)
	{
		rt = 0;
		rt += g_AllFlag.m_bMagOutIsRuning;
		rt += g_AllFlag.m_bOvenLoopIsRuning;

		Sleep(300);
		//if (g_AllFlag.m_bAbort) break;
		if (g_AllFlag.m_bOvenStop) break;
	}
	g_AllFlag.m_bRunFlag = FALSE;
	g_AllFlag.m_bOvenRunFlag = FALSE;
	d_run.LED_Yellow();
	::PostMessage(hwnd, WM_USER_NOTIFY_MAIN, ENABLE_ALL_BTN, 1);
#pragma endregion
	return 0;
}


//11--跳线台
UINT ThreadAutoRcTab(LPVOID para)
{
	g_AllFlag.m_bRcTabIsRuning = TRUE;
	g_AutoRcTab.SetNextStep(0);
	int rt = 1;
	while (rt)
	{
		rt = g_AutoRcTab.Step();
		SleepExms(g_AllFlag.m_iSleepTime);
		if (g_AllFlag.m_bAbort)
		{
			break;
		}
	}
	g_AllFlag.m_bRcTabIsRuning = FALSE;
	return 0;
}

//12--切跳线
UINT ThreadAutoCutRc(LPVOID para)
{
	g_AllFlag.m_bCutRcIsRuning = TRUE;
	g_AutoCutRc.SetNextStep(0);
	int rt = 1;
	while (rt)
	{
		rt = g_AutoCutRc.Step();
		SleepExms(g_AllFlag.m_iSleepTime);
		if (g_AllFlag.m_bAbort)
		{
			break;
		}
	}
	g_AllFlag.m_bCutRcIsRuning = FALSE;
	return 0;
}

//13--贴跳线
UINT ThreadAutoBdRc(LPVOID para)
{
	g_AllFlag.m_bBdRcIsRuning = TRUE;
	g_AutoRc.SetNextStep(0);

	g_AllFlag.m_cutCycle.Start();
	int rt = 1;
	while (rt)
	{
		rt = g_AutoRc.Step();
		SleepExms(g_AllFlag.m_iSleepTime);
		if (g_AllFlag.m_bAbort)
		{
			break;
		}
	}
	g_AllFlag.m_bBdRcIsRuning = FALSE;
	return 0;
}

//-14 --跳线台出料
UINT ThreadRcTabOut(LPVOID para)
{
	int rt = 1;
	g_AllFlag.m_bRcTabOutIsRuning = TRUE;
	g_AutoRcTabOut.SetNextStep(0);
	while (rt)
	{
		rt = g_AutoRcTabOut.Step();
		Sleep(g_AllFlag.m_iSleepTime);
		if (g_AllFlag.m_bAbort)
		{
			break;
		}
	}
	g_AllFlag.m_bRcTabOutIsRuning = FALSE;
	return 0;
}

//-15 --取石墨盘 -- 004材料进炉膛, 关闭取石墨盘
UINT ThreadAutoPkSm(LPVOID para)
{
	int rt = 1;
	g_AllFlag.m_bPkSmIsRuning = TRUE;
	g_AutoPkSm.SetNextStep(0);
	while (rt)
	{
		rt = g_AutoPkSm.Step();
		Sleep(g_AllFlag.m_iSleepTime);
		if (g_AllFlag.m_bAbort)
		{
			break;
		}
	}
	g_AllFlag.m_bPkSmIsRuning = FALSE;
	return 0;
}

//-16 --烤炉
UINT ThreadAutoOvenLoop(LPVOID para)
{
	int rt = 1;
	g_AllFlag.m_bOvenLoopIsRuning = TRUE;
	g_AutoOvenLoop.SetNextStep(0);
	while (rt)
	{
		rt = g_AutoOvenLoop.Step();
		Sleep(g_AllFlag.m_iSleepTime);
		if (g_AllFlag.m_bAbort)
		{
			break;
		}
	}
	g_AllFlag.m_bOvenLoopIsRuning = FALSE;
	return 0;
}

//-17 --出炉
UINT ThreadAutoOvenOut(LPVOID para)
{
	int rt = 1;
	g_AllFlag.m_bOvenOutIsRuning = TRUE;
	g_AutoOvenOut.SetNextStep(0);
	while (rt)
	{
		rt = g_AutoOvenOut.Step();
		Sleep(g_AllFlag.m_iSleepTime);
		if (g_AllFlag.m_bAbort)
		{
			break;
		}
	}
	g_AllFlag.m_bOvenOutIsRuning = FALSE;
	return 0;
}

//-18 -- 料盒出料
UINT ThreadAutoMagOut(LPVOID para)
{
	int rt = 1;
	g_AllFlag.m_bMagOutIsRuning = TRUE;
	g_AutoMagOut.SetNextStep(0);
	while (rt)
	{
		rt = g_AutoMagOut.Step();
		Sleep(g_AllFlag.m_iSleepTime);
		if (g_AllFlag.m_bAbort)
		{
			break;
		}
	}
	g_AllFlag.m_bMagOutIsRuning = FALSE;
	return 0;
}

// 料带滚动
UINT ThreadBeltRoll(LPVOID para)
{
	if (d_run.pOutBit[OUT_BELT_ROLL_SW] == NULL)
	{
		return 1;
	}

	g_AllFlag.m_bBeltIsRuning = TRUE;

	d_run.pOutBit[OUT_BELT_ROLL_SW]->On();
	DWORD dStartTime = GetTickCount();// 循环开始时间
	
	do
	{
		Sleep(50);
		int nRollTime = int(GetTickCount() - dStartTime) / 1000;
		if (nRollTime >= g_MachDat.GetPara(MACH_BELT_ROOL_DELAY))
		{
			break;
		}
	} while (!g_AllFlag.m_bBeltStop);
	d_run.pOutBit[OUT_BELT_ROLL_SW]->Off();

	g_AllFlag.m_bBeltIsRuning = FALSE;
	
	return 0;
}