// DlgMainUiOven.cpp: 实现文件
//
#include "stdafx.h"
#include "IC_Bond.h"
#include "DlgMainUiOven.h"
#include "MyImage.h"

UINT ThreadStartOvenLoopTest(LPVOID para)
{
	DlgMainUiOven* pDlg = (DlgMainUiOven*)para;
	if (pDlg) pDlg->OvenLoopTest();
	return 0;
}

UINT ThreadStartOpenAllOP(LPVOID para)
{
	DlgMainUiOven* pDlg = (DlgMainUiOven*)para;
	if (pDlg) pDlg->OpenAllOP();
	return 0;
}

DlgMainUiOven::DlgMainUiOven(CWnd* pParent /*=nullptr*/)
	: CDialogBasEx(DlgMainUiOven::IDD, pParent)
{
	g_OvenData.SetEvenStrip(FALSE);	// 一温区一料片
	g_OvenData.SetEvenStrip(TRUE);	// 一温区双料片
}

DlgMainUiOven::~DlgMainUiOven(){}

void DlgMainUiOven::DoDataExchange(CDataExchange* pDX)
{
	CDialogBasEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(DlgMainUiOven, CDialogBasEx)
	ON_WM_SHOWWINDOW()
	ON_WM_TIMER()
	ON_BN_CLICKED(IDC_BTN_SINGLE_OVEN_LOOP, &DlgMainUiOven::OnBnClickedBtnSingleOvenLoop)
	ON_BN_CLICKED(IDC_CHK_OVEN_LOOP_TEST, &DlgMainUiOven::OnBnClickedChkOvenLoopTest)
	ON_BN_CLICKED(IDC_CHK_LASTONE, &DlgMainUiOven::OnBnClickedChkLastone)
	ON_BN_CLICKED(IDC_BTN_EMPTY_STATUS, &DlgMainUiOven::OnBnClickedBtnEmptyStatus)
	ON_BN_CLICKED(IDC_BTN_LISTEN_SW, &DlgMainUiOven::OnBnClickedBtnListenSw)
	ON_WM_PAINT()
	ON_BN_CLICKED(IDC_BTN_OPEN_OP, &DlgMainUiOven::OnBnClickedBtnOpenOp)
END_MESSAGE_MAP()

BOOL DlgMainUiOven::OnInitDialog()
{
	CDialogBasEx::OnInitDialog();
	int		nVal = 0,	nMax = 1000,	nMin = -1000;
	double	dVal = 0.0, dMax = 1000.00, dMin = -1000.00;

	int arrid[] = { 
		IDC_BTN_CUR_T_1, IDC_BTN_CUR_T_2,IDC_BTN_CUR_T_3, IDC_BTN_CUR_T_4,
		IDC_BTN_CUR_T_5, IDC_BTN_CUR_T_6, IDC_BTN_CUR_T_7, IDC_BTN_CUR_T_8,
		IDC_BTN_CUR_T_9, IDC_BTN_CUR_T_10, IDC_BTN_CUR_T_11, IDC_BTN_CUR_T_12,
		IDC_BTN_CUR_T_13 };
	// 温区单
	int arr[] = {
		IDC_BUTTON_AREA_1, IDC_BUTTON_AREA_2,IDC_BUTTON_AREA_3, IDC_BUTTON_AREA_4,
		IDC_BUTTON_AREA_5, IDC_BUTTON_AREA_6,IDC_BUTTON_AREA_7, IDC_BUTTON_AREA_8,
		IDC_BUTTON_AREA_9, IDC_BUTTON_AREA_10,IDC_BUTTON_AREA_11, IDC_BUTTON_AREA_12,
		IDC_BUTTON_AREA_13 };

	// 温区双
	int arr2[] = {
		IDC_BUTTON_AREA_14, IDC_BUTTON_AREA_15,IDC_BUTTON_AREA_16, IDC_BUTTON_AREA_17,
		IDC_BUTTON_AREA_18, IDC_BUTTON_AREA_19,IDC_BUTTON_AREA_20, IDC_BUTTON_AREA_21,
		IDC_BUTTON_AREA_22, IDC_BUTTON_AREA_23,IDC_BUTTON_AREA_24, IDC_BUTTON_AREA_25,
		IDC_BUTTON_AREA_26 };

	for (size_t i = 0; i < AREA_MAX; i++)
	{
		SetWndSubClass(/*IDC_BUTTON_AREA_1 + i*/arr[i], &m_MyColorBtns[i]);
		m_MyColorBtns[i].SetFlat(TRUE);
		//m_MyColorBtns[i].SetDisClrChg(FALSE);
		m_MyColorBtns[i].SetImgPath(CButtonST::BTNST_IMG_BK_IN, NULL);
		m_MyColorBtns[i].SetImgPath(CButtonST::BTNST_IMG_BK_OUT, NULL);
		m_MyColorBtns[i].SetImgPath(CButtonST::BTNST_IMG_BK_DIS, NULL);
	
		SetWndSubClass(/*IDC_BUTTON_AREA_14 + i*/arr2[i], &m_MyColorBtns2[i]);
		m_MyColorBtns[i].SetFlat(TRUE);
		//m_MyColorBtns[i].SetDisClrChg(FALSE);
		m_MyColorBtns[i].SetImgPath(CButtonST::BTNST_IMG_BK_IN, NULL);
		m_MyColorBtns[i].SetImgPath(CButtonST::BTNST_IMG_BK_OUT, NULL);
		m_MyColorBtns[i].SetImgPath(CButtonST::BTNST_IMG_BK_DIS, NULL);
		if (i < HOT_AREA_MAX)
		{
			SetWndSubClass(arrid[i], &m_sBtnCurrT[i]);
			m_sBtnCurrT[i].SetFlat(TRUE);
			m_sBtnCurrT[i].SetImgPath(CButtonST::BTNST_IMG_BK_IN, NULL);
			m_sBtnCurrT[i].SetImgPath(CButtonST::BTNST_IMG_BK_OUT, NULL);
			m_sBtnCurrT[i].SetImgPath(CButtonST::BTNST_IMG_BK_DIS, NULL);
		}
	}
	//m_MyColorBtns[IDC_BTN_CUR_T_11].SetFlat(TRUE);
	//m_MyColorBtns[IDC_BTN_CUR_T_11].SetImgPath(CButtonST::BTNST_IMG_BK_IN, NULL);
	//m_MyColorBtns[i].SetImgPath(CButtonST::BTNST_IMG_BK_OUT, NULL);
	//m_MyColorBtns[i].SetImgPath(CButtonST::BTNST_IMG_BK_DIS, NULL);
	//m_MyColorBtns[i].SetFlat(TRUE);
	//m_MyColorBtns[i].SetImgPath(CButtonST::BTNST_IMG_BK_IN, NULL);
	//m_MyColorBtns[i].SetImgPath(CButtonST::BTNST_IMG_BK_OUT, NULL);
	//m_MyColorBtns[i].SetImgPath(CButtonST::BTNST_IMG_BK_DIS, NULL);
	//m_MyColorBtns[i].SetFlat(TRUE);
	//m_MyColorBtns[i].SetImgPath(CButtonST::BTNST_IMG_BK_IN, NULL);
	//m_MyColorBtns[i].SetImgPath(CButtonST::BTNST_IMG_BK_OUT, NULL);
	//m_MyColorBtns[i].SetImgPath(CButtonST::BTNST_IMG_BK_DIS, NULL);

	SetWndSubClass(IDC_BTN_EMPTY_STATUS, &m_sBtnEmptyStatus);
	SetWndSubClass(IDC_BTN_LISTEN_SW, &m_sBtnListenSwSet);
	SetWndSubClass(IDC_BTN_OPEN_OP, &m_sBtnOpenOP);

	CheckDlgButton(IDC_CHK_OVEN_LOOP_TEST, FALSE);
	int nPort = g_MachDat.GetPara(MACH_OVEN_COM_PORT) + 1;
	if (!g_OvenData.OpenPort(nPort))
	{
		CString str;
		str.Format("炉温485串口%d打开失败！", nPort);
		g_UserMsgBox.ShowUserMsgBox(str);
	}

	//::CreateThread(NULL, 0,  (LPTHREAD_START_ROUTINE)CallWritePort, this, 0, NULL);

	g_OvenData.SetShowRect(OVEN_T_MAP_X, OVEN_T_MAP_Y, OVEN_T_MAP_W, OVEN_T_MAP_H);
	//m_rtShowMap.SetRect(OVEN_T_MAP_X, OVEN_T_MAP_Y, OVEN_T_MAP_X +OVEN_T_MAP_W, OVEN_T_MAP_Y + OVEN_T_MAP_H);

	SetTimer(1983, 1000, 0);
	SetTimer(1984, 2000, 0);// 发送读取指令
	return TRUE;
}

void DlgMainUiOven::CallWritePort(PVOID lParam){}

void DlgMainUiOven::OnShowWindow(BOOL bShow, UINT nStatus)
{
	CDialogBasEx::OnShowWindow(bShow, nStatus);
	if (bShow)
	{
		AutoRefresh();
		UpdateLogLevel();
	}
	else
	{
		// 右料盒参数
		//g_AllFlag.m_iCurMagSlotR = m_EditMagzCurSoltR.GetNval();
	}
}

void DlgMainUiOven::OnTimer(UINT nIDEvent)
{
	if (nIDEvent == 1983)
	{
		UpdateLogLevel();
		AutoRefresh();
		if (!g_AllFlag.m_bOvenSmLoopTest)
		{
			CheckDlgButton(IDC_CHK_OVEN_LOOP_TEST, g_AllFlag.m_bOvenSmLoopTest);
		}

		g_OvenData.UpdatePolyBezierRect(this->GetSafeHwnd());
	}
	else if (nIDEvent == 1984)
	{
		g_OvenData.ReadAllState();
	}
	CDialogBasEx::OnTimer(nIDEvent);
}


// 按钮状态更新
void DlgMainUiOven::UpdateLogLevel()
{
	if (g_AllFlag.m_bRunFlag)
	{
		SetWndEnable(IDC_CHK_OVEN_LOOP_TEST, FALSE);
		SetWndEnable(IDC_BTN_EMPTY_STATUS, FALSE);
	}
	else
	{
		SetWndEnable(IDC_CHK_OVEN_LOOP_TEST, TRUE);
		SetWndEnable(IDC_BTN_EMPTY_STATUS, TRUE);
	}

	BOOL bEnable = TRUE;
	if (g_LogIn.GetCurLogLevel() < 1)// 权限不够
	{
		bEnable = FALSE;
	}

	//SetWndEnable(IDC_CHK_OVEN_LOOP_TEST, bEnable);
	//SetWndEnable(IDC_BTN_EMPTY_STATUS, bEnable);
	SetWndEnable(IDC_BTN_LISTEN_SW, bEnable); // 监控开关
}

// 炉膛实时状态更新
void DlgMainUiOven::AutoRefresh()
{
	static COLORREF clrArry[StripStatusEnd] = { RGB(163, 148, 128),RGB(0, 201, 87) ,RGB(255, 193, 37) };
	static COLORREF clrTxt = RGB(0, 0, 0);
	COLORREF clrSetBk = RGB(163, 148, 128);
	static int nCount = 0;
	CString str;

	nCount++;
	for (int i = 0; i < AREA_MAX; i++)
	{
		m_MyColorBtns[i].SetColor(CButtonST::BTNST_COLOR_BK_IN, clrArry[g_OvenData.GetStatus(i,0)]);
		m_MyColorBtns[i].SetColor(CButtonST::BTNST_COLOR_FG_IN, clrTxt);
		m_MyColorBtns[i].SetColor(CButtonST::BTNST_COLOR_BK_OUT, clrArry[g_OvenData.GetStatus(i,0)]);
		m_MyColorBtns[i].SetColor(CButtonST::BTNST_COLOR_FG_OUT, clrTxt);
		m_MyColorBtns[i].SetColor(CButtonST::BTNST_COLOR_BK_FOCUS, clrArry[g_OvenData.GetStatus(i,0)]);
		m_MyColorBtns[i].SetColor(CButtonST::BTNST_COLOR_FG_FOCUS, clrTxt);


		m_MyColorBtns2[i].SetColor(CButtonST::BTNST_COLOR_BK_IN, clrArry[g_OvenData.GetStatus(i,1)]);
		m_MyColorBtns2[i].SetColor(CButtonST::BTNST_COLOR_FG_IN, clrTxt);
		m_MyColorBtns2[i].SetColor(CButtonST::BTNST_COLOR_BK_OUT, clrArry[g_OvenData.GetStatus(i,1)]);
		m_MyColorBtns2[i].SetColor(CButtonST::BTNST_COLOR_FG_OUT, clrTxt);
		m_MyColorBtns2[i].SetColor(CButtonST::BTNST_COLOR_BK_FOCUS, clrArry[g_OvenData.GetStatus(i, 1)]);
		m_MyColorBtns2[i].SetColor(CButtonST::BTNST_COLOR_FG_FOCUS, clrTxt);

		
		if (i < HOT_AREA_MAX)
		{
			COLORREF clrBk = RGB(163, 148, 128);
			if (nCount % 2 == 0)
			{
				if (g_OvenData.IsAram(i))
				{
					clrBk = RGB(255, 0, 0);
				}
			}
			m_sBtnCurrT[i].SetColor(CButtonST::BTNST_COLOR_BK_IN, clrBk);
			m_sBtnCurrT[i].SetColor(CButtonST::BTNST_COLOR_FG_IN, clrTxt);
			m_sBtnCurrT[i].SetColor(CButtonST::BTNST_COLOR_BK_OUT, clrBk);
			m_sBtnCurrT[i].SetColor(CButtonST::BTNST_COLOR_FG_OUT, clrTxt);
			m_sBtnCurrT[i].SetColor(CButtonST::BTNST_COLOR_BK_FOCUS, clrBk);
			m_sBtnCurrT[i].SetColor(CButtonST::BTNST_COLOR_FG_FOCUS, clrTxt);
			
			str.Format(_T("加热区 %d: %.1f/%.1f"), i + 1, g_OvenData.GetCurT(i), g_OvenData.GetSetT(i));
			m_sBtnCurrT[i].SetWindowTextA(str);

		}
	}

	str.Format(_T("烤炉循环计时: %02d/%02d"), g_AutoOvenLoop.GetLoopTimes(), g_MachDat.GetPara(MACH_OVEN_LOOP_TIME));

	SetWndText(IDC_STATIC_LOOP_CURRTIME, str);

	static CString sArry[] = { "空闲",  "循环"  ,"报警" ,"停止" };
	str = "烤炉运行状态: " + sArry[g_AutoOvenLoop.GetLoopStatus()];
	SetWndText(IDC_ST_RUN_STATUS, str);

	str =  g_OvenData.IsOpen() ? "打开" : "关闭" ;
	SetWndText(IDC_ST_COM_STATUS, "串口打开状态: " +str);
	
}

void DlgMainUiOven::OnBnClickedBtnSingleOvenLoop()
{
	g_OvenData.SetStauts(12,1);
}


void DlgMainUiOven::OvenLoopTest()
{
	HWND hwnd = (HWND)gDlgMainBondWnd->d_DlgMainUiBond->GetSafeHwnd();// 获取主操作界面句柄

	g_AllFlag.m_bOvenSmLoopTest = TRUE;
	g_AllFlag.m_bRunFlag = TRUE;
	g_AllFlag.m_bAbort = FALSE;
	g_AllFlag.m_bStop = FALSE;
	g_AllFlag.m_bOvenStop = FALSE;
	::PostMessage(hwnd, WM_USER_NOTIFY_MAIN, ENABLE_ALL_BTN, 0);

	SleepExms(100);
	AfxBeginThread(ThreadAutoMagOut, NULL);
	AfxBeginThread(ThreadAutoOvenLoop, NULL);
	//AfxBeginThread(ThreadAutoPkSm, NULL);
	//AfxBeginThread(ThreadAutoOvenOut, NULL);


	SleepExms(100);
	int rt = 1;
	while (rt)
	{
		rt = 0;
		rt += g_AllFlag.m_bMagOutIsRuning;
		//rt += g_AllFlag.m_bPkSmIsRuning;
		rt += g_AllFlag.m_bOvenLoopIsRuning;
		//rt += g_AllFlag.m_bOvenOutIsRuning;
		DoEvent();
	}

	g_AllFlag.m_bOvenSmLoopTest = FALSE;
	g_AllFlag.m_bRunFlag = FALSE;
	//CheckDlgButton(IDC_CHK_OVEN_LOOP_TEST, FALSE);

	::PostMessage(hwnd, WM_USER_NOTIFY_MAIN, ENABLE_ALL_BTN, 1);
}

// 石墨盘预热
void DlgMainUiOven::OnBnClickedChkOvenLoopTest()
{
	g_AllFlag.m_bOvenSmLoopTest = !g_AllFlag.m_bOvenSmLoopTest;
	//if (IsDlgButtonChecked(IDC_CHK_OVEN_LOOP_TEST))
	//{
	//	if (g_AllFlag.m_bOvenSmLoopTest)
	//	{
	//		return;
	//	}
	//	if (!d_run.Get_AllReadOk())
	//	{
	//		return;
	//	}
	//	AfxBeginThread(ThreadStartOvenLoopTest, this);
	//}
	//else
	//{
	//	g_AllFlag.m_bOvenStop = TRUE;
	//	g_AllFlag.m_bStop = TRUE;
	//}
}


void DlgMainUiOven::OnBnClickedChkLastone()
{
	g_AllFlag.m_bLastOne = IsDlgButtonChecked(IDC_CHK_LASTONE);
}


void DlgMainUiOven::OnBnClickedBtnEmptyStatus()
{
	if (IDOK == g_UserMsgBox.ShowUserMsgBox("确定要清空料片吗？！", OK_CAN_YEW))
	{
		g_OvenData.EmptyStatus();
	}
}

// 一键加热
void DlgMainUiOven::OpenAllOP()
{
	SetWndEnable(IDC_BTN_OPEN_OP, FALSE);

	// 开启偶数加热棒
	for (int i = 0; i < HOT_AREA_MAX; i++)
	{
		if (i % 2 == 0)// 偶数
		{
			for (int j = 0; j < 25; j++)// 等5秒
			{
				g_OvenData.SendOP(i, TRUE);
				Sleep(200);
				if (g_AllFlag.m_bSysStatExit)
				{
					return;
				}
			}	
		}
	}

	// 等180秒后，开启偶数组
	for (int i = 0; i < 1800; i++)
	{
		if (g_AllFlag.m_bSysStatExit)
		{
			return;
		}
		Sleep(100);
	}

	// 开启奇数加热棒
	for (int i = 0; i < HOT_AREA_MAX; i++)
	{
		if (i % 2 != 0)// 奇数
		{
			for (int j = 0; j < 25; j++)// 同一个点位打开8次
			{
				g_OvenData.SendOP(i, TRUE);
				Sleep(200);
				if (g_AllFlag.m_bSysStatExit)
				{
					return;
				}
			}
		}
	}

	//  等180秒
	for (int i = 0; i < 1800/*60*30*/; i++)
	{
		if (g_AllFlag.m_bSysStatExit)
		{
			return;
		}
		Sleep(100);
	}

	SetWndEnable(IDC_BTN_OPEN_OP, TRUE);
}

void DlgMainUiOven::OnBnClickedBtnOpenOp()
{
	if (g_OvenData.AllOPIsOpen())
	{
		g_UserMsgBox.ShowUserMsgBox("所有加热棒已开启！", OK_YEW);
		return;
	}

	if (IDOK != g_UserMsgBox.ShowUserMsgBox("确定分段开启所有加热棒吗？！", OK_CAN_YEW))
	{
		return;
	}
	
	AfxBeginThread(ThreadStartOpenAllOP, this);
}


#include "DlgSysListenSw.h"

void DlgMainUiOven::OnBnClickedBtnListenSw()
{
	DlgSysListenSw dlg;
	dlg.DoModal();
}

void DlgMainUiOven::OnPaint()
{
	CPaintDC dc(this); 
	
	g_OvenData.DrawPolyBezierT(dc.GetSafeHdc());
}