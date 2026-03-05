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

//--02 A固晶台控制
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

//--09 晶圆上下料
UINT ThreadAutoWfInOut(LPVOID para)
{
	g_AllFlag.m_bWfInOutIsRuning = TRUE;
	g_AutoWfInOut.SetNextStep(0);
	int rt = 1;
	while (rt)
	{
		rt = g_AutoWfInOut.Step();
		Sleep(g_AllFlag.m_iSleepTime);
		if (g_AllFlag.m_bAbort)
		{
			break;
		}
	}
	g_AllFlag.m_bWfInOutIsRuning = FALSE;
	return 0;
}

//01-固晶
UINT ThreadAutoDbWh_A(LPVOID para)
{
	g_AutoDbDb_A.m_bDbWhIsRuning = TRUE;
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
	g_AutoDbDb_A.m_bDbWhIsRuning = FALSE;
	return 0;
}

//04-固晶
UINT ThreadAutoDbWh_B(LPVOID para)
{
	g_AutoDbDb_B.m_bDbWhIsRuning = TRUE;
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
	g_AutoDbDb_B.m_bDbWhIsRuning = FALSE;
	return 0;
}


//02-固晶
UINT ThreadAutoDbDb_A(LPVOID para)
{
	g_AllFlag.m_bDbDbIsRuning_A = TRUE;
	g_AutoDbDb_A.SetNextStep(0);

	g_AutoDbDb_A.m_tmCycle.Start();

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

	g_AutoDbDb_B.m_tmCycle.Start();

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
	HWND hwnd = (HWND)para;
	g_AllFlag.m_bAbort = FALSE;
	g_AllFlag.m_bStop = FALSE;
	g_AllFlag.m_bRunFlag = TRUE;
	g_AllFlag.m_bAllAuto = TRUE;

	d_run.LED_Green();
	::PostMessage(hwnd, WM_USER_NOTIFY_MAIN, ENABLE_ALL_BTN, 0);

	AfxBeginThread(ThreadAutoPkDn, para);// 全自动执行
	AfxBeginThread(ThreadAutoBdTab1, para);
	AfxBeginThread(ThreadAutoBdTab1Out, para);
	AfxBeginThread(ThreadAutoBdTab2, para);
	AfxBeginThread(ThreadAutoBdTab2Out, para);
	AfxBeginThread(ThreadAutoWfInOut, para);

	//AfxBeginThread(ThreadEpTab,para);
	//AfxBeginThread(ThreadEpTabOut, para);
	//AfxBeginThread(ThreadAutoEp, para);

	if (!g_MachDat.GetPara(MACH_JUMP_BD))
	{
		AfxBeginThread(ThreadAutoDbWh_A, para);
		AfxBeginThread(ThreadAutoDbDb_A, para);
		AfxBeginThread(ThreadAutoDbWf_A, para);
	}

	if (!g_MachDat.GetPageXPara(MACH_JUMP_BD,1))
	{
		AfxBeginThread(ThreadAutoDbWh_B, para);
		AfxBeginThread(ThreadAutoDbDb_B, para);
		AfxBeginThread(ThreadAutoDbWf_B, para);
	}

	Sleep(100);
	int rt =1;
	while (rt)
	{
		rt = 0;
		rt += g_AllFlag.m_bPkDnIsRunning;
		rt += g_AllFlag.m_bBdTabIsRunning_A;
		rt += g_AllFlag.m_bBdTabOutIsRuning_A;
		rt += g_AllFlag.m_bBdTabIsRunning_B;
		rt += g_AllFlag.m_bBdTabOutIsRuning_B;
		rt += g_AllFlag.m_bEpTabIsRuning;
		rt += g_AllFlag.m_bEpIsRuning;
		rt += g_AllFlag.m_bEpTabOutIsRuning;
		rt += g_AllFlag.m_bWfInOutIsRuning;
		rt += g_AutoDbDb_A.m_bDbWhIsRuning;
		rt += g_AllFlag.m_bDbDbIsRuning_A;
		rt += g_AllFlag.m_bDbWfIsRuning_A;
		rt += g_AutoDbDb_B.m_bDbWhIsRuning;
		rt += g_AllFlag.m_bDbDbIsRuning_B;
		rt += g_AllFlag.m_bDbWfIsRuning_B;

		Sleep(300);
		if (g_AllFlag.m_bAbort) break;
	}
	
	g_AllFlag.m_bAllAuto = FALSE;
	g_AllFlag.m_bRunFlag = FALSE;
	d_run.LED_Yellow();
	::PostMessage(hwnd, WM_USER_NOTIFY_MAIN, ENABLE_ALL_BTN, 1);
	return 0;
}
