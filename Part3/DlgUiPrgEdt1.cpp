// DlgUiPrgEdt1.cpp : implementation file
//

#include "stdafx.h"
#include "ic_bond.h"
#include "DlgUiPrgEdt1.h"
#include "CIniRead.h"
//#include "DlgCam.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// DlgUiPrgEdt1 dialog
#define FLAG_CCD_ALG	0

extern ProgInfo_Blk ProgInfo;
extern DlgMainUiPrg *g_pPrgSel;
DlgUiPrgEdt1::DlgUiPrgEdt1(CWnd* pParent /*=NULL*/)
	: CDialogBasEx(DlgUiPrgEdt1::IDD, pParent)
{
	//{{AFX_DATA_INIT(DlgUiPrgEdt1)
	//}}AFX_DATA_INIT	int d_cur_pt_no;
	d_pt_no	=0;
	d_grp_no=0;
	d_pt_total	=0;
	d_grp_total	=0;

	d_x1 = 0;
	d_y1 = 0;
	d_flag1=0;
	d_x2 = 0;
	d_y2 = 0;
	d_flag2=0;
	d_x3 = 0;
	d_y3 = 0;
	d_flag3=0;

	d_grp_x1;
	d_grp_y1;
	d_grp_flag1=0;
	d_grp_x2;
	d_grp_y2;
	d_grp_flag2=0;
	d_grp_x3;
	d_grp_y3;
	d_grp_flag3=0;

	pMtrTabX=NULL;
	pMtrTabY=NULL;

	m_pProgData = NULL;

	m_bEnableCam = FALSE;

	m_nSub_Prog_ID =-1;	//默认没有子程式编号

	d_copy_multi_Cnt = 0;
	d_copy_pt_x1 = 0;
	d_copy_pt_y1 = 0;
	d_copy_pt_flg1 = 0;
	d_copy_pt_x2 = 0;
	d_copy_pt_y2 = 0;
	d_copy_pt_flg2 = 0;
}

DlgUiPrgEdt1::~DlgUiPrgEdt1()
{

}


void DlgUiPrgEdt1::DoDataExchange(CDataExchange* pDX)
{
	CDialogBasEx::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(DlgUiPrgEdt1)
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(DlgUiPrgEdt1, CDialogBasEx)
	//{{AFX_MSG_MAP(DlgUiPrgEdt1)
	ON_WM_PAINT()
	ON_WM_SHOWWINDOW()
	ON_BN_CLICKED(IDC_BTN_GET_ALG1, OnBtnGetAlg1)
	ON_BN_CLICKED(IDC_BTN_TO_ALG1, OnBtnToAlg1)
	ON_BN_CLICKED(IDC_BTN_TO_ALG2, OnBtnToAlg2)
	ON_BN_CLICKED(IDC_BTN_GET_ALG2, OnBtnGetAlg2)
	ON_BN_CLICKED(IDC_BTN_PRG_SET_PT1, OnBtnPrgSetPt1)
	ON_BN_CLICKED(IDC_BTN_PRG_TO_PT1, OnBtnPrgToPt1)
	ON_BN_CLICKED(IDC_BTN_PRG_SET_PT2, OnBtnPrgSetPt2)
	ON_BN_CLICKED(IDC_BTN_PRG_TO_PT2, OnBtnPrgToPt2)
	ON_BN_CLICKED(IDC_BTN_PRG_SET_PT3, OnBtnPrgSetPt3)
	ON_BN_CLICKED(IDC_BTN_PRG_TO_PT3, OnBtnPrgToPt3)
	ON_BN_CLICKED(IDC_BTN_PRG_RECT_CAL, OnBtnPrgRectCal)
	ON_BN_CLICKED(IDC_BTN_PRG_PT_ADD, OnBtnPrgPtAdd)
	ON_BN_CLICKED(IDC_BTN_PRADJ_ALG2, OnBtnPradjAlg2)
	ON_BN_CLICKED(IDC_BTN_PRADJ_ALG1, OnBtnPradjAlg1)
	ON_BN_CLICKED(IDC_BTN_PRG_PT_DEL, OnBtnPrgPtDel)
	ON_BN_CLICKED(IDC_BTN_GRP_ADD, OnBtnGrpAdd)
	ON_BN_CLICKED(IDC_BTN_PT_PREV, OnBtnPtPrev)
	ON_BN_CLICKED(IDC_BTN_PT_NEXT, OnBtnPtNext)
	ON_BN_CLICKED(IDC_BTN_PT_JMP, OnBtnPtJmp)
	ON_BN_CLICKED(IDC_BTN_PT_CHG, OnBtnPtChg)
	ON_BN_CLICKED(IDC_BTN_PRV_GRP, OnBtnPrvGrp)
	ON_BN_CLICKED(IDC_BTN_NXT_GRP, OnBtnNxtGrp)
	ON_BN_CLICKED(IDC_BTN_PRG_RECT_GRP_CAL, OnBtnPrgRectGrpCal)
	ON_BN_CLICKED(IDC_BTN_PRG_SET_GRP_PT1, OnBtnPrgSetGrpPt1)
	ON_BN_CLICKED(IDC_BTN_PRG_SET_GRP_PT2, OnBtnPrgSetGrpPt2)
	ON_BN_CLICKED(IDC_BTN_PRG_SET_GRP_PT3, OnBtnPrgSetGrpPt3)
	ON_BN_CLICKED(IDC_BTN_PRG_TO_GRP_PT1, OnBtnPrgToGrpPt1)
	ON_BN_CLICKED(IDC_BTN_PRG_TO_GRP_PT2, OnBtnPrgToGrpPt2)
	ON_BN_CLICKED(IDC_BTN_PRG_TO_GRP_PT3, OnBtnPrgToGrpPt3)
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDC_CHK_ENABLE_FD, &DlgUiPrgEdt1::OnBnClickedChkEnableFd)
	ON_BN_CLICKED(IDC_BTN_ADD_FD, &DlgUiPrgEdt1::OnBnClickedBtnAddFd)
	ON_BN_CLICKED(IDC_BTN_CHANGE_FD, &DlgUiPrgEdt1::OnBnClickedBtnChangeFd)
	ON_BN_CLICKED(IDC_BTN_DEL_FD, &DlgUiPrgEdt1::OnBnClickedBtnDelFd)
	ON_BN_CLICKED(IDC_BTN_PREP_FD, &DlgUiPrgEdt1::OnBnClickedBtnPrepFd)
	ON_BN_CLICKED(IDC_BTN_NEXT_FD, &DlgUiPrgEdt1::OnBnClickedBtnNextFd)
	ON_BN_CLICKED(IDC_BTN_GET_FD_XY, &DlgUiPrgEdt1::OnBnClickedBtnGetFdXy)
	ON_BN_CLICKED(IDC_BTN_ALG1PT_TP_EDT, &DlgUiPrgEdt1::OnBnClickedBtnAlg1ptTpEdt)
	ON_BN_CLICKED(IDC_BTN_ALG2PT_TP_EDT, &DlgUiPrgEdt1::OnBnClickedBtnAlg2ptTpEdt)
	ON_BN_CLICKED(IDC_BTN_PRPT_TP_EDT, &DlgUiPrgEdt1::OnBnClickedBtnPrptTpEdt)
	ON_BN_CLICKED(IDC_BTN_SRCH_PT, &DlgUiPrgEdt1::OnBnClickedBtnSrchPt)
	ON_BN_CLICKED(IDC_BTN_GRP_CHANGE, &DlgUiPrgEdt1::OnBnClickedBtnGrpChange)
	ON_BN_CLICKED(IDC_BTN_PT_COPY_SIG, &DlgUiPrgEdt1::OnBnClickedBtnPtCopySig)
	ON_BN_CLICKED(IDC_BTN_PT_COPY_MUL, &DlgUiPrgEdt1::OnBnClickedBtnPtCopyMul)
	ON_BN_CLICKED(IDC_BTN_COPY_GET_PT1, &DlgUiPrgEdt1::OnBnClickedBtnCopyGetPt1)
	ON_BN_CLICKED(IDC_BTN_COPY_GET_PT2, &DlgUiPrgEdt1::OnBnClickedBtnCopyGetPt2)
	ON_BN_CLICKED(IDC_BTN_COPY_MV_PT1, &DlgUiPrgEdt1::OnBnClickedBtnCopyMvPt1)
	ON_BN_CLICKED(IDC_BTN_COPY_MV_PT2, &DlgUiPrgEdt1::OnBnClickedBtnCopyMvPt2)
	ON_BN_CLICKED(IDC_BTN_CAL_PT, &DlgUiPrgEdt1::OnBnClickedBtnCalPt)
	ON_WM_DESTROY()
	ON_BN_CLICKED(IDC_BTN_GRP_DEL, &DlgUiPrgEdt1::OnBnClickedBtnGrpDel)

	ON_MESSAGE(WM_USER_END_EDIT, &DlgUiPrgEdt1::OnEndEdit)
	ON_BN_CLICKED(IDC_BTN_PRPT_TP_EDT2, &DlgUiPrgEdt1::OnBnClickedBtnPrptTpEdt2)
	ON_BN_CLICKED(IDC_BTN_SRCH_PT2, &DlgUiPrgEdt1::OnBnClickedBtnSrchPt2)
	ON_BN_CLICKED(IDC_BTN_CAL_PT2, &DlgUiPrgEdt1::OnBnClickedBtnCalPt2)
	ON_EN_CHANGE(IDC_EDIT_BD_OFF_X, &DlgUiPrgEdt1::OnEnChangeEditBdOffX)
	ON_EN_CHANGE(IDC_EDIT_BD_OFF_Y, &DlgUiPrgEdt1::OnEnChangeEditBdOffY)
	ON_EN_CHANGE(IDC_EDIT_DEL_LAST_NUM, &DlgUiPrgEdt1::OnEnChangeEditDelLastNum)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// DlgUiPrgEdt1 message handlers

BOOL DlgUiPrgEdt1::OnInitDialog() 
{
	CDialog::OnInitDialog();

	// TODO: Add extra initialization here
	m_EdtRows.SubclassDlgItem(IDC_EDIT_ROW,this);
	m_EdtCols.SubclassDlgItem(IDC_EDIT_COL,this);

	m_EdtBdGrpTotal.SubclassDlgItem(IDC_EDIT_BD_GRP_TOTAL,this);
	m_EdtBdPtTotal.SubclassDlgItem(IDC_EDIT_BD_PT_TOTAL,this);
	m_EditCur.SubclassDlgItem(IDC_EDIT_BD_PT_CUR,this);

	m_EdtGrpRows.SubclassDlgItem(IDC_EDIT_GRP_ROW,this);
	m_EdtGrpCols.SubclassDlgItem(IDC_EDIT_GRP_COL,this);	

	m_EditFdOffSetX.SubclassDlgItem(IDC_EDIT_FD_X_OFFSET,this);
	m_EditFdOffSetY.SubclassDlgItem(IDC_EDIT_FD_Y_OFFSET,this);

	m_EditBdOffX.SubclassDlgItem(IDC_EDIT_BD_OFF_X,this);
	m_EditBdOffY.SubclassDlgItem(IDC_EDIT_BD_OFF_Y,this);
	m_EditDelLastNum.SubclassDlgItem(IDC_EDIT_DEL_LAST_NUM,this);

	m_EditStart.SubclassDlgItem(IDC_EDIT_BD_PT_START,this);
	m_EditEnd.SubclassDlgItem(IDC_EDIT_BD_PT_END,this);
	m_EditCOPY_CNT.SubclassDlgItem(IDC_EDIT_COPY_CNT,this);

	m_EditCurGrp.SubclassDlgItem(IDC_EDIT_CUR_GRP,this);

	int nMax=100000,nMin=0,nVal=0;
	double dMax=100000.0,dMin=-100000.0,dVal=0.0;
	m_EdtRows.SetParams(nMax,nMin);
	m_EdtCols.SetParams(nMax,nMin);

	m_EdtBdGrpTotal.SetParams(nMax,nMin);
	m_EdtBdPtTotal.SetParams(nMax,nMin);
	m_EditCur.SetParams(nMax,nMin);

	m_EdtGrpRows.SetParams(nMax,nMin);
	m_EdtGrpCols.SetParams(nMax,nMin);	

	m_EditFdOffSetX.SetParams(dMax,dMin,_T("%.3f"));
	m_EditFdOffSetY.SetParams(dMax,dMin,_T("%.3f"));

	m_EditBdOffX.SetParams(nMax, -10000);
	m_EditBdOffY.SetParams(nMax, -10000);
	m_EditDelLastNum.SetParams(10000, 0);

	m_EditStart.SetParams(nMax,nMin);
	m_EditEnd.SetParams(nMax,nMin);
	m_EditCOPY_CNT.SetParams(nMax,nMin);

	m_EditCurGrp.SetParams(nMax,nMin);

	m_EdtRows.InitVal(nVal);
	m_EdtCols.InitVal(nVal);

	m_EdtBdGrpTotal.InitVal(nVal);
	m_EdtBdPtTotal.InitVal(nVal);
	m_EditCur.InitVal(nVal);

	m_EdtGrpRows.InitVal(nVal);
	m_EdtGrpCols.InitVal(nVal);	

	m_EditFdOffSetX.InitVal(dVal);
	m_EditFdOffSetY.InitVal(dVal);

	if (m_pProgData)
	{
		m_EditBdOffX.InitVal(m_pProgData->m_iBdOffX);
		m_EditBdOffY.InitVal(m_pProgData->m_iBdOffY);
		m_EditDelLastNum.InitVal(m_pProgData->m_iDelLastNum);
	}
	else
	{
		m_EditBdOffX.InitVal(0);
		m_EditBdOffY.InitVal(0);
		m_EditDelLastNum.InitVal(0);
	}

	m_EditStart.InitVal(nVal);
	m_EditEnd.InitVal(nVal);
	m_EditCOPY_CNT.InitVal(nVal);

	m_EditCurGrp.InitVal(nVal);

	m_VecBtnID.push_back(IDC_BTN_PRG_PT_ADD);	
	m_VecBtnID.push_back(IDC_BTN_PRG_PT_DEL);	
	m_VecBtnID.push_back(IDC_BTN_PRG_RECT_CAL);	

	m_VecBtnID.push_back(IDC_BTN_PRG_SET_PT1);	
	m_VecBtnID.push_back(IDC_BTN_PRG_TO_PT1);	
	m_VecBtnID.push_back(IDC_BTN_PRG_SET_PT2);	
	m_VecBtnID.push_back(IDC_BTN_PRG_TO_PT2);	
	m_VecBtnID.push_back(IDC_BTN_PRG_SET_PT3);	
	m_VecBtnID.push_back(IDC_BTN_PRG_TO_PT3);	

	m_VecBtnID.push_back(IDC_BTN_PT_PREV);	
	m_VecBtnID.push_back(IDC_BTN_PT_NEXT);	
	m_VecBtnID.push_back(IDC_BTN_PT_JMP);	
	m_VecBtnID.push_back(IDC_BTN_PT_CHG);	

	m_VecBtnID.push_back(IDC_BTN_PRG_RECT_GRP_CAL);	
	m_VecBtnID.push_back(IDC_BTN_PRG_SET_GRP_PT1);	
	m_VecBtnID.push_back(IDC_BTN_PRG_TO_GRP_PT1);	
	m_VecBtnID.push_back(IDC_BTN_PRG_SET_GRP_PT2);	
	m_VecBtnID.push_back(IDC_BTN_PRG_TO_GRP_PT2);	
	m_VecBtnID.push_back(IDC_BTN_PRG_SET_GRP_PT3);	
	m_VecBtnID.push_back(IDC_BTN_PRG_TO_GRP_PT3);	

	m_VecBtnID.push_back(IDC_BTN_GRP_ADD);	
	m_VecBtnID.push_back(IDC_BTN_GRP_DEL);	
	m_VecBtnID.push_back(IDC_BTN_GRP_CHANGE);	
	m_VecBtnID.push_back(IDC_BTN_PRV_GRP);	
	m_VecBtnID.push_back(IDC_BTN_NXT_GRP);	

	m_VecBtnID.push_back(IDC_BTN_GET_ALG1);	
	m_VecBtnID.push_back(IDC_BTN_GET_ALG2);	
	m_VecBtnID.push_back(IDC_BTN_ALG1PT_TP_EDT);	
	m_VecBtnID.push_back(IDC_BTN_ALG2PT_TP_EDT);	
	m_VecBtnID.push_back(IDC_BTN_TO_ALG1);	
	m_VecBtnID.push_back(IDC_BTN_TO_ALG2);	
	m_VecBtnID.push_back(IDC_BTN_PRADJ_ALG1);	
	m_VecBtnID.push_back(IDC_BTN_PRADJ_ALG2);

	m_VecBtnID.push_back(IDC_BTN_PRPT_TP_EDT);	
	m_VecBtnID.push_back(IDC_BTN_SRCH_PT);	
	m_VecBtnID.push_back(IDC_BTN_CAL_PT);
	m_VecBtnID.push_back(IDC_BTN_PRPT_TP_EDT2);	
	m_VecBtnID.push_back(IDC_BTN_SRCH_PT2);	
	m_VecBtnID.push_back(IDC_BTN_CAL_PT2);	

	m_VecBtnID.push_back(IDC_BTN_ADD_FD);	
	m_VecBtnID.push_back(IDC_BTN_CHANGE_FD);	
	m_VecBtnID.push_back(IDC_BTN_DEL_FD);	
	m_VecBtnID.push_back(IDC_BTN_PREP_FD);	
	m_VecBtnID.push_back(IDC_BTN_NEXT_FD);	
	m_VecBtnID.push_back(IDC_BTN_GET_FD_XY);

	m_VecBtnID.push_back(IDC_BTN_PT_COPY_SIG);	
	m_VecBtnID.push_back(IDC_BTN_COPY_GET_PT1);	
	m_VecBtnID.push_back(IDC_BTN_COPY_MV_PT1);	
	m_VecBtnID.push_back(IDC_BTN_COPY_GET_PT2);	
	m_VecBtnID.push_back(IDC_BTN_COPY_MV_PT2);	
	m_VecBtnID.push_back(IDC_BTN_PT_COPY_MUL);	

	m_iMaxBtn = m_VecBtnID.size();
	m_pAllBtn= new CButtonEx[m_iMaxBtn];
	for (int i=0;i<m_iMaxBtn;i++)
	{
		m_pAllBtn[i].SubclassDlgItem(m_VecBtnID[i],this);
	}
	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}

void DlgUiPrgEdt1::OnPaint() 
{
	CPaintDC dc(this); // device context for painting

	// TODO: Add your message handler code here

	// Do not call CDialog::OnPaint() for painting messages
}

void DlgUiPrgEdt1::ForceOnShow()
{
	GetDlgItem(IDC_STATIC_RLT)->SetWindowText("");
	SetPrgIDName();
	m_EdtRows.InitVal(m_pProgData->GetRow());
	m_EdtCols.InitVal(m_pProgData->GetCol());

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

	m_EdtGrpRows.InitVal(m_pProgData->m_GrpRow);
	m_EdtGrpCols.InitVal(m_pProgData->m_GrpCol);

	d_grp_x1 = m_pProgData->m_GrpPos[0].x;
	d_grp_y1 = m_pProgData->m_GrpPos[0].y;
	d_grp_x2 = m_pProgData->m_GrpPos[1].x;
	d_grp_y2 = m_pProgData->m_GrpPos[1].y;
	d_grp_x3 = m_pProgData->m_GrpPos[2].x;
	d_grp_y3 = m_pProgData->m_GrpPos[2].y;

	m_EditBdOffX.InitVal(m_pProgData->m_iBdOffX);
	m_EditBdOffY.InitVal(m_pProgData->m_iBdOffY);
	m_EditDelLastNum.InitVal(m_pProgData->m_iDelLastNum);

	m_EditCurGrp.InitVal(d_grp_no);


	//if ( m_pProgData == &g_ProgDataBd)
	//{
	GetDlgItem(IDC_CHK_ENABLE_FD)->ShowWindow(TRUE);
	RefreshFd();
	ShowOffMdu(TRUE);
	//	}
	//else
	//{
	//	GetDlgItem(IDC_CHK_ENABLE_FD)->ShowWindow(FALSE);
	//	ShowFd(FALSE);

	//	ShowOffMdu(FALSE);
	//}


	if (PRO_WH1 == m_nSub_Prog_ID || PRO_WH2 == m_nSub_Prog_ID )
	{
		EnableAlg(TRUE);
	}
	else
	{
		EnableAlg(FALSE);
	}
}

void DlgUiPrgEdt1::SaveUIToData()
{
	m_pProgData->m_iBdOffX = m_EditBdOffX.GetNval();
	m_pProgData->m_iBdOffY = m_EditBdOffY.GetNval();
	m_pProgData->m_iDelLastNum = m_EditDelLastNum.GetNval();
}

void DlgUiPrgEdt1::OnShowWindow(BOOL bShow, UINT nStatus) 
{
	CDialog::OnShowWindow(bShow, nStatus);
	if (bShow)
	{
		ForceOnShow();
		Update_UI();
	}
	else
	{
		//SaveUIToData();
	}

	// TODO: Add your message handler code here
	return;  
}

void DlgUiPrgEdt1::OnBtnPrgPtAdd() 
{
	if(!CheckGroupInit())
		return;


	pposx = GetPos_X();
	pposy = GetPos_Y();

	if(d_pt_no==0)
		m_pProgData->AddPos(pposx, pposy);
	else
		m_pProgData->AddPos(d_pt_no, pposx, pposy);
	d_pt_no++;

	UpdatePrgInfo();

}

void DlgUiPrgEdt1::OnBtnPrgPtDel() 
{
	if(!CheckGroupInit())
		return;

	if(d_pt_no==0)
	{
		AfxMessageBox("当前固晶点为0，请先选择有效固晶点");
		return;
	}
	m_pProgData->DelPos(d_pt_no);
	d_pt_no--;
	if(d_pt_no==0)
	{
		if(m_pProgData->GetPosTotal()>0)
			d_pt_no = 1;//如果没有删完，则始终是最前一个作为当前点
	}

	UpdatePrgInfo();

	if(d_pt_no>0)
	{
		int x, y;
		m_pProgData->GetPos(1, d_pt_no, x ,y);
		WhTableMove(x, y);
	}
}


void DlgUiPrgEdt1::OnBtnPrgSetPt1() 
{
	d_x1 = GetPos_X();
	d_y1 = GetPos_Y();
	d_flag1 = 1;
	Pos_Blk blk;
	blk.x = d_x1;
	blk.y = d_y1;
	m_pProgData->SetRectPoint(0,blk);

	int pposx = GetPos_X();
	int pposy = GetPos_Y();

	if(m_pProgData->GetGroupTotal()==0)
	{
		m_pProgData->AddGroup(pposx, pposy);
		g_Log.LogShow("if %d %d",pposy,pposx);
	}
	else
	{
		if (PRO_WH1 == m_nSub_Prog_ID || PRO_WH2 == m_nSub_Prog_ID )
		{
			//固晶使用，不允许修改该坐标
			m_pProgData->SetAlg1(1, pposx, pposy);
			g_Log.LogShow("else %d %d",pposy,pposx);
		}
	}
}

void DlgUiPrgEdt1::OnBtnPrgToPt1() 
{
	WhTableMove(d_x1, d_y1);
}

void DlgUiPrgEdt1::OnBtnPrgSetPt2() 
{
	d_x2 = GetPos_X();
	d_y2 = GetPos_Y();
	d_flag2 = 1;
	Pos_Blk blk;
	blk.x = d_x2;
	blk.y = d_y2;
	m_pProgData->SetRectPoint(1,blk);
}

void DlgUiPrgEdt1::OnBtnPrgToPt2() 
{
	WhTableMove(d_x2, d_y2);
}

void DlgUiPrgEdt1::OnBtnPrgSetPt3() 
{
	d_x3 = GetPos_X();
	d_y3 = GetPos_Y();
	d_flag3 = 1;
	Pos_Blk blk;
	blk.x = d_x3;
	blk.y = d_y3;
	m_pProgData->SetRectPoint(2,blk);
}

void DlgUiPrgEdt1::OnBtnPrgToPt3() 
{
	WhTableMove(d_x3, d_y3);
}

void DlgUiPrgEdt1::OnBtnPrgRectCal() 
{
	int pposx = GetPos_X();
	int pposy = GetPos_Y();

	if(m_pProgData != &g_ProgDataBd)
	{
		if(m_pProgData->GetGroupTotal()==0)
		{
			m_pProgData->AddGroup(pposx, pposy);
			g_Log.LogShow("if %d %d",pposy,pposx);
		}
		else
		{
			//固晶使用，不允许修改该坐标
			m_pProgData->SetAlg1(1, pposx, pposy);
			g_Log.LogShow("else %d %d",pposy,pposx);
		}
	}

	int a=m_EdtRows.GetNval();
	int b=m_EdtCols.GetNval();
	m_pProgData->SetRow(a);
	m_pProgData->SetCol(b);

	m_pProgData->EmptyPt();	


	if(m_EdtRows.GetNval()==1 && m_EdtCols.GetNval()==1)
	{
		AfxMessageBox("请正确设置行与列的值！");
		return;
	}

	if(!(d_flag1 && d_flag2 && d_flag3))
	{
		AfxMessageBox("请先设置三点参数");
		return;
	}
	int row_dx, row_dy, col_dx, col_dy;
	int rows = m_EdtRows.GetNval();
	int cols = m_EdtCols.GetNval();
	if(cols==1)//一二点确定行的方向
	{
		row_dx = 0;
		row_dy = 0;
	}
	else
	{
		row_dx = (d_x2-d_x1)/(cols-1);
		row_dy = (d_y2-d_y1)/(cols-1);
	}
	if(rows==1)//一三点确定列的方向
	{
		col_dx = 0;
		col_dy = 0;
	}
	else
	{
		col_dx = (d_x3-d_x1)/(rows-1);
		col_dy = (d_y3-d_y1)/(rows-1);
	}

	{
		d_pt_no = m_pProgData->GetPosTotal()+1;
		int x, y;
		x = d_x1;
		y = d_y1;
		int i,j;
		for(i=0; i<rows; i++)
		{
			m_pProgData->AddPos(x, y);
			if(i%2 == 0)//单行按秩序进行增加
			{
				for(j=1; j<cols; j++)
				{
					x += row_dx;
					y += row_dy;
					m_pProgData->AddPos(x, y);
				}
			}
			else//双行反过来增加
			{
				for(j=1; j<cols; j++)
				{
					x -= row_dx;
					y -= row_dy;
					m_pProgData->AddPos(x, y);
				}
			}
			//一行结束跳到下一行
			x += col_dx;
			y += col_dy;
		}

		UpdatePrgInfo();
	}

}


void DlgUiPrgEdt1::OnBtnPtPrev() 
{	
	if (!d_run.Get_AllReadOk())
		return;
	WaitStop_X();
	WaitStop_Y();

	if (d_grp_no>m_pProgData->GetGroupTotal() || d_grp_no<=0)
	{
		return;
	}
	d_pt_no--;
	if(d_pt_no<1)
		d_pt_no = 1;

	int x, y;

	m_pProgData->GetPos(d_grp_no, d_pt_no, x, y);

	m_EditCur.InitVal(d_pt_no);
	UpdatePrgInfo();

	g_Log.LogShow("当前坐标：x = %d,y = %d",x,y);
	WhTableMove(x, y);
}

void DlgUiPrgEdt1::OnBtnPtNext() 
{
	if (!d_run.Get_AllReadOk())
		return;
	WaitStop_X();
	WaitStop_Y();

	int x, y;
	{
		if (d_grp_no>m_pProgData->GetGroupTotal() || d_grp_no<=0)
		{
			return;
		}
		d_pt_no++;
		if(d_pt_no> m_pProgData->GetPosTotal())
			d_pt_no = m_pProgData->GetPosTotal();


		m_pProgData->GetPos(d_grp_no, d_pt_no, x, y);
	}


	m_EditCur.InitVal(d_pt_no);
	g_Log.LogShow("当前坐标：x = %d,y = %d",x,y);
	WhTableMove(x, y);
}

void DlgUiPrgEdt1::OnBtnPtJmp() 
{
	if (!d_run.Get_AllReadOk())
		return;
	d_pt_no = m_EditCur.GetNval();

	WaitStop_X();
	WaitStop_Y();

	int x, y;

	if (d_grp_no>m_pProgData->GetGroupTotal() || d_grp_no<=0)
	{
		return;
	}

	if(d_pt_no>=m_pProgData->GetPosTotal())
		return;

	if(d_pt_no<1)
		return;

	m_pProgData->GetPos(d_grp_no, d_pt_no, x, y);
	WhTableMove(x, y);



}

void DlgUiPrgEdt1::OnBtnPtChg() 
{
	if(!CheckGroupInit())
		return;
	
	{
		if(d_pt_no==0)
		{
			AfxMessageBox("当前固晶点为0，请先选择有效固晶点");
			return;
		}

		if (d_pt_no>m_pProgData->GetPosTotal())
		{
			return;
		}

		if (d_grp_no!=1)
		{
			AfxMessageBox("只能修改第一组群的点坐标位置数据");
			return;
		}

		m_pProgData->SetPos(d_pt_no, GetPos_X(), GetPos_Y());
	}
}

void DlgUiPrgEdt1::OnBtnPrgSetGrpPt1() 
{
	d_grp_flag1 = 1;
	d_grp_x1 = GetPos_X();
	d_grp_y1 = GetPos_Y();

	//SetTmpDataPt(11,d_grp_x1,d_grp_y1);

	//m_BtnPrgToGrpPt1.EnableWindow(TRUE);

	m_pProgData->m_GrpPos[0].x = d_grp_x1;
	m_pProgData->m_GrpPos[0].y = d_grp_y1;


}

void DlgUiPrgEdt1::OnBtnPrgSetGrpPt2() 
{
	d_grp_flag2 = 1;
	d_grp_x2 = GetPos_X();
	d_grp_y2 = GetPos_Y();

	m_pProgData->m_GrpPos[1].x = d_grp_x2;
	m_pProgData->m_GrpPos[1].y = d_grp_y2;
}

void DlgUiPrgEdt1::OnBtnPrgSetGrpPt3() 
{
	d_grp_flag3 = 1;
	d_grp_x3 = GetPos_X();
	d_grp_y3 = GetPos_Y();
	m_pProgData->m_GrpPos[2].x = d_grp_x3;
	m_pProgData->m_GrpPos[2].y = d_grp_y3;

}

void DlgUiPrgEdt1::OnBtnPrgToGrpPt1() 
{
	WhTableMove(d_grp_x1, d_grp_y1);
}

void DlgUiPrgEdt1::OnBtnPrgToGrpPt2() 
{
	WhTableMove(d_grp_x2, d_grp_y2);
}

void DlgUiPrgEdt1::OnBtnPrgToGrpPt3() 
{
	WhTableMove(d_grp_x3, d_grp_y3);
}

void DlgUiPrgEdt1::OnBtnPrgRectGrpCal() 
{
	if (!m_pProgData)
	{
		return;
	}

	if (m_pProgData->GetPosTotal()<=0)
	{
		return;
	}

	int a=m_EdtGrpRows.GetNval();
	int b=m_EdtGrpCols.GetNval();

	m_pProgData->m_GrpRow = a;
	m_pProgData->m_GrpCol = b;

	if(m_EdtGrpRows.GetNval()==1 && m_EdtGrpCols.GetNval()==1)
	{
		AfxMessageBox("请正确设置行与列的值！");
		return;
	}

	if(!(d_grp_flag1 && d_grp_flag2 && d_grp_flag3))
	{
		AfxMessageBox("请先设置组群三点参数");
		return;
	}

	int row_grp_dx=0, row_grp_dy=0, col_grp_dx=0, col_grp_dy=0;
	int rows = m_EdtGrpRows.GetNval();
	int cols = m_EdtGrpCols.GetNval();
	if(cols==1)//一二点确定行的方向
	{
		row_grp_dx = 0;
		row_grp_dy = 0;
	}
	else
	{
		row_grp_dx = (d_grp_x2-d_grp_x1)/(cols-1);
		row_grp_dy = (d_grp_y2-d_grp_y1)/(cols-1);
	}

	if(rows==1)//一三点确定列的方向
	{
		col_grp_dx = 0;
		col_grp_dy = 0;
	}
	else
	{
		col_grp_dx = (d_grp_x3-d_grp_x1)/(rows-1);
		col_grp_dy = (d_grp_y3-d_grp_y1)/(rows-1);
	}


	int omit = 0;
	int d_cur_no=0;
	//如果当前只有一个组群，则认为组群计算是以第一个组群作为基准的
	if(m_pProgData->GetGroupTotal()==1)
	{
		omit = 1;
		d_cur_no = 1;
	}
	else
	{
		d_cur_no = m_pProgData->GetGroupTotal()+1;
	}
	//删除所有组群
	for (int i= m_pProgData->GetGroupTotal();i>0;--i)
	{
		m_pProgData->DelGroup(i);
	}
	int x, y;
	x = d_grp_x1;
	y = d_grp_y1;

	int i,j;

	for(i=0; i<rows; i++)
	{
		if(omit==1)//第一个点可能会被忽略
		{
			omit = 2;
			m_pProgData->AddGroup(x, y);
		}

		for(j=0; j<cols; j++)
		{

			if (i%2==0)
			{
				x = d_grp_x1 + row_grp_dx*j+col_grp_dx*i;
				y = d_grp_y1 + row_grp_dy*j+col_grp_dy*i;
			}
			else
			{
				x = d_grp_x1 + row_grp_dx*(cols-j-1)+col_grp_dx*i;
				y = d_grp_y1 + row_grp_dy*(cols-j-1)+col_grp_dy*i;
			}

			if (omit == 2)
			{
				omit=0;
			}
			else
			{
				m_pProgData->AddGroup(x, y);

			}
		}


	}
	d_grp_no = m_pProgData->GetGroupTotal();
	UpdatePrgInfo();
}


void DlgUiPrgEdt1::OnBtnGrpAdd() 
{
	if(!CheckGroupInit())
		return;

	UpdatePrgInfo();
	if(d_grp_no==0)
	{
		AfxMessageBox("当前组群为0，请先选择有效组群");
		return;
	}
	m_pProgData->AddGroup(d_grp_no, GetPos_X(), GetPos_Y());
	d_grp_no++;
	UpdatePrgInfo();
}

void DlgUiPrgEdt1::OnBnClickedBtnGrpDel()
{
	if(!CheckGroupInit())
		return;

	if (m_pProgData->GetGroupTotal()<=0)
	{
		return;
	}

	{
		if(d_grp_no==0)
		{
			AfxMessageBox("当前组群为0，请先选择有效组群");
			return;
		}
		if(d_grp_no==1)
		{
			AfxMessageBox("第一组群不能删除");
			return;
		}
		m_pProgData->DelGroup(d_grp_no);
		d_grp_no--;

		UpdatePrgInfo();

		int x, y;
		m_pProgData->GetAlg1(d_grp_no, x ,y);
		WhTableMove(x, y);
	}
}


void DlgUiPrgEdt1::OnBtnGrpChange() 
{
	if(!CheckGroupInit())
		return;


	if(d_grp_no==0)
	{
		AfxMessageBox("当前组群为0，请先选择有效组群");
		return;
	}
	if(d_grp_no==1)
	{
		AfxMessageBox("第一组群请在编辑对点界面修改");
		return;
	}
	m_pProgData->SetAlg1(d_grp_no, GetPos_X(), GetPos_Y());
	g_Log.LogShow("x坐标：%d,y坐标：%d",GetPos_X(),GetPos_Y());
}

void DlgUiPrgEdt1::OnBnClickedBtnGrpChange()
{
	if (!d_run.Get_AllReadOk())
	{
		return;
	}

	if (m_pProgData==NULL)
	{
		return;
	}

	WaitStop_X();
	WaitStop_Y();
	{
		if(d_grp_no>m_pProgData->GetGroupTotal())
			return;
		if (d_grp_no<=0)
		{
			return;
		}

		int posX = GetPos_X();
		int posY = GetPos_Y();
		this->m_pProgData->Set_Modify_GrpAlg1(d_grp_no,posX,posY);
	}

}

void DlgUiPrgEdt1::OnBtnPrvGrp() 
{
	if (!d_run.Get_AllReadOk())
		return;
	WaitStop_X();
	WaitStop_Y();

	if(d_grp_no<2)
		return;

	d_grp_no--;
	int x, y;

	UpdatePrgInfo();
	if(d_grp_no==0)//group
	{
		m_pProgData->GetAlg1(d_grp_no, x, y);
	}
	else
	{
		m_pProgData->GetAlg1(d_grp_no, x, y);
	}
	//m_EdtRevGrpCur.InitVal(d_grp_no);
	g_Log.LogShow("当前坐标：x = %d,y = %d",x,y);
	WhTableMove(x, y);
}

void DlgUiPrgEdt1::OnBtnNxtGrp() 
{
	if (!d_run.Get_AllReadOk())
		return;
	WaitStop_X();
	WaitStop_Y();

	int x, y;

	{
		if(d_grp_no>=m_pProgData->GetGroupTotal())
			return;
		d_grp_no++;
		m_pProgData->GetAlg1(d_grp_no, x, y);
	}

	//	m_EditCur.InitVal(d_cur_no);
	UpdatePrgInfo();
	g_Log.LogShow("当前坐标：x = %d,y = %d",x,y);
	WhTableMove(x, y);
}



void DlgUiPrgEdt1::OnBtnGetAlg1() 
{
	if(IDNO==MessageBox("请确认是否重新设置对点1的位置？", "提示", MB_YESNO | MB_ICONQUESTION)) return;

	int pposx = GetPos_X();
	int pposy = GetPos_Y();

	if(m_pProgData->GetGroupTotal()==0){
		m_pProgData->AddGroup(pposx, pposy);
		g_Log.LogShow("%d %d",pposy,pposx);
	}
	else{
		m_pProgData->SetAlg1(1, pposx, pposy);
		g_Log.LogShow("%d %d",pposy,pposx);
	}
}

void DlgUiPrgEdt1::OnBtnToAlg1() 
{
	if (!d_run.Get_AllReadOk())
		return;
	if (m_pProgData->GetGroupTotal() == 0)
	{
		MessageBox("请先选择或设置一个有效的程式!");
		return;
	}

	WaitStop_X();
	WaitStop_Y();

	int x, y;

	m_pProgData->GetAlg1(1, x, y);

	MoveAbs_X(x);
	MoveAbs_Y(y);
	Sleep(100);

	WaitStop_X();
	WaitStop_Y();

	UpdatePrgInfo();
}

void DlgUiPrgEdt1::OnBtnToAlg2() 
{
	if (!d_run.Get_AllReadOk())
		return;
	if (m_pProgData->GetGroupTotal() == 0)
	{
		MessageBox("请先选择或设置一个有效的程式!");
		return;
	}

	WaitStop_X();
	WaitStop_Y();


	int x, y;

	m_pProgData->GetAlg2(1, x, y);

	MoveAbs_X(x);
	MoveAbs_Y(y);

	WaitStop_X();
	WaitStop_Y();

	Sleep(100);

	UpdatePrgInfo();
}

void DlgUiPrgEdt1::OnBtnGetAlg2() 
{
	if(m_pProgData->GetGroupTotal()==0)
	{
		AfxMessageBox("请先设置第一个对点");
		return;
	}

	if(IDNO==MessageBox("请确认是否重新设置对点2的位置？","提示", MB_YESNO | MB_ICONQUESTION)) return;

	//...set pr for alg2...???
	int x1, y1, x2, y2;
	m_pProgData->GetAlg1(1, x1, y1);

	x2 = GetPos_X();
	y2 = GetPos_Y();

	m_pProgData->SetAlg2(1, x2, y2);
	m_pProgData->SetBaseAlg(x1, y1, x2, y2);


	m_pProgData->Save();
}

void DlgUiPrgEdt1::OnBtnPradjAlg1() 
{
	if (!d_run.Get_AllReadOk()) return;
	m_prid = ePR_ALG1;
	if (m_nSub_Prog_ID == PRO_WH1 || m_nSub_Prog_ID == PRO_WH2)
	{
		gDlgMainBondWnd->m_pImageView[m_ccdid].SetID(m_ccdid, m_prid);
	}

	g_Ins.DoSerach(m_ccdid,m_prid);
	double score,x,y,angle,time;
	g_Ins.GetResult(m_ccdid,m_prid,&score,&x,&y,&angle,&time);
	g_Log.LogShow2("识别分数=%.1f,偏移 x = %.2f, y = %.2f\n",score,x,y);
	CString str;
	if (score < g_Ins.GetPara(m_ccdid,m_prid,eSCORE) && score < 1)
	{
		g_Log.LogShow2("模型搜索失败");
		return;
	}
	if (pMtrTabX && pMtrTabY)
	{
		double xpos = pMtrTabX->GetPosMm();
		double ypos = pMtrTabY->GetPosMm();
		g_Log.LogShow2("当前位置 xpos = %.6f, ypos = %.6f\n",xpos,ypos);

		double ratex = g_Ins.GetParaF(m_ccdid, eCAL_RESULT_RX);
		double ratey = g_Ins.GetParaF(m_ccdid, eCAL_RESULT_RY);
		g_Log.LogShow2("比列 ratex = %.6f, ratey = %.6f\n",ratex,ratey);
		double rateXDir = g_Ins.GetParaF(m_ccdid,  eCAL_RX_DIR) > 0 ? 1.0:-1.0;
		double rateYDir = g_Ins.GetParaF(m_ccdid, eCAL_RY_DIR) > 0 ? 1.0:-1.0;
		g_Log.LogShow2("方向 x = %.6f,  y = %.6f\n",rateXDir,rateYDir);
		if (ratex < 0.000001 || ratey < 0.000001)
		{
			g_Log.LogShow2("请先做好标定，再定位!");
			return;
		}

		double xx = x*ratex*rateXDir + xpos;
		double yy = y*ratey*rateYDir + ypos;

		g_Log.LogShow2("计算位置 xx = %.6f, yy = %.6f\n",x*ratex*rateXDir,y*ratey*rateYDir);

		pMtrTabX->MoveAbsMm(xx);
		pMtrTabY->MoveAbsMm(yy);
		pMtrTabX->WaitStop();
		pMtrTabY->WaitStop();

	}
}

void DlgUiPrgEdt1::OnBtnPradjAlg2() 
{
	if (!d_run.Get_AllReadOk()) return;
	m_prid = ePR_ALG2;

	gDlgMainBondWnd->m_pImageView[m_ccdid].SetID(m_ccdid, m_prid);
	

	g_Ins.DoSerach(m_ccdid,m_prid);
	double score,x,y,angle,time;
	g_Ins.GetResult(m_ccdid,m_prid,&score,&x,&y,&angle,&time);
	g_Log.LogShow2("识别分数=%.1f,偏移 x = %.2f, y = %.2f\n",score,x,y);
	CString str;
	if (score < g_Ins.GetPara(m_ccdid,m_prid,eSCORE) && score < 1)
	{
		g_Log.LogShow2("模型搜索失败");
		return;
	}
	if (pMtrTabX && pMtrTabY)
	{
		double xpos = pMtrTabX->GetPosMm();
		double ypos = pMtrTabY->GetPosMm();
		g_Log.LogShow2("当前位置 xpos = %.6f, ypos = %.6f\n",xpos,ypos);

		double ratex = g_Ins.GetParaF(m_ccdid, eCAL_RESULT_RX);
		double ratey = g_Ins.GetParaF(m_ccdid, eCAL_RESULT_RY);
		g_Log.LogShow2("比列 ratex = %.6f, ratey = %.6f\n",ratex,ratey);
		double rateXDir = g_Ins.GetParaF(m_ccdid,  eCAL_RX_DIR) > 0 ? 1.0:-1.0;
		double rateYDir = g_Ins.GetParaF(m_ccdid, eCAL_RY_DIR) > 0 ? 1.0:-1.0;
		g_Log.LogShow2("方向 x = %.6f,  y = %.6f\n",rateXDir,rateYDir);
		if (ratex < 0.000001 || ratey < 0.000001)
		{
			g_Log.LogShow2("请先做好标定，再定位!");
			return;
		}

		double xx = x*ratex*rateXDir + xpos;
		double yy = y*ratey*rateYDir + ypos;

		g_Log.LogShow2("计算位置 xx = %.6f, yy = %.6f\n",x*ratex*rateXDir,y*ratey*rateYDir);

		pMtrTabX->MoveAbsMm(xx);
		pMtrTabY->MoveAbsMm(yy);
		pMtrTabX->WaitStop();
		pMtrTabY->WaitStop();

	}
}

void DlgUiPrgEdt1::OnBnClickedBtnAlg1ptTpEdt()
{
	if (!d_run.Get_AllReadOk()) return;
	if (PRO_WH1 == m_nSub_Prog_ID) //BD
	{
		g_AllFlag.m_bRunFlag = TRUE;
		Sleep(100);
		g_Ins.ShowDlg(m_ccdid,ePR_ALG1,pMtrTabX,pMtrTabY,NULL,d_run.pwm_BdLight);
		g_AllFlag.m_bRunFlag = FALSE;
	}
	else if (PRO_WH2 == m_nSub_Prog_ID) //BD
	{
		g_AllFlag.m_bRunFlag = TRUE;
		Sleep(100);
		g_Ins.ShowDlg(m_ccdid, ePR_ALG1, pMtrTabX, pMtrTabY, NULL, d_run.pwm_BdLight_B);
		g_AllFlag.m_bRunFlag = FALSE;
	}
	else if (PRO_EP1 == m_nSub_Prog_ID )// 点胶
	{
		d_run.EpzMvSafePos();
		d_run.EpxyMoveToBasePos();
		g_AllFlag.m_bRunFlag = TRUE;
		Sleep(100);
		g_Ins.ShowDlg(eCCD_EP1,ePR_ALG1,d_run.pMtrEpTabX,d_run.pMtrEpTabY,NULL,d_run.pwm_EpLight1);
		g_AllFlag.m_bRunFlag = FALSE;
	}
	else
	{
		//....
	}
}

void DlgUiPrgEdt1::OnBnClickedBtnAlg2ptTpEdt()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.EpzMvSafePos();
	d_run.EpxyMoveToBasePos();
	if (PRO_WH1 == m_nSub_Prog_ID) //BD
	{
		g_AllFlag.m_bRunFlag = TRUE;
		Sleep(100);
		g_Ins.ShowDlg(eCCD_WH1,ePR_ALG2,pMtrTabX,pMtrTabY,NULL,d_run.pwm_BdLight);
		g_AllFlag.m_bRunFlag = FALSE;
	}
	else if (PRO_WH2 == m_nSub_Prog_ID) //BD
	{
		g_AllFlag.m_bRunFlag = TRUE;
		Sleep(100);
		g_Ins.ShowDlg(eCCD_WH2, ePR_ALG2, pMtrTabX, pMtrTabY, NULL, d_run.pwm_BdLight_B);
		g_AllFlag.m_bRunFlag = FALSE;
	}
	else if (PRO_EP1 == m_nSub_Prog_ID )// 点胶
	{
		g_AllFlag.m_bRunFlag = TRUE;
		Sleep(100);
		g_Ins.ShowDlg(eCCD_EP1,ePR_ALG2,d_run.pMtrEpTabX,d_run.pMtrEpTabY,NULL,d_run.pwm_EpLight1);
		g_AllFlag.m_bRunFlag = FALSE;
	}
	else
	{
		//....
	}
}


void DlgUiPrgEdt1::OnBnClickedBtnPrptTpEdt()
{
	//if (!d_run.Get_AllReadOk()) return;
	if (PRO_WH1 == m_nSub_Prog_ID) //BD
	{
		g_AllFlag.m_bRunFlag = TRUE;
		Sleep(100);
		g_Ins.ShowDlg(eCCD_WH1,ePR_PT,pMtrTabX,pMtrTabY,NULL,d_run.pwm_BdLight);
		g_AllFlag.m_bRunFlag = FALSE;
	}
	else if (PRO_WH2 == m_nSub_Prog_ID) //BD
	{
		g_AllFlag.m_bRunFlag = TRUE;
		Sleep(100);
		g_Ins.ShowDlg(eCCD_WH2, ePR_PT, pMtrTabX, pMtrTabY, NULL, d_run.pwm_BdLight_B);
		g_AllFlag.m_bRunFlag = FALSE;
	}
	else if (PRO_EP1 == m_nSub_Prog_ID )// 点胶
	{
		d_run.EpzMvSafePos();
		d_run.EpxyMoveToBasePos();

		g_AllFlag.m_bRunFlag = TRUE;
		Sleep(100);
		//g_Ins.SetEpMtr(d_run.pMtrEPX1,d_run.pMtrEPY1,NULL,NULL);
		g_Ins.ShowDlg(eCCD_EP1,ePR_PT,d_run.pMtrEpTabX,d_run.pMtrEpTabY, d_run.pMtrEPZ1,d_run.pwm_EpLight1);
		g_AllFlag.m_bRunFlag = FALSE;
	}
	else
	{
		//...
	}
}

void DlgUiPrgEdt1::OnBnClickedBtnSrchPt()
{
	m_prid = ePR_PT;
	if (m_nSub_Prog_ID == PRO_WH1 || m_nSub_Prog_ID == PRO_WH2)
	{
		gDlgMainBondWnd->m_pImageView[m_ccdid].SetID(m_ccdid, m_prid);
	}
	else if (PRO_EP1 == m_nSub_Prog_ID )// 点胶
	{
		//gDlgMainBondWnd->m_pImageView[m_ccdid].SetID(m_ccdid, m_prid);
	}
	else
	{
		//...
	}
	g_Ins.DoSerach(m_ccdid,m_prid);
	double score,x,y,angle,time;
	g_Ins.GetResult(m_ccdid,m_prid,&score,&x,&y,&angle,&time);
	g_Log.LogShow2("识别分数=%.1f,偏移 x = %.2f, y = %.2f\n",score,x,y);
	CString str;
	if (score < g_Ins.GetPara(m_ccdid,m_prid,eSCORE) && score < 1)
	{
		g_Log.LogShow2("模型搜索失败");
		return;
	}
}

void DlgUiPrgEdt1::OnBnClickedBtnCalPt()
{
	if (!d_run.Get_AllReadOk()) return;
	m_prid = ePR_PT;
	if (m_nSub_Prog_ID == PRO_WH1 || m_nSub_Prog_ID == PRO_WH2)
	{
		gDlgMainBondWnd->m_pImageView[m_ccdid].SetID(m_ccdid, m_prid);
	}
	else if (PRO_EP1 == m_nSub_Prog_ID )// 点胶
	{
		gDlgMainBondWnd->m_pImageView[m_ccdid].SetID(m_ccdid, m_prid);
	}
	else
	{
		//...
	}

	g_Ins.DoSerach(m_ccdid,m_prid);
	double score,x,y,angle,time;
	g_Ins.GetResult(m_ccdid,m_prid,&score,&x,&y,&angle,&time);
	g_Log.LogShow2("识别分数=%.1f,偏移 x = %.2f, y = %.2f\n",score,x,y);
	CString str;
	if (score < g_Ins.GetPara(m_ccdid,m_prid,eSCORE) && score < 1)
	{
		g_Log.LogShow2("模型搜索失败");
		return;
	}
	if (pMtrTabX && pMtrTabY)
	{
		double xpos = pMtrTabX->GetPosMm();
		double ypos = pMtrTabY->GetPosMm();
		g_Log.LogShow2("当前位置 xpos = %.6f, ypos = %.6f\n",xpos,ypos);

		double ratex = g_Ins.GetParaF(m_ccdid, eCAL_RESULT_RX);
		double ratey = g_Ins.GetParaF(m_ccdid, eCAL_RESULT_RY);
		g_Log.LogShow2("比列 ratex = %.6f, ratey = %.6f\n",ratex,ratey);
		double rateXDir = g_Ins.GetParaF(m_ccdid,  eCAL_RX_DIR) > 0 ? 1.0:-1.0;
		double rateYDir = g_Ins.GetParaF(m_ccdid, eCAL_RY_DIR) > 0 ? 1.0:-1.0;
		g_Log.LogShow2("方向 x = %.6f,  y = %.6f\n",rateXDir,rateYDir);
		if (ratex < 0.000001 || ratey < 0.000001)
		{
			g_Log.LogShow2("请先做好标定，再定位!");
			return;
		}

		double xx = x*ratex*rateXDir + xpos;
		double yy = y*ratey*rateYDir + ypos;

		g_Log.LogShow2("计算位置 xx = %.6f, yy = %.6f\n",x*ratex*rateXDir,y*ratey*rateYDir);

		pMtrTabX->MoveAbsMm(xx);
		pMtrTabY->MoveAbsMm(yy);
		pMtrTabX->WaitStop();
		pMtrTabY->WaitStop();

	}
}


void DlgUiPrgEdt1::OnBnClickedChkEnableFd()
{
	m_pProgData->m_bEnableFd = IsDlgButtonChecked(IDC_CHK_ENABLE_FD);
	RefreshFd();
}

void DlgUiPrgEdt1::OnBnClickedBtnAddFd()
{
	m_pProgData->AddFdPos(m_EditFdOffSetX.GetFval(),m_EditFdOffSetY.GetFval());
	RefrushFdPos();
}

void DlgUiPrgEdt1::OnBnClickedBtnChangeFd()
{
	m_pProgData->ChangeFdPos(GetDlgItemInt(IDC_EDIT_CUR_FD),m_EditFdOffSetX.GetFval(),m_EditFdOffSetY.GetFval());
	RefrushFdPos();
}

void DlgUiPrgEdt1::OnBnClickedBtnDelFd()
{
	if (m_pProgData->m_iTTFd > 1)
	{
		m_pProgData->DelFdPos();
		RefrushFdPos();
	}
}

void DlgUiPrgEdt1::OnBnClickedBtnPrepFd()
{
	if (m_pProgData->m_iTTFd < 1)
	{
		return;
	}
	int curFd = GetDlgItemInt(IDC_EDIT_CUR_FD);
	--curFd;
	if (curFd < 1)
	{
		curFd = 1;
	}
	m_pProgData->SetCurFd(curFd);
	MoveToCurFd();
	RefrushFdPos();
}

void DlgUiPrgEdt1::OnBnClickedBtnNextFd()
{
	if (m_pProgData->m_iTTFd < 1)
	{
		return;
	}
	int curFd = GetDlgItemInt(IDC_EDIT_CUR_FD);
	++curFd;
	if (curFd > m_pProgData->m_iTTFd)
	{
		curFd = m_pProgData->m_iTTFd;
	}
	m_pProgData->SetCurFd(curFd);
	MoveToCurFd();
	RefrushFdPos();
}

void DlgUiPrgEdt1::OnBnClickedBtnGetFdXy()
{
	double posx = pMtrTabX->GetPosMm();
	double posy = pMtrTabY->GetPosMm();

	Pos_Blk blk;
	m_pProgData->GetRectPoint(0,blk);
	int pos1_x = blk.x;
	int pos1_y = blk.y;
	double pos1_mmx,pos1_mmy,offx,offy;
	pos1_mmx = pMtrTabX->PulseToMm(pos1_x);
	pos1_mmy = pMtrTabY->PulseToMm(pos1_y);
	offx = posx-pos1_mmx;
	offy = posy-pos1_mmy;

	m_EditFdOffSetX.InitVal(offx);
	m_EditFdOffSetY.InitVal(offy);
}




void DlgUiPrgEdt1::OnBnClickedBtnPtCopySig()
{
	if (!m_pProgData)
	{
		return;
	}

	if (m_pProgData->GetPosTotal()<=0)
	{
		AfxMessageBox("点数总数为零，不能进行复制");

	}

	GetDlgItem(IDC_BTN_PT_COPY_SIG)->EnableWindow(FALSE);


	if(m_EditStart.GetNval()>m_pProgData->GetPosTotal())
	{
		AfxMessageBox("起始点要小于等于点总数，请先修改参数");
		return;
	}
	if(m_EditEnd.GetNval()>m_pProgData->GetPosTotal())
	{
		AfxMessageBox("终止点要小于等于点总数，请先修改参数");
		return;
	}
	if(m_EditStart.GetNval()>m_EditEnd.GetNval())
	{
		AfxMessageBox("起始点要小于等于终止点，请先修改参数");
		return;
	}

	//复制的固晶点增加到末尾
	d_pt_no = m_pProgData->GetPosTotal()+1;
	m_pProgData->AddPos(pMtrTabX->GetPos(), pMtrTabY->GetPos(), m_EditStart.GetNval(), m_EditEnd.GetNval());


	CString str;
	str.Format("%d",m_pProgData->GetPosTotal());
	m_EdtBdPtTotal.SetWindowText(str);
	m_EditCur.InitVal(d_pt_no);

	UpdatePrgInfo();

	GetDlgItem(IDC_BTN_PT_COPY_SIG)->EnableWindow(TRUE);
}


void DlgUiPrgEdt1::OnBnClickedBtnPtCopyMul()
{
	GetDlgItem(IDC_BTN_PT_COPY_MUL)->EnableWindow(FALSE);
	int n = m_EditCOPY_CNT.GetNval();
	if (n<=0)	
	{
		GetDlgItem(IDC_BTN_PT_COPY_MUL)->EnableWindow(TRUE);
		return;
	}

	double dx,dy,ddx,ddy;
	dy = ddy = dx= ddx = 0;


	dy = d_copy_pt_y2-d_copy_pt_y1;
	dx = d_copy_pt_x2-d_copy_pt_x1;
	if (n>1)
	{
		ddy = dy/(n-1+0.0);
		ddx = dx/(n-1+0.0);
	}

	double x0 = d_copy_pt_x1;
	double y0 = d_copy_pt_y1;
	for (int i=0;i<n;i+=1)
	{

		double xx = d_copy_pt_x1+i*ddx;
		double yy = d_copy_pt_y1+i*ddy;



		if (m_pProgData->GetPosTotal()<=0)
		{
			AfxMessageBox("点数总数为零，不能进行复制");

		}

		if(m_EditStart.GetNval()>m_pProgData->GetPosTotal())
		{
			AfxMessageBox("起始点要小于等于点总数，请先修改参数");
			return;
		}
		if(m_EditEnd.GetNval()>m_pProgData->GetPosTotal())
		{
			AfxMessageBox("终止点要小于等于点总数，请先修改参数");
			return;
		}
		if(m_EditStart.GetNval()>m_EditEnd.GetNval())
		{
			AfxMessageBox("起始点要小于等于终止点，请先修改参数");
			return;
		}

		//复制的固晶点增加到末尾
		d_pt_no = m_pProgData->GetPosTotal()+1;
		{
			//正向复制数据
			m_pProgData->AddPos(xx, yy, m_EditStart.GetNval(), m_EditEnd.GetNval());	
		}

		CString str;
		str.Format("%d",m_pProgData->GetPosTotal());
		m_EdtBdPtTotal.SetWindowText(str);
		m_EditCur.InitVal(d_pt_no);

		UpdatePrgInfo();

		GetDlgItem(IDC_BTN_PT_COPY_MUL)->EnableWindow(TRUE);

	}
}


void DlgUiPrgEdt1::OnBnClickedBtnCopyGetPt1()
{
	d_copy_pt_flg1 = 1;
	d_copy_pt_x1 = GetPos_X();
	d_copy_pt_y1 = GetPos_Y();
}


void DlgUiPrgEdt1::OnBnClickedBtnCopyGetPt2()
{
	d_copy_pt_flg2 = 1;
	d_copy_pt_x2 = GetPos_X();
	d_copy_pt_y2 = GetPos_Y();

}


void DlgUiPrgEdt1::OnBnClickedBtnCopyMvPt1()
{
	d_copy_pt_flg1=1;

	WhTableMove(d_copy_pt_x1, d_copy_pt_y1);

}


void DlgUiPrgEdt1::OnBnClickedBtnCopyMvPt2()
{
	d_copy_pt_flg2=1;
	WhTableMove(d_copy_pt_x2, d_copy_pt_y2);

}



int DlgUiPrgEdt1::SetPrgIDName()
{
	if (!m_pProgData)
	{
		return 1;
	}
	UpdatePrgInfo();
	return 0;
}




int DlgUiPrgEdt1::UpdatePrgInfo()
{
	if (!m_pProgData)
	{
		return 1;
	}

	d_grp_total = m_pProgData->GetGroupTotal();
	d_pt_total  = m_pProgData->GetPosTotal();

	if (g_pPrgSel)
	{
		ProgInfo.group_total = d_grp_total;
		ProgInfo.pos_total = d_pt_total;

		g_pPrgSel->UpdatePrgTotal();
	}
	CString st;
	st.Format("%d",d_grp_total);
	m_EdtBdGrpTotal.SetWindowText(st);

	st.Format("%d",d_pt_total);

	m_EdtBdPtTotal.SetWindowText(st);

	if (d_grp_total>=1 && d_grp_no==0)
	{
		d_grp_no = 1;
	}

	st.Format("%d",d_pt_no);
	m_EditCur.SetWindowText(st);


	m_EdtRows.InitVal(m_pProgData->GetRow());
	m_EdtCols.InitVal(m_pProgData->GetCol());

	m_EditBdOffX.InitVal(m_pProgData->m_iBdOffX);
	m_EditBdOffY.InitVal(m_pProgData->m_iBdOffY);
	m_EditDelLastNum.InitVal(m_pProgData->m_iDelLastNum);
	
	m_EditCurGrp.InitVal(d_grp_no);

	//RefreshFd();


	return 0;
}

int DlgUiPrgEdt1::GetPos_X()
{
	if (pMtrTabX)
	{
		//g_Log.LogShow("pwhx = %d",pWHX->GetPos());
		return pMtrTabX->GetPos();

	}
	return (0);
}

int DlgUiPrgEdt1::GetPos_Y()
{

	if (pMtrTabY)
	{
		return pMtrTabY->GetPos();
	}
	return 0;
}

int DlgUiPrgEdt1::MoveAbs_X(int pos)
{

	if (pMtrTabX){
		pMtrTabX->MoveAbs(pos);
	}

	return 0;
}

int DlgUiPrgEdt1::MoveAbs_Y(int pos)
{
	if (pMtrTabY){
		pMtrTabY->MoveAbs(pos);
	}

	return 0;
}



int DlgUiPrgEdt1::WaitStop_X()
{
	if (pMtrTabX)
	{
		pMtrTabX->WaitStop();
	}

	return 0;
}
int DlgUiPrgEdt1::WaitStop_Y()
{
	if (pMtrTabY)
	{
		pMtrTabY->WaitStop();
	}

	return 0;
}


void DlgUiPrgEdt1::WhTableMove(int x, int y)
{

	if (pMtrTabX)
	{
		pMtrTabX->MoveAbs(x);
	}
	if (pMtrTabY)
	{
		pMtrTabY->MoveAbs(y);
	}
	Sleep(100);


	if (pMtrTabX)
	{
		while(pMtrTabX->IsMoving());
	}

	if (pMtrTabY)
	{
		while(pMtrTabY->IsMoving());
	}

}

int DlgUiPrgEdt1::CheckGroupInit()
{
	if(m_pProgData->GetGroupTotal()<1)
	{
		AfxMessageBox("请先设定对点，建立第一组群");
		return 0;
	}
	return 1;
}

void DlgUiPrgEdt1::EnableAlg( BOOL bEnable )
{
	GetDlgItem(IDC_STATIC_ALGX)->ShowWindow(bEnable);
	GetDlgItem(IDC_STATIC_ALGY)->ShowWindow(bEnable);

	GetDlgItem(IDC_EDIT_CUR_POS_X)->ShowWindow(bEnable);
	GetDlgItem(IDC_EDIT_CUR_POS_Y)->ShowWindow(bEnable);

	GetDlgItem(IDC_STATIC_ALG)->ShowWindow(bEnable);

	GetDlgItem(IDC_STATIC_ALG1)->ShowWindow(bEnable);
	GetDlgItem(IDC_STATIC_ALG2)->ShowWindow(bEnable);

	GetDlgItem(IDC_BTN_GET_ALG1)->ShowWindow(bEnable);
	GetDlgItem(IDC_BTN_GET_ALG2)->ShowWindow(bEnable);
	GetDlgItem(IDC_BTN_TO_ALG1)->ShowWindow(bEnable);
	GetDlgItem(IDC_BTN_TO_ALG2)->ShowWindow(bEnable);
	GetDlgItem(IDC_BTN_PRADJ_ALG1)->ShowWindow(bEnable);
	GetDlgItem(IDC_BTN_PRADJ_ALG2)->ShowWindow(bEnable);

	GetDlgItem(IDC_BTN_ALG1PT_TP_EDT)->ShowWindow(bEnable);
	GetDlgItem(IDC_BTN_ALG2PT_TP_EDT)->ShowWindow(bEnable);

	GetDlgItem(IDC_BTN_PRPT_TP_EDT)->ShowWindow(bEnable);
	GetDlgItem(IDC_BTN_SRCH_PT)->ShowWindow(bEnable);
	GetDlgItem(IDC_BTN_CAL_PT)->ShowWindow(bEnable);

	if (PRO_WH1 == m_nSub_Prog_ID || PRO_WH2 == m_nSub_Prog_ID)
	{
		bEnable = FALSE;
	}
	// 仅点胶编程的时候才显示 [2022-11-24 Pizhufan]
	GetDlgItem(IDC_BTN_PRPT_TP_EDT2)->ShowWindow(FALSE);
	GetDlgItem(IDC_BTN_SRCH_PT2)->ShowWindow(FALSE);
	GetDlgItem(IDC_BTN_CAL_PT2)->ShowWindow(FALSE);
}

void DlgUiPrgEdt1::MoveToCurFd()
{
	double offx,offy;
	m_pProgData->GetFdPos(m_pProgData->m_iCurFd,offx,offy);
	int posx,posy;
	posx = pMtrTabX->MmToPulse(offx);
	posy = pMtrTabY->MmToPulse(offy);

	Pos_Blk blk;
	m_pProgData->GetRectPoint(0,blk);
	int pos1_x = blk.x;
	int pos1_y = blk.y;

	pMtrTabX->MoveAbs(pos1_x+posx);
	pMtrTabY->MoveAbs(pos1_y+posy);
	pMtrTabX->WaitStop();
	pMtrTabY->WaitStop();
}


void DlgUiPrgEdt1::RefreshFd()
{
	CheckDlgButton(IDC_CHK_ENABLE_FD,m_pProgData->m_bEnableFd);
	if (m_pProgData->m_bEnableFd)
	{
		
		GetDlgItem(IDC_STATIC_GRP_FD)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_TT_FD)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_CUR_FD)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_BTN_ADD_FD)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_BTN_CHANGE_FD)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_BTN_DEL_FD)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_BTN_PREP_FD)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_BTN_NEXT_FD)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_FD_X_OFFSET)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_FD_Y_OFFSET)->ShowWindow(SW_SHOW);

		GetDlgItem(IDC_STATIC_TT_FD)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_STATIC_CUR_FD)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_STATIC_FD_X_OFFSET)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_STATIC_FD_Y_OFFSET)->ShowWindow(SW_SHOW);

		GetDlgItem(IDC_BTN_GET_FD_XY)->ShowWindow(SW_SHOW);

		SetDlgItemInt(IDC_EDIT_TT_FD,m_pProgData->m_iTTFd);
		SetDlgItemInt(IDC_EDIT_CUR_FD,m_pProgData->m_iCurFd);
		

		if (m_pProgData->m_iCurFd >= 1 && m_pProgData->m_iCurFd <= m_pProgData->m_iTTFd)
		{
			double x,y;
			m_pProgData->GetFdPos(m_pProgData->m_iCurFd,x,y);
			m_EditFdOffSetX.InitVal(x);
			m_EditFdOffSetY.InitVal(y);
		}
		else
		{
			m_EditFdOffSetX.InitVal(0.0);
			m_EditFdOffSetY.InitVal(0.0);
		}
	}
	else
	{
		GetDlgItem(IDC_STATIC_GRP_FD)->ShowWindow(SW_HIDE);

		GetDlgItem(IDC_EDIT_TT_FD)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_EDIT_CUR_FD)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_BTN_ADD_FD)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_BTN_CHANGE_FD)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_BTN_DEL_FD)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_BTN_PREP_FD)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_BTN_NEXT_FD)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_EDIT_FD_X_OFFSET)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_EDIT_FD_Y_OFFSET)->ShowWindow(SW_HIDE);

		GetDlgItem(IDC_BTN_GET_FD_XY)->ShowWindow(SW_HIDE);

		GetDlgItem(IDC_STATIC_TT_FD)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_STATIC_CUR_FD)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_STATIC_FD_X_OFFSET)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_STATIC_FD_Y_OFFSET)->ShowWindow(SW_HIDE);
	}
}

void DlgUiPrgEdt1::ShowFd(BOOL bShow)
{
	GetDlgItem(IDC_STATIC_GRP_FD)->ShowWindow(bShow);

	GetDlgItem(IDC_EDIT_TT_FD)->ShowWindow(bShow);
	GetDlgItem(IDC_EDIT_CUR_FD)->ShowWindow(bShow);
	GetDlgItem(IDC_BTN_ADD_FD)->ShowWindow(bShow);
	GetDlgItem(IDC_BTN_CHANGE_FD)->ShowWindow(bShow);
	GetDlgItem(IDC_BTN_DEL_FD)->ShowWindow(bShow);
	GetDlgItem(IDC_BTN_PREP_FD)->ShowWindow(bShow);
	GetDlgItem(IDC_BTN_NEXT_FD)->ShowWindow(bShow);
	GetDlgItem(IDC_EDIT_FD_X_OFFSET)->ShowWindow(bShow);
	GetDlgItem(IDC_EDIT_FD_Y_OFFSET)->ShowWindow(bShow);

	GetDlgItem(IDC_BTN_GET_FD_XY)->ShowWindow(bShow);

	GetDlgItem(IDC_STATIC_TT_FD)->ShowWindow(bShow);
	GetDlgItem(IDC_STATIC_CUR_FD)->ShowWindow(bShow);
	GetDlgItem(IDC_STATIC_FD_X_OFFSET)->ShowWindow(bShow);
	GetDlgItem(IDC_STATIC_FD_Y_OFFSET)->ShowWindow(bShow);
}

void DlgUiPrgEdt1::RefrushFdPos()
{
	SetDlgItemInt(IDC_EDIT_TT_FD,m_pProgData->m_iTTFd);
	SetDlgItemInt(IDC_EDIT_CUR_FD,m_pProgData->m_iCurFd);
	double x,y;
	m_pProgData->GetFdPos(m_pProgData->m_iCurFd,x,y);
	m_EditFdOffSetX.InitVal(x);
	m_EditFdOffSetY.InitVal(y);
}

void DlgUiPrgEdt1::Update_UI()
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

	for (int i = 0; i < m_iMaxBtn; i++)
	{
		m_pAllBtn[i].EnableWindow(rt1);
	}
	m_EditBdOffX.EnableWindow(rt1);
	m_EditBdOffY.EnableWindow(rt1);
	m_EditDelLastNum.EnableWindow(rt1);

	GetDlgItem(IDC_CHK_ENABLE_FD)->EnableWindow(rt1);
}

void DlgUiPrgEdt1::ShowOffMdu( BOOL bShow )
{
	GetDlgItem(IDC_STATIC_ALL_OFF)->ShowWindow(bShow);

	GetDlgItem(IDC_STATIC_BD_OFF_X)->ShowWindow(bShow);
	GetDlgItem(IDC_STATIC_BD_OFF_Y)->ShowWindow(bShow);

	GetDlgItem(IDC_EDIT_BD_OFF_X)->ShowWindow(bShow);
	GetDlgItem(IDC_EDIT_BD_OFF_Y)->ShowWindow(bShow);
}


void DlgUiPrgEdt1::OnDestroy()
{
	CDialogBasEx::OnDestroy();

	if (m_pAllBtn)
	{
		delete [] m_pAllBtn;
		m_pAllBtn = NULL;
	}
}


LRESULT DlgUiPrgEdt1::OnEndEdit(WPARAM wp, LPARAM lp)
{
	/*UINT iID = wp;
	switch (iID)
	{
	case IDC_EDIT_BD_OFF_X:
		m_pProgData->m_iBdOffX = m_EditBdOffX.GetNval();
		break;
	case IDC_EDIT_BD_OFF_Y:
		m_pProgData->m_iBdOffY = m_EditBdOffY.GetNval();
		break;
	case IDC_EDIT_DEL_LAST_NUM:
		m_pProgData->m_iDelLastNum = m_EditDelLastNum.GetNval();
		break;
	}*/

	return 0;
}

void DlgUiPrgEdt1::OnBnClickedBtnPrptTpEdt2()
{
	//if (!d_run.Get_AllReadOk()) return;
	
	if (PRO_EP2 == m_nSub_Prog_ID )// 点胶
	{
		d_run.EpzMvSafePos();
		d_run.EpxyMoveToBasePos();
		g_AllFlag.m_bRunFlag = TRUE;
		Sleep(100);
		g_Ins.SetEpMtr(NULL,NULL,d_run.pMtrEPX2,d_run.pMtrEPY2);
		g_Ins.ShowDlg(eCCD_EP2, ePR_PT, d_run.pMtrEpTabX, d_run.pMtrEpTabY, NULL, d_run.pwm_EpLight2);
		g_AllFlag.m_bRunFlag = FALSE;
	}
}


void DlgUiPrgEdt1::OnBnClickedBtnSrchPt2()
{
	m_prid = ePR_PT;
	eCCDName ccdid = eCCD_EP2;
	if (PRO_EP2 == m_nSub_Prog_ID )// 点胶
	{
		//gDlgMainBondWnd->m_pImageView[3].SetID(ccdid, m_prid);
	}

	g_Ins.DoSerach(ccdid,m_prid);
	double score,x,y,angle,time;
	g_Ins.GetResult(ccdid,m_prid,&score,&x,&y,&angle,&time);
	g_Log.LogShow2("识别分数=%.1f,偏移 x = %.2f, y = %.2f\n",score,x,y);
	CString str;
	if (score < g_Ins.GetPara(ccdid,m_prid,eSCORE) && score < 1)
	{
		g_Log.LogShow2("模型搜索失败");
		return;
	}
}


void DlgUiPrgEdt1::OnBnClickedBtnCalPt2()
{
	if (!d_run.Get_AllReadOk()) return;
	m_prid = ePR_PT;

	eCCDName m_ccdid = eCCD_EP2;

	if (PRO_EP2 == m_nSub_Prog_ID )// 点胶
	{
		//gDlgMainBondWnd->m_pImageView[3].SetID(ccdid, m_prid);
	}
	
	g_Ins.DoSerach(m_ccdid,m_prid);
	double score,x,y,angle,time;
	g_Ins.GetResult(m_ccdid,m_prid,&score,&x,&y,&angle,&time);
	g_Log.LogShow2("识别分数=%.1f,偏移 x = %.2f, y = %.2f\n",score,x,y);
	CString str;
	if (score < g_Ins.GetPara(m_ccdid,m_prid,eSCORE) && score < 1)
	{
		g_Log.LogShow2("模型搜索失败");
		return;
	}
	if (pMtrTabX && pMtrTabY)
	{
		double xpos = pMtrTabX->GetPosMm();
		double ypos = pMtrTabY->GetPosMm();
		g_Log.LogShow2("当前位置 xpos = %.6f, ypos = %.6f\n",xpos,ypos);

		double ratex = g_Ins.GetParaF(m_ccdid, eCAL_RESULT_RX);
		double ratey = g_Ins.GetParaF(m_ccdid, eCAL_RESULT_RY);
		g_Log.LogShow2("比列 ratex = %.6f, ratey = %.6f\n",ratex,ratey);
		double rateXDir = g_Ins.GetParaF(m_ccdid,  eCAL_RX_DIR) > 0 ? 1.0:-1.0;
		double rateYDir = g_Ins.GetParaF(m_ccdid, eCAL_RY_DIR) > 0 ? 1.0:-1.0;
		g_Log.LogShow2("方向 x = %.6f,  y = %.6f\n",rateXDir,rateYDir);
		if (ratex < 0.000001 || ratey < 0.000001)
		{
			g_Log.LogShow2("请先做好标定，再定位!");
			return;
		}

		double xx = x*ratex*rateXDir + xpos;
		double yy = y*ratey*rateYDir + ypos;

		g_Log.LogShow2("计算位置 xx = %.6f, yy = %.6f\n",x*ratex*rateXDir,y*ratey*rateYDir);

		pMtrTabX->MoveAbsMm(xx);
		pMtrTabY->MoveAbsMm(yy);
		pMtrTabX->WaitStop();
		pMtrTabY->WaitStop();

	}
}

void DlgUiPrgEdt1::OnEnChangeEditBdOffX()
{
	m_pProgData->m_iBdOffX = m_EditBdOffX.GetNval();
}


void DlgUiPrgEdt1::OnEnChangeEditBdOffY()
{
	m_pProgData->m_iBdOffY = m_EditBdOffY.GetNval();
}


void DlgUiPrgEdt1::OnEnChangeEditDelLastNum()
{
	m_pProgData->m_iDelLastNum = m_EditDelLastNum.GetNval();
}
