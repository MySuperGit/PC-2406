// DlgMainBondWnd.cpp : implementation file
//

#include "stdafx.h"
#include "ic_bond.h"
#include "DlgLogIn.h"
#include "DlgMainBondWnd.h"
#include "math.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// DlgMainBondWnd dialog
//int g_WndOfSetX = 0; //窗口右移640int g_WndOfSetX = 640; //窗口右移640
static int g_nImgWndID[] = { IDC_STC_IMG ,IDC_STC_IMG2 ,IDC_STC_IMG3 ,IDC_STC_IMG4 ,IDC_STC_IMG5 ,IDC_STC_IMG6 };
DlgMainBondWnd* gDlgMainBondWnd = NULL;

UINT ThreadAllMtrHome(LPVOID para)
{
	DlgMainBondWnd* pDlg = (DlgMainBondWnd*)para;
	if (pDlg != NULL)
	{
		pDlg->AllMtrHome();
	}
	return  0;
}

void DlgMainBondWnd::AllMtrHome()
{
	if (d_DlgMainUiBond)
	{
		d_DlgMainUiBond->EnableAllBtn(FALSE);
	}

	CString str;
	//g_bOffLineWork = 1;
	str.Format("%s%s", g_bOffLineWork ? "离线模式" : "在线模式", "电机开始归零-----------------");
	g_Log.LogShow2(str);
	Sleep(100);

	d_run.UpdatePwmValue();//打开所有光源

	if (d_run.m_bFirstHome)
	{
		d_run.CloseAllOutPut();
		d_run.m_bFirstHome = FALSE;
	}
	else
	{
		d_run.CloseAllSyn();// 只关闭气缸，不关闭真空
	}

	if (FALSE == d_run.AllMotorHome())
	{
		if (!g_UserMsgBox.GetUserMsgFlag())
		{
			Sleep(100);
			g_UserMsgBox.ShowUserMsgBox("电机回零失败！", OK_RED);
		}
	}


	EnableALlBtn(TRUE);
	if (d_DlgMainUiBond)
	{
		d_DlgMainUiBond->EnableAllBtn(TRUE);
	}
}

DlgMainBondWnd::DlgMainBondWnd(CWnd* pParent /*=NULL*/)
	: CDialogBaseEx(DlgMainBondWnd::IDD, pParent)
{
	//{{AFX_DATA_INIT(DlgMainBondWnd)
	//}}AFX_DATA_INIT

	m_CurPage = 1;
	m_CurTab = 0;
	m_nImgGroup = 0;
	m_iMainPageID = 0;
	d_DlgMainUiBond		= new DlgMainUiBond;
	d_DlgMainUiSys		= new DlgMainUiSys;
	d_DlgMainUiPrg		= new DlgMainUiPrg;
	d_DlgMainUIPara		= new DlgMainUIPara;
	d_DlgMainUiDiag		= new DlgMainUiDiag;
	d_DlgMainUiOven		= new DlgMainUiOven;
	d_DlgMainUiDebug	= new DlgMainUiDebug;
	//d_DlgMainUiStatusBar = new DlgMainUiStatusBar;
	for (int i1 = 0; i1 < MAX_JOG; i1++)
	{
		d_DlgUiJogMvTo[i1] = new  DlgUiJogMvTo;

	}
	bDlgUiJoMvToCreated = FALSE;

	m_pImageView = new CImageView[eCCD_END];
}


DlgMainBondWnd::~DlgMainBondWnd()
{
	if (m_pImageView)
	{
		delete[] m_pImageView;
		m_pImageView = NULL;
	}

	//CWnd* pPcTxt = GetDlgItem(IDC_STATIC_PCTXT);
	//if (pPcTxt)
	//{
	//	CFont* pFont = pPcTxt->GetFont();
	//	if (pFont)
	//	{
	//		// 解除控件对字体的引用,释放字体对象
	//		pPcTxt->SetFont(NULL, TRUE); 
	//		delete pFont;
	//	}
	//}
	//CWnd* pVersionCtrl = GetDlgItem(IDC_STATIC_VERSION);
	//if (pVersionCtrl)
	//{
	//	//CFont* pFont = reinterpret_cast<CFont*>(pVersionCtrl->GetWindowLongPtr(GWLP_USERDATA));
	//	CFont* pFont = pPcTxt->GetFont();
	//	if (pFont)
	//	{
	//		pVersionCtrl->SetFont(NULL, TRUE);
	//		delete pFont;
	//	}
	//}
}

void DlgMainBondWnd::DoDataExchange(CDataExchange* pDX)
{
	CDialogBaseEx::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(DlgMainBondWnd)
	DDX_Control(pDX, IDC_BTN_AUTO_BOND	, m_BtnAutobond);
	DDX_Control(pDX, IDC_BTN_DEBUG		, m_BtnDebug);
	DDX_Control(pDX, IDC_BTN_SYSSET		, m_BtnSysSet);
	DDX_Control(pDX, IDC_BTN_PRG_SET	, m_BtnPrgSet);
	DDX_Control(pDX, IDC_BTN_PARA_SET	, m_BtnParaSet);
	DDX_Control(pDX, IDC_BTN_DIAG		, m_BtnDiag);
	DDX_Control(pDX, IDC_BTN_ALL_HOME	, m_BtnAllHome);
	DDX_Control(pDX, IDC_BTN_CAMERA		, m_BtnCamera);
	DDX_Control(pDX, IDC_BTN_CLOSE		, m_btnClose);
	DDX_Control(pDX, IDC_BTN_MINIMIZE	, m_btnMinimize);
	DDX_Control(pDX, IDC_BTN_USR_MANAGE	,m_Btn_USR_MANAGE);
	DDX_Control(pDX, IDC_BTN_OPEN_APP2	,m_BtnOpenApp2);
	DDX_Control(pDX, IDC_BTN_OPEN_APP3	,m_BtnOpenApp3);
	DDX_Control(pDX, IDC_STATIC_SYSTIME	, m_StaSysTime);

	//}}AFX_DATA_MAP
	/*DDX_Control(pDX, IDC_STATIC_PCBDT, m_staticPC);*/
}

//	ON_WM_NCLBUTTONDOWN()

BEGIN_MESSAGE_MAP(DlgMainBondWnd, CDialogBaseEx)
	//{{AFX_MSG_MAP(DlgMainBondWnd)
	ON_WM_PAINT()
	ON_WM_TIMER()
	ON_WM_SHOWWINDOW()
	ON_WM_CLOSE()
	ON_WM_DESTROY()
	ON_BN_CLICKED(IDC_BTN_SYSSET, OnBtnSysset)
	ON_BN_CLICKED(IDC_BTN_PRG_SET, OnBtnPrgSet)
	ON_BN_CLICKED(IDC_BTN_PARA_SET, OnBtnParaSet)
	ON_BN_CLICKED(IDC_BTN_DIAG, OnBtnDiag)
	ON_BN_CLICKED(IDC_BTN_AUTO_BOND, OnBtnAutoBond)
	ON_BN_CLICKED(IDC_BTN_CAMERA, OnBtnCamera)
	ON_BN_CLICKED(IDC_BTN_DEBUG, OnBnDebug)
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDC_BTN_MINIMIZE, &DlgMainBondWnd::OnBnClickedBtnMinimize)
	ON_BN_CLICKED(IDC_BTN_CLOSE, &DlgMainBondWnd::OnBnClickedBtnClose)
	ON_BN_CLICKED(IDC_BTN_ALL_HOME, &DlgMainBondWnd::OnBnClickedBtnAllHome)
	ON_WM_LBUTTONDOWN()
	ON_MESSAGE(WM_USER_SENDX2_MOVE,&DlgMainBondWnd::OnUserSendX2Move)
	ON_MESSAGE(WM_USER_SWITCH_PROG,&DlgMainBondWnd::OnUserSwitchProg)
	ON_MESSAGE(WM_USER_MAIN_PAGE_UPDOWN,&DlgMainBondWnd::OnMainPageUpDown)
	ON_MESSAGE(WM_USER_MAIN_SWITCH_CAM,&DlgMainBondWnd::OnMainSwitchCam)
	ON_BN_CLICKED(IDC_JOG_MV_PREP, &DlgMainBondWnd::OnBnClickedJogMvPrep)
	ON_BN_CLICKED(IDC_JOG_MV_NEXT, &DlgMainBondWnd::OnBnClickedJogMvNext)
	ON_WM_LBUTTONDBLCLK()
	ON_BN_CLICKED(IDC_BTN_USR_MANAGE, &DlgMainBondWnd::OnBnClickedBtnUsrManage)
	ON_BN_CLICKED(IDC_BTN_OPEN_APP2, &DlgMainBondWnd::OnBnClickedBtnOpenApp2)
	ON_MESSAGE(WM_USR_UPATE_CCD_WH,&DlgMainBondWnd::OnCCDDispWhCam)
	ON_MESSAGE(WM_USR_UPATE_CCD_WF,&DlgMainBondWnd::OnCCDDispWfCam)
	ON_BN_CLICKED(IDC_BTN_OPEN_APP3, &DlgMainBondWnd::OnBnClickedBtnOpenApp3)
	ON_BN_CLICKED(IDC_CHK_AUTO_BOND, &DlgMainBondWnd::OnBnClickedChkAutoBond)
	ON_BN_CLICKED(IDC_CHK_SYSSET, &DlgMainBondWnd::OnBnClickedChkSysset)
	ON_BN_CLICKED(IDC_CHK_PRG_SET, &DlgMainBondWnd::OnBnClickedChkPrgSet)
	ON_BN_CLICKED(IDC_CHK_PARA_SET, &DlgMainBondWnd::OnBnClickedChkParaSet)
	ON_BN_CLICKED(IDC_CHK_DIAG, &DlgMainBondWnd::OnBnClickedChkDiag)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// DlgMainBondWnd message handlers

LRESULT DlgMainBondWnd::OnCCDDispWhCam(WPARAM wParam, LPARAM)
{
	return 1;
};

LRESULT DlgMainBondWnd::OnCCDDispWfCam(WPARAM wParam, LPARAM)
{
	int nParam = int(wParam);
	if (0 == nParam)
		m_pImageView[eCCD_WF1].DrawView();
	else
		m_pImageView[eCCD_WF2].DrawView();

	return 2;
}

void DlgMainBondWnd::OnPaint()
{
	CPaintDC dc(this); // device context for painting

	if (GetActiveWindow() != this)
	{
		return;
	}
}

//void DlgMainBondWnd::OnNcLButtonDown(UINT nHitTest, CPoint point)
//{
//	if (HTCAPTION == nHitTest) {
//		return;
//	}
//	CDialogBaseEx::OnNcLButtonDown(nHitTest, point);
//}

void DlgMainBondWnd::OnBnClickedBtnAllHome()
{
	if (d_run.pInBit[IN_ABORT]->Get()) //
	{
		g_UserMsgBox.ShowUserMsgBox("急停信号触发！", OK_ABORT);
		return;
	}

	if (d_run.pInBit[IN_ALL_SYN]->Get()) //
	{
		g_UserMsgBox.ShowUserMsgBox("正压保护信号报警！", OK_RED);
		return;
	}

	if (d_run.IsAllMtrHomeOK() && !d_run.m_bAbortError)// 马达上电已提示，不需要询问
	{
		int rtn = g_UserMsgBox.ShowUserMsgBox("所有马达已归零成功，是否需要继续归零！,按【确定】键继续，【取消】退出");
		if (rtn != IDOK ) return;	
	}	
	SwitchWnd(0);
	SetTimer(99999, 100, 0);
}

void DlgMainBondWnd::UpdateCCdImage(int ch)
{
	if (ch == 1)
	{
		PostMessage(WM_USR_UPATE_CCD_WH, 0, 0);
	}
	else //if (ch==2)
	{
		PostMessage(WM_USR_UPATE_CCD_WF, 0, 0);
	}
}

void DlgMainBondWnd::OnTimer(UINT nIDEvent)
{
	if (99999 == nIDEvent)
	{
		KillTimer(nIDEvent);
		AfxBeginThread(ThreadAllMtrHome, this);
	}
	if (9991 == nIDEvent)
	{
		UpdateSystemTime(); // 更新系统时间: 放大，加粗
		//CTime tm = CTime::GetCurrentTime();
		//CString str = tm.Format("%Y-%m-%d %X");
		//GetDlgItem(IDC_STATIC_SYSTIME)->SetWindowText(str);
	}
	CDialogBaseEx::OnTimer(nIDEvent);
}

void DlgMainBondWnd::OnShowWindow(BOOL bShow, UINT nStatus) 
{
	CDialogBaseEx::OnShowWindow(bShow, nStatus);

}

void DlgMainBondWnd::ChangeImageView(int nImgGroup)
{
	return;
	m_nImgGroup = nImgGroup;
	if (0 == nImgGroup)// 固晶组
	{
		GetDlgItem(IDC_STC_IMG)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_STC_IMG2)->ShowWindow(SW_SHOW);

		GetDlgItem(IDC_STC_IMG3)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_STC_IMG4)->ShowWindow(SW_HIDE);
	} 
	else//  晶圆组
	{
		GetDlgItem(IDC_STC_IMG)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_STC_IMG2)->ShowWindow(SW_HIDE);

		GetDlgItem(IDC_STC_IMG3)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_STC_IMG4)->ShowWindow(SW_SHOW);
	}
}

const int g_iTitleHeight = 26;
BOOL DlgMainBondWnd::OnInitDialog()
{
	CDialogBaseEx::OnInitDialog();
	OnFullShow(); // 主对话框操作
	theApp.LoadCurProg();
	g_UserMsgBox.SetHwnd(this->GetSafeHwnd());
	g_AutoEp.SetTimerClean();
	PCTXT();

	GetDlgItem(IDC_STC_IMG)->ShowWindow(SW_HIDE);// 全部隐藏
	GetDlgItem(IDC_STC_IMG2)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_STC_IMG3)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_STC_IMG4)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_STC_IMG5)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_STC_IMG6)->ShowWindow(SW_HIDE);

	//m_Font.CreatePointFont(1.6, "宋体", NULL);
	//GetDlgItem(IDC_RADIO_1)->SetFont(&m_Font, true);
	//GetDlgItem(IDC_RADIO_2)->SetFont(&m_Font, true);
	//GetDlgItem(IDC_RADIO_3)->SetFont(&m_Font, true);
	//GetDlgItem(IDC_RADIO_4)->SetFont(&m_Font, true);
	//((CButton*)GetDlgItem(IDC_RADIO_1))->SetCheck(1);
	//ChangeImageView(0);
	//m_hIcon = AfxGetApp()->LoadIcon(IDR_IC_BONTYPE);
	//m_BtnAutobond.SetIcon(m_hIcon);

	static CBaseMotor* pMtrX[] = { d_run.pMtrWHX, d_run.pMtrWFX, d_run.pMtrWHX_B, d_run.pMtrWFX_B };
	static CBaseMotor* pMtrY[] = { d_run.pMtrWHY, d_run.pMtrWFY, d_run.pMtrWHY_B, d_run.pMtrWFY_B };

	for (int i = 0; i < eCCD_END; i++)
	{
		m_pImageView[i].Create(GetDlgItem(g_nImgWndID[i]), 640, 480);
		m_pImageView[i].SetID((eCCDName)i, ePR_PT);
		m_pImageView[i].SetMachineNum(2);
		g_Ins.SetImgWnd((eCCDName)i, m_pImageView[i].GetSafeHwnd());
		m_pImageView[i].SetMtr(pMtrX[i], pMtrY[i]);
	}

	m_pImageView[eCCD_WF1].SetCircle(g_MachDat.GetParaF(MACH_F_WF_CEN_R)
		, g_MachDat.GetParaF(MACH_F_WF_CEN_X)
		, g_MachDat.GetParaF(MACH_F_WF_CEN_Y));

	m_pImageView[eCCD_WF2].SetCircle(g_MachDat.GetWfPara(MACH_F_WF_CEN_R, 1)
		, g_MachDat.GetWfPara(MACH_F_WF_CEN_X, 1)
		, g_MachDat.GetWfPara(MACH_F_WF_CEN_Y, 1));


	CRect rc;
	GetDlgItem(IDC_BTN_AUTO_BOND)->GetClientRect(rc);
	int width = rc.Width() + 19; // 调整切换页的宽，铺满剩余
	int x = 658, y = 9, s = 0/*1*/; 
	GetDlgItem(IDC_BTN_AUTO_BOND)	->MoveWindow(x, y, width, rc.Height());
	x += width + s;
	GetDlgItem(IDC_BTN_DEBUG)		->MoveWindow(x, y, width, rc.Height());
	x += width + s;
	GetDlgItem(IDC_BTN_SYSSET)		->MoveWindow(x, y, width, rc.Height());
	x += width + s;
	GetDlgItem(IDC_BTN_PRG_SET)		->MoveWindow(x, y, width, rc.Height());
	x += width + s;
	GetDlgItem(IDC_BTN_PARA_SET)	->MoveWindow(x, y, width, rc.Height());
	x += width + s;
	GetDlgItem(IDC_BTN_DIAG)		->MoveWindow(x, y, width, rc.Height());
	x += width + s;
	GetDlgItem(IDC_BTN_ALL_HOME)	->MoveWindow(x, y, width, rc.Height());
	x += width + s;
	GetDlgItem(IDC_BTN_USR_MANAGE)	->MoveWindow(x, y, width, rc.Height());
	//GetDlgItem(IDC_BTN_CAMERA)->MoveWindow(y, y, width, rc.Height()); 

	 //调整字体大小, 原来的size的倍数 double size = 1.8; 
	CButtonEx* butEx[] = {
		&m_BtnSysSet,
		&m_BtnPrgSet,
		&m_BtnParaSet,
		&m_BtnDiag,
		&m_BtnAutobond,
		&m_BtnAllHome,
		&m_Btn_USR_MANAGE,
		//&m_BtnOpenApp2,
		//&m_BtnOpenApp3,
		&m_BtnCamera,
		&m_BtnDebug,
	};
	for (int i = 0; i < sizeof(butEx) / sizeof(butEx[0]); ++i) {
		butEx[i]->SetFontSize(1.8);
	}


	CRect rc2;
	GetDlgItem(IDC_BTN_MINIMIZE)->GetClientRect(rc2);
	int width2 = rc2.Width() + 10; // 调整切换页的宽，铺满剩余
	int x2 = 658, y2 = 988 + 16, s2 = 0/*1*/;
	GetDlgItem(IDC_BTN_MINIMIZE)->MoveWindow(x2, y2, width2, rc2.Height());
	x2 += width2 + s2;
	GetDlgItem(IDC_BTN_CLOSE)->MoveWindow(x2, y2, width2, rc2.Height());

	CButtonEx* butEx1[] = { &m_btnClose, &m_btnMinimize };
	for (int i = 0; i < sizeof(butEx1) / sizeof(butEx1[0]); ++i) {
		butEx1[i]->SetFontSize(1.4);
	}

	m_btnMinimize.ShowWindow(SW_SHOW); // 最大最小化，退出按钮
	m_btnClose.ShowWindow(SW_SHOW);
	// 设置按钮背景颜色: 天蓝(红)/橙黄/橙黄
	m_btnMinimize.SetBackgroundColors(RGB(35, 180, 250), RGB(255, 200, 100), RGB(255, 200, 100), 0);
	m_btnClose.SetBackgroundColors(RGB(35, 180, 250/*255, 100, 100*/), RGB(255, 200, 100), RGB(255, 200, 100), 0);
	
		//d_DlgMainUiLog->Create(DlgMainUiLog::IDD,this);
		d_DlgMainUiBond		->Create(DlgMainUiBond::IDD,this);
		d_DlgMainUiSys		->Create(DlgMainUiSys::IDD,this);
		d_DlgMainUiPrg		->Create(DlgMainUiPrg::IDD,this);
		d_DlgMainUIPara		->Create(DlgMainUIPara::IDD,this);
		d_DlgMainUiDiag		->Create(DlgMainUiDiag::IDD,this);
		//d_DlgSysTime		->Create(DlgSysTime::IDD,this);
		d_DlgMainUiOven		->Create(DlgMainUiOven::IDD, this);
		d_DlgMainUiDebug	->Create(DlgMainUiDebug::IDD, this);
		//d_DlgSysTime		->MoveWindow(1685,940-g_iTitleHeight,1920-1685,140);
		//d_DlgSysTime		->ShowWindow(SW_SHOW);

		//----- 以1920*1080计算
		int xx = 640 + 18; // 参考图像X轴大小
		int yy = 43 + 18 + 18;
		int ww = 1920 - xx;
		int hh = 978; // 与图像齐平
		//(int x, int y, int nWidth, int nHeight, BOOL bRepaint)
		d_DlgMainUiOven		->ShowWindow(SW_SHOW);
		d_DlgMainUiOven		->MoveWindow(9, 0, 640, 988);
		d_DlgMainUiBond		->MoveWindow(xx, yy, ww - 6, hh - yy);
		d_DlgMainUiDebug	->MoveWindow(xx, yy, ww - 6, hh - yy);
		d_DlgMainUIPara		->MoveWindow(xx, yy, ww - 6, hh - yy);
		d_DlgMainUiPrg		->MoveWindow(xx, yy, ww - 253, hh - yy);// 编程
		d_DlgMainUiDiag		->MoveWindow(xx, yy, ww - 6, hh - yy);
		d_DlgMainUiSys		->MoveWindow(xx, yy, ww - 253, hh - yy);// 参数
		//d_DlgSysTime->MoveWindow(1685, 940 - g_iTitleHeight, 1920 - 1685, 140);
		//d_DlgSysTime->ShowWindow(SW_SHOW);
		//d_DlgMainUiStatusBar->MoveWindow(0, ww + 300, 1920, 80);// 系统

		yy = 80;
		for (int i2 = 0; i2 < MAX_JOG; i2++)
		{
			d_DlgUiJogMvTo[i2]->Create(DlgUiJogMvTo::IDD, this);
			d_DlgUiJogMvTo[i2]->MoveWindow(1920 - 247, yy + (yy + 17) * i2, 240, 100);
			d_DlgUiJogMvTo[i2]->ShowWindow(SW_SHOW);
		}

	bDlgUiJoMvToCreated = TRUE;

	// 显示默认对话框
	gDlgMainBondWnd = this;
	SwitchWnd(0);
	SwitchMtrTab(999);

	// 上一页与下一页按钮
	m_BtnJogMvPrep.SubclassDlgItem(IDC_JOG_MV_PREP, this);
	m_BtnJogMvNext.SubclassDlgItem(IDC_JOG_MV_NEXT, this);
	m_BtnJogMvPrep.ShowWindow(SW_HIDE);
	m_BtnJogMvNext.ShowWindow(SW_HIDE);
	m_BtnJogMvPrep.MoveWindow(1080 - 970, 0, 100, 40);
	m_BtnJogMvNext.MoveWindow(1080 - 970, 220, 100, 40);

	g_Log.LogShow2("第一部分:软件版本：%s", GetAppVersion());
	g_Log.LogArray("第一部分:软件版本：%s", GetAppVersion());

	SetTimer(99999, 100, 0); // 全部归零定时器
	OnUserSwitchProg(0, 0);
	Insp_SetTimeOut(15);
	
	UpdateVersionInfo(); // 编译版本号
	SetPcControlFontAndPosition(); // 程序编号
	
	SetTimer(9991, 1000, 0); // 系统时间。时间间隔1000毫秒

	return TRUE;
}


void DlgMainBondWnd::OnClose()
{

	if (g_AutoOvenLoop.GetLoopStatus() != LOOP_STOP)
	{
		g_UserMsgBox.ShowUserMsgBox(_T("烤炉运行中，请先停炉！"), OK_CAN_YEW);
		return;
	}
	else if (g_AllFlag.m_bRunFlag > 0 /*&&*/)
	{
		g_UserMsgBox.ShowUserMsgBox(_T("运动未停止，不允准退出！"), OK_CAN_YEW);
		return;
	}
	if (g_AllFlag.m_bRunFlag > 0) return;

	int rt = g_UserMsgBox.ShowUserMsgBox(_T(" 是否确定退出系统？\r\n点击【是】退出系统，点击【否】返回"), OK_CAN_YEW);
	if (rt == IDOK)
	
	g_AllFlag.m_bSysStatExit = TRUE;// 系统准备退出，所有线程及时释放资源并关闭
	Sleep(500);

	if (g_OvenData.IsOpen() && g_OvenData.AllOPIsOpen())
	{
		if ((g_UserMsgBox.ShowUserMsgBox(_T("退出前是否关闭所有加热棒？"), OK_CAN_YEW) == IDOK))
		{
			g_OvenData.PauseSend(TRUE);

			// 闭关所有加热棒----------------------------------------------------
			int nVal = 1;// 关闭
			for (size_t i = 0; i < HOT_AREA_MAX; i++)
			{
				g_OvenData.SetOP(i, nVal);
			}
			Sleep(300);
			g_OvenData.SendOP(0, FALSE);
			Sleep(300);
			g_OvenData.SendOP(Set_Mac2_OP1 - Set_Mac1_OP1, FALSE);
			Sleep(300);
			g_OvenData.SendOP(Set_Mac3_OP1 - Set_Mac1_OP1, FALSE);
			Sleep(300);
		}
	}
	d_DlgMainUiBond->SaveCurPtPos();
	
	g_OvenData.ClosePort();
	//d_run.pOutBit[OUT_BELT_ROLL_SW]->Off();// 传送带启动
	g_AllFlag.m_bExit = TRUE;

	gDlgMainBondWnd=NULL;

	KillTimer(9991);
	Sleep(1000);
	CDialogBaseEx::OnOK();
}

void DlgMainBondWnd::OnDestroy()
{
	CDialogBaseEx::OnDestroy();
	if (d_DlgMainUiBond)
	{
		d_DlgMainUiBond->DestroyWindow();
		delete d_DlgMainUiBond;
		d_DlgMainUiBond = NULL;
	}
	if (d_DlgMainUiSys)
	{
		d_DlgMainUiSys->DestroyWindow();
		delete d_DlgMainUiSys;
		d_DlgMainUiSys = NULL;
	}
	if (d_DlgMainUiPrg)
	{
		d_DlgMainUiPrg->DestroyWindow();
		delete d_DlgMainUiPrg;
		d_DlgMainUiPrg = NULL;
	}
	if (d_DlgMainUIPara)
	{
		d_DlgMainUIPara->DestroyWindow();
		delete d_DlgMainUIPara;
		d_DlgMainUIPara = NULL;
	}
	if (d_DlgMainUiDiag)
	{
		d_DlgMainUiDiag->DestroyWindow();
		delete d_DlgMainUiDiag;
		d_DlgMainUiDiag = NULL;
	}

	//if (d_DlgMainUiHomeMtr)
	//{
	//	d_DlgMainUiHomeMtr->DestroyWindow();
	//	delete d_DlgMainUiHomeMtr;
	//	d_DlgMainUiHomeMtr=NULL;
	//}

	for (int i1 = 0; i1 < MAX_JOG; i1++)
	{
		if (d_DlgUiJogMvTo[i1])
		{
			d_DlgUiJogMvTo[i1]->DestroyWindow();
			delete d_DlgUiJogMvTo[i1];
			d_DlgUiJogMvTo[i1] = NULL;
		}

	}
	if (d_DlgMainUiDebug)
	{
		d_DlgMainUiDebug->DestroyWindow();
		delete d_DlgMainUiDebug;
		d_DlgMainUiDebug = NULL;
	}
	//if (d_DlgSysTime)
	//{
	//	d_DlgSysTime->DestroyWindow();
	//	delete d_DlgSysTime;
	//}	
}

int DlgMainBondWnd::SwitchWnd(int id)
{
	d_run.LED_Yellow();
	m_iMainPageID = id;

	//// 根据id启用或禁用关闭按钮
	//::EnableMenuItem(::GetSystemMenu(this->m_hWnd, false), SC_CLOSE, id == 0 ? MF_BYCOMMAND | MF_ENABLED : MF_BYCOMMAND | MF_GRAYED);

	// 对话框指针数组 YYL
	//std::array<CWnd*, 6> dlg = {
	CWnd* dlg[6] = {
			d_DlgMainUiBond,
			d_DlgMainUiSys,
			d_DlgMainUiPrg,
			d_DlgMainUIPara,
			d_DlgMainUiDiag,
			d_DlgMainUiDebug
	};

	// 按钮指针数组
	CButtonEx* but[6] = {
		&m_BtnAutobond,
		&m_BtnSysSet,
		&m_BtnPrgSet,
		&m_BtnParaSet,
		&m_BtnDiag,
		&m_BtnDebug
	};

	// 日志消息数组
	const char* logMessages[6] = {
		"进入主界面",
		"进入系统设置界面",
		"进入程式编辑界面",
		"进入参数设置界面",
		"进入诊断测试界面",
		"进入步骤调试界面"
	};

	// 隐藏所有对话框
	//for (auto& dlg : dlg) {
	for (int i = 0; i < 6; ++i) {
		dlg[i]->ShowWindow(SW_HIDE);
	}

	// 显示选中的对话框
	dlg[id]->ShowWindow(SW_SHOWNA);

	// 更新按钮状态
	//for (int i = 0; i < but.size(); ++i) {
	for (int i = 0; i < 6; ++i) {
		but[i]->SetSelected(i == id);
	}

	// 记录日志消息
	CString str;
	str.Format("%s", logMessages[id]);
	g_Log.LogShow(str);

	// 如果主页面ID为0，则切换电机标签
	if (id == 0) {
		SwitchMtrTab(999);
	}
	return 0;
}

void DlgMainBondWnd::OnBtnCamera()
{
	if (m_nImgGroup)
	{
		m_nImgGroup = 0;
	}
	else
	{
		m_nImgGroup = 1;
	}
	ChangeImageView(m_nImgGroup);
}

void DlgMainBondWnd::OnBtnAutoBond()
{
	SwitchWnd(0);
	if (gDlgMainBondWnd)
	{
		gDlgMainBondWnd->SwitchMtrTab(999);
	}
}

int DlgMainBondWnd::SendClawToPro2()
{
	return 0;
	CWnd* hwnd = FindWindow(NULL, "程序2");
	if (hwnd == NULL)
	{
		return 0;
	}
	CString m_sTest = L"我是谁";
	COPYDATASTRUCT data;
	data.dwData = 1983;
	data.cbData = (m_sTest.GetLength()+1)*2;
	data.lpData = &m_sTest;
	// 发送消息给程序2
	int rtn = ::SendMessage(hwnd->GetSafeHwnd(), WM_COPYDATA, 0, (LPARAM)(&data/*d_run.pMtrSendClawX2*/));
	return 0;
}

LRESULT DlgMainBondWnd::OnUserSendX2Move( WPARAM wParam,LPARAM lParam )
{
	int nPos = (int)wParam;
	switch (nPos)
	{
	case SENDX2_IN_POS:
		d_run.pMtrSendX2->MoveAbs(g_MachDat.GetPara(MACH_F_SEND_CLAW2_PK_POS));
		d_run.pMtrSendX2->WaitStop();
		break;
	case SENDX2_OUT_POS:
		d_run.pMtrSendX2->MoveAbs(g_MachDat.GetPara(MACH_F_SEND_CLAW2_OUT_POS));
		d_run.pMtrSendX2->WaitStop();
		break;
	case SENDX2_SAFE_POS:
		d_run.pMtrSendX2->MoveAbs(g_MachDat.GetPara(MACH_F_SEND_CLAW2_PK_POS));
		d_run.pMtrSendX2->WaitStop();
		break;
	default:
		break;
	}
	return 0;
}

LRESULT DlgMainBondWnd::OnUserSwitchProg( WPARAM wParam,LPARAM lParam )
{
	SwitchWnd(m_iMainPageID);
	//d_run.pwm_Ep1Light->Out(g_Ins.GetPara(eCCD_EPA,eLIGHT));
	//d_run.pwm_PkDieLight->Out(g_Ins.GetPara(eCCD_PK_DIE,eLIGHT));
	//d_run.pwm_BdLight->Out(g_Ins.GetPara(eCCD_BD,eLIGHT));
	//d_run.pwm_Ep2Light->Out(g_Ins.GetPara(eCCD_EPb,eLIGHT));
	//d_run.pwm_PkRcLight->Out(g_Ins.GetPara(eCCD_PK_RC,eLIGHT));
	//d_run.pwm_RcLight->Out(g_Ins.GetPara(eCCD_BD_RC,eLIGHT));
	//if (d_run.pwm_WfLight)
	//{
	//	int nPrCoax= g_PRData.GetPRPara(ID_WF1_CAM_COAX);
	//	d_run.pwm_WfLight->Out(nPrCoax);
	//}
	//if (d_run.pwm_BdLight)
	//{
	//	int nPrCoax = g_PRData.GetPRPara(ID_WH_CAM_COAX);
	//	d_run.pwm_BdLight->Out(nPrCoax);
	//}
	//{
	//	int val = 0;
	//	val = g_MachDat.GetPara(MACH_INSPECT1_LIGHT_VAL);
	//	if (d_run.pwm_SjLight)
	//	{
	//		d_run.pwm_SjLight->Out(val);
	//	}
	//	val=g_MachDat.GetPara(MACH_INSPECT2_LIGHT_VAL);
	//	if (d_run.pwm_EpLight)
	//	{
	//		d_run.pwm_EpLight->Out(val);
	//	}
	//	val=g_MachDat.GetPara(MACH_INSPECT3_LIGHT_VAL);
	//	if (d_run.pwm_RcLight)
	//	{
	//		d_run.pwm_RcLight->Out(val);
	//	}
	//}

	return 0;
}

void DlgMainBondWnd::OnBtnSysset()
{
	SwitchWnd(1);
}

void DlgMainBondWnd::OnBtnPrgSet()
{
	SwitchWnd(2);

}

// 延时
void DlgMainBondWnd::OnBtnParaSet()
{
	SwitchWnd(3);
	if (gDlgMainBondWnd)
	{
		gDlgMainBondWnd->SwitchMtrTab(999);
	}
}

void DlgMainBondWnd::OnBtnDiag()
{
	SwitchWnd(4);
	d_run.EpzMvSafePos();
	d_run.EpxyMoveToBasePos();
	if (gDlgMainBondWnd)
	{
		gDlgMainBondWnd->SwitchMtrTab(999);

	}
	//g_Log.LogShow2(_T("点胶头1：Posx=%d，Posy=%d---Posmmx=%d，Posmmy=%d"),d_run.pMtrEPX1->GetPos(),d_run.pMtrEPY1->GetPos(),d_run.pMtrEPX1->GetPosMm(),d_run.pMtrEPY1->GetPosMm());
	//g_Log.LogShow2(_T("点胶头2：Posx=%d，Posy=%d---Posmmx=%d，Posmmy=%d"),d_run.pMtrEPX2->GetPos(),d_run.pMtrEPY2->GetPos(),d_run.pMtrEPX2->GetPosMm(),d_run.pMtrEPY2->GetPosMm());
	//g_Log.LogShow2(_T("点胶台：Posx=%d，Posy=%d---Posmmx=%d，Posmmy=%d"),d_run.pMtrEpTabX->GetPos(),d_run.pMtrEpTabY->GetPos(),d_run.pMtrEpTabX->GetPosMm(),d_run.pMtrEpTabY->GetPosMm());
}

// 调试模式
void DlgMainBondWnd::OnBnDebug()
{
	SwitchWnd(5);
	if (gDlgMainBondWnd)
	{
		gDlgMainBondWnd->SwitchMtrTab(999);
	}
}

int DlgMainBondWnd::SwitchMtrTab(int mtrTab)
{
	if (!bDlgUiJoMvToCreated)
	{
		return 0;
	}
	m_CurTab = mtrTab;
	for (int i = 0; i < MAX_JOG; i++)
	{
		d_DlgUiJogMvTo[i]->ShowWindow(SW_HIDE);
	}
	int nIndex = 0;

	switch (mtrTab)
	{
	//case 0://A固晶参数设置
	//	{
	//		d_DlgUiJogMvTo[0]->InitMtrBase(d_run.pMtrWHX,0,1);
	//		d_DlgUiJogMvTo[1]->InitMtrBase(d_run.pMtrWHY,0,1);
	//		d_DlgUiJogMvTo[2]->InitMtrBase(d_run.pMtrBdX,0,1);
	//		d_DlgUiJogMvTo[3]->InitMtrBase(d_run.pMtrBdZ,0,1);
	//		d_DlgUiJogMvTo[4]->InitMtrBase(d_run.pMtrEjpZ,0,1);
	//		d_DlgUiJogMvTo[5]->InitMtrBase(d_run.pMtrWFX);
	//		d_DlgUiJogMvTo[6]->InitMtrBase(d_run.pMtrWFY);
	//		d_DlgUiJogMvTo[7]->InitMtrBase(d_run.pMtrSendX2);
	//	}	
	//	break;
	//case 1://B固晶参数设置
	//{
	//	d_DlgUiJogMvTo[0]->InitMtrBase(d_run.pMtrWHX_B, 0, 1);
	//	d_DlgUiJogMvTo[1]->InitMtrBase(d_run.pMtrWHY_B, 0, 1);
	//	d_DlgUiJogMvTo[2]->InitMtrBase(d_run.pMtrBdX_B, 0, 1);
	//	d_DlgUiJogMvTo[3]->InitMtrBase(d_run.pMtrBdZ_B, 0, 1);
	//	d_DlgUiJogMvTo[4]->InitMtrBase(d_run.pMtrEjpZ_B, 0, 1);
	//	d_DlgUiJogMvTo[5]->InitMtrBase(d_run.pMtrWFX_B);
	//	d_DlgUiJogMvTo[6]->InitMtrBase(d_run.pMtrWFY_B);
	//	d_DlgUiJogMvTo[7]->InitMtrBase(d_run.pMtrSendX2);
	//}
	//break;
	//case 2:// 刷胶参数设置
	//	{
	//		d_DlgUiJogMvTo[0]->InitMtrBase(d_run.pMtrPkClawX);
	//		//d_DlgUiJogMvTo[1]->InitMtrBase(d_run.pMtrDnPkZ);
	//		d_DlgUiJogMvTo[1]->InitMtrBase(d_run.pMtrDnSjTabX);	
	//		d_DlgUiJogMvTo[2]->InitMtrBase(d_run.pMtrDnSjTabY);	
	//		d_DlgUiJogMvTo[3]->InitMtrBase(d_run.pMtrDnSjZ);
	//		d_DlgUiJogMvTo[4]->InitMtrBase(d_run.pMtrDnSjX);
	//		d_DlgUiJogMvTo[5]->InitMtrBase(d_run.pMtrWHX);
	//		d_DlgUiJogMvTo[6]->InitMtrBase(d_run.pMtrWHY);
	//	}
	//	break;
	//case 3:// 刷胶检测
	//	{
	//		d_DlgUiJogMvTo[0]->InitMtrBase(d_run.pMtrDnSjTabY);
	//		d_DlgUiJogMvTo[1]->InitMtrBase(d_run.pMtrDnSjTabX);
	//	}
	//	break;
	case 0:// 点胶参数设置
		{
			d_DlgUiJogMvTo[0]->InitMtrBase(d_run.pMtrEpTabX);
			d_DlgUiJogMvTo[1]->InitMtrBase(d_run.pMtrEpTabY);
			//d_DlgUiJogMvTo[2]->InitMtrBase(d_run.pMtrEPX1);
			//d_DlgUiJogMvTo[3]->InitMtrBase(d_run.pMtrEPY1);
			d_DlgUiJogMvTo[2]->InitMtrBase(d_run.pMtrEPZ1);
			//d_DlgUiJogMvTo[5]->InitMtrBase(d_run.pMtrEPX2);
			//d_DlgUiJogMvTo[6]->InitMtrBase(d_run.pMtrEPY2);
			//d_DlgUiJogMvTo[7]->InitMtrBase(d_run.pMtrEPZ2);
			//d_DlgUiJogMvTo[3]->InitMtrBase(d_run.pMtrPkClawX);
			//d_DlgUiJogMvTo[4]->InitMtrBase(d_run.pMtrDnPkZ);
			d_DlgUiJogMvTo[3]->InitMtrBase(d_run.pMtrEpTabX, 0, 1);
			d_DlgUiJogMvTo[4]->InitMtrBase(d_run.pMtrEpTabY, 0, 1);
		}
		break;
	case 1:// 跳线参数设置
	{
		d_DlgUiJogMvTo[0]->InitMtrBase(d_run.pMtrPkRcY);
		d_DlgUiJogMvTo[1]->InitMtrBase(d_run.pMtrPkRcZ);
		d_DlgUiJogMvTo[2]->InitMtrBase(d_run.pMtrRcTabX);
		d_DlgUiJogMvTo[3]->InitMtrBase(d_run.pMtrRcTabY);
		d_DlgUiJogMvTo[4]->InitMtrBase(d_run.pMtrCutRcY);
		d_DlgUiJogMvTo[5]->InitMtrBase(d_run.pMtrCutRcZ);
		d_DlgUiJogMvTo[6]->InitMtrBase(d_run.pMtrOvenPkClaw);

		//d_DlgUiJogMvTo[6]->InitMtrBase(d_run.pMtrSendX2);
	}
	break;
	
	case 2:// 烤炉参数设置
	{
		d_DlgUiJogMvTo[0]->InitMtrBase(d_run.pMtrOvenPkClaw);
		d_DlgUiJogMvTo[1]->InitMtrBase(d_run.pMtrOvenOutClaw);
		//d_DlgUiJogMvTo[2]->InitMtrBase(d_run.pMtrSmSeparateClaw);
		d_DlgUiJogMvTo[2]->InitMtrBase(d_run.pMtrOvenTabY);
		d_DlgUiJogMvTo[3]->InitMtrBase(d_run.pMtrOvenTabZ);
		d_DlgUiJogMvTo[4]->InitMtrBase(d_run.pMtrRMagOutY);
		//d_DlgUiJogMvTo[6]->InitMtrBase(d_run.pMtrRMagLoadY);
		d_DlgUiJogMvTo[5]->InitMtrBase(d_run.pMtrRMagZ);
		//d_DlgUiJogMvTo[6]->InitMtrBase(d_run.pMtrRPushX);
	}
	break;
	case 4:// 点胶检测
	{
		d_DlgUiJogMvTo[0]->InitMtrBase(d_run.pMtrEpTabX);
		d_DlgUiJogMvTo[1]->InitMtrBase(d_run.pMtrEpTabY);
	}
	break;
	case 5:// 跳线检测
	{
		d_DlgUiJogMvTo[0]->InitMtrBase(d_run.pMtrRcTabX);
		d_DlgUiJogMvTo[1]->InitMtrBase(d_run.pMtrRcTabY);
	}
	break;

	//case 10:// A固晶编程
	//	{
	//		d_DlgUiJogMvTo[0]->InitMtrBase(d_run.pMtrWHX,0,1);
	//		d_DlgUiJogMvTo[1]->InitMtrBase(d_run.pMtrWHY,0,1);
	//	}
	//	break;
	//case 11:// B固晶编程
	//{
	//	d_DlgUiJogMvTo[0]->InitMtrBase(d_run.pMtrWHX_B, 0, 1);
	//	d_DlgUiJogMvTo[1]->InitMtrBase(d_run.pMtrWHY_B, 0, 1);
	//}
	//break;
	//case 12:// A晶圆编程
	//	{
	//		d_DlgUiJogMvTo[0]->InitMtrBase(d_run.pMtrWFX,0,1);
	//		d_DlgUiJogMvTo[1]->InitMtrBase(d_run.pMtrWFY,0,1);
	//		d_DlgUiJogMvTo[2]->InitMtrBase(d_run.pMtrWFR, 0, 1);
	//	}
	//	break;
	//case 13:// B晶圆编程
	//{
	//	d_DlgUiJogMvTo[0]->InitMtrBase(d_run.pMtrWFX_B, 0, 1);
	//	d_DlgUiJogMvTo[1]->InitMtrBase(d_run.pMtrWFY_B, 0, 1);
	//	d_DlgUiJogMvTo[2]->InitMtrBase(d_run.pMtrWFR_B, 0, 1);
	//}
	//break;
	//case 14://
	//{
	//	d_DlgUiJogMvTo[0]->InitMtrBase(d_run.pMtrWFX, 0, 1);
	//	d_DlgUiJogMvTo[1]->InitMtrBase(d_run.pMtrWFY, 0, 1);
	//	d_DlgUiJogMvTo[2]->InitMtrBase(d_run.pMtrWFR, 0, 1);
	//}
	//break;
	//case 15://
	//{
	//	d_DlgUiJogMvTo[0]->InitMtrBase(d_run.pMtrWFX_B, 0, 1);
	//	d_DlgUiJogMvTo[1]->InitMtrBase(d_run.pMtrWFY_B, 0, 1);
	//	d_DlgUiJogMvTo[2]->InitMtrBase(d_run.pMtrWFR_B, 0, 1);
	//}
	//break;
	case 10:// 点胶编程
	{
		d_DlgUiJogMvTo[0]->InitMtrBase(d_run.pMtrEpTabX, 0, 1);
		d_DlgUiJogMvTo[1]->InitMtrBase(d_run.pMtrEpTabY, 0, 1);
		d_DlgUiJogMvTo[2]->InitMtrBase(d_run.pMtrEPZ1, 0, 1);
		//d_DlgUiJogMvTo[3]->InitMtrBase(d_run.pMtrEPZ2, 0, 1);
	}
	break;
	case 11:// 跳线编程
	{
		d_DlgUiJogMvTo[0]->InitMtrBase(d_run.pMtrRcTabX, 0, 1);
		d_DlgUiJogMvTo[1]->InitMtrBase(d_run.pMtrRcTabY, 0, 1);
		d_DlgUiJogMvTo[2]->InitMtrBase(d_run.pMtrPkRcY, 0, 1);
		d_DlgUiJogMvTo[3]->InitMtrBase(d_run.pMtrPkRcZ, 0, 1);
	}
	break;

	case 12:// 排胶编程
	{
		d_DlgUiJogMvTo[0]->InitMtrBase(d_run.pMtrEpTabX, 0, 1);
		d_DlgUiJogMvTo[1]->InitMtrBase(d_run.pMtrEpTabY, 0, 1);
		d_DlgUiJogMvTo[2]->InitMtrBase(d_run.pMtrEPZ1, 0, 1);
	}
		break;

	case 19:
		{
			//d_DlgUiJogMvTo[0]->InitMtrBase(d_run.pMtrJumpTabX,0,0);
			//d_DlgUiJogMvTo[1]->InitMtrBase(d_run.pMtrJumpTabY,0,0);
		}
		break;
	case 20:
		{
			//d_DlgUiJogMvTo[0]->InitMtrBase(d_run.pMtrJumpTabX,0,0);
			//d_DlgUiJogMvTo[1]->InitMtrBase(d_run.pMtrJumpTabY,0,0);
		}
		break;
	}
	return 0;

}

void DlgMainBondWnd::OnFullShow()  
{  
	ModifyStyle(WS_CAPTION, 0); // 移除标题栏
	SetWindowText("程序3");

	//获取对话框原始位置  
	GetWindowPlacement(&m_OldWndPlacement);
	CRect WindowRect;
	GetWindowRect(&WindowRect);
	CRect ClientRect;
	RepositionBars(0, 0xffff, AFX_IDW_PANE_FIRST, reposQuery, &ClientRect);
	ClientToScreen(&ClientRect);

	//获取屏幕的分辨率  
	int nFullWidth = GetSystemMetrics(SM_CXSCREEN);
	int nFullHeight = GetSystemMetrics(SM_CYSCREEN);

	// 限制分辨率
	nFullWidth = (nFullWidth > 1920) ? 1920 : nFullWidth;
	nFullHeight = (nFullHeight > 1080) ? 1080 : nFullHeight;
	//SetWindowPos(NULL, 0, 0, nFullWidth, nFullHeight, SWP_NOMOVE);

	// 计算对话框全屏显示的位置
	m_FullScreenRect.left = WindowRect.left - ClientRect.left;
	m_FullScreenRect.top = WindowRect.top;
	m_FullScreenRect.right = WindowRect.right - ClientRect.right + nFullWidth;
	m_FullScreenRect.bottom = WindowRect.bottom - ClientRect.bottom + nFullHeight;

	// 设置窗口位置以全屏显示
	m_NewWndPlacement.length = sizeof(WINDOWPLACEMENT);
	m_NewWndPlacement.flags = 0;
	m_NewWndPlacement.showCmd = SW_MAX;
	m_NewWndPlacement.rcNormalPosition = m_FullScreenRect;
	SetWindowPlacement(&m_NewWndPlacement);

	// 全屏显示Picture控件（如有需要，可以取消注释以下行）
	// GetDlgItem(IDC_PLAY)->MoveWindow(CRect(0, 0, nFullWidth, nFullHeight));
	// 隐藏控件（如有需要，可以取消注释以下行）
	// GetDlgItem(IDC_PLAY)->ShowWindow(SW_HIDE);
}

void DlgMainBondWnd::OnBnClickedBtnMinimize()
{
	ShowWindow(SW_SHOWMINIMIZED);
}


void DlgMainBondWnd::OnBnClickedBtnClose()
{
	OnClose();
}


void DlgMainBondWnd::OnLButtonDown(UINT nFlags, CPoint point)
{
	CDialogBaseEx::OnLButtonDown(nFlags, point);
}


BOOL DlgMainBondWnd::PreTranslateMessage(MSG* pMsg)
{
	if (pMsg->message == WM_LBUTTONDBLCLK)
	{
	}

	return CDialogBaseEx::PreTranslateMessage(pMsg);
}

void DlgMainBondWnd::EnableALlBtn(BOOL bEnable)
{
	m_BtnSysSet.EnableWindow(bEnable);
	m_BtnPrgSet.EnableWindow(bEnable);
	m_BtnParaSet.EnableWindow(bEnable);
	m_BtnDiag.EnableWindow(bEnable);
	m_BtnAutobond.EnableWindow(bEnable);
	m_BtnAllHome.EnableWindow(bEnable);
	//m_btnClose.EnableWindow(bEnable);
	m_BtnDebug.EnableWindow(bEnable);

	for (int i = 0; i < eCCD_END; i++)
	{
		m_pImageView[i].SetIsRuning(!bEnable);
	}
}

LRESULT DlgMainBondWnd::OnMainPageUpDown(WPARAM wParam, LPARAM lParam)
{
	m_CurPage = 1;
	if (wParam == 1)
	{
		m_BtnJogMvPrep.ShowWindow(SW_SHOW);
		m_BtnJogMvNext.ShowWindow(SW_SHOW);
	}
	else
	{
		m_BtnJogMvPrep.ShowWindow(SW_HIDE);
		m_BtnJogMvNext.ShowWindow(SW_HIDE);
	}
	return 0;
}

LRESULT DlgMainBondWnd::OnMainSwitchCam(WPARAM wParam, LPARAM)
{
	return 0;
}

void DlgMainBondWnd::OnBnClickedJogMvPrep()
{
	m_CurPage = 1;
	SwitchMtrTab(m_CurTab);
}


void DlgMainBondWnd::OnBnClickedJogMvNext()
{
	m_CurPage = 2;
	SwitchMtrTab(m_CurTab);
}


void DlgMainBondWnd::OnLButtonDblClk(UINT nFlags, CPoint point)
{

	CDialogBaseEx::OnLButtonDblClk(nFlags, point);
}

void DlgMainBondWnd::OnBnClickedBtnUsrManage()
{
	DlgLogIn dlg;
	dlg.DoModal();
	SwitchWnd(m_iMainPageID);
	//d_DlgMainUiLog->ShowWindow(SW_SHOWNA);
	//d_DlgMainUiSys->Update_UI();
	//d_DlgMainUiPrg->Update_UI();
}

void DlgMainBondWnd::OnBnClickedBtnOpenApp2()
{
	CWnd* hwnd = FindWindow(NULL, "程序2");
	if (hwnd != NULL)
	{
		hwnd->ShowWindow(SW_SHOWNORMAL);
		hwnd->SetForegroundWindow();
	}
	else
	{
		CString strPath;
		strPath.Format("%s", GetAppFolder());
		strPath.TrimRight('\\');
		int nPos = strPath.ReverseFind('\\');
		if (nPos != -1)
		{
			strPath = strPath.Left(nPos + 1);
		}
		MakeFolder(strPath);
		CString strName;
		strName.Format("%sBt_Bin2\\2.exe", strPath);

		HINSTANCE hInst = ShellExecute(NULL, _T("open"), strName, NULL, NULL, SW_SHOW);
		if (int(hInst) < 32)
		{
			AfxMessageBox("没有启动程序2！");
		}
	}
}


void DlgMainBondWnd::OnBnClickedBtnOpenApp3()
{
	CWnd* hwnd = FindWindow(NULL, "SMC");
	if (hwnd != NULL)
	{
		hwnd->ShowWindow(SW_SHOWNORMAL);
		hwnd->SetForegroundWindow();
	}
	else
	{
		AfxMessageBox("没有启动主显程序！");
	}
}


void DlgMainBondWnd::OnBnClickedChkAutoBond()
{
	SwitchWnd(0);
}


void DlgMainBondWnd::OnBnClickedChkSysset()
{
	SwitchWnd(1);
}


void DlgMainBondWnd::OnBnClickedChkPrgSet()
{
	SwitchWnd(2);
}


void DlgMainBondWnd::OnBnClickedChkParaSet()
{
	SwitchWnd(3);
}


void DlgMainBondWnd::OnBnClickedChkDiag()
{
	SwitchWnd(4);
}

void DlgMainBondWnd::UpdateVersionInfo()
{
	CWnd* pVersionCtrl = GetDlgItem(IDC_STATIC_VERSION);
	if (pVersionCtrl)
	{
		pVersionCtrl->SetWindowText(GetCompileDateTime());

		// 创建并设置字体
		CFont* pFont = new CFont();
		LOGFONT lf;
		ZeroMemory(&lf, sizeof(LOGFONT));
		lf.lfHeight = 20; // 字体高度，可以根据需要调整
		//lf.lfWeight = FW_BOLD; // 字体加粗
		_tcscpy_s(lf.lfFaceName, _T("宋体"));
		pFont->CreateFontIndirect(&lf);
		pVersionCtrl->SetFont(pFont, TRUE);

		CRect rect;
		GetClientRect(&rect);

		int width = 310;
		int height = 30;

		int x = rect.right - width - 99;
		int y = rect.bottom - height - 20;
		pVersionCtrl->MoveWindow(x, y, width, height);
	}
}

// 时间  版本
CString DlgMainBondWnd::GetCompileDateTime()
{
	const char* szEnglishMonth[12] = {
		"Jan","Feb","Mar","Apr","May","Jun",
		"Jul","Aug","Sep","Oct","Nov","Dec" };

	CString strRet;
	char szTmpDate[100] = { 0 };
	char szTmpTime[100] = { 0 };
	char szMonth[10] = { 0 };
	wchar_t szDateTime[250] = { 0 };
	int iYear, iMonth, iDay;
	int iHour, iMin, iSec;

	//获取编译日期、时间 
	sprintf_s(szTmpDate, "%s", __DATE__); // "Sep 18 2010" 
	sprintf_s(szTmpTime, "%s", __TIME__); // "10:59:19" 

	memcpy(szMonth, szTmpDate, 3);
	for (int i = 0; i < 12; i++)
	{
		if (strncmp(szMonth, szEnglishMonth[i], 3) == 0)
		{
			iMonth = i + 1;
			break;
		}
	}
	memset(szMonth, 0, 10);
	memcpy(szMonth, szTmpDate + 4, 2);
	iDay = atoi(szMonth);

	memset(szMonth, 0, 10);
	memcpy(szMonth, szTmpDate + 7, 4);
	iYear = atoi(szMonth) - 2000;

	memset(szMonth, 0, 10);
	memcpy(szMonth, szTmpTime, 2);
	iHour = atoi(szMonth);

	memset(szMonth, 0, 10);
	memcpy(szMonth, szTmpTime + 3, 2);
	iMin = atoi(szMonth);

	memset(szMonth, 0, 10);
	memcpy(szMonth, szTmpTime + 6, 2);
	iSec = atoi(szMonth);
	strRet.Format(_T("版本: 2.%d%02d%02d-%02d%02d"), iYear, iMonth, iDay, iHour, iMin);

	return strRet;
}

void DlgMainBondWnd::SetPcControlFontAndPosition()
{
	CWnd* pStPc = GetDlgItem(IDC_STATICPC1);
	if (!pStPc) return;

	if (m_FontPC.GetSafeHandle() == NULL) // 只创建一次

		m_FontPC.CreatePointFont(688, _T("宋体"), NULL);	// 加粗，放大

	pStPc->SetFont(&m_FontPC, TRUE);

	// 获取客户区尺寸
	CRect rect;
	this->GetClientRect(&rect);
	int temp = 90;
	int x = rect.right - temp;
	int y = rect.bottom - temp;
	pStPc->MoveWindow(x - 1, y - 1, temp, temp); // 设置控件位置

	// 设置控件文本居中
	pStPc->ModifyStyle(0, SS_CENTER | SS_CENTERIMAGE);
}

void DlgMainBondWnd::UpdateSystemTime()
{
	if (!m_StaSysTime) return;
	if (m_FontTime.GetSafeHandle() == NULL)
	{
		LOGFONT lf;
		ZeroMemory(&lf, sizeof(LOGFONT));
		lf.lfHeight = 30; // 数值越大字体越大
		lf.lfWeight = FW_BOLD; // 字体加粗
		_tcscpy_s(lf.lfFaceName, _T("宋体"));
		m_FontTime.CreateFontIndirect(&lf);
	}
	m_StaSysTime.SetFont(&m_FontTime, TRUE);

	// 获取当前时间并设置到控件上
	CTime tm = CTime::GetCurrentTime();
	CString str = tm.Format("%Y-%m-%d %X");
	m_StaSysTime.SetWindowText(str);

	// 获取父对话框的客户区尺寸并设置控件位置和大小
	CRect rect;
	this->GetClientRect(&rect);
	int width = 310;
	int height = 30;
	int x = rect.right  - width - 99; // 99是程序编号
	int y = rect.bottom  - height - 50; // 20是程序编译版本
	m_StaSysTime.MoveWindow(x, y, width, height);
}

void DlgMainBondWnd::PCTXT()
{
	CWnd* pPcTxt = GetDlgItem(IDC_STATIC_PCTXT);
	if (pPcTxt)
	{
		CFont* pFont = new CFont();
		//pFont->CreatePointFont(688, _T("宋体"), NULL); // 加粗，放大

		LOGFONT lf;
		ZeroMemory(&lf, sizeof(LOGFONT));
		lf.lfHeight = 50; // 数值越大字体越大
		lf.lfWeight = FW_BOLD; // 字体加粗
		_tcscpy_s(lf.lfFaceName, _T("宋体"));
		pFont->CreateFontIndirect(&lf);
		pPcTxt->SetFont(pFont, TRUE);

		CRect rect;
		this->GetClientRect(&rect);
		//GetClientRect(&rect);
		pPcTxt->MoveWindow(rect.left + 9, rect.bottom - 9 - 60, 460, 60);
	}
}
