// DlgMainUiLog.cpp : implementation file
//

#include "stdafx.h"
#include "ic_bond.h"
#include "DlgMainUiLog.h"
#include "Takescreen.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// DlgMainUiLog dialog


DlgMainUiLog::DlgMainUiLog(CWnd* pParent /*=NULL*/)
	: CDialogBaseEx(DlgMainUiLog::IDD, pParent)
{
	//{{AFX_DATA_INIT(DlgMainUiLog)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INI
	id=0;
	id2 = 0;
	m_sMsg1 = "请登录管理员权限！";
	m_sMsg2 = "是否确认清零？";
}


void DlgMainUiLog::DoDataExchange(CDataExchange* pDX)
{
	CDialogBaseEx::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(DlgMainUiLog)
	DDX_Control(pDX, IDC_LIST_LOG, m_listboxLog);
	//}}AFX_DATA_MAP
	DDX_Control(pDX, IDC_STATICPC, m_StaticPC);
}


BEGIN_MESSAGE_MAP(DlgMainUiLog, CDialogBaseEx)
	//{{AFX_MSG_MAP(DlgMainUiLog)
	ON_BN_CLICKED(IDC_STC_LOG_CLR, OnStcLogClr)
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDC_BTN_SAVE, &DlgMainUiLog::OnBnClickedBtnSave)
	ON_MESSAGE(WM_USER_LOG_TO_LIST,OnLogToList)
	ON_BN_CLICKED(IDC_BTN_CLEAR, &DlgMainUiLog::OnBnClickedBtnClear)
	ON_WM_TIMER()
	ON_BN_CLICKED(IDC_BTN_CLEAR_BDTT, &DlgMainUiLog::OnBnClickedBtnClearBdtt)
	ON_BN_CLICKED(IDC_BTN_CLEAR_BDTCLCLE, &DlgMainUiLog::OnBnClickedBtnClearBdtclcle)
	ON_WM_CTLCOLOR()
	ON_STN_CLICKED(IDC_STATICPC, &DlgMainUiLog::OnStnClickedStaticpc)
	ON_BN_CLICKED(IDC_BTN_SJ_A_TIMES_CLEAR, &DlgMainUiLog::OnBnClickedBtnSjATimesClear)
	ON_BN_CLICKED(IDC_BTN_SJ_B_TIMES_CLEAR, &DlgMainUiLog::OnBnClickedBtnSjBTimesClear)
	ON_BN_CLICKED(IDC_BTN_MISS_DIE_TIMES_CLEAR, &DlgMainUiLog::OnBnClickedBtnMissDieTimesClear)
	ON_BN_CLICKED(IDC_BTN_CLEAR_NZ, &DlgMainUiLog::OnBnClickedBtnClearNz)
	ON_BN_CLICKED(IDC_BTN_CLEAR_EJP, &DlgMainUiLog::OnBnClickedBtnClearEjp)
	ON_BN_CLICKED(IDC_BTN_CLEAR_CUTTT, &DlgMainUiLog::OnBnClickedBtnClearCuttt)
	ON_BN_CLICKED(IDC_BTN_CLEAR_SMOUT_TT, &DlgMainUiLog::OnBnClickedBtnClearSmoutTt)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// DlgMainUiLog message handlers
BOOL DlgMainUiLog::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here
	m_BtnSave.SubclassDlgItem(IDC_BTN_SAVE,this);
	m_BtnClearBdTT.SubclassDlgItem(IDC_BTN_CLEAR_BDTT,this);
	m_BtnClearBdCycle.SubclassDlgItem(IDC_BTN_CLEAR_BDTCLCLE,this);
	

	m_BtnSjATimesClear.SubclassDlgItem(IDC_BTN_SJ_A_TIMES_CLEAR, this);
	m_BtnSjBTimesClear.SubclassDlgItem(IDC_BTN_SJ_B_TIMES_CLEAR, this);
	m_BtnMissDieTimesClear.SubclassDlgItem(IDC_BTN_MISS_DIE_TIMES_CLEAR, this);

	m_BtnClearNZ.SubclassDlgItem(IDC_BTN_CLEAR_NZ, this);
	m_BtnClearEJP.SubclassDlgItem(IDC_BTN_CLEAR_EJP, this);

	SetWndSubClass(IDC_BTN_CLEAR_CUTTT, &m_BtnClearCutTT);
	SetWndSubClass(IDC_BTN_CLEAR_SMOUT_TT, &m_BtnClearSmOutTT);

	m_listboxLog.SetHorizontalExtent(1000);

	m_Font.CreatePointFont(800, "宋体", NULL);
	m_StaticPC.SetFont(&m_Font,true);
	m_StaticPC.SetWindowText("③");//("平晨半导体-①");//①②③④
	

	g_Log.SetHwnd(GetSafeHwnd());

	g_AllFlag.m_iBdTT = g_MachDat.GetPara(MACH_TT_BD);
	g_AllFlag.m_Die_Bd_TT = g_MachDat.GetPara(MACH_DIE_BD_TOTAL);
	g_AllFlag.m_iMissDieCounts = g_MachDat.GetPara(MACH_MISS_DIE_TIMES);

	g_AllFlag.m_iBdTT_B = g_MachDat.GetPageXPara(MACH_TT_BD,1);
	g_AllFlag.m_Die_Bd_TT_B = g_MachDat.GetPageXPara(MACH_DIE_BD_TOTAL,1);
	g_AllFlag.m_iMissDieCounts_B = g_MachDat.GetPageXPara(MACH_MISS_DIE_TIMES,1);

	g_AllFlag.m_iSjATimes = g_MachDat.GetPara(MACH_SJ_A_TIMES);
	g_AllFlag.m_iSjBTimes = g_MachDat.GetPara(MACH_SJ_B_TIMES);

	g_AllFlag.m_iCutCounts = g_MachDat.GetPara(MACH_CUT_TOTAL);
	g_AllFlag.m_iSmOutCounts = g_MachDat.GetPara(MACH_SM_OUT_TOTAL);
	
	SetTimer(100,100,0);
	return TRUE;  
}

void DlgMainUiLog::OnSize(UINT nType, int cx, int cy) 
{
	
	CDialog::OnSize(nType, cx, cy);

	GetDlgItem(IDC_STATIC_LOG_OUT)->MoveWindow(0,0,cx/2,cy-5);
	GetDlgItem(IDC_LIST_LOG)->MoveWindow(10,30,cx/2-20,cy-45);
	GetDlgItem(IDC_STC_LOG_CLR)->MoveWindow(cx/2-50,10,50,20);

}


void DlgMainUiLog::LogText(CString st)
{
	if (1) //stOld!=st)
	{
		id+=1;
		//CTime tm = CTime::GetCurrentTime();
		//stOld = st;
		//	CString date = tm.Format("%Y-%m-%d-%H:%M:%S");
		//	int yy = tm.GetYear()%100;
		//	CString date = tm.Format("%m-%d-%H:%M");
		//	stccur.Format("[ID%d-%s]:%s",id,date,st.GetBuffer(st.GetLength()));
		SYSTEMTIME tm;
		GetLocalTime(&tm);
		stccur.Format("[ID%05d-%02d-%02d-%02d-%03d]:%s",id,tm.wHour,tm.wMinute,tm.wSecond,tm.wMilliseconds,st);

		m_listboxLog.InsertString(0,stccur);//AddString(stccur);

		int nCount;

		nCount = m_listboxLog.GetCount();
		{
			if (nCount>50000)
			{
				m_listboxLog.ResetContent();
			}
		}
		if(nCount>0) {
			//m_listboxLog.SetCurSel(nCount-1);
		}

	}
}

void DlgMainUiLog::LogText2(CString st)
{
	id2+=1;	
	SYSTEMTIME tm;
	GetLocalTime(&tm);
	CString str;
	str.Format("[ID%05d-%02d-%02d-%02d-%03d]:%s",id,tm.wHour,tm.wMinute,tm.wSecond,tm.wMilliseconds,st);

	m_StrArray.Add(str);//AddString(stccur);

	int nCount;

	nCount = m_StrArray.GetCount();
	{
		if (nCount>50000)
		{
			m_StrArray.RemoveAll();
		}
	}

}

void DlgMainUiLog::OnStcLogClr() 
{
	m_listboxLog.ResetContent();
	g_Log.clearShow();
	g_Log.clearArray();
	g_Log.clearArrayBd();
}

LRESULT DlgMainUiLog::OnLogToList( WPARAM wparam,LPARAM lParam )
{
	CString str = *(CString*)lParam;
	if (str.GetLength() > MAX_PATH)
	{
		return 0;
	}

	m_listboxLog.InsertString(0, str);
	int nCount = m_listboxLog.GetCount();
	if (nCount > 20)
	{
		m_listboxLog.DeleteString(nCount - 1);
		//m_listboxLog.ResetContent();
	}
	return 0;
}

void DlgMainUiLog::OnBnClickedBtnSave()
{
	g_Log.SaveShow();
	g_Log.SaveArray();
	g_Log.SaveArrayBd();

	HWND Handle = NULL;
	Handle = gDlgMainBondWnd->m_hWnd;
	CRect   rect;
	//::GetClientRect(Handle, &rect);
	//ClientToScreen(rect);
	::GetWindowRect(Handle, &rect);
	CRect   rc;
	CString lpFileName;
	CTime   curTime = CTime::GetCurrentTime();
	CString	strTime = curTime.Format("%Y%m%d-%H%M%S");
	//
	CString strDir;
	strDir.Format("%sLog", GetAppFolder());
	//CreateDirectory(strDir, NULL);
	lpFileName.Format("%s\\%s.bmp", strDir, strTime);
	::GetScreenAndSave(Handle, rect, lpFileName);
}



void DlgMainUiLog::OnBnClickedBtnClear()
{
	// TODO: 在此添加控件通知处理程序代码
}


void DlgMainUiLog::OnTimer(UINT_PTR nIDEvent)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值
	if (100 == nIDEvent)
	{
		SetDlgItemInt(IDC_EDIT_BD_TT,g_AllFlag.m_Die_Bd_TT);
		SetDlgItemInt(IDC_EDIT_BD_CYCLE,g_AllFlag.m_iBdCycle);	

		SetDlgItemInt(IDC_EDIT_SJ_A_TIMES, g_AllFlag.m_iSjATimes);
		SetDlgItemInt(IDC_EDIT_SJ_B_TIMES, g_AllFlag.m_iSjBTimes);
		SetDlgItemInt(IDC_EDIT_MISS_DIE_TIMES, g_AllFlag.m_iMissDieCounts);

		SetDlgItemInt(IDC_EDIT_NZ_NUM, g_MachDat.GetPara(MACH_CURR_NZ_NUM));
		SetDlgItemInt(IDC_EDIT_EJP_NUM, g_MachDat.GetPara(MACH_CURR_EJP_NUM));

		
		

		if (g_AutoEp.m_iEpCycle != 0)
		{
			double uph = 3600/(g_AutoEp.m_iEpCycle *1.0);
			CString str;
			str.Format("%.2f",uph);
			GetDlgItem(IDC_EDIT_BD_UPH)->SetWindowText(str);
		}
		else
		{
			GetDlgItem(IDC_EDIT_BD_UPH)->SetWindowText("0");
		}

		SetDlgItemInt(IDC_EDIT_EP_CYCLE, g_AutoEp.m_iEpCycle);
		SetDlgItemInt(IDC_EDIT_CUT_CYCLE, g_AllFlag.m_iCutCycle);

		SetDlgItemInt(IDC_EDIT_CUT_TT, g_AllFlag.m_iCutCounts);
		SetDlgItemInt(IDC_EDIT_SMOUT_TT, g_AllFlag.m_iSmOutCounts);
	
	}
	CDialogBaseEx::OnTimer(nIDEvent);
}


void DlgMainUiLog::OnBnClickedBtnClearBdtt()
{
	if (g_LogIn.GetCurLogLevel() < 1)
	{
		g_UserMsgBox.ShowUserMsgBox(m_sMsg1, OK_YEW);
		return;
	}
	if (IDOK == g_UserMsgBox.ShowUserMsgBox(m_sMsg2,OK_CAN_YEW))
	{
		g_AllFlag.m_iBdTT = 0;
		g_MachDat.SetPara(MACH_TT_BD,g_AllFlag.m_iBdTT);

		g_AllFlag.m_Die_Bd_TT=0;
		g_MachDat.SetPara(MACH_DIE_BD_TOTAL,g_AllFlag.m_Die_Bd_TT);
	}
}


void DlgMainUiLog::OnBnClickedBtnClearBdtclcle()
{
	if (g_UserMsgBox.ShowUserMsgBox(m_sMsg2,OK_CAN_YEW))
	{
		g_AllFlag.m_iBdCycle = 0;
	}
}


HBRUSH DlgMainUiLog::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialogBaseEx::OnCtlColor(pDC, pWnd, nCtlColor);

	// TODO:  在此更改 DC 的任何特性
	if (nCtlColor == CTLCOLOR_STATIC)
	{
		if (pWnd == GetDlgItem(IDC_STATICPC))
		{
			pDC->SetTextColor(RGB(0,0,255)); 
			pDC->SetBkMode(TRANSPARENT); 
		}
	}
	// TODO:  如果默认的不是所需画笔，则返回另一个画笔
	return hbr;
}


void DlgMainUiLog::OnStnClickedStaticpc()
{
	// TODO: 在此添加控件通知处理程序代码
}


void DlgMainUiLog::OnBnClickedBtnSjATimesClear()
{
	if (g_LogIn.GetCurLogLevel() < 1)
	{
		g_UserMsgBox.ShowUserMsgBox(m_sMsg1, OK_YEW);
		return;
	}
	if (g_UserMsgBox.ShowUserMsgBox(m_sMsg2, OK_CAN_YEW))
	{
		g_AllFlag.m_iSjATimes = 0;
		g_MachDat.SetPara(MACH_SJ_A_TIMES, 0);
	}
}


void DlgMainUiLog::OnBnClickedBtnSjBTimesClear()
{
	if (g_LogIn.GetCurLogLevel() < 1)
	{
		g_UserMsgBox.ShowUserMsgBox(m_sMsg1, OK_YEW);
		return;
	}
	if (g_UserMsgBox.ShowUserMsgBox(m_sMsg2, OK_CAN_YEW))
	{
		g_AllFlag.m_iSjBTimes = 0;
		g_MachDat.SetPara(MACH_SJ_B_TIMES, 0);
	}
}


void DlgMainUiLog::OnBnClickedBtnMissDieTimesClear()
{
	if (g_LogIn.GetCurLogLevel() < 1)
	{
		g_UserMsgBox.ShowUserMsgBox(m_sMsg1, OK_YEW);
		return;
	}
	if (g_UserMsgBox.ShowUserMsgBox(m_sMsg2, OK_CAN_YEW))
	{
		g_AllFlag.m_iMissDieCounts = 0;
		g_MachDat.SetPara(MACH_MISS_DIE_TIMES, 0);
	}
}


void DlgMainUiLog::OnBnClickedBtnClearNz()
{
	if (g_LogIn.GetCurLogLevel() < 1)
	{
		g_UserMsgBox.ShowUserMsgBox(m_sMsg1, OK_YEW);
		return;
	}
	if (IDOK == g_UserMsgBox.ShowUserMsgBox(m_sMsg2, OK_CAN_YEW))
	{
		g_MachDat.SetPara(MACH_CURR_NZ_NUM, 0);
	}
}


void DlgMainUiLog::OnBnClickedBtnClearEjp()
{
	if (g_LogIn.GetCurLogLevel() < 1)
	{
		g_UserMsgBox.ShowUserMsgBox(m_sMsg1, OK_YEW);
		return;
	}
	if (IDOK == g_UserMsgBox.ShowUserMsgBox(m_sMsg2, OK_CAN_YEW))
	{
		g_MachDat.SetPara(MACH_CURR_EJP_NUM, 0);
	}
}


void DlgMainUiLog::OnBnClickedBtnClearCuttt()
{
	if (g_LogIn.GetCurLogLevel() < 1)
	{
		g_UserMsgBox.ShowUserMsgBox(m_sMsg1, OK_YEW);
		return;
	}
	if (IDOK == g_UserMsgBox.ShowUserMsgBox(m_sMsg2, OK_CAN_YEW))
	{
		g_MachDat.SetPara(MACH_CUT_TOTAL, 0);
		g_AllFlag.m_iCutCounts = 0;
	}
}


void DlgMainUiLog::OnBnClickedBtnClearSmoutTt()
{
	if (g_LogIn.GetCurLogLevel() < 1)
	{
		g_UserMsgBox.ShowUserMsgBox(m_sMsg1, OK_YEW);
		return;
	}
	if (IDOK == g_UserMsgBox.ShowUserMsgBox(m_sMsg2, OK_CAN_YEW))
	{
		g_MachDat.SetPara(MACH_SM_OUT_TOTAL, 0);
		g_AllFlag.m_iSmOutCounts = 0;
	}
}
