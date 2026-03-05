// DlgManualAlg.cpp : 实现文件
//

#include "stdafx.h"
#include "IC_Bond.h"
#include "DlgManualAlg.h"
#include "afxdialogex.h"


// DlgManualAlg 对话框

IMPLEMENT_DYNAMIC(DlgManualAlg, CDialogBasEx)

DlgManualAlg::DlgManualAlg(CWnd* pParent /*=NULL*/)
	: CDialogBasEx(DlgManualAlg::IDD, pParent)
{
	m_tpid = 1;
	for (int i1=0;i1<2;i1++)
	{
		
		//d_DlgUiJogMvTo[i1] = new  DlgUiJogMvTo;
	}

	m_rlt=1;
	m_nJogMode=0;
}

DlgManualAlg::~DlgManualAlg()
{
}

void DlgManualAlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogBasEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(DlgManualAlg, CDialogBasEx)
	ON_BN_CLICKED(IDC_BTN_CHANGE_SPD, &DlgManualAlg::OnBnClickedBtnChangeSpd)
	ON_BN_CLICKED(IDC_BTN_OK, &DlgManualAlg::OnBnClickedBtnOk)
	ON_BN_CLICKED(IDC_BTN_STOP, &DlgManualAlg::OnBnClickedBtnStop)
	ON_WM_SHOWWINDOW()
	ON_WM_TIMER()
	ON_BN_CLICKED(IDC_BTN_JUMP, &DlgManualAlg::OnBnClickedBtnJump)
END_MESSAGE_MAP()


// DlgManualAlg 消息处理程序


BOOL DlgManualAlg::OnInitDialog()
{
	CDialogBasEx::OnInitDialog();

	m_BtnOk.SetColor(CButtonST::BTNST_COLOR_BK_OUT, RGB(50, 200, 50), FALSE);
	m_BtnOk.SetColor(CButtonST::BTNST_COLOR_BK_FOCUS, RGB(50, 200, 50), FALSE);
	m_BtnOk.SetColor(CButtonST::BTNST_COLOR_BK_IN, RGB(50, 200, 50), FALSE);
	m_BtnOk.OffsetColor(CButtonST::BTNST_COLOR_BK_IN, 30, FALSE);
	m_BtnStop.SetColor(CButtonST::BTNST_COLOR_BK_OUT, RGB(255, 99, 99), FALSE);
	m_BtnStop.SetColor(CButtonST::BTNST_COLOR_BK_FOCUS, RGB(255, 99, 99), FALSE);
	m_BtnStop.SetColor(CButtonST::BTNST_COLOR_BK_IN, RGB(255, 99, 99), FALSE);
	m_BtnStop.OffsetColor(CButtonST::BTNST_COLOR_BK_IN, 30, FALSE);
	
	//m_Movexadd.SubclassDlgItem(IDC_BTN_MOVEX_ADD,this);
	//m_Movexdec.SubclassDlgItem(IDC_BTN_MOVEX_DEC,this);
	//m_Moveyadd.SubclassDlgItem(IDC_BTN_MOVEY_ADD,this);
	//m_Moveydec.SubclassDlgItem(IDC_BTN_MOVEY_DEC,this);
	//m_Changespd.SubclassDlgItem(IDC_BTN_CHANGE_SPD,this);

	m_BtnOk.SubclassDlgItem(IDC_BTN_OK,this);
	m_BtnStop.SubclassDlgItem(IDC_BTN_STOP,this);
	m_BtnJump.SubclassDlgItem(IDC_BTN_JUMP,this);
	if (m_ccdid == eCCD_EP1 || m_ccdid == eCCD_EP2)
	{
		m_BtnJump.ShowWindow(SW_SHOW);
	}

	if (m_nJogMode==0)
	{
		int xx = 150;
		int yy = 26;
		for (int i1=0;i1<2;i1++)
		{
			d_DlgUiJogMvTo[i1].Create(DlgUiJogMvTo::IDD,this);
			d_DlgUiJogMvTo[i1].MoveWindow(xx,yy+110*i1,300,110);
			d_DlgUiJogMvTo[i1].ShowWindow(SW_HIDE);
		}

	}


	CenterWindow(this);
	CRect rc;
	GetWindowRect(rc);
	::SetWindowPos(GetSafeHwnd(),HWND_TOPMOST,0,0,0,0,SWP_NOSIZE|SWP_NOMOVE);
	//::SetWindowPos(GetSafeHwnd(),HWND_TOPMOST,rc.left,rc.top,rc.Width(),rc.Height(),SWP_NOSIZE|SWP_NOMOVE);


	m_nSpeedLevel = 1;

	CString strCCDName;

//	switch(m_ccdid)
//	{
//	case CH_WH:
//		{
//			if (m_tpid==1)
//			{
//				strCCDName.Format("固晶台相机，对点1");
//			}
//			else if (m_tpid==2)
//			{
//				strCCDName.Format("固晶台相机，对点2");
//			}
//			else if (m_tpid==5)
//			{
//				strCCDName.Format("固晶台相机，固晶点");
//			}
//;
//		}
//		break;
//	case CH_WF:
//		{
//			strCCDName.Format("晶圆相机");
//		}
//		break;
//	}
	CString str;
	str.Format("%s手动对点",strCCDName);
	SetWindowText(str);

	SetTimer(1000, 50, 0);
	ModifyStyle(WS_CAPTION, 0); // 移除标题栏

	return TRUE;  // return TRUE unless you set the focus to a control
	// 异常: OCX 属性页应返回 FALSE
}

void DlgManualAlg::PreExit()
{
	KillTimer(1000);
	if (m_nJogMode==0)
	{
		for (int i1=0;i1<2;i1++)
		{
			if (d_DlgUiJogMvTo[i1])
			{
				d_DlgUiJogMvTo[i1].Stop();
				//d_DlgUiJogMvTo[i1].DestroyWindow();
				//delete d_DlgUiJogMvTo[i1];
				//d_DlgUiJogMvTo[i1]=NULL;
			}
		}

	}
	//d_run.LED_Yellow();
}

BOOL DlgManualAlg::PreTranslateMessage(MSG* pMsg)
{

	return CDialogBasEx::PreTranslateMessage(pMsg);
}


void DlgManualAlg::OnBnClickedBtnChangeSpd()
{
	//CString str;
	//m_Changespd.GetWindowText(str);
	//if(str==_T("低速")) {
	//	m_nSpeedLevel = 10;
	//	m_Changespd.SetWindowText(_T("中速"));
	//} else if(str==_T("中速")) {
	//	m_nSpeedLevel = 15;
	//	m_Changespd.SetWindowText(_T("高速"));
	//} else if(str==_T("高速")) {
	//	m_nSpeedLevel = 50;
	//	m_Changespd.SetWindowText(_T("低速"));
	//} else {
	//	m_nSpeedLevel = 1;
	//	m_Changespd.SetWindowText(_T("低速"));
	//}
}


void DlgManualAlg::OnBnClickedBtnOk()
{
	PreExit();
	EndModalLoop(IDOK);
}


void DlgManualAlg::OnBnClickedBtnStop()
{
	PreExit();
	EndModalLoop(IDCANCEL);
}


void DlgManualAlg::OnShowWindow(BOOL bShow, UINT nStatus)
{
	CDialogBasEx::OnShowWindow(bShow, nStatus);
	if (bShow)
	{
		d_run.LED_Red();

		if (m_nJogMode==0)
		{
			for (int i1=0;i1<2;i1++)
			{
				d_DlgUiJogMvTo[i1].ShowWindow(SW_SHOW);
			}
			d_DlgUiJogMvTo[0].SetPosMove(0.02);
			d_DlgUiJogMvTo[1].SetPosMove(0.02);
			d_DlgUiJogMvTo[0].InitMtrBase(m_pmtrX,0,1);
			d_DlgUiJogMvTo[1].InitMtrBase(m_pmtrY,0,1);

		}


		CenterWindow(this);
	}
}

void DlgManualAlg::OnTimer(UINT_PTR nIDEvent)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值
	if (1000 == nIDEvent)
	{
		g_Ins.SoftTrig(m_ccdid);
	}
	CDialogBasEx::OnTimer(nIDEvent);
}


void DlgManualAlg::OnBnClickedBtnJump()
{
	PreExit();
	EndModalLoop(IDIGNORE);// 跳过
}
