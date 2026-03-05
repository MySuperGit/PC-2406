// DlgUiJogMvTo.cpp : 实现文件
//

#include "stdafx.h"
#include "BasePr.h"
#include "DlgUiJogMvTo.h"
#include "afxdialogex.h"


// DlgUiJogMvTo 对话框

//IMPLEMENT_DYNAMIC(DlgUiJogMvTo, CDialogEx)


	DlgUiJogMvTo::DlgUiJogMvTo(CWnd* pParent /*=NULL*/)
	: CDialogBaseEx(DlgUiJogMvTo::IDD, pParent)
{
	//{{AFX_DATA_INIT(DlgUiJogMvTo)
	//}}AFX_DATA_INIT
	m_pMtr=NULL;
	m_Mode=0;
	bTime = FALSE;
}


void DlgUiJogMvTo::DoDataExchange(CDataExchange* pDX)
{
	CDialogBaseEx::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(DlgUiJogMvTo)
	DDX_Control(pDX, IDC_BTN_MOVETO, m_BtnMoveTo);
	DDX_Control(pDX, IDC_BTN_MOVE_INC, m_BtnMoveInc);
	DDX_Control(pDX, IDC_BTN_MOVE_DEC, m_BtnMoveDec);
	DDX_Control(pDX,IDC_BTN_MOVETO_STOP, m_BtnMovetoStop);
	DDX_Control(pDX, IDC_CHECK_FAST_MV, m_BtnChkFastMv);
	DDX_Control(pDX, IDC_BTN_MOVE_POSN, m_BtnMovePosN);
	DDX_Control(pDX, IDC_BTN_MOVE_POSF, m_BtnMovePosF);
	DDX_Control(pDX, IDC_BTN_MOVETO_HOME, m_BtnHome);	
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(DlgUiJogMvTo, CDialogBaseEx)
	//{{AFX_MSG_MAP(DlgUiJogMvTo)
	ON_WM_PAINT()
	ON_WM_SHOWWINDOW()
	ON_BN_CLICKED(IDC_BTN_MOVETO, OnBtnMoveto)
	ON_BN_CLICKED(IDC_BTN_MOVE_INC, OnBtnMoveInc)
	ON_BN_CLICKED(IDC_BTN_MOVE_DEC, OnBtnMoveDec)
	ON_BN_CLICKED(IDC_BTN_MOVE_POSN, OnBtnMovePosN)
	ON_BN_CLICKED(IDC_BTN_MOVE_POSF, OnBtnMovePosF)
	ON_WM_TIMER()
	ON_BN_CLICKED(IDC_BTN_MOVETO_STOP, OnBtnMovetoStop)
	ON_BN_CLICKED(IDC_CHECK_FAST_MV, OnCheckFastMv)
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDC_BTN_MOVETO_HOME, &DlgUiJogMvTo::OnBnClickedBtnMovetoHome)
	ON_BN_CLICKED(IDC_BTN_MOVETO_HOME, &DlgUiJogMvTo::OnBnClickedBtnMovetoHome)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// DlgUiJogMvTo message handlers
void DlgUiJogMvTo::UpDateLan()
{
	int nLan = DataSwapSys(2,SWAPDATA_LAN_ID,0);
	if (LANG_ENG == nLan)
	{
		GetDlgItem(IDC_STATIC_CURRPOS)->SetWindowText("CurrPos");// 当前值
		GetDlgItem(IDC_STATIC_INPUT)->SetWindowText("Input");// 位置
		GetDlgItem(IDC_BTN_MOVETO)->SetWindowText("MV");// 移至
		GetDlgItem(IDC_BTN_MOVETO_STOP)->SetWindowText("STOP");// 停止
		GetDlgItem(IDC_BTN_MOVETO_HOME)->SetWindowText("HOME");// 归零
		GetDlgItem(IDC_CHECK_FAST_MV)->SetWindowText("FAST");// 高速
		GetDlgItem(IDC_STATIC_INCR)->SetWindowText("INCR");// 增量increment
	}
	else
	{
		GetDlgItem(IDC_STATIC_CURRPOS)->SetWindowText("当前值");// 当前值
		GetDlgItem(IDC_STATIC_INPUT)->SetWindowText("位置");// 位置
		GetDlgItem(IDC_BTN_MOVETO)->SetWindowText("移至");// 移至
		GetDlgItem(IDC_BTN_MOVETO_STOP)->SetWindowText("停止");// 停止
		GetDlgItem(IDC_BTN_MOVETO_HOME)->SetWindowText("归零");// 归零
		GetDlgItem(IDC_CHECK_FAST_MV)->SetWindowText("高速");// 高速
		GetDlgItem(IDC_STATIC_INCR)->SetWindowText("增量");// 增量increment
	}
}

BOOL DlgUiJogMvTo::OnInitDialog() 
{
	CDialog::OnInitDialog();

	

	m_Edt_POS_JOG_DST.SubclassDlgItem(IDC_EDIT_POS_JOG_DST,this);
	m_Edt_POS_JOG_DST.InitVal(200);
	m_Edt_POS_JOG_DST.SetParams(-10000, 10000,"%0.4f");

	m_EdtMovePos.SubclassDlgItem(IDC_EDIT_MOVE_POS,this);
	m_EdtMovePos.InitVal(100);
	m_EdtMovePos.SetParams(-10000, 10000,"%0.4f");


	// TODO: Add extra initialization here
	GetDlgItem(IDC_EDIT_POS_JOG_STEP)->SetWindowText("400");

	if (m_pMtr)
	{
		m_BtnMoveInc.Init(m_pMtr);
		m_BtnMoveDec.Init(m_pMtr);
		m_BtnMoveInc.SetDir(1);
		m_BtnMoveDec.SetDir(0);
		m_BtnMoveInc.SetSpd(m_pMtr->GetConstMvVel());
		m_BtnMoveDec.SetSpd(m_pMtr->GetConstMvVel());
	}

	UpDateLan();

	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}

void DlgUiJogMvTo::OnPaint() 
{
	CPaintDC dc(this); // device context for painting

	// TODO: Add your message handler code here

	// Do not call CDialog::OnPaint() for painting messages
}

void DlgUiJogMvTo::OnShowWindow(BOOL bShow, UINT nStatus) 
{
	CDialog::OnShowWindow(bShow, nStatus);

	// TODO: Add your message handler code here
	if (bShow)
	{
		Start();
	}
	else
	{
		Stop();
	}

}

void DlgUiJogMvTo::OnBtnMoveto() 
{
	if (m_pMtr)
	{
		CString st;
		GetDlgItem(IDC_EDIT_POS_JOG_DST)->GetWindowText(st);
		if (m_Mode == 0 )
		{
			double val = atof(st);
			m_pMtr->MoveAbsMm(val);
			m_pMtr->WaitStop();
		}
		else if (m_Mode == 1)
		{
			int val = atoi(st);
			m_pMtr->MoveAbs(val);
			m_pMtr->WaitStop();
		}
		else if (m_Mode == 2)
		{
			double val = atof(st);
			int pos = CV_TO_I(val*ROTATE_PULSE);
			m_pMtr->MoveAbs(pos);
			m_pMtr->WaitStop();
		}
	}	
}

void DlgUiJogMvTo::OnBtnMoveInc() 
{
	//if (m_pMtr)
	//{		
	//	if (m_Mode == 2) //旋转
	//	{
	//		return;
	//	}
	//	int max_pos =m_pMtr->GetLimitP();
	//	if (m_BtnChkFastMv.GetCheck())
	//	{	
	//		m_pMtr->ConstMove(max_pos,12);
	//	}
	//	else
	//	{
	//		m_pMtr->ConstMove(max_pos,5);
	//	}			
	//}
}

void DlgUiJogMvTo::OnBtnMoveDec() 
{
	//if (m_pMtr)
	//{
	//	if (m_Mode == 2) //旋转
	//	{
	//		return;
	//	}
	//	int min_pos =m_pMtr->GetPara(MOTOR_MIN_POS);
	//	if (m_BtnChkFastMv.GetCheck())
	//	{
	//		m_pMtr->ConstMove(min_pos,12);
	//	}
	//	else
	//	{
	//		m_pMtr->ConstMove(min_pos,5);
	//	}
	//}
}


void DlgUiJogMvTo::OnBtnMovePosN() 
{
	if (m_pMtr)
	{
		CString st;
		GetDlgItem(IDC_EDIT_MOVE_POS)->GetWindowText(st);
		if (m_Mode == 0)
		{
			double dist = atof(st);
			m_pMtr->MoveRelMm(-dist);
		}
		else if (m_Mode == 1)
		{
			int dist = atoi(st);
			m_pMtr->MoveRel(-dist);
		}	
		else if (m_Mode == 2)
		{
			double dist = atof(st);
			m_pMtr->MoveRel(-dist*ROTATE_PULSE);
		}
		m_pMtr->WaitStop();
	}
}

void DlgUiJogMvTo::OnBtnMovePosF() 
{
	if (m_pMtr)
	{
		CString st;
		GetDlgItem(IDC_EDIT_MOVE_POS)->GetWindowText(st);
		if (m_Mode == 0)
		{
			double dist = atof(st);
			m_pMtr->MoveRelMm(dist);
		}
		else if (m_Mode == 1)
		{
			int dist = atoi(st);
			m_pMtr->MoveRel(dist);
		}		
		else if (m_Mode == 2)
		{
			double dist = atof(st);
			m_pMtr->MoveRel(dist*ROTATE_PULSE);
		}
		m_pMtr->WaitStop();
	}
}

void DlgUiJogMvTo::OnTimer(UINT nIDEvent) 
{
	if (nIDEvent==1050)
	{
		if (m_pMtr)
		{
			CString st;
			if (m_Mode == 0)
			{				
				double pos = m_pMtr->GetPosMm();
				st.Format("%.3f",pos);
				GetDlgItem(IDC_EDIT_CUR_MTR_POS1)->SetWindowText(st);
			}
			else if (m_Mode == 1)
			{
				int pos = m_pMtr->GetPos();
				st.Format("%d",pos);
				GetDlgItem(IDC_EDIT_CUR_MTR_POS1)->SetWindowText(st);
			}
			else if (m_Mode == 2)
			{
				int pos = m_pMtr->GetPos();
				st.Format("%.3f",pos*1.0/ROTATE_PULSE);
				GetDlgItem(IDC_EDIT_CUR_MTR_POS1)->SetWindowText(st);
			}
		}
	}
	CDialog::OnTimer(nIDEvent);
}


int DlgUiJogMvTo::InitMtrBase(CBaseMotor *pmtr,int homeMode,int mode)
{
	m_Mode = mode;
	m_pMtr = pmtr;
	m_HomeMode = homeMode;

	m_BtnMoveInc.Init(m_pMtr);
	m_BtnMoveDec.Init(m_pMtr);

	if (m_pMtr)
	{
		GetDlgItem(IDC_STC_GBX_NAME)->SetWindowText(m_pMtr->GetMtrName());

		CString	st;
		if (m_Mode == 0) //mm
		{
			GetDlgItem(IDC_STATIC_UINT)->SetWindowText("mm");
			m_Edt_POS_JOG_DST.SetParams(m_pMtr->GetLimitP(), m_pMtr->GetLimitN(),"%.3f");
			st.Format("%.3f",m_pMtr->GetPosMm());
			GetDlgItem(IDC_EDIT_POS_JOG_DST)->SetWindowText(st);

			m_EdtMovePos.SetParams(-100.0, 100.0,"%0.3f");
			m_EdtMovePos.InitVal(0.01);

		}
		else if (m_Mode == 1)
		{
			GetDlgItem(IDC_STATIC_UINT)->SetWindowText("pulse");
			m_Edt_POS_JOG_DST.SetParams(m_pMtr->GetLimitP(), m_pMtr->GetLimitN());
			st.Format("%d",m_pMtr->GetPos());
			GetDlgItem(IDC_EDIT_POS_JOG_DST)->SetWindowText(st);

			m_EdtMovePos.SetParams(-10000, 10000);
			m_EdtMovePos.InitVal(100);		
		}	                                                 
		else if (m_Mode == 2)
		{
			GetDlgItem(IDC_STATIC_UINT)->SetWindowText("°");
			m_Edt_POS_JOG_DST.SetParams(-10.0, 10.0,"%.3f");
			st.Format("%.3f",0.0);
			GetDlgItem(IDC_EDIT_POS_JOG_DST)->SetWindowText(st);

			m_EdtMovePos.SetParams(-10.0, 10.0,"%0.3f");
			m_EdtMovePos.InitVal(0.5);	
		}
	}
	ShowWindow(SW_SHOW);
	return 0;
}

int DlgUiJogMvTo::Start()
{
	SetTimer(1050,100,0);
	CheckDlgButton(IDC_CHECK_FAST_MV, FALSE);
	if (m_pMtr)
	{
		m_BtnMoveInc.SetSpd(m_pMtr->GetConstMvVel());
		m_BtnMoveDec.SetSpd(m_pMtr->GetConstMvVel());

		m_BtnMoveInc.SetDir(1);
		m_BtnMoveDec.SetDir(0);
	}


	bTime = TRUE;
	return 0;
}

int DlgUiJogMvTo::Stop()
{
	if (bTime)
	{	
		KillTimer(1050);
		bTime = FALSE;
	}

	return 0;
}



void DlgUiJogMvTo::OnBtnMovetoStop() 
{
	if (m_pMtr)
	{
		m_pMtr->StopMove();
	}
}


LRESULT DlgUiJogMvTo::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	//if (message==WM_COMMAND)
	//{
	//	if (wParam == 9922)
	//	{
	//		OutputDebugString("up");
	//		if (m_pMtr)
	//		{
	//			m_pMtr->StopMove();

	//		}
	//	}
	//}
	return CDialog::WindowProc(message,wParam,lParam);
}


void DlgUiJogMvTo::OnCheckFastMv() 
{
	if (IsDlgButtonChecked(IDC_CHECK_FAST_MV))
	{
		m_BtnMoveInc.SetSpd(m_pMtr->GetConstMvVel_H());
		m_BtnMoveDec.SetSpd(m_pMtr->GetConstMvVel_H());
	}
	else
	{
		m_BtnMoveInc.SetSpd(m_pMtr->GetConstMvVel());
		m_BtnMoveDec.SetSpd(m_pMtr->GetConstMvVel());
	}

}


void DlgUiJogMvTo::OnBnClickedBtnMovetoHome()
{
	if (m_pMtr)
	{	
		if (m_HomeMode == 1)
		{
			m_pMtr->HomeZero();
		}
		else
		{
			m_pMtr->Home();	
			Sleep(1);
			m_pMtr->WaitHome();
			if (!m_pMtr->IsHomeOk())
			{
				m_pMtr->WaitStop();
				Sleep(1000);

				m_pMtr->Home();// 失败后二次归零，确保归零成功率
				Sleep(1);
				m_pMtr->WaitHome();
			}
		}	
	}
}
