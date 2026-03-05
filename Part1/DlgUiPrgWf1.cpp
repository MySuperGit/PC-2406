// DlgUiPrgWf1.cpp : implementation file
//

#include "stdafx.h"
#include "ic_bond.h"
#include "DlgUiPrgWf1.h"
#include "Algthms.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// DlgUiPrgWf1 dialog


DlgUiPrgWf1::DlgUiPrgWf1(CWnd* pParent /*=NULL*/)
	: CDialogBasEx(DlgUiPrgWf1::IDD, pParent)
{
	//{{AFX_DATA_INIT(DlgUiPrgWf1)
	//}}AFX_DATA_INIT
	m_nPageID = 0;
	m_pMtrX = NULL;
	m_pMtrY = NULL;	
	m_pMtrZ = NULL;

	m_nScore=880;
	m_nAngle=0;
	
	m_fStreetX = 200;
	m_fStreetY = 200;
	m_fRadius=20;
	

	m_nDieValid1=0;
	m_nDieValid2=0;
	m_nDieValid3=0;

	m_fStreetX=0;
	m_fStreetY=0;

	m_nWfPosValid1=0;
	m_nWfPosValid2=0;
	m_nWfPosValid3=0;

	 x=0,y=0;

	 m_curCh=0;

	 memset(m_chtmpStr,0, MAX_PATH);
	 m_Time=0;

	 d_x1 = 0;
	 d_y1 = 0;
	 d_flag1 = 0;
	 d_x2 = 0;
	 d_y2 = 0;
	 d_flag2 = 0;
	 d_x3 = 0;
	 d_y3 = 0;
	 d_flag3 = 0;
	 m_iCurGrp = 0;
	 m_iCurPt = 0;

}

void DlgUiPrgWf1::SetPageID(int nPage)
{
	m_nPageID = nPage;
	if (0 == m_nPageID)
	{
		m_eCCdid = eCCD_WF1;
		m_pMtrX = d_run.pMtrWFX;
		m_pMtrY = d_run.pMtrWFY;
		m_pMtrZ = d_run.pMtrEjpZ;
	} 
	else
	{
		m_eCCdid = eCCD_WF2;
		m_pMtrX = d_run.pMtrWFX_B;
		m_pMtrY = d_run.pMtrWFY_B;
		m_pMtrZ = d_run.pMtrEjpZ_B;
	}
}


void DlgUiPrgWf1::DoDataExchange(CDataExchange* pDX)
{
	CDialogBasEx::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(DlgUiPrgWf1)
	DDX_Control(pDX, IDC_BTN_CAL_PT, m_BtnCalPt);
	DDX_Control(pDX, IDC_BTN_SET_LEFT_TOP, m_BtnSetLeftTop);
	DDX_Control(pDX, IDC_BTN_SET_RIGHT_TOP, m_BtnSetRightTop);
	DDX_Control(pDX, IDC_BTN_SET_LEFT_BOTTOM, m_BtnSetLeftBottom);
	DDX_Control(pDX, IDC_MV_SET_LEFT_TOP, m_BtnMvLeftTop);
	DDX_Control(pDX, IDC_MV_SET_RIGHT_TOP, m_BtnMvRightTop);
	DDX_Control(pDX, IDC_MV_SET_LEFT_BOTTOM, m_BtnMvLeftBottom);
	DDX_Control(pDX, IDC_BTN_DEL_POS, m_BtnDelPos);
	DDX_Control(pDX, IDC_BTN_ADD_GRP, m_BtnAddGrp);
	DDX_Control(pDX, IDC_BTN_DEL_GRP, m_BtnDelGrp);
	DDX_Control(pDX, IDC_BTN_CHANGE_GRP, m_BtnChangeGrp);
	DDX_Control(pDX, IDC_BTN_PREP_PT, m_BtnPrepPt);
	DDX_Control(pDX, IDC_BTN_NEXT_PT, m_BtnNextPt);
	DDX_Control(pDX, IDC_BTN_PREP_GRP, m_BtnPrepGrp);
	DDX_Control(pDX, IDC_BTN_NEXT_GRP, m_BtnNextGrp);

	DDX_Control(pDX, IDC_CHK_Y_DIR, m_BtnChk_DirY);
	DDX_Control(pDX, IDC_CHK_X_DIR, m_BtnChk_DirX);
	DDX_Control(pDX, IDC_BTN_SET_DIE3, m_BtnSetDie3);
	DDX_Control(pDX, IDC_BTN_SET_DIE2, m_BtnSetDie2);
	DDX_Control(pDX, IDC_BTN_SET_DIE1, m_BtnSetDie1);
	DDX_Control(pDX, IDC_BTN_MODEL_SRCH, m_BtnModelSrch);
	DDX_Control(pDX, IDC_BTN_MODEL_ADJ, m_BtnModelAdj);
	DDX_Control(pDX, IDC_BTN_MODEL_SET, m_BtnModelSet);
	DDX_Control(pDX, IDC_EDIT_WFSRCH_MODE,m_Edit_WfSrchMode);
	DDX_Control(pDX, IDC_EDIT_WF_GRAB_DELAY, m_Edit_WF_GRAB_DELAY);
	//}}AFX_DATA_MAP
	DDX_Control(pDX, IDC_CB_MODE, m_CbMode);
}


BEGIN_MESSAGE_MAP(DlgUiPrgWf1, CDialogBasEx)
	//{{AFX_MSG_MAP(DlgUiPrgWf1)
	ON_WM_PAINT()
	ON_WM_SHOWWINDOW()
	ON_BN_CLICKED(IDC_BTN_MODEL_SET, OnBtnModelSet)
	ON_BN_CLICKED(IDC_BTN_MODEL_SRCH, OnBtnModelSrch)
	ON_BN_CLICKED(IDC_BTN_MODEL_ADJ, OnBtnModelAdj)
	ON_BN_CLICKED(IDC_BTN_SET_DIE1, OnBtnSetDie1)
	ON_BN_CLICKED(IDC_BTN_SET_DIE2, OnBtnSetDie2)
	ON_BN_CLICKED(IDC_BTN_SET_DIE3, OnBtnSetDie3)
	ON_BN_CLICKED(ID_BTN_RESET_RANGE, OnBtnResetRange)
	ON_BN_CLICKED(IDC_BTN_MV_DIE1, OnBtnMvDie1)
	ON_BN_CLICKED(IDC_BTN_MV_DIE2, OnBtnMvDie2)
	ON_BN_CLICKED(IDC_BTN_MV_DIE3, OnBtnMvDie3)
	ON_BN_CLICKED(ID_BTN_SET_PT1, OnBtnSetPt1)
	ON_BN_CLICKED(ID_BTN_SET_PT2, OnBtnSetPt2)
	ON_BN_CLICKED(ID_BTN_SET_PT3, OnBtnSetPt3)
	ON_BN_CLICKED(ID_BTN_RANGE_CAL, OnBtnRangeCal)
	ON_BN_CLICKED(IDC_BTN_CAL_DIST, OnBtnCalDist)
	ON_BN_CLICKED(ID_BTN_TO_CENTER, OnBtnToCenter)
	ON_BN_CLICKED(IDC_BTN_REST_START, OnBtnRestStart)
	ON_BN_CLICKED(IDC_BTN_WF_TEST, OnBtnWfTest)
	ON_BN_CLICKED(IDC_CHK_X_DIR, OnChkXDir)
	ON_BN_CLICKED(IDC_CHK_Y_DIR, OnChkYDir)
	ON_BN_CLICKED(IDC_BTN_WF_STOP, OnBtnWfStop)
	ON_BN_CLICKED(ID_BTN_MV_PTA, OnBtnMvPta)
	ON_BN_CLICKED(ID_BTN_MV_PTB, OnBtnMvPtb)
	ON_BN_CLICKED(ID_BTN_MV_PTC, OnBtnMvPtc)
	ON_BN_CLICKED(IDC_BTN_WF_CAM_CAL, OnBtnWfCamCal)
	ON_BN_CLICKED(IDC_BTN_PK_T_ROT, OnBtnPkTRot)
	ON_BN_CLICKED(IDC_BTN_PK_T_RESET, OnBtnPkTReset)
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDC_BTN_CAL_DIST2, &DlgUiPrgWf1::OnBnClickedBtnCalDist2)
	ON_CBN_SELCHANGE(IDC_CB_MODE, &DlgUiPrgWf1::OnCbnSelchangeCbMode)
	ON_BN_CLICKED(IDC_BTN_SET_LEFT_TOP, &DlgUiPrgWf1::OnBnClickedBtnSetLeftTop)
	ON_BN_CLICKED(IDC_MV_SET_LEFT_TOP, &DlgUiPrgWf1::OnBnClickedMvSetLeftTop)
	ON_BN_CLICKED(IDC_BTN_SET_RIGHT_TOP, &DlgUiPrgWf1::OnBnClickedBtnSetRightTop)
	ON_BN_CLICKED(IDC_MV_SET_RIGHT_TOP, &DlgUiPrgWf1::OnBnClickedMvSetRightTop)
	ON_BN_CLICKED(IDC_BTN_SET_LEFT_BOTTOM, &DlgUiPrgWf1::OnBnClickedBtnSetLeftBottom)
	ON_BN_CLICKED(IDC_MV_SET_LEFT_BOTTOM, &DlgUiPrgWf1::OnBnClickedMvSetLeftBottom)
	ON_BN_CLICKED(IDC_BTN_CAL_PT, &DlgUiPrgWf1::OnBnClickedBtnCalPt)
	ON_BN_CLICKED(IDC_BTN_DEL_POS, &DlgUiPrgWf1::OnBnClickedBtnDelPos)
	ON_BN_CLICKED(IDC_BTN_PREP_PT, &DlgUiPrgWf1::OnBnClickedBtnPrepPt)
	ON_BN_CLICKED(IDC_BTN_NEXT_PT, &DlgUiPrgWf1::OnBnClickedBtnNextPt)
	ON_BN_CLICKED(IDC_BTN_PREP_GRP, &DlgUiPrgWf1::OnBnClickedBtnPrepGrp)
	ON_BN_CLICKED(IDC_BTN_NEXT_GRP, &DlgUiPrgWf1::OnBnClickedBtnNextGrp)
	ON_BN_CLICKED(IDC_BTN_ADD_GRP, &DlgUiPrgWf1::OnBnClickedBtnAddGrp)
	ON_BN_CLICKED(IDC_BTN_DEL_GRP, &DlgUiPrgWf1::OnBnClickedBtnDelGrp)
	ON_BN_CLICKED(IDC_BTN_CHANGE_GRP, &DlgUiPrgWf1::OnBnClickedBtnChangeGrp)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// DlgUiPrgWf1 message handlers

BOOL DlgUiPrgWf1::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	m_EditRow.SubclassDlgItem(IDC_EDIT_ROW,this);
	m_EditCol.SubclassDlgItem(IDC_EDIT_COL,this);
	m_EditTTPt.SubclassDlgItem(IDC_EDIT_TT_PT,this);
	m_EditCurPt.SubclassDlgItem(IDC_EDIT_CUR_PT,this);
	m_EditTTGrp.SubclassDlgItem(IDC_EDIT_TT_GRP,this);
	m_EditCurGrp.SubclassDlgItem(IDC_EDIT_CUR_GRP,this);


	m_Btn_REST_START.SubclassDlgItem(IDC_BTN_REST_START,this),
	m_Btn_CAL_DIST.SubclassDlgItem(IDC_BTN_CAL_DIST,this),
	m_Btn_RESET_RANGE.SubclassDlgItem(ID_BTN_RESET_RANGE,this),

	m_Btn_SET_PT1.SubclassDlgItem(ID_BTN_SET_PT1,this),
	m_Btn_SET_PT2.SubclassDlgItem(ID_BTN_SET_PT2,this),
	m_Btn_SET_PT3.SubclassDlgItem(ID_BTN_SET_PT3,this),

	m_Btn_RANGE_CAL.SubclassDlgItem(ID_BTN_RANGE_CAL,this),
	m_Btn_TO_CENTER.SubclassDlgItem(ID_BTN_TO_CENTER,this),
	m_Btn_WF_STOP.SubclassDlgItem(IDC_BTN_WF_STOP,this);
	m_Btn_WF_TEST.SubclassDlgItem(IDC_BTN_WF_TEST,this);

	m_BtnMV_PTA.SubclassDlgItem(ID_BTN_MV_PTA,this);
	m_BtnMV_PTB.SubclassDlgItem(ID_BTN_MV_PTB,this);
	m_BtnMV_PTC.SubclassDlgItem(ID_BTN_MV_PTC,this);
	m_BtnMV_DIE3.SubclassDlgItem(IDC_BTN_MV_DIE3,this);
	m_BtnMV_DIE2.SubclassDlgItem(IDC_BTN_MV_DIE2,this);
	m_BtnMV_DIE1.SubclassDlgItem(IDC_BTN_MV_DIE1,this);
	m_BtnWF_CAM_CAL.SubclassDlgItem(IDC_BTN_WF_CAM_CAL,this);

	m_EditMissDieNum.SubclassDlgItem(IDC_EDIT_MISS_DIE_NUM, this);
	m_EditMissDieNum.SetParams(1000, 0);

	m_Edit_WfSrchMode.InitVal(7);
	m_Edit_WfSrchMode.SetParams(0,20);

	m_Edit_WF_GRAB_DELAY.InitVal(10);
	m_Edit_WF_GRAB_DELAY.SetParams(0,100);

	m_CbMode.AddString("不识别");
	m_CbMode.AddString("相机识别模式");
	//m_CbMode.AddString("点位搜晶模式");
	//m_CbMode.AddString("编程搜晶模式");

	//CRect rc3;
	//d_DlgUIJogMv.Create(DlgUIJogMv::IDD,this);
	//GetDlgItem(IDC_BTN_WF_CAM_CAL)->GetWindowRect(rc3);
	//ScreenToClient(rc3);
	//d_DlgUIJogMv.MoveWindow(rc3.left,rc3.top,160,140);
	//GetDlgItem(IDC_BTN_WF_CAM_CAL)->GetClientRect(rc3);
	int		 nVal = 0, nMax = 10000000, nMin = -10000000;
	double dVal = 0.0, dMax = 1000000.00, dMin = -1000000.00;
	m_EditRow.SetParams(nMax,nMin);
	m_EditCol.SetParams(nMax,nMin);
	m_EditTTPt.SetParams(nMax,nMin);
	m_EditCurPt.SetParams(nMax,nMin);
	m_EditTTGrp.SetParams(nMax,nMin);
	m_EditCurGrp.SetParams(nMax,nMin);
	
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void DlgUiPrgWf1::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	
	// TODO: Add your message handler code here
	
	// Do not call CDialog::OnPaint() for painting messages
}

//int DlgUiPrgWf1::SetDataToUI()
//{
//		if (m_curCh==CH_WF1)
//		{
//			m_fStreetX =  g_MachDat.GetPara(MACH_WF_DIE_DIST_X);
//			m_fStreetY =  g_MachDat.GetPara(MACH_WF_DIE_DIST_Y);
//			nWfSrch_Mode = g_MachDat.GetPara(MACH_WF_SRH_MODE);
//
//			CString str;
//			str.Format("%.3f",m_fStreetX);
//			SetDlgItemText(IDC_EDIT_STREET_X,str);
//			str.Format("%.3f",m_fStreetY);
//			SetDlgItemText(IDC_EDIT_STREET_Y,str);
//
//		
//			{
//				int dx = g_PRData.GetPRPara(ID_WF1_CAM_OPT_DX);
//				int dy = g_PRData.GetPRPara(ID_WF1_CAM_OPT_DY);
//
//				int opt_cenx = CCD_W/2+dx;
//				int opt_ceny = CCD_H/2+dy;
//
//				gDlgMainBondWnd->m_pImageView_WF->Set_Opt(opt_cenx,opt_ceny);
//				
//				int lx = g_PRData.GetPRPara(ID_WF1_ROI_LX);
//				int ly = g_PRData.GetPRPara(ID_WF1_ROI_LY);
//				int rx = g_PRData.GetPRPara(ID_WF1_ROI_RX);
//				int ry = g_PRData.GetPRPara(ID_WF1_ROI_RY);
//				int m_w = rx-lx;
//				int m_h = ry-ly;
//				int m_cx = (lx+rx)/2;
//				int m_cy = (ly+ry)/2;
//				
//				gDlgMainBondWnd->m_pImageView_WF->Set_ROI(m_cx,m_cy,m_w,m_h);
//
//			}
//			//相机固定参数
//		
//			//晶圆中心
//			double cenx=0,ceny=0;
//			g_MachDat.GetParaF(MACH_F_WF_CEN_X,cenx);	//WF1?
//			g_MachDat.GetParaF(MACH_F_WF_CEN_Y,ceny);
//		
//			m_fWfCenXY.x = cenx;
//			m_fWfCenXY.y = ceny;
//
//			g_MachDat.GetParaF(MACH_F_WF_CEN_R,m_fRadius);	//??
//
//			str.Format("%.3f",m_fWfCenXY.x);
//			SetDlgItemText(IDC_EDIT_CENX,str);
//			
//			str.Format("%.3f",m_fWfCenXY.y);
//			SetDlgItemText(IDC_EDIT_CENY,str);
//			
//			str.Format("%.3f",m_fRadius);
//			SetDlgItemText(IDC_EDIT_RADIUS,str);
//
//
//			if (g_MachDat.GetPara(MACH_WF_SRCH_DIR_X)>0)
//			{
//				m_BtnChk_DirX.SetCheck(1);
//			}
//			else
//			{
//				m_BtnChk_DirX.SetCheck(0);
//			}
//
//			if (g_MachDat.GetPara(MACH_WF_SRCH_DIR_Y)>0)
//			{
//				m_BtnChk_DirY.SetCheck(1);
//			}
//			else
//			{
//				m_BtnChk_DirY.SetCheck(0);
//			
//			}
//
//			m_Edit_WfSrchMode.InitVal(nWfSrch_Mode);
//
//
//			int val_1 = g_MachDat.GetPara(MACH_WF_CCD_DELAY);
//			m_Edit_WF_GRAB_DELAY.InitVal(val_1);
//
//
//		}
//
//
//		return 0;
//}
//
//int DlgUiPrgWf1::GetDataFromUI()
//{
//	if (m_curCh==CH_WF1)
//	{
//	
//		nWfSrch_Mode = m_Edit_WfSrchMode.GetNval();
//
//		g_MachDat.SetPara(MACH_WF_SRH_MODE,nWfSrch_Mode);
//
//		int val_1 = m_Edit_WF_GRAB_DELAY.GetNval();
//		g_MachDat.SetPara(MACH_WF_CCD_DELAY,val_1);
//
//		m_CcdGrab_Time = val_1;
//	;
//
//		
//		
//	}
//	
//	return 0;
//}

void DlgUiPrgWf1::OnShowWindow(BOOL bShow, UINT nStatus) 
{
	CDialog::OnShowWindow(bShow, nStatus);
	if(bShow)
	{
		Update_UI();
		m_iCurGrp = 1;
		m_iCurPt = 1;

		Pos_Blk blk;
		m_pProgData->GetRectPoint(0,blk);
		d_x1 = blk.x;
		d_y1 = blk.y;
		m_pProgData->GetRectPoint(1,blk);
		d_x2 = blk.x;
		d_y2 = blk.y;
		m_pProgData->GetRectPoint(2,blk);
		d_x3 = blk.x;
		d_y3 = blk.y;
		m_EditRow.InitVal(m_pProgData->GetRow());
		m_EditCol.InitVal(m_pProgData->GetCol());

		m_EditTTPt.InitVal(m_pProgData->GetPosTotal());
		m_EditCurPt.InitVal(m_iCurPt);
		m_EditTTGrp.InitVal(m_pProgData->GetGroupTotal());
		m_EditCurGrp.InitVal(m_iCurGrp);

		m_EditMissDieNum.InitVal(g_MachDat.GetPageXPara(PROG_WF_MISS_DIE_NUM, m_nPageID));//晶圆漏空个数

		m_fDiePos1.x=g_MachDat.GetWfPara(MACH_F_DIE_STREET1_X, m_nPageID);
		m_fDiePos1.y=g_MachDat.GetWfPara(MACH_F_DIE_STREET1_Y, m_nPageID);
		m_fDiePos2.x=g_MachDat.GetWfPara(MACH_F_DIE_STREET2_X, m_nPageID);
		m_fDiePos2.y=g_MachDat.GetWfPara(MACH_F_DIE_STREET2_Y, m_nPageID);
		m_fDiePos3.x=g_MachDat.GetWfPara(MACH_F_DIE_STREET3_X, m_nPageID);
		m_fDiePos3.y=g_MachDat.GetWfPara(MACH_F_DIE_STREET3_Y, m_nPageID);

		m_fStreetX = g_MachDat.GetWfPara(MACH_F_WF_DIE_DIST_X, m_nPageID);
		m_fStreetY = g_MachDat.GetWfPara(MACH_F_WF_DIE_DIST_Y, m_nPageID);

		SetDlgItemInt(IDC_EDIT_STREET_X,(int)m_fStreetX);
		SetDlgItemInt(IDC_EDIT_STREET_Y,(int)m_fStreetY);

		m_fWFPos1.x = g_MachDat.GetWfPara(MACH_F_WF_CEN_PT1_X, m_nPageID);
		m_fWFPos1.y = g_MachDat.GetWfPara(MACH_F_WF_CEN_PT1_Y, m_nPageID);
		m_fWFPos2.x = g_MachDat.GetWfPara(MACH_F_WF_CEN_PT2_X, m_nPageID);
		m_fWFPos2.y = g_MachDat.GetWfPara(MACH_F_WF_CEN_PT2_Y, m_nPageID);
		m_fWFPos3.x = g_MachDat.GetWfPara(MACH_F_WF_CEN_PT3_X, m_nPageID);
		m_fWFPos3.y = g_MachDat.GetWfPara(MACH_F_WF_CEN_PT3_Y, m_nPageID);

		m_fWfCenXY.x = g_MachDat.GetWfPara(MACH_F_WF_CEN_X, m_nPageID);
		m_fWfCenXY.y = g_MachDat.GetWfPara(MACH_F_WF_CEN_Y, m_nPageID);
		m_fRadius = g_MachDat.GetWfPara(MACH_F_WF_CEN_R, m_nPageID);

		CString str;
		str.Format("%.3f",m_fWfCenXY.x);
		SetDlgItemText(IDC_EDIT_CENX,str);

		str.Format("%.3f",m_fWfCenXY.y);
		SetDlgItemText(IDC_EDIT_CENY,str);

		str.Format("%.3f",m_fRadius);
		SetDlgItemText(IDC_EDIT_RADIUS,str);

		m_CbMode.SetCurSel(g_MachDat.GetPageXPara(MACH_WF_SRH_MODE,m_nPageID));

		m_BtnSetDie2.EnableWindow(FALSE);
		m_BtnSetDie3.EnableWindow(FALSE);
		m_Btn_SET_PT2.EnableWindow(FALSE);
		m_Btn_SET_PT3.EnableWindow(FALSE);
	}
	else
	{
		g_MachDat.SetWfPara(MACH_F_DIE_STREET1_X,m_fDiePos1.x, m_nPageID);
		g_MachDat.SetWfPara(	MACH_F_DIE_STREET1_Y,m_fDiePos1.y, m_nPageID);
		g_MachDat.SetWfPara(MACH_F_DIE_STREET2_X,m_fDiePos2.x, m_nPageID);
		g_MachDat.SetWfPara(	MACH_F_DIE_STREET2_Y,m_fDiePos2.y, m_nPageID);
		g_MachDat.SetWfPara(	MACH_F_DIE_STREET3_X,m_fDiePos3.x, m_nPageID);
		g_MachDat.SetWfPara(	MACH_F_DIE_STREET3_Y,m_fDiePos3.y, m_nPageID);

		g_MachDat.SetWfPara(MACH_F_WF_DIE_DIST_X,m_fStreetX, m_nPageID);
		g_MachDat.SetWfPara(MACH_F_WF_DIE_DIST_Y,m_fStreetY, m_nPageID);

		g_MachDat.SetWfPara(MACH_F_WF_CEN_PT1_X,m_fWFPos1.x, m_nPageID);
		g_MachDat.SetWfPara(MACH_F_WF_CEN_PT1_Y,m_fWFPos1.y, m_nPageID);
		g_MachDat.SetWfPara(MACH_F_WF_CEN_PT2_X,m_fWFPos2.x, m_nPageID);
		g_MachDat.SetWfPara(MACH_F_WF_CEN_PT2_Y,m_fWFPos2.y, m_nPageID);
		g_MachDat.SetWfPara(MACH_F_WF_CEN_PT3_X,m_fWFPos3.x, m_nPageID);
		g_MachDat.SetWfPara(MACH_F_WF_CEN_PT3_Y,m_fWFPos3.y, m_nPageID);

		g_MachDat.SetWfPara(MACH_F_WF_CEN_X,m_fWfCenXY.x, m_nPageID);
		g_MachDat.SetWfPara(MACH_F_WF_CEN_Y,m_fWfCenXY.y, m_nPageID);
		g_MachDat.SetWfPara(MACH_F_WF_CEN_R,m_fRadius, m_nPageID);

		g_MachDat.SetPageXPara(MACH_WF_SRH_MODE,m_CbMode.GetCurSel(),m_nPageID);
		g_MachDat.SetPageXPara(PROG_WF_MISS_DIE_NUM, m_EditMissDieNum.GetNval(), m_nPageID);

		g_MachDat.Save();
	}
	
}



void DlgUiPrgWf1::OnBtnModelSet() 
{
	//if (!d_run.Get_AllReadOk()) return;
	g_AllFlag.m_bRunFlag = TRUE;
	Sleep(100);
	COutPWM *pPwmLight = NULL;
	if (0 == m_nPageID)
	{
		pPwmLight = d_run.pwm_WfLight;
	}
	else
	{
		pPwmLight = d_run.pwm_WfLight_B;
	}

	g_Ins.ShowDlg(m_eCCdid, ePR_PT, m_pMtrX, m_pMtrY, NULL, pPwmLight
		, g_MachDat.GetWfPara(MACH_F_WF_CEN_R, m_nPageID)
		, g_MachDat.GetWfPara(MACH_F_WF_CEN_X, m_nPageID)
		,g_MachDat.GetWfPara(MACH_F_WF_CEN_Y, m_nPageID));
	
	g_AllFlag.m_bRunFlag = FALSE;
}

void DlgUiPrgWf1::OnBtnModelSrch() 
{
	gDlgMainBondWnd->m_pImageView[m_eCCdid].SetID(m_eCCdid, ePR_PT);
	g_Ins.DoSerach(m_eCCdid, ePR_PT);
	g_Ins.GetResult(m_eCCdid, ePR_PT, &m_Num, m_Score, m_Posx, m_Posy, m_Angle, &m_Time);
	CString str;
	if (m_Num >= 1)
	{
		str.Format("识别OK--个数：%d,时间：%.0f ms",m_Num,m_Time);
	}
	else
	{
		str.Format("识别NG--时间：%.0f ms",m_Time);
	}	
	g_Log.LogShow2(str);
}

double DlgUiPrgWf1::GetCenterPos( double& posx,double& posy )
{
	CTRealPoint RpCenter(CCD_W/2,CCD_H/2);
	CTRealPoint RpTemp;
	double dist1 = 10000;
	double dist = 0;
	for (int i=0;i<m_Num;i++)
	{
		RpTemp.Set(m_Posx[i],m_Posy[i]);
		dist = RpCenter.CalDist(RpTemp);
		if (dist < dist1)
		{
			dist1 = dist;
			posx = m_Posx[i]-CCD_W/2;
			posy = m_Posy[i]-CCD_H/2;
		}
	}
	return dist1;
}


void DlgUiPrgWf1::OnBtnModelAdj() 
{
	gDlgMainBondWnd->m_pImageView[m_eCCdid].SetID(m_eCCdid, ePR_PT);
	int iSaveFindMode = g_Ins.GetPara(m_eCCdid, ePR_PT, eFINDMODE);// 保存查找模式
	g_Ins.DoSerach(m_eCCdid, ePR_PT);
	g_Ins.GetResult(m_eCCdid, ePR_PT, &m_Num, m_Score, m_Posx, m_Posy, m_Angle, &m_Time);
	g_Ins.SetPara(m_eCCdid, ePR_PT, eFINDMODE, iSaveFindMode);
	CString str;
	if (m_Num >= 1)
	{
		str.Format("识别OK--个数：%d,时间：%.0f ms",m_Num,m_Time);	
		g_Log.LogShow2(str);
	}
	else
	{
		str.Format("识别NG--时间：%.0f ms",m_Time);
		g_Log.LogShow2(str);
		return;
	}			
	GetCenterPos(x,y);

	if (m_pMtrX && m_pMtrY)
	{
		double xpos = m_pMtrX->GetPosMm();
		double ypos = m_pMtrY->GetPosMm();
		g_Log.LogShow2("当前位置 xpos = %.6f, ypos = %.6f\n",xpos,ypos);

		double ratex = g_Ins.GetParaF(m_eCCdid, eCAL_RESULT_RX);
		double ratey = g_Ins.GetParaF(m_eCCdid, eCAL_RESULT_RY);
		g_Log.LogShow2("比列 ratex = %.6f, ratey = %.6f\n",ratex,ratey);
		double rateXDir = g_Ins.GetParaF(m_eCCdid, eCAL_RX_DIR) > 0 ? 1.0:-1.0;
		double rateYDir = g_Ins.GetParaF(m_eCCdid, eCAL_RY_DIR) > 0 ? 1.0:-1.0;
		g_Log.LogShow2("方向 x = %.6f,  y = %.6f\n",rateXDir,rateYDir);
		if (ratex < 0.000001 || ratey < 0.000001)
		{
			g_Log.LogShow2("请先做好标定，再定位!");
			return;
		}

		double xx = x*ratex*rateXDir + xpos;
		double yy = y*ratey*rateYDir + ypos;

		g_Log.LogShow2("计算位置 xx = %.6f, yy = %.6f\n",x*ratex*rateXDir,y*ratey*rateYDir);

		m_pMtrX->MoveAbsMm(xx);
		m_pMtrY->MoveAbsMm(yy);
		m_pMtrX->WaitStop();
		m_pMtrY->WaitStop();
	}
}


int DlgUiPrgWf1::GetMtrPos(double &x,double &y)
{
	
	if (m_pMtrX || m_pMtrY)
	{
		m_pMtrX->WaitStop();
		m_pMtrY->WaitStop();

		if (m_pMtrX->IsHomeOk()&& m_pMtrY->IsHomeOk()){
			x = m_pMtrX->GetPos();
			y = m_pMtrY->GetPos();
			return 1;

		}
	}
	return 1;
}

int DlgUiPrgWf1::MoveToPos(double x,double y)
{
	if (m_pMtrX || m_pMtrY)
	{
		m_pMtrX->MoveAbs(static_cast<int>(x));
		m_pMtrY->MoveAbs(static_cast<int>(y));
		m_pMtrX->WaitStop();
		m_pMtrY->WaitStop();
		return 1;
	}
	return 0;
}


void DlgUiPrgWf1::OnBtnSetDie1() 
{
	GetMtrPos(m_fDiePos1.x ,m_fDiePos1.y);
	m_BtnSetDie2.EnableWindow(TRUE);
}

void DlgUiPrgWf1::OnBtnSetDie2() 
{
	GetMtrPos(m_fDiePos2.x ,m_fDiePos2.y);
	m_BtnSetDie3.EnableWindow(TRUE);
}

void DlgUiPrgWf1::OnBtnSetDie3() 
{
	GetMtrPos(m_fDiePos3.x ,m_fDiePos3.y);
}


void DlgUiPrgWf1::OnBtnMvDie1() 
{
	MoveToPos(m_fDiePos1.x,m_fDiePos1.y);	
}

void DlgUiPrgWf1::OnBtnMvDie2() 
{
	MoveToPos(m_fDiePos2.x,m_fDiePos2.y);
}

void DlgUiPrgWf1::OnBtnMvDie3() 
{
	MoveToPos(m_fDiePos3.x,m_fDiePos3.y);	
}


void DlgUiPrgWf1::OnBtnCalDist() 
{
	m_fStreetX = fabs(m_fDiePos2.x-m_fDiePos1.x);
	m_fStreetY = fabs(m_fDiePos3.y-m_fDiePos1.y);

	double mmx = m_pMtrX->PulseToMm(m_fStreetX);
	double mmy = m_pMtrY->PulseToMm(m_fStreetY);
	double pixStreetX = mmx / g_Ins.GetParaF(m_eCCdid, eCAL_RESULT_RX);
	double pixStreetY = mmy / g_Ins.GetParaF(m_eCCdid, eCAL_RESULT_RY);

	CString st;
	st.Format("%.f",m_fStreetX);
	SetDlgItemText(IDC_EDIT_STREET_X,st);
	st.Format("%.f",m_fStreetY);
	SetDlgItemText(IDC_EDIT_STREET_Y,st);

	g_MachDat.SetWfPara(MACH_F_WF_DIE_DIST_X, m_fStreetX, m_nPageID);
	g_MachDat.SetWfPara(MACH_F_WF_DIE_DIST_Y, m_fStreetY, m_nPageID);

	g_MachDat.SetWfPara(MACH_F_WF_PIX_DIST_X, pixStreetX, m_nPageID);
	g_MachDat.SetWfPara(MACH_F_WF_PIX_DIST_Y, pixStreetY, m_nPageID);


	CRect rect;
	int lx=0,ly=0,rx=0,ry=0;
	lx = CCD_W/2 - pixStreetX/2;
	ly = CCD_H/2 - pixStreetY/2;
	rx = CCD_W/2 + pixStreetX/2;
	ry = CCD_H/2 + pixStreetY/2;
	rect.SetRect(lx,ly,rx,ry);
	gDlgMainBondWnd->m_pImageView[m_eCCdid].SetRect(rect);

	m_BtnSetDie2.EnableWindow(FALSE);
	m_BtnSetDie3.EnableWindow(FALSE);
}



void DlgUiPrgWf1::OnBtnResetRange() 
{
	m_nWfPosValid1=0;
	m_nWfPosValid2=0;
	m_nWfPosValid3=0;

	GetDlgItem(ID_BTN_SET_PT1)->EnableWindow(TRUE);
	
	GetDlgItem(ID_BTN_SET_PT2)->EnableWindow(FALSE);
	
	GetDlgItem(ID_BTN_SET_PT3)->EnableWindow(FALSE);
	GetDlgItem(ID_BTN_RANGE_CAL)->EnableWindow(FALSE);

}

void DlgUiPrgWf1::OnBtnSetPt1() 
{
	 GetMtrPos(m_fWFPos1.x,m_fWFPos1.y);
	 m_Btn_SET_PT2.EnableWindow(TRUE);
}

void DlgUiPrgWf1::OnBtnSetPt2() 
{
	GetMtrPos(m_fWFPos2.x,m_fWFPos2.y);
	m_Btn_SET_PT3.EnableWindow(TRUE);
}

void DlgUiPrgWf1::OnBtnSetPt3() 
{
	GetMtrPos(m_fWFPos3.x,m_fWFPos3.y);
}

void DlgUiPrgWf1::OnBtnMvPt1() 
{
	MoveToPos(m_fWFPos1.x,m_fWFPos1.y);
}

void DlgUiPrgWf1::OnBtnMvPt2() 
{
	MoveToPos(m_fWFPos2.x,m_fWFPos2.y);
}

void DlgUiPrgWf1::OnBtnMvPt3() 
{
	MoveToPos(m_fWFPos3.x,m_fWFPos3.y);
}

void DlgUiPrgWf1::OnBtnRangeCal() 
{
	CircleData R;

	int rt = Find_Circle2(m_fWFPos1,m_fWFPos2,m_fWFPos3,R);
	if (rt)
	{
		CString str;
		str.Format("圆心(%.3f,%.3f),半径:%0.3f,是否更新当前圆心和半径",R.center.x,R.center.y,R.radius);
		int rt = g_UserMsgBox.ShowUserMsgBox(str,OK_CAN_YEW);
		if (IDOK==rt)
		{
			str.Format("%.3f",R.center.x);
			SetDlgItemText(IDC_EDIT_CENX,str);

			str.Format("%.3f",R.center.y);
			SetDlgItemText(IDC_EDIT_CENY,str);

			str.Format("%.3f",R.radius);
			SetDlgItemText(IDC_EDIT_RADIUS,str);

			m_fRadius = R.radius;

			m_fWfCenXY.x = R.center.x;
			m_fWfCenXY.y = R.center.y;

			g_MachDat.SetWfPara(MACH_F_WF_CEN_X,R.center.x, m_nPageID);	//WF1??	
			g_MachDat.SetWfPara(MACH_F_WF_CEN_Y,R.center.y, m_nPageID);
			g_MachDat.SetWfPara(MACH_F_WF_CEN_R,R.radius, m_nPageID);	//		


			m_Btn_SET_PT2.EnableWindow(FALSE);
			m_Btn_SET_PT3.EnableWindow(FALSE);


			gDlgMainBondWnd->m_pImageView[m_eCCdid].SetCircle(R.radius,R.center.x,R.center.y);
		}
	}
	else
	{
		g_UserMsgBox.ShowUserMsgBox(MSG_ResetParameters,OK_YEW);
	}
}


void DlgUiPrgWf1::OnBtnToCenter() 
{
	MoveToPos(m_fWfCenXY.x,m_fWfCenXY.y);	
}

void DlgUiPrgWf1::OnBtnRestStart() 
{
	//switch(m_curCh)
	//{
	//case CH_WF1:
	//	{
	//		int dir_x = m_BtnChk_DirX.GetCheck();
	//		int dir_y = m_BtnChk_DirY.GetCheck();

	//		int dirx = {dir_x>0?1:0};
	//		int diry = {dir_y>0?1:0};
	//
	//		g_MachDat.SetPara(MACH_WF_SRCH_DIR_X,dirx);
	//		g_MachDat.SetPara(MACH_WF_SRCH_DIR_Y,diry);

	//			

	//		double x=0,y=0;
	//		if (GetMtrPos(x,y))
	//		{
	//			g_MachDat.SetPara(MACH_WF_CHG_X_POS,x);
	//			g_MachDat.SetPara(MACH_WF_CHG_Y_POS,y);
	//		}


	//		int m_nPrScore = g_PRData.GetPRPara(ID_WF1_TP_SCORE);
	//		WFTable.m_nPrAccept = m_nPrScore;



	//		WFTable.m_ncam_id = CH_WF1;
	//		WFTable.Init_Mtr(m_pMtrX,m_pMtrY);

	//		WFTable.m_nSrch_mode = this->nWfSrch_Mode;
	//		WFTable.ResetBlock();

	//		g_MachDat.Save();

	//		if (gDlgMainBondWnd)
	//		{
	//			gDlgMainBondWnd->m_pImageView_WF->flag_DieMS=0;

	//		}


	//	}
	//	break;
	//}

}

void DlgUiPrgWf1::OnBtnWfTest() 
{
	//GetDataFromUI();

	//switch(m_curCh)
	//{
	//case CH_WF1:
	//	{
	//		StartWf1(420);

	//	}
	//	break;
	//}

}

void DlgUiPrgWf1::OnChkXDir() 
{
	
	
}

void DlgUiPrgWf1::OnChkYDir() 
{
	
}

void DlgUiPrgWf1::OnBtnWfStop() 
{
	//GetDataFromUI();
	
}

void DlgUiPrgWf1::OnBtnExpInc() 
{
	// TODO: Add your control notification handler code here
	
}

void DlgUiPrgWf1::OnBtnExpDec() 
{
	// TODO: Add your control notification handler code here
	
}

void DlgUiPrgWf1::OnBtnGainInc() 
{
	// TODO: Add your control notification handler code here
	
}

void DlgUiPrgWf1::OnBtnGainDec() 
{
	// TODO: Add your control notification handler code here
	
}



void DlgUiPrgWf1::OnBtnMvPta() 
{
	MoveToPos(m_fWFPos1.x,m_fWFPos1.y);
}

void DlgUiPrgWf1::OnBtnMvPtb() 
{
	MoveToPos(m_fWFPos2.x,m_fWFPos2.y);
}

void DlgUiPrgWf1::OnBtnMvPtc() 
{
	MoveToPos(m_fWFPos3.x,m_fWFPos3.y);
}


void DlgUiPrgWf1::OnBtnWfCamCal() 
{
	
}




void DlgUiPrgWf1::OnBtnPkTRot() 
{
	/*switch(m_curCh)
	{
	case  CH_WF1:
	{
	d_run.pMtrWFX->MoveAbs(0);
	d_run.pMtrWFX->WaitStop();
	{
	CWFPR wfpr;

	sprintf(m_chtmpStr,"%s","晶圆1-> 图像识别定位开始");
	theApp.LogText(m_chtmpStr);

	d_run.d_pStatus->ResetWhRlt(m_curCh);


	int rtn = wfpr.Search();

	rtn = wfpr.GetResult(999,&score,&posx,&posy,&angle);
	if (rtn>0)
	{

	d_run.d_pStatus->SetWhRlt(posx,posy,angle,m_curCh);
	double rx,ry=0;
	g_MachDat.GetParaF(MACH_F_WF_X_CPP,rx);
	g_MachDat.GetParaF(MACH_F_WF_Y_CPP,ry);

	double ppx=0,ppy = 0;
	double xpos,ypos = 0;
	GetMtrPos(xpos,ypos);
	ppx = -1.0*posx*rx;
	ppy = posy*ry;

	MoveToPos(ppx+xpos,ppy+ypos);
	sprintf(m_chtmpStr,"[X,Y,Score,Angle,time] = [%0.3f,%0.3f,%0.3f,%0.3f,%0.3f]\n",posx,posy,score,angle,time);


	}
	else
	{
	sprintf(m_chtmpStr,"%s","晶圆1->图像识别定位失败");
	}

	theApp.LogText(m_chtmpStr);


	wfpr.DrawDie(1911,"test");

	}
	}
	break;

	}*/
	
	
}

void DlgUiPrgWf1::OnBtnPkTReset() 
{

}





void DlgUiPrgWf1::OnBnClickedBtnCalDist2()
{

}


void DlgUiPrgWf1::OnCbnSelchangeCbMode()
{
	// TODO: 在此添加控件通知处理程序代码
}

int DlgUiPrgWf1::GetPos_X()
{
	if (m_pMtrX)
	{
		return m_pMtrX->GetPos();
	}
	return (0);
}

int DlgUiPrgWf1::GetPos_Y()
{
	if (m_pMtrY)
	{
		return m_pMtrY->GetPos();
	}
	return 0;
}


void DlgUiPrgWf1::MoveToPos()
{
	if (m_pProgData->GetPosTotal() < 1 || m_pProgData->GetGroupTotal() < 1)
	{
		m_iCurGrp = 1;
		m_iCurPt = 1;

		m_EditCurPt.InitVal(m_iCurPt);
		m_EditCurGrp.InitVal(m_iCurGrp);

		g_Log.LogShow2("当前程式为空");
		return;
	}
	if (m_iCurPt < 1)
	{
		m_iCurPt = 1;
	}
	if (m_iCurPt > m_pProgData->GetPosTotal())
	{
		m_iCurPt = m_pProgData->GetPosTotal();
	}
	if (m_iCurGrp < 1)
	{
		m_iCurGrp = 1;
	}
	if (m_iCurGrp > m_pProgData->GetGroupTotal())
	{
		m_iCurGrp = m_pProgData->GetGroupTotal();
	}

	m_EditCurPt.InitVal(m_iCurPt);
	m_EditCurGrp.InitVal(m_iCurGrp);

	int x, y;
	m_pProgData->GetPos(m_iCurGrp, m_iCurPt, x, y);

	//int offx = m_pMtrX->MmToPulse(m_EditBdOffX.GetFval());
	//int offy = m_pMtrY->MmToPulse(m_EditBdOffY.GetFval());

	m_pMtrX->MoveAbs(x );
	m_pMtrY->MoveAbs(y);
	m_pMtrX->WaitStop();
	m_pMtrY->WaitStop();
}

void DlgUiPrgWf1::OnBnClickedBtnSetLeftTop()
{
	d_x1 = GetPos_X();
	d_y1 = GetPos_Y();
	d_flag1 = 1;
	Pos_Blk blk;
	blk.x = d_x1;
	blk.y = d_y1;
	m_pProgData->SetRectPoint(0,blk);
}


void DlgUiPrgWf1::OnBnClickedMvSetLeftTop()
{
	MoveToPos(d_x1, d_y1);
}


void DlgUiPrgWf1::OnBnClickedBtnSetRightTop()
{
	d_x2 = GetPos_X();
	d_y2 = GetPos_Y();
	d_flag2 = 1;
	Pos_Blk blk;
	blk.x = d_x2;
	blk.y = d_y2;
	m_pProgData->SetRectPoint(1,blk);
}


void DlgUiPrgWf1::OnBnClickedMvSetRightTop()
{
	MoveToPos(d_x2, d_y2);
}


void DlgUiPrgWf1::OnBnClickedBtnSetLeftBottom()
{
	d_x3 = GetPos_X();
	d_y3 = GetPos_Y();
	d_flag3 = 1;
	Pos_Blk blk;
	blk.x = d_x3;
	blk.y = d_y3;
	m_pProgData->SetRectPoint(2,blk);
}


void DlgUiPrgWf1::OnBnClickedMvSetLeftBottom()
{
	MoveToPos(d_x3, d_y3);
}


void DlgUiPrgWf1::OnBnClickedBtnCalPt()
{
	if(!(d_flag1 && d_flag2 && d_flag3))
	{
		AfxMessageBox("请先设置三点参数");
		return;
	}

	if (m_EditRow.GetNval() < 1)
	{
		g_UserMsgBox.ShowUserMsgBox(MSG_RowGreater1, OK_RED);
		return;
	}
	if (m_EditCol.GetNval() < 1)
	{
		g_UserMsgBox.ShowUserMsgBox(MSG_COlGreater1, OK_RED);
		return;
	}
	int row = m_EditRow.GetNval();
	int col = m_EditCol.GetNval();
	m_pProgData->SetRow(row);
	m_pProgData->SetCol(col);

	int distX = 0;
	int distY = 0;
	if (col == 1)
	{
		distX = 0;
	}
	else
	{
		distX = (d_x2 - d_x1) / (col - 1);
	}
	if (row == 1)
	{
		distY = 0;
	}
	else
	{
		distY = (d_y3 - d_y1) / (row - 1);
	}

	/*g_MachDat.SetPara(PROG_ROW, row);
	g_MachDat.SetPara(PROG_COL, col);*/
	g_MachDat.SetWfPara(PROG_F_DIST_X, distX,1);
	g_MachDat.SetWfPara(PROG_F_DIST_Y, distY,1);
	m_pProgData->EmptyPt();
	int posX = 0, posY = 0;
	int startX = d_x1;//m_pProgData->GetProgPara(PROG_BASE_X);
	int startY = d_y1;//m_pProgData->GetProgPara(PROG_BASE_Y);

	if (m_pProgData->GetGroupTotal() == 0)
	{
		m_pProgData->AddGroup(startX, startY);
	}
	else
	{
		m_pProgData->Set_Modify_GrpAlg1(1, startX, startY);
	}
	for (int i = 0; i < row; i++)
	{
		for (int j = 0; j < col; j++)
		{
			if (i % 2 == 0) //单行
			{
				posX = startX + distX * j;
				posY = startY + distY * i;
			}
			else //双行
			{
				posX = startX + distX * (col - j - 1);
				posY = startY + distY * i;
			}
			m_pProgData->AddPos(posX, posY);
		}
	}


	m_iCurPt = 1;
	m_EditTTGrp.InitVal(m_pProgData->GetGroupTotal());
	m_EditTTPt.InitVal(m_pProgData->GetPosTotal());
	m_EditCurPt.InitVal(m_iCurPt);
}


void DlgUiPrgWf1::OnBnClickedBtnDelPos()
{
	if (m_pProgData->GetPosTotal() <= 1)
	{
		g_UserMsgBox.ShowUserMsgBox(MSG_ProgramsNumLess2);
		return;
	}
	int curPos = m_EditCurPt.GetNval();
	if (curPos < 1)
	{
		g_UserMsgBox.ShowUserMsgBox(MGS_PointCannotDeleted);
		return;
	}
	if (curPos > m_pProgData->GetPosTotal())
	{
		curPos = m_pProgData->GetPosTotal();
	}
	m_pProgData->DelPos(curPos);
	--curPos;
	m_EditCurPt.InitVal(curPos);
	m_EditTTPt.InitVal(m_pProgData->GetPosTotal());
}


void DlgUiPrgWf1::OnBnClickedBtnPrepPt()
{
	--m_iCurPt;
	MoveToPos();
}


void DlgUiPrgWf1::OnBnClickedBtnNextPt()
{
	++m_iCurPt;
	MoveToPos();
}


void DlgUiPrgWf1::OnBnClickedBtnPrepGrp()
{
	--m_iCurGrp;
	MoveToPos();
}


void DlgUiPrgWf1::OnBnClickedBtnNextGrp()
{
	++m_iCurGrp;
	MoveToPos();
}


void DlgUiPrgWf1::OnBnClickedBtnAddGrp()
{
	if (m_pProgData->GetGroupTotal() == 0)
	{
		g_UserMsgBox.ShowUserMsgBox(MGS_GroupCalculatedPoint);
		return;
	}
	int curGrp = m_EditCurGrp.GetNval();
	m_pProgData->AddGroup(curGrp, m_pMtrX->GetPos(), m_pMtrY->GetPos());
	m_EditCurGrp.InitVal(++curGrp);
	m_EditTTGrp.InitVal(m_pProgData->GetGroupTotal());
}


void DlgUiPrgWf1::OnBnClickedBtnDelGrp()
{
	int curGrp = m_EditCurGrp.GetNval();
	if (m_pProgData->GetGroupTotal() < 1 || curGrp < 2)
	{
		g_UserMsgBox.ShowUserMsgBox(MGS_GroupCannotDelete);
		return;
	}
	m_pProgData->DelGroup(curGrp);
	m_EditCurGrp.InitVal(--curGrp);
	m_EditTTGrp.InitVal(m_pProgData->GetGroupTotal());
}


void DlgUiPrgWf1::OnBnClickedBtnChangeGrp()
{
	if (m_pProgData->GetGroupTotal() == 0)
	{
		g_UserMsgBox.ShowUserMsgBox(MSG_GroupNum);
		return;
	}
	int curGrp = m_EditCurGrp.GetNval();
	if (curGrp < 1)
	{
		g_UserMsgBox.ShowUserMsgBox(MGS_GroupNumError);
		return;
	}
	m_pProgData->Set_Modify_GrpAlg1(curGrp, m_pMtrX->GetPos(), m_pMtrY->GetPos());
}


void DlgUiPrgWf1::Update_UI()
{
	int rt1 = 0;
	if (g_LogIn.GetCurLogLevel() > 0)
	{
		rt1 = 1;
	}
	else
	{
		rt1 = 0;
	}

	/*for (int i = 0; i < m_iMaxBtn; i++)
	{
		m_pAllBtn[i].EnableWindow(rt1);
	}*/
	m_EditMissDieNum.EnableWindow(rt1);
	m_BtnCalPt.EnableWindow(rt1);
	m_BtnSetLeftTop.EnableWindow(rt1);
	m_BtnSetRightTop.EnableWindow(rt1);
	m_BtnSetLeftBottom.EnableWindow(rt1);
	m_BtnMvLeftTop.EnableWindow(rt1);
	m_BtnMvRightTop.EnableWindow(rt1);
	m_BtnMvLeftBottom.EnableWindow(rt1);
	m_BtnDelPos.EnableWindow(rt1);
	m_BtnAddGrp.EnableWindow(rt1);
	m_BtnDelGrp.EnableWindow(rt1);
	m_BtnChangeGrp.EnableWindow(rt1);
	m_BtnPrepPt.EnableWindow(rt1);
	m_BtnNextPt.EnableWindow(rt1);
	m_BtnPrepGrp.EnableWindow(rt1);
	m_BtnNextGrp.EnableWindow(rt1);


	m_EditRow.EnableWindow(rt1);
	m_EditCol.EnableWindow(rt1);
	m_EditTTGrp.EnableWindow(FALSE);
	m_EditTTPt.EnableWindow(FALSE);
	m_EditCurGrp.EnableWindow(rt1);
	m_EditCurPt.EnableWindow(rt1);

	//SetWndEnable(IDC_BTN_MODEL_SET, rt1);
	SetWndEnable(IDC_CB_MODE, rt1);
	SetWndEnable(IDC_BTN_CAL_DIST, rt1);
	SetWndEnable(ID_BTN_RANGE_CAL, rt1);

}
