// DlgUpPrgWfR.cpp: 实现文件
//

//#include "pch.h"
#include "StdAfx.h"
#include "IC_Bond.h"
#include "DlgUiPrgWfR.h"
#include "afxdialogex.h"


// DlgUpPrgWfR 对话框

IMPLEMENT_DYNAMIC(DlgUiPrgWfR, CDialogBasEx)

DlgUiPrgWfR::DlgUiPrgWfR(CWnd* pParent /*=nullptr*/)
	: CDialogBasEx(IDD_UIDLG_PRG_WF_R, pParent)
{
	m_PtAX = 0;
	m_PtAY = 0;
	m_PtBX = 0;
	m_PtBY = 0;
	m_PtCX = 0;
	m_PtCY = 0;

	m_iRStartPos = 0;
	m_iREndPos = 0;
}

DlgUiPrgWfR::~DlgUiPrgWfR()
{
	if (m_pAllBtn)
	{
		delete[] m_pAllBtn;
		m_pAllBtn = NULL;
	}
}

void DlgUiPrgWfR::DoDataExchange(CDataExchange* pDX)
{
	CDialogBasEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(DlgUiPrgWfR, CDialogBasEx)
	ON_BN_CLICKED(ID_BTN_SET_PT1, &DlgUiPrgWfR::OnBnClickedBtnSetPt1)
	ON_BN_CLICKED(ID_BTN_MV_PTA, &DlgUiPrgWfR::OnBnClickedBtnMvPta)
	ON_BN_CLICKED(ID_BTN_SET_PT2, &DlgUiPrgWfR::OnBnClickedBtnSetPt2)
	ON_BN_CLICKED(ID_BTN_MV_PTB, &DlgUiPrgWfR::OnBnClickedBtnMvPtb)
	ON_BN_CLICKED(ID_BTN_SET_PT3, &DlgUiPrgWfR::OnBnClickedBtnSetPt3)
	ON_BN_CLICKED(ID_BTN_MV_PTC, &DlgUiPrgWfR::OnBnClickedBtnMvPtc)
	ON_BN_CLICKED(ID_BTN_RANGE_CAL, &DlgUiPrgWfR::OnBnClickedBtnRangeCal)
	ON_BN_CLICKED(ID_BTN_TO_CENTER, &DlgUiPrgWfR::OnBnClickedBtnToCenter)
	ON_BN_CLICKED(ID_BTN_SET_CAL_START, &DlgUiPrgWfR::OnBnClickedBtnSetCalStart)
	ON_BN_CLICKED(ID_BTN_SET_CAL_END, &DlgUiPrgWfR::OnBnClickedBtnSetCalEnd)
	ON_BN_CLICKED(IDC_BTN_ANGLE_CAL, &DlgUiPrgWfR::OnBnClickedBtnAngleCal)
	ON_WM_SHOWWINDOW()
	ON_BN_CLICKED(IDC_GET_WF_JL_R_POS, &DlgUiPrgWfR::OnBnClickedGetWfJlRPos)
	ON_BN_CLICKED(IDC_MV_WF_JL_R_POS, &DlgUiPrgWfR::OnBnClickedMvWfJlRPos)
	
	ON_BN_CLICKED(IDC_BTN_SET_ROTATE_CENT, &DlgUiPrgWfR::OnBnClickedBtnSetRotateCent)

	ON_BN_CLICKED(IDC_BTN_ANGLE_ROTATE_P, &DlgUiPrgWfR::OnBnClickedBtnAngleRotateP)
	ON_BN_CLICKED(IDC_BTN_ANGLE_ROTATE_N, &DlgUiPrgWfR::OnBnClickedBtnAngleRotateN)
	ON_BN_CLICKED(IDC_BTN_CONT_ROTATE_P, &DlgUiPrgWfR::OnBnClickedBtnContRotateP)
	ON_BN_CLICKED(IDC_BTN_CONT_ROTATE_N, &DlgUiPrgWfR::OnBnClickedBtnContRotateN)
	ON_BN_CLICKED(IDC_BTN_CAL_ANGLE_ROTATE, &DlgUiPrgWfR::OnBnClickedBtnCalAngleRotate)
	ON_BN_CLICKED(ID_MV_SET_CAL_START, &DlgUiPrgWfR::OnBnClickedMvSetCalStart)
	ON_BN_CLICKED(ID_MV_SET_CAL_END, &DlgUiPrgWfR::OnBnClickedMvSetCalEnd)
	ON_BN_CLICKED(IDC_BTN_MOD_SET, &DlgUiPrgWfR::OnBnClickedBtnModSet)
	ON_BN_CLICKED(IDC_BTN_MOD_FIND, &DlgUiPrgWfR::OnBnClickedBtnModFind)
END_MESSAGE_MAP()


// DlgUpPrgWfR 消息处理程序

void DlgUiPrgWfR::SetPageID(int nPage)
{
	m_nPageID = nPage;
	if (0 == m_nPageID)
	{
		m_eCCdid = eCCD_WF1;
		m_pMtrX = d_run.pMtrWFX;
		m_pMtrY = d_run.pMtrWFY;
		m_pMtrR = d_run.pMtrWFR;
	}
	else
	{
		m_eCCdid = eCCD_WF2;
		m_pMtrX = d_run.pMtrWFX_B;
		m_pMtrY = d_run.pMtrWFY_B;
		m_pMtrR = d_run.pMtrWFR_B;
	}
}

int DlgUiPrgWfR::GetPara(enum MachID id)
{
	return g_MachDat.GetPageXPara(id, m_nPageID);
}

void DlgUiPrgWfR::SetPara(enum MachID id, int val)
{
	g_MachDat.SetPageXPara(id, val,m_nPageID);
}

double DlgUiPrgWfR::GetCenterPos(double& xpos, double& ypos, double& angle)
{
	CTRealPoint RpCenter(CCD_W / 2, CCD_H / 2);
	CTRealPoint RpTemp;
	double dist1 = 10000;
	double dist = 0;
	double tmpAngle= 0;
	for (int i = 0; i < m_Num; i++)
	{
		RpTemp.Set(m_Posx[i], m_Posy[i]);
		dist = RpCenter.CalDist(RpTemp);
		if (dist < dist1)
		{
			xpos = m_Posx[i] - CCD_W / 2;
			ypos = m_Posy[i] - CCD_H / 2;
			dist1 = dist;
			tmpAngle = m_Angle[i];
		}
	}
	if (tmpAngle > 180)
	{
		tmpAngle = tmpAngle - 360;
	}
	angle = tmpAngle;
	return dist1;
}



void DlgUiPrgWfR::OnBnClickedBtnSetPt1()
{
	m_PtAX = m_pMtrX->GetPos();
	m_PtAY =m_pMtrY->GetPos();
}


void DlgUiPrgWfR::OnBnClickedBtnMvPta()
{
	if (!d_run.Get_AllReadOk()) return;
	m_pMtrX->MoveAbs(m_PtAX);
	m_pMtrY->MoveAbs(m_PtAY);
	m_pMtrX->WaitStop();
	m_pMtrY->WaitStop();
}


void DlgUiPrgWfR::OnBnClickedBtnSetPt2()
{
	m_PtBX = m_pMtrX->GetPos();
	m_PtBY =m_pMtrY->GetPos();
}


void DlgUiPrgWfR::OnBnClickedBtnMvPtb()
{
	if (!d_run.Get_AllReadOk()) return;
	m_pMtrX->MoveAbs(m_PtBX);
	m_pMtrY->MoveAbs(m_PtBY);
	m_pMtrX->WaitStop();
	m_pMtrY->WaitStop();
}


void DlgUiPrgWfR::OnBnClickedBtnSetPt3()
{
	m_PtCX = m_pMtrX->GetPos();
	m_PtCY =m_pMtrY->GetPos();
}


void DlgUiPrgWfR::OnBnClickedBtnMvPtc()
{
	if (!d_run.Get_AllReadOk()) return;
	m_pMtrX->MoveAbs(m_PtCX);
	m_pMtrY->MoveAbs(m_PtCY);
	m_pMtrX->WaitStop();
	m_pMtrY->WaitStop();
}


void DlgUiPrgWfR::OnBnClickedBtnRangeCal()
{
	CircleData R;
	CpointF m_fWFPos1;
	CpointF m_fWFPos2;
	CpointF m_fWFPos3;

	m_fWFPos1.x = m_PtAX;
	m_fWFPos1.y = m_PtAY;
	m_fWFPos2.x = m_PtBX;
	m_fWFPos2.y = m_PtBY;
	m_fWFPos3.x = m_PtCX;
	m_fWFPos3.y = m_PtCY;

	int rt = Find_Circle2(m_fWFPos1, m_fWFPos2, m_fWFPos3, R);
	if (rt)
	{
		CString str;
		str.Format("圆心(%.3f,%.3f),半径:%0.3f,是否更新当前圆心和半径", R.center.x, R.center.y, R.radius);
		int rt = g_UserMsgBox.ShowUserMsgBox(str, OK_CAN_YEW);
		if (IDOK == rt)
		{
			m_EditCentX.InitVal((int)R.center.x);
			m_EditCentY.InitVal((int)R.center.y);

			SetPara(MACH_WF_ROTATE_CENT_X, R.center.x);	//WF1??	
			SetPara(MACH_WF_ROTATE_CENT_Y, R.center.y);
			SetPara(MACH_WF_ROTATE_CENT_R, R.radius);	//
			if (0 == m_nPageID)
			{
				g_HomMat2D_A.SetCenter(R.center.y, R.center.x);
			}
			else
			{
				g_HomMat2D_B.SetCenter(R.center.y, R.center.x);
			}
			
		}
	}
	else
	{
		g_UserMsgBox.ShowUserMsgBox("参数设置不对，请重新设置", OK_YEW);
	}
}


void DlgUiPrgWfR::OnBnClickedBtnToCenter()
{
	m_pMtrX->MoveAbs(m_EditCentX.GetNval());
	m_pMtrY->MoveAbs(m_EditCentY.GetNval());
	m_pMtrX->WaitStop();
	m_pMtrY->WaitStop();
}


void DlgUiPrgWfR::OnBnClickedBtnSetCalStart()
{
	m_iRStartPos = m_pMtrR->GetPos();
}


void DlgUiPrgWfR::OnBnClickedBtnSetCalEnd()
{
	m_iREndPos = m_pMtrR->GetPos();
}





BOOL DlgUiPrgWfR::OnInitDialog()
{
	CDialogBasEx::OnInitDialog();

	// TODO:  在此添加额外的初始化

	m_EditCentX.SubclassDlgItem(IDC_EDIT_CENX,this);
	m_EditCentY.SubclassDlgItem(IDC_EDIT_CENY, this);
	m_EditPulsePerDeg.SubclassDlgItem(IDC_EDIT_PULSE_PER_DEG, this);

	m_EditWfJlRPos.SubclassDlgItem(IDC_EDIT_WF_JL_R_POS, this);

	m_EditAngleStep.SubclassDlgItem(IDC_EDIT_ANGLE_STEP, this);

	pMtrContRotateP.SubclassDlgItem(IDC_BTN_CONT_ROTATE_P,this);
	pMtrContRotateN.SubclassDlgItem(IDC_BTN_CONT_ROTATE_N, this);

	m_EditPulsePerCircle.SubclassDlgItem(IDC_EDIT_PULSE_PER_CIRCLE, this);

	m_EditWfAngleAlarm.SubclassDlgItem(IDC_EDIT_WF_ANGLE_ALARM, this);
	m_EditWfAngleMin.SubclassDlgItem(IDC_EDIT_WF_ANGLE_MIN, this);

	pMtrContRotateP.Init(m_pMtrR);
	pMtrContRotateP.SetDir(1);
	pMtrContRotateN.Init(m_pMtrR);
	pMtrContRotateN.SetDir(-1);

	int nMax = 10000000, nMin = -100000, nVal = 0;
	m_EditCentX.SetParams(nMax,nMin);
	m_EditCentY.SetParams(nMax, nMin);
	m_EditPulsePerDeg.SetParams(nMax, nMin);

	m_EditWfJlRPos.SetParams(nMax, nMin);

	m_EditAngleStep.SetParams(360, -360,"%.1f");
	m_EditWfAngleMin.SetParams(360, -360, "%.1f");

	m_EditPulsePerCircle.SetParams(nMax, nMin);

	m_EditWfAngleAlarm.SetParams(180, 1);

	m_VecBtnID.push_back(ID_BTN_SET_PT1);
	m_VecBtnID.push_back(ID_BTN_MV_PTA);
	m_VecBtnID.push_back(ID_BTN_SET_PT2);
	m_VecBtnID.push_back(ID_BTN_MV_PTB);
	m_VecBtnID.push_back(ID_BTN_SET_PT3);
	m_VecBtnID.push_back(ID_BTN_MV_PTC);
	m_VecBtnID.push_back(ID_BTN_RANGE_CAL);
	m_VecBtnID.push_back(ID_BTN_TO_CENTER);
	m_VecBtnID.push_back(ID_BTN_SET_CAL_START);
	m_VecBtnID.push_back(ID_BTN_SET_CAL_END);

	m_VecBtnID.push_back(IDC_BTN_ANGLE_CAL);	

	m_VecBtnID.push_back(IDC_GET_WF_JL_R_POS);
	m_VecBtnID.push_back(IDC_MV_WF_JL_R_POS);

	m_VecBtnID.push_back(IDC_BTN_SET_ROTATE_CENT);
	m_VecBtnID.push_back(IDC_BTN_ANGLE_ROTATE_P);
	m_VecBtnID.push_back(IDC_BTN_ANGLE_ROTATE_N);
	//m_VecBtnID.push_back(IDC_BTN_CONT_ROTATE_P);
	//m_VecBtnID.push_back(IDC_BTN_CONT_ROTATE_N);

	m_VecBtnID.push_back(IDC_BTN_MOD_SET);
	m_VecBtnID.push_back(IDC_BTN_MOD_FIND);

	m_VecBtnID.push_back(ID_MV_SET_CAL_START);
	m_VecBtnID.push_back(ID_MV_SET_CAL_END);
	m_VecBtnID.push_back(IDC_BTN_CAL_ANGLE_ROTATE);

	m_iMaxBtn = m_VecBtnID.size();
	m_pAllBtn = new CButtonEx[m_iMaxBtn];
	for (int i = 0; i < m_iMaxBtn; i++)
	{
		m_pAllBtn[i].SubclassDlgItem(m_VecBtnID[i], this);
	}


	return TRUE;  // return TRUE unless you set the focus to a control
				  // 异常: OCX 属性页应返回 FALSE
}

void DlgUiPrgWfR::Update_UI()
{
	int rt = g_LogIn.GetCurLogLevel();
	BOOL rt1 = TRUE;
	if (rt < 1)
	{
		rt1 = FALSE;
	}

	SetWndEnable(ID_BTN_SET_PT1, rt1);
	SetWndEnable(ID_BTN_SET_PT2, rt1);
	SetWndEnable(ID_BTN_SET_PT3, rt1);
	SetWndEnable(ID_BTN_RANGE_CAL, rt1);
	SetWndEnable(IDC_BTN_SET_ROTATE_CENT, rt1);
	SetWndEnable(IDC_EDIT_PULSE_PER_CIRCLE, rt1);
	SetWndEnable(IDC_BTN_CAL_ANGLE_ROTATE, rt1);
	SetWndEnable(IDC_EDIT_WF_JL_R_POS, rt1);
	SetWndEnable(IDC_GET_WF_JL_R_POS, rt1);
	SetWndEnable(IDC_EDIT_ANGLE_STEP, rt1);

	SetWndEnable(IDC_CHK_ENABLE_AUTO_ANGLE_CAL, rt1);
	SetWndEnable(IDC_EDIT_WF_ANGLE_ALARM, rt1);
	SetWndEnable(IDC_EDIT_WF_ANGLE_MIN, rt1);

}

void DlgUiPrgWfR::OnShowWindow(BOOL bShow, UINT nStatus)
{
	CDialogBasEx::OnShowWindow(bShow, nStatus);

	// TODO: 在此处添加消息处理程序代码
	if (bShow)
	{
		Update_UI();
		m_PtAX = GetPara(MACH_WF_R_CENT_A_X);
		m_PtAY = GetPara(MACH_WF_R_CENT_A_Y);
		m_PtBX = GetPara(MACH_WF_R_CENT_B_X);
		m_PtBY = GetPara(MACH_WF_R_CENT_B_Y);
		m_PtCX = GetPara(MACH_WF_R_CENT_C_X);
		m_PtCY = GetPara(MACH_WF_R_CENT_C_Y);

		m_EditCentX.InitVal(GetPara(MACH_WF_ROTATE_CENT_X));
		m_EditCentY.InitVal(GetPara(MACH_WF_ROTATE_CENT_Y));
		m_EditPulsePerDeg.InitVal(GetPara(MACH_WF_R_PULSE_PER_DEG));

		m_EditWfJlRPos.InitVal(GetPara(MACH_WF_JL_R_POS));

		m_EditAngleStep.InitVal(g_MachDat.GetWfPara(MACH_F_AGNLE_STEP,m_nPageID));
		m_EditWfAngleMin.InitVal(g_MachDat.GetWfPara(PROG_F_ANGLE_MIN, m_nPageID));

		m_iRStartPos = GetPara(MACH_WF_ROTATE_CAL_START_POS);
		m_iREndPos = GetPara(MACH_WF_ROTATE_CAL_END_POS);

		m_EditPulsePerCircle.InitVal(GetPara(MACH_WF_R_PULSE_PER_CIRCLE));

		m_EditWfAngleAlarm.InitVal(GetPara(MACH_WF_ANGLE_ALARM));
		

		CheckDlgButton(IDC_CHK_ENABLE_AUTO_ANGLE_CAL, GetPara(MACH_ENABLE_AUTO_ANGLE_CAL));

		//CheckDlgButton(IDC_CHK_ENABLE_AUTO_WF_INOUT, GetPara(MACH_ENABLE_AUTO_WF_INOUT));
	}
	else
	{
		SetPara(MACH_WF_R_CENT_A_X, m_PtAX);
		SetPara(MACH_WF_R_CENT_A_Y, m_PtAY);
		SetPara(MACH_WF_R_CENT_B_X, m_PtBX);
		SetPara(MACH_WF_R_CENT_B_Y, m_PtBY);
		SetPara(MACH_WF_R_CENT_C_X, m_PtCX);
		SetPara(MACH_WF_R_CENT_C_Y, m_PtCY);

		SetPara(MACH_WF_ROTATE_CENT_X, m_EditCentX.GetNval());
		SetPara(MACH_WF_ROTATE_CENT_Y, m_EditCentY.GetNval());
		SetPara(MACH_WF_R_PULSE_PER_DEG, m_EditPulsePerDeg.GetNval());

		SetPara(MACH_WF_JL_R_POS, m_EditWfJlRPos.GetNval());

		g_MachDat.SetWfPara(MACH_F_AGNLE_STEP, m_EditAngleStep.GetFval(), m_nPageID);
		g_MachDat.SetWfPara(PROG_F_ANGLE_MIN, m_EditWfAngleMin.GetFval(), m_nPageID);

		SetPara(MACH_WF_ROTATE_CAL_START_POS, m_iRStartPos);
		SetPara(MACH_WF_ROTATE_CAL_END_POS, m_iREndPos);

		SetPara(MACH_WF_R_PULSE_PER_CIRCLE, m_EditPulsePerCircle.GetNval());

		SetPara(MACH_WF_ANGLE_ALARM, m_EditWfAngleAlarm.GetNval());

		SetPara(MACH_ENABLE_AUTO_ANGLE_CAL, IsDlgButtonChecked(IDC_CHK_ENABLE_AUTO_ANGLE_CAL));

		//SetPara(MACH_ENABLE_AUTO_WF_INOUT, IsDlgButtonChecked(IDC_CHK_ENABLE_AUTO_WF_INOUT));

		if (gDlgMainBondWnd)
		{
			gDlgMainBondWnd->m_pImageView[m_eCCdid].SetID(m_eCCdid, ePR_PT);
		}		

		g_MachDat.Save();
	}
}


void DlgUiPrgWfR::OnBnClickedGetWfJlRPos()
{
	m_EditWfJlRPos.InitVal(m_pMtrR->GetPos());
}


void DlgUiPrgWfR::OnBnClickedMvWfJlRPos()
{
	if (!d_run.Get_AllReadOk()) return;
	m_pMtrR->MoveAbs(m_EditWfJlRPos.GetNval());
	m_pMtrR->WaitStop();
}



void DlgUiPrgWfR::OnBnClickedBtnSetRotateCent()
{
	int centX = m_pMtrX->GetPos();
	int centY =m_pMtrY->GetPos();
	CString str;
	str.Format("圆心(%d,%d),是否更新当前圆心", centX, centY);
	int rt = g_UserMsgBox.ShowUserMsgBox(str, OK_CAN_YEW);
	if (IDOK == rt)
	{
		m_EditCentX.InitVal(centX);
		m_EditCentY.InitVal(centY);

		SetPara(MACH_WF_ROTATE_CENT_X, centX);	//WF1??	
		SetPara(MACH_WF_ROTATE_CENT_Y, centY);
	//	SetPara(MACH_WF_ROTATE_CENT_R, R.radius);	//	
		if (0 == m_nPageID)
		{
			g_HomMat2D_A.SetCenter(centY, centX);
		}
		else
		{
			g_HomMat2D_B.SetCenter(centY, centX);
		}
		
	}
}


void DlgUiPrgWfR::OnBnClickedBtnAngleRotateP()
{
	double AngleStep = m_EditAngleStep.GetFval();
	if (m_EditPulsePerDeg.GetNval() < 1)
	{
		g_UserMsgBox.ShowUserMsgBox("请先做好旋转标定");
		return;
	}
	int pos = AngleStep * m_EditPulsePerDeg.GetNval();
	m_pMtrR->MoveRel(pos);
	m_pMtrR->WaitStop();
}


void DlgUiPrgWfR::OnBnClickedBtnAngleRotateN()
{
	double AngleStep = m_EditAngleStep.GetFval();
	if (AngleStep < 1)
	{
		g_UserMsgBox.ShowUserMsgBox("请先做好旋转标定");
		return;
	}
	int pos = -1.0*AngleStep * m_EditPulsePerDeg.GetNval();
	m_pMtrR->MoveRel(pos);
	m_pMtrR->WaitStop();
}


void DlgUiPrgWfR::OnBnClickedBtnContRotateP()
{

}


void DlgUiPrgWfR::OnBnClickedBtnContRotateN()
{

}


void DlgUiPrgWfR::OnBnClickedBtnCalAngleRotate()
{
	double pulse = fabs(m_EditPulsePerCircle.GetNval() / 360.0);
	CString str;
	str.Format("标定结果 %d,是否更新", (int)pulse);
	if (IDOK == g_UserMsgBox.ShowUserMsgBox(str,OK_CAN_YEW))
	{
		m_EditPulsePerDeg.InitVal((int)pulse);
	}
}


void DlgUiPrgWfR::OnBnClickedMvSetCalStart()
{
	if (!d_run.Get_AllReadOk()) return;
	m_pMtrR->MoveAbs(m_iRStartPos);
	m_pMtrR->WaitStop();
}


void DlgUiPrgWfR::OnBnClickedMvSetCalEnd()
{
	if (!d_run.Get_AllReadOk()) return;
	m_pMtrR->MoveAbs(m_iREndPos);
	m_pMtrR->WaitStop();
}


void DlgUiPrgWfR::OnBnClickedBtnModSet()
{
	//if (!d_run.Get_AllReadOk()) return;
	//g_AllFlag.m_bRunFlag = TRUE;
	//Sleep(100);
	//g_Ins.ShowDlg(m_eCCdid, ePR_PT, m_pMtrX,m_pMtrY, NULL, d_run.pwm_WfLight
	//	, g_MachDat.GetParaF(MACH_F_WF_CEN_R), g_MachDat.GetParaF(MACH_F_WF_CEN_X), g_MachDat.GetParaF(MACH_F_WF_CEN_Y));
	//g_AllFlag.m_bRunFlag = FALSE;
}


void DlgUiPrgWfR::OnBnClickedBtnModFind()
{
	gDlgMainBondWnd->m_pImageView[m_eCCdid].SetID(m_eCCdid, ePR_PT);
	g_Ins.DoSerach(m_eCCdid, ePR_PT);
	g_Ins.GetResult(m_eCCdid, ePR_PT, &m_Num, m_Score, m_Posx, m_Posy, m_Angle, &m_Time);
	CString str;
	if (m_Num >= 1)
	{
		double angle = m_Angle[0];
		if (angle > 180)
		{
			angle = m_Angle[0] - 360;
		}
		str.Format("识别OK--个数：%d,时间：%.0f ms,角度=%.2f", m_Num, m_Time, angle);
	}
	else
	{
		str.Format("识别NG--时间：%.0f ms", m_Time);
	}
	g_Log.LogShow2(str);
}

void DlgUiPrgWfR::OnBnClickedBtnAngleCal()
{
	gDlgMainBondWnd->m_pImageView[m_eCCdid].SetID(m_eCCdid, ePR_PT);
	//OnBnClickedBtnToCenter();
	//Sleep(300);

	//g_Ins.DoSerach(m_eCCdid, ePR_PT);

	//g_Ins.GetResult(m_eCCdid, ePR_PT, &m_Num, m_Score, m_Posx, m_Posy, m_Angle, &m_Time);
	//CString str;
	//if (m_Num >= 1)
	//{
	//	str.Format("识别OK--个数：%d,时间：%.0f ms", m_Num, m_Time);
	//	g_Log.LogShow2(str);
	//}
	//else
	//{
	//	str.Format("识别NG--时间：%.0f ms", m_Time);
	//	g_Log.LogShow2(str);
	//	return;
	//}
	//double angle;
	//GetCenterPos(angle);
	//double dist = angle * m_EditPulsePerDeg.GetNval();
	//g_Log.LogShow2("识别角度%.2f",angle);
	//m_pMtrR->MoveRel((int)dist);
	//m_pMtrR->WaitStop();

	int curPosx = m_pMtrX->GetPos();
	int curPosy =m_pMtrY->GetPos();
	g_Ins.DoSerach(m_eCCdid, ePR_PT);

	g_Ins.GetResult(m_eCCdid, ePR_PT, &m_Num, m_Score, m_Posx, m_Posy, m_Angle, &m_Time);
	CString str;
	if (m_Num >= 1)
	{
		str.Format("识别OK--个数：%d,时间：%.0f ms", m_Num, m_Time);
		g_Log.LogShow2(str);
	}
	else
	{
		str.Format("识别NG--时间：%.0f ms", m_Time);
		g_Log.LogShow2(str);
		return;
	}
	double posx, posy, angle, OutPosX, OutPosY;
	GetCenterPos(posx, posy, angle);
	double ratex = g_Ins.GetParaF(m_eCCdid, eCAL_RESULT_RX);
	double ratey = g_Ins.GetParaF(m_eCCdid, eCAL_RESULT_RY);
	double rateXDir = g_Ins.GetParaF(m_eCCdid, eCAL_RX_DIR) > 0 ? 1.0 : -1.0;
	double rateYDir = g_Ins.GetParaF(m_eCCdid, eCAL_RY_DIR) > 0 ? 1.0 : -1.0;
	if (ratex < 0.000001 || ratey < 0.000001)
	{
		g_Log.LogShow2("请先做好标定，再定位!");
		return;
	}

	int  xx = curPosx;
	int  yy = curPosy;

	double dist = angle * m_EditPulsePerDeg.GetNval();
	g_Log.LogShow2("识别角度%.2f", angle);
	m_pMtrR->MoveRel((int)dist);

	if (0 == m_nPageID)
	{
		g_HomMat2D_A.SetCenter(GetPara(MACH_WF_ROTATE_CENT_Y), GetPara(MACH_WF_ROTATE_CENT_X));
		g_HomMat2D_A.GetCalPos(yy, xx, angle, OutPosY, OutPosX);
	}
	else
	{
		g_HomMat2D_B.SetCenter(GetPara(MACH_WF_ROTATE_CENT_Y), GetPara(MACH_WF_ROTATE_CENT_X));
		g_HomMat2D_B.GetCalPos(yy, xx, angle, OutPosY, OutPosX);
	}

	if (CheckLimit(OutPosX, OutPosY)) //在圆内
	{
		m_pMtrX->MoveAbs(OutPosX);
		m_pMtrY->MoveAbs(OutPosY);

		m_pMtrX->WaitStop();
		m_pMtrY->WaitStop();
	}
	else
	{
		g_Log.LogShow2("超出极限范围");
	}
	m_pMtrR->WaitStop();

	Sleep(200);
	double xpos = m_pMtrX->GetPosMm();
	double ypos =m_pMtrY->GetPosMm();
	g_Ins.SoftTrig(m_eCCdid);
	g_Ins.WaitImageOk(m_eCCdid);
	g_Ins.DoSerach(m_eCCdid, ePR_PT);
	g_Ins.GetResult(m_eCCdid, ePR_PT, &m_Num, m_Score, m_Posx, m_Posy, m_Angle, &m_Time);
	if (m_Num < 1)
	{
		return;
	}
	GetCenterPos(posx, posy, angle);
	//TRACE("像素偏移:posx = %.2f,posy = %.2f",posx,posy);
	double xx1 = posx * ratex * rateXDir + xpos;
	double yy1 = posy * ratey * rateYDir + ypos;

	m_pMtrX->MoveAbsMm(xx1);
	m_pMtrY->MoveAbsMm(yy1);
	m_pMtrX->WaitStop();
	m_pMtrY->WaitStop();

}

int DlgUiPrgWfR::CheckLimit(int x, int y)
{
	double cx = g_MachDat.GetWfPara(MACH_F_WF_CEN_X,m_nPageID);
	double cy = g_MachDat.GetWfPara(MACH_F_WF_CEN_Y, m_nPageID);
	double  r = g_MachDat.GetWfPara(MACH_F_WF_CEN_R, m_nPageID);

	double dx = x - cx;
	double dy = y - cy;
	double dr = sqrt(dx * dx + dy * dy);
	if (dr < r)
	{
		return 1;
	}
	return 0;
}
