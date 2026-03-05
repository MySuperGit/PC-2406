// DlgDiagMtrBse.cpp: 实现文件
//

#include "stdafx.h"
#include "IC_Bond.h"
#include "DlgDiagMtrBse.h"



// DlgDiagMtrBse 对话框

IMPLEMENT_DYNAMIC(DlgDiagMtrBse, CDialogBasEx)

DlgDiagMtrBse::DlgDiagMtrBse(CWnd* pParent /*=nullptr*/)
	: CDialogBasEx(IDD_DLG_DIAG_MTR_BASE, pParent)
{
	m_pMotor = NULL;
	m_bUserMM = 0;
	m_HomeMode = 0;

	m_iEditStartPos = 0;
	m_iEditEndPos = 0;
	m_dEditStartVel = 0;
	m_dEditMaxVel = 0;
	m_dEditAcc = 0;
	m_dEditDec = 0;
	m_dEditConstVel = 0;
	m_dEditConstVel_H = 0;
}

DlgDiagMtrBse::~DlgDiagMtrBse(){}

void DlgDiagMtrBse::DoDataExchange(CDataExchange* pDX)
{
	CDialogBasEx::DoDataExchange(pDX);
}

void DlgDiagMtrBse::EnableAllBtn(BOOL bEnable)
{
	GetDlgItem(IDC_BTN_TO_START)->EnableWindow(bEnable);
	GetDlgItem(IDC_BTN_TO_END)->EnableWindow(bEnable);
	GetDlgItem(IDC_BTN_HOME)->EnableWindow(bEnable);
}

void DlgDiagMtrBse::SetMtr(CBaseMotor* pMotor)
{
	m_pMotor = pMotor;
}

void DlgDiagMtrBse::SetPara(CBaseMotor* pMotor, BOOL bUseMM, int mode /*= 0*/)
{
	m_pMotor = pMotor;
	m_bUserMM = bUseMM;
	m_HomeMode = mode;
}

BEGIN_MESSAGE_MAP(DlgDiagMtrBse, CDialogBasEx)
	ON_WM_SHOWWINDOW()
	ON_WM_TIMER()
	ON_BN_CLICKED(IDC_BTN_TO_START, &DlgDiagMtrBse::OnBnClickedBtnToStart)
	ON_BN_CLICKED(IDC_BTN_TO_END, &DlgDiagMtrBse::OnBnClickedBtnToEnd)
	ON_BN_CLICKED(IDC_CHK_LOOP_MOVE, &DlgDiagMtrBse::OnBnClickedChkLoopMove)
	ON_BN_CLICKED(IDC_BTN_HOME, &DlgDiagMtrBse::OnBnClickedBtnHome)

	ON_MESSAGE(WM_USER_END_EDIT, &DlgDiagMtrBse::OnEndEdit)
	ON_BN_CLICKED(IDC_BTN_JOYMV_N_LOW, &DlgDiagMtrBse::OnBnClickedBtnJoymvNLow)
END_MESSAGE_MAP()

BOOL DlgDiagMtrBse::OnInitDialog()
{
	CDialogBasEx::OnInitDialog();

	m_EditStartPos.SubclassDlgItem(IDC_EDIT_START_POS,this);
	m_EditEndPos.SubclassDlgItem(IDC_EDIT_END_POS,this);
	m_EditMtrPos.SubclassDlgItem(IDC_EDIT_MTR_POS,this);
	m_EditEncPos.SubclassDlgItem(IDC_EDIT_ENC_POS,this);
	m_EditTime.SubclassDlgItem(IDC_EDIT_TIME,this);
	m_EditStartVel.SubclassDlgItem(IDC_EDIT_START_VEL,this);
	m_EditAcc.SubclassDlgItem(IDC_EDIT_ACC,this);
	m_EditMaxVel.SubclassDlgItem(IDC_EDIT_MAX_VEL,this);
	m_EditDec.SubclassDlgItem(IDC_EDIT_DEC,this);
	m_EditSTime.SubclassDlgItem(IDC_EDIT_S_TIME,this);
	m_EditConstVel.SubclassDlgItem(IDC_EDIT_CONST_VEL,this);
	m_EditConstVel_H.SubclassDlgItem(IDC_EDIT_CONST_VEL_H,this);

	m_BtnStart.SubclassDlgItem(IDC_BTN_TO_START,this);
	m_BtnEnd.SubclassDlgItem(IDC_BTN_TO_END,this);
	m_BtnHome.SubclassDlgItem(IDC_BTN_HOME,this);

	m_BtnJoyN.SubclassDlgItem(IDC_BTN_JOYMV_N_LOW,this);
	m_BtnJoyP.SubclassDlgItem(IDC_BTN_JOYMV_P_LOW,this);
	m_BtnJoyN_H.SubclassDlgItem(IDC_BTN_JOYMV_N_HIGH,this);
	m_BtnJoyP_H.SubclassDlgItem(IDC_BTN_JOYMV_P_HIGH,this);

	int nMax = 1000000, nMin = -1000000, nVal = 0;
	int dMax = 1000000.0, dMin = -100000.0, dVal = 0.0;

	m_EditStartPos.SetParams(nMax,nMin);
	m_EditEndPos.SetParams(nMax, nMin);
	m_EditMtrPos.SetParams(nMax, nMin);
	m_EditEncPos.SetParams(nMax, nMin);
	m_EditTime.SetParams(dMax, dMin, "%.1f");
	m_EditStartVel.SetParams(dMax,1.0,"%.0f");
	m_EditAcc.SetParams(1000,1,"%.0f");
	m_EditMaxVel.SetParams(dMax, 1, "%.0f");
	m_EditDec.SetParams(1000, 1, "%.0f");
	m_EditSTime.SetParams(100, 1, "%.0f");
	m_EditConstVel.SetParams(dMax, 1,"%.0f");
	m_EditConstVel_H.SetParams(dMax, 1, "%.0f");

	m_EditStartPos.InitVal(0);
	m_EditEndPos.InitVal(0);
	m_EditMtrPos.InitVal(0);
	m_EditEncPos.InitVal(0);
	m_EditTime.InitVal(0.0);
	m_EditStartVel.InitVal(0.0);
	m_EditAcc.InitVal(0.0);
	m_EditMaxVel.InitVal(0.0);
	m_EditDec.InitVal(0.0);
	m_EditSTime.InitVal(0.0);
	m_EditConstVel.InitVal(0.0);
	m_EditConstVel_H.InitVal(0.0);

	m_BtnJoyN.SetDir(0);
	m_BtnJoyP.SetDir(1);
	m_BtnJoyN_H.SetDir(0);
	m_BtnJoyP_H.SetDir(1);

	if (m_pMotor)
	{
		CString str;
		str.Format("%s%s", m_pMotor->GetMtrName(), m_bUserMM ? "mm" : "pulse");
		GetDlgItem(IDC_STATIC_NAME)->SetWindowTextA(str);
	}

	return TRUE;  // return TRUE unless you set the focus to a control
				  // 异常: OCX 属性页应返回 FALSE
}


void DlgDiagMtrBse::OnShowWindow(BOOL bShow, UINT nStatus)
{
	CDialogBasEx::OnShowWindow(bShow, nStatus);

	if (bShow)
	{
		if (m_pMotor)
		{
			m_iEditStartPos = m_pMotor->GetStartPos();
			m_EditStartPos.InitVal(m_iEditStartPos);
			m_iEditEndPos = m_pMotor->GetEndPos();
			m_EditEndPos.InitVal(m_iEditEndPos);

			m_dEditStartVel = m_pMotor->GetPf1IniSpd();
			m_EditStartVel.InitVal(m_dEditStartVel);
			m_dEditMaxVel = m_pMotor->GetPf1MaxSpd();
			m_EditMaxVel.InitVal(m_dEditMaxVel);

			m_dEditAcc = m_pMotor->GetPf1Acc();
			m_EditAcc.InitVal(m_dEditAcc);
			m_dEditDec = m_pMotor->GetPf1Dec();
			m_EditDec.InitVal(m_dEditDec);
			//m_EditSTime.InitVal(m_pMotor->GetSTime());

			m_dEditConstVel = m_pMotor->GetConstMvVel();
			m_EditConstVel.InitVal(m_dEditConstVel);
			m_dEditConstVel_H = m_pMotor->GetConstMvVel_H();
			m_EditConstVel_H.InitVal(m_dEditConstVel_H);

			m_BtnJoyN.Init(m_pMotor);
			m_BtnJoyP.Init(m_pMotor);
			m_BtnJoyN_H.Init(m_pMotor);
			m_BtnJoyP_H.Init(m_pMotor);

			m_BtnJoyN.SetSpd(m_dEditConstVel);
			m_BtnJoyP.SetSpd(m_dEditConstVel);
			m_BtnJoyN_H.SetSpd(m_dEditConstVel_H);
			m_BtnJoyP_H.SetSpd(m_dEditConstVel_H);
		}
		SetTimer(1000, 50, 0);
	}
	else
	{
		if (m_pMotor)
		{
			m_pMotor->StopMove();

			BOOL bNeedSave = FALSE;
			if (m_iEditStartPos != m_EditStartPos.GetNval())
			{
				m_iEditStartPos = m_EditStartPos.GetNval();
				bNeedSave = TRUE;
			}
			if (m_iEditEndPos != m_EditEndPos.GetNval())
			{
				m_iEditEndPos = m_EditEndPos.GetNval();
				bNeedSave = TRUE;
			}
			if (m_dEditStartVel != m_EditStartVel.GetFval())
			{
				m_dEditStartVel = m_EditStartVel.GetFval();
				bNeedSave = TRUE;
			}
			if (m_dEditMaxVel != m_EditMaxVel.GetFval())
			{
				m_dEditMaxVel = m_EditMaxVel.GetFval();
				bNeedSave = TRUE;
			}
			if (m_dEditAcc != m_EditAcc.GetFval())
			{
				m_dEditAcc = m_EditAcc.GetFval();
				bNeedSave = TRUE;
			}
			if (m_dEditDec != m_EditDec.GetFval())
			{
				m_dEditDec = m_EditDec.GetFval();
				bNeedSave = TRUE;
			}
	
			if (m_dEditConstVel != m_EditConstVel.GetFval())
			{
				m_dEditConstVel = m_EditConstVel.GetFval();
				bNeedSave = TRUE;
			}

			if (m_dEditConstVel_H != m_EditConstVel_H.GetFval())
			{
				m_dEditConstVel_H = m_EditConstVel_H.GetFval();
				bNeedSave = TRUE;
			}

			if (bNeedSave)
			{
				m_pMotor->SetStartPos(m_iEditStartPos);
				m_pMotor->SetEndPos(m_iEditEndPos);

				m_pMotor->SetPf1IniSpd(m_dEditStartVel);
				m_pMotor->SetPf1MaxSpd(m_dEditMaxVel);

				m_pMotor->SetPf1Acc(m_dEditAcc);
				m_pMotor->SetPf1Dec(m_dEditDec);

				m_pMotor->SetPfPara(0, m_dEditStartVel, m_dEditMaxVel, m_dEditStartVel, m_dEditAcc, m_dEditDec);

				m_pMotor->SetConstMvVel(m_dEditStartVel);
				m_pMotor->SetConstMvVel_H(m_dEditMaxVel);

				m_pMotor->SaveConfig();
			}
		}
		KillTimer(1000);
		KillTimer(1001);
	}
}


void DlgDiagMtrBse::OnTimer(UINT_PTR nIDEvent)
{
	if (1000 == nIDEvent)
	{
		if (m_pMotor)
		{
			m_EditMtrPos.InitVal(m_pMotor->GetPos());
			m_EditEncPos.InitVal(m_pMotor->GetEncPos());

			((CButton*)GetDlgItem(IDC_RADIO_HOME))->SetCheck(m_pMotor->GetSnr0());
		}
	}
	if (1001 == nIDEvent)
	{
		if (m_pMotor && m_pMotor->IsHomeOk() && !m_pMotor->IsMoving())
		{
			if (m_pMotor->GetPos() == m_EditStartPos.GetNval())
			{
				m_pMotor->MoveAbs(m_EditEndPos.GetNval());
			}
			else
			{
				m_pMotor->MoveAbs(m_EditStartPos.GetNval());
			}
		}
	}
	CDialogBasEx::OnTimer(nIDEvent);
}


void DlgDiagMtrBse::OnBnClickedBtnToStart()
{
	if (m_pMotor)
	{
		m_tm.Start();
		m_pMotor->MoveAbs(m_EditStartPos.GetNval());
		m_pMotor->WaitStop();
		m_EditTime.InitVal(m_tm.Getms());
	}
}


void DlgDiagMtrBse::OnBnClickedBtnToEnd()
{
	if (m_pMotor)
	{
		m_tm.Start();
		m_pMotor->MoveAbs(m_EditEndPos.GetNval());
		m_pMotor->WaitStop();
		m_EditTime.InitVal(m_tm.Getms());
	}
}


void DlgDiagMtrBse::OnBnClickedChkLoopMove()
{
	if (m_pMotor)
	{
		if (IsDlgButtonChecked(IDC_CHK_LOOP_MOVE))
		{
			SetTimer(1001, 50, 0);
			EnableAllBtn(FALSE);
		}
		else
		{
			m_pMotor->StopMove();
			KillTimer(1001);
			EnableAllBtn(TRUE);
		}
	}
}


void DlgDiagMtrBse::OnBnClickedBtnHome()
{
	if (m_pMotor)// 电机二次归零失败后提示失败 [2022-10-16 Pizhufan]
	{
		if (m_HomeMode != 0)
		{
			m_pMotor->HomeZero();
			return;
		}
		m_pMotor->Home();
		Sleep(1);
		m_pMotor->WaitHome();
		if (!m_pMotor->IsHomeOk()) 
		{
			m_pMotor->WaitStop();
			Sleep(1000);
			m_pMotor->Home();
			Sleep(1);
			m_pMotor->WaitHome();
			if (!m_pMotor->IsHomeOk()) 
			{
				g_Log.LogShow("%s电机归零失败-----------------", m_pMotor->GetMtrName());
				//g_UserMsgBox.ShowUserMsgBox("电机归零失败！", OK_RED);
				return;
			}
		}

		g_Log.LogShow("%s电机归零成功-----------------", m_pMotor->GetMtrName());
	}
}

LRESULT DlgDiagMtrBse::OnEndEdit(WPARAM wp, LPARAM lp)
{
	if (m_pMotor)
	{
		UINT iID = wp;
		switch (iID)
		{
		case IDC_EDIT_START_POS:
			m_pMotor->SetStartPos(m_EditStartPos.GetNval());
			break;
		case IDC_EDIT_END_POS:
			m_pMotor->SetEndPos(m_EditEndPos.GetNval());
			break;
		case IDC_EDIT_START_VEL:
			m_pMotor->SetPf1IniSpd(m_EditStartVel.GetFval());
			m_pMotor->SetPfPara(0, m_EditStartVel.GetFval(), m_EditMaxVel.GetFval(), m_EditStartVel.GetFval(), m_EditAcc.GetFval(), m_EditDec.GetFval());

			break;
		case IDC_EDIT_ACC:
			m_pMotor->SetPf1Acc(m_EditAcc.GetFval());
			m_pMotor->SetPfPara(0, m_EditStartVel.GetFval(), m_EditMaxVel.GetFval(), m_EditStartVel.GetFval(), m_EditAcc.GetFval(), m_EditDec.GetFval());
			break;
		case IDC_EDIT_MAX_VEL:
			m_pMotor->SetPf1MaxSpd(m_EditMaxVel.GetFval());
			m_pMotor->SetPfPara(0, m_EditStartVel.GetFval(), m_EditMaxVel.GetFval(), m_EditStartVel.GetFval(), m_EditAcc.GetFval(), m_EditDec.GetFval());
			break;
		case IDC_EDIT_DEC:
			m_pMotor->SetPf1Dec(m_EditDec.GetFval());
			m_pMotor->SetPfPara(0, m_EditStartVel.GetFval(), m_EditMaxVel.GetFval(), m_EditStartVel.GetFval(), m_EditAcc.GetFval(), m_EditDec.GetFval());
			break;
		case IDC_EDIT_S_TIME:
			//m_pMotor->SetSTime(m_EditSTime.GetFval());
			//m_pMotor->SetProfileEx(m_EditStartVel.GetFval(), m_EditMaxVel.GetFval(), m_EditStartVel.GetFval(), m_EditAcc.GetFval(), m_EditDec.GetFval());
			//m_pMotor->SetSProfile(m_EditSTime.GetFval());
			break;
		case IDC_EDIT_CONST_VEL:
			m_pMotor->SetConstMvVel(m_EditConstVel.GetFval());

			m_BtnJoyN.SetSpd(m_pMotor->GetConstMvVel());
			m_BtnJoyP.SetSpd(m_pMotor->GetConstMvVel());
			m_BtnJoyN_H.SetSpd(m_pMotor->GetConstMvVel_H());
			m_BtnJoyP_H.SetSpd(m_pMotor->GetConstMvVel_H());

			break;
		case IDC_EDIT_CONST_VEL_H:
			m_pMotor->SetConstMvVel_H(m_EditConstVel_H.GetFval());

			m_BtnJoyN.SetSpd(m_pMotor->GetConstMvVel());
			m_BtnJoyP.SetSpd(m_pMotor->GetConstMvVel());
			m_BtnJoyN_H.SetSpd(m_pMotor->GetConstMvVel_H());
			m_BtnJoyP_H.SetSpd(m_pMotor->GetConstMvVel_H());

			break;
		default:
			break;
		}
	}
	return 0;
}

void DlgDiagMtrBse::OnBnClickedBtnJoymvNLow()
{
	// TODO: 在此添加控件通知处理程序代码
}