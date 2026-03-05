// IC_Bond.cpp : Defines the class behaviors for the application.
//

#include "stdafx.h"
#include "IC_Bond.h"
#include "DlgMainBondWnd.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CIC_BondApp

int g_colorBK0 =RGB(95,211,250);
int g_colorBK1=RGB(214,229,249);
//DlgMainUiBond *d_DlgMainUiBond;

GdiplusStartupInput m_gdiplusStartupInput;
ULONG_PTR m_gdiplusToken;

BEGIN_MESSAGE_MAP(CIC_BondApp, CWinApp)
	//{{AFX_MSG_MAP(CIC_BondApp)
	ON_COMMAND(ID_APP_ABOUT, OnAppAbout)
		// NOTE - the ClassWizard will add and remove mapping macros here.
		//    DO NOT EDIT what you see in these blocks of generated code!
	//}}AFX_MSG_MAP
	// Standard file based document commands
	ON_COMMAND(ID_FILE_NEW, CWinApp::OnFileNew)
	ON_COMMAND(ID_FILE_OPEN, CWinApp::OnFileOpen)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CIC_BondApp construction
int CIC_BondApp::LogText(const char *str)
{
	g_Log.LogShow(str);
	return 0;
}


int CIC_BondApp::AfxMsgDlg(const char* str)
{
	return g_UserMsgBox.ShowUserMsgBox(str);

}
CIC_BondApp::CIC_BondApp()
{
	// TODO: add construction code here,
	// Place all significant initialization in InitInstance
}

/////////////////////////////////////////////////////////////////////////////
// The one and only CIC_BondApp object

CIC_BondApp theApp;

/////////////////////////////////////////////////////////////////////////////
// CIC_BondApp initialization

void CIC_BondApp::Inc_EJP_Cont()
{
	int cnt = g_MachDat.GetPara(MACH_EJP_CONT);
	cnt+=1;
	g_MachDat.SetPara(MACH_EJP_CONT,cnt);
}

void CIC_BondApp::Inc_Collect_Cont()
{
	int cnt = g_MachDat.GetPara(MACH_COLLET_CONT);
	cnt+=1;
	g_MachDat.SetPara(MACH_COLLET_CONT,cnt);
}




#define G_NEW_FLAG	1

#pragma comment(lib,".\\stResam.lib")
extern "C" BOOL _stdcall CheckFunction(int flag=1);
extern "C" BOOL _stdcall ResetFunction();
extern "C" BOOL _stdcall SetMaFunction(const char *str);

#if G_NEW_FLAG
extern "C" BOOL _stdcall SetMoFunction(int mode=9999);

#else

#endif



int CIC_BondApp::InstallSoftDog()
{
	if(PathFileExists("C:\\WINDOWS\\JOTKEY.DAT"))
	{
		return 1;
	}
#if G_NEW_FLAG
	SetMaFunction(NT220_DB_NAM);
	SetMoFunction(NT220_DB_KEY);
#endif

	int rt = CheckFunction(1);

	return rt;
}


void CIC_BondApp::InitGlobalVar()
{
	CString strWorkingDir;
	::GetCurrentDirectory(MAX_PATH, strWorkingDir.GetBufferSetLength(MAX_PATH + 1));
	strWorkingDir.ReleaseBuffer();

	CString strPath;
	strPath.Format("%sConfig\\Config.ini", GetAppFolder());

	g_bOffLineWork = (BOOL)CIniFile::GetLong(strPath, "默认配置", "离线运行", 0, 1); // 默认0，离线运行

	g_Net_Insp_Mode = FALSE;// 检测模式
	g_bCnntAppUseSocket = TRUE;// 程序相互通讯模式
	g_bEnableWfInOut = FALSE;
	g_bEnableWfInOut_B = FALSE;
	g_ProgDataEp.m_bOnlyLastGrpDelNum = FALSE;// 点胶每组末尾点数都删除
}


BOOL CIC_BondApp::InitInstance()
{

	HANDLE hMutex = ::CreateMutex( NULL, TRUE, "PC-PART3" );
	if (::GetLastError()==ERROR_ALREADY_EXISTS )
	{
		::MessageBoxA(NULL,"程序已经运行！","错误",MB_OK | MB_ICONSTOP);
		::ReleaseMutex(hMutex);
		::CloseHandle( hMutex );
		return FALSE;
	}

	//// 启用注册码 [2022-9-19 Pizhufan]
	//if (InstallSoftDog()!=1)
	//{
	//	return FALSE;
	//}

	AfxEnableControlContainer();

	GdiplusStartup(&m_gdiplusToken, &m_gdiplusStartupInput, NULL);

	InitGlobalVar();
	
	g_MachDat.Load();

	cur_prg = g_MachDat.GetPara(id_cur_prg);
	if (cur_prg<=0)
	{
		cur_prg = 1;
	}
	g_Ins.SetProg(cur_prg);	
	g_Ins.Init(0, eDOTHINK);
	g_Ins.LoadMach();
	g_OvenData.LoadConfig();

	// 多语言
	/*CString strXmlPath;
	strXmlPath.Format("%sLanguageXML\\", GetAppFolder());
	CLangId::SetLangPath(strXmlPath);

	LANG_NAME nLan = (LANG_NAME)g_MachDat.GetPara(MACH_LANID);
	if (LANG_CHS!= nLan)
	{
		nLan = LANG_ENG ;
	}*/
	DataSwapSys(1,SWAPDATA_LAN_ID, LANG_CHS);

	// 当前料层
	g_AllFlag.m_iCurMagSlotR = g_MachDat.GetPara(MACH_CURMAGSLOT_R);

	// 加载主界面 [2022-9-20 Pizhufan]
	DlgMainBondWnd dlg;
	m_pMainWnd = &dlg;
	dlg.DoModal();
	m_pMainWnd=NULL;

	CSkinManager::Destroy();
	
	g_Ins.Exit();
	d_run.Exit_MtrSys();

	cur_prg = g_MachDat.GetPara(id_cur_prg);
	if (cur_prg<=0)
	{
		cur_prg = 1;
	}

	g_MachDat.SetPara(id_cur_prg,cur_prg);
	g_MachDat.Save();	
	SaveProg(cur_prg);
	g_OvenData.SaveConfig();

	return TRUE;
}

int CIC_BondApp::ExitInstance()
{
	// 释放GDI+资源
	if (m_gdiplusToken)
	{
		Gdiplus::GdiplusShutdown( m_gdiplusToken );
	}
	
	return CWinApp::ExitInstance();
}

////////////////////////////////////////////////////////////////////////////
// CAboutDlg dialog used for App About

class CAboutDlg : public CDialog
{
public:
	CAboutDlg();

// Dialog Data
	//{{AFX_DATA(CAboutDlg)
	enum { IDD = IDD_ABOUTBOX };
	//}}AFX_DATA

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CAboutDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	//{{AFX_MSG(CAboutDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialog(CAboutDlg::IDD)
{
	//{{AFX_DATA_INIT(CAboutDlg)
	//}}AFX_DATA_INIT
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CAboutDlg)
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialog)
	//{{AFX_MSG_MAP(CAboutDlg)
	ON_WM_PAINT()
	ON_WM_SHOWWINDOW()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

// App command to run the dialog
void CIC_BondApp::OnAppAbout()
{
	CAboutDlg aboutDlg;
	aboutDlg.DoModal();
}


int CIC_BondApp::LoadProg(int prg)
{
	g_ProgDataBd.Load(prg);
	g_ProgDataBd.LoadParaDB();
	g_ProgDataBd_B.Load(prg);
	g_ProgDataBd_B.LoadParaDB();

	g_ProgDataWf1.Load(prg);
	g_ProgDataWf1.LoadParaDB();

	g_ProgDataWf_B.Load(prg);
	g_ProgDataWf_B.LoadParaDB();

	g_ProgBdRc.Load(prg);
	g_ProgBdRc.LoadParaDB();

	g_ProgDataEp.Load(prg);
	g_ProgDataEp.LoadParaDB();
	g_ProgDataEp.LoadEpc();
	
	g_InsData1.Reset();
	g_InsData2.Reset();
	g_InsData3.Reset();

	g_InsData1.Load(prg);
	g_InsData2.Load(prg);
	g_InsData3.Load(prg);

	g_Ins.SetProg(prg);
	g_Ins.Load();// 相机参数导入

	CString st;
	st.Format("读入程式%d====",prg);
	g_Log.LogShow(st);
	return 0;

}

int CIC_BondApp::LoadCurProg()
{
	LoadProg(cur_prg);
	return 0;
}

int CIC_BondApp::SaveProg(int prg)
{
	g_ProgDataEp.SetPrgID(prg);
	g_ProgDataEp.Save();
	g_ProgDataEp.SaveEpc();

	g_ProgDataBd.SetPrgID(prg);
	g_ProgDataBd.Save();
	g_ProgDataBd_B.SetPrgID(prg);
	g_ProgDataBd_B.Save();

	g_ProgBdRc.SetPrgID(prg);
	g_ProgBdRc.Save();

	g_ProgDataWf1.Save();
	g_ProgDataWf_B.Save();

	g_InsData1.Save();
	g_InsData2.Save();
	g_InsData3.Save();

	g_Ins.SetProg(prg);
	g_Ins.Save();
	return 0;
}

/////////////////////////////////////////////////////////////////////////////
// CIC_BondApp message handlers


BOOL CAboutDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CAboutDlg::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	
	// TODO: Add your message handler code here
	
	// Do not call CDialog::OnPaint() for painting messages
}

void CAboutDlg::OnShowWindow(BOOL bShow, UINT nStatus) 
{
	CDialog::OnShowWindow(bShow, nStatus);
	
	// TODO: Add your message handler code here
	
}
