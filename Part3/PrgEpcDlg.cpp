// PrgEpcDlg.cpp : 实现文件
//

#include "stdafx.h"
#include "IC_Bond.h"
#include "PrgEpcDlg.h"
#include "afxdialogex.h"


// CPrgEpcDlg 对话框

IMPLEMENT_DYNAMIC(CPrgEpcDlg, CDialogBasEx)

CPrgEpcDlg::CPrgEpcDlg(CWnd* pParent /*=NULL*/)
	: CDialogBasEx(CPrgEpcDlg::IDD, pParent)
{
	d_curPt_no = 1;
	m_iMaxBtn = 0;
	d_x1 = 0;
	d_y1 = 0;
	d_x2 = 0;
	d_y2 = 0;
	d_x3 = 0;
	d_y3 = 0;
	m_pAllBtn = NULL;
}

CPrgEpcDlg::~CPrgEpcDlg()
{
}

void CPrgEpcDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogBasEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CPrgEpcDlg, CDialogBasEx)
	ON_WM_SHOWWINDOW()
	ON_WM_DESTROY()
	ON_BN_CLICKED(IDC_BTN_SET1, &CPrgEpcDlg::OnBnClickedBtnSet1)
	ON_BN_CLICKED(IDC_BTN_SET2, &CPrgEpcDlg::OnBnClickedBtnSet2)
	ON_BN_CLICKED(IDC_BTN_SET3, &CPrgEpcDlg::OnBnClickedBtnSet3)
	ON_BN_CLICKED(IDC_BTN_MOVE1, &CPrgEpcDlg::OnBnClickedBtnMove1)
	ON_BN_CLICKED(IDC_BTN_MOVE2, &CPrgEpcDlg::OnBnClickedBtnMove2)
	ON_BN_CLICKED(IDC_BTN_MOVE3, &CPrgEpcDlg::OnBnClickedBtnMove3)
	ON_BN_CLICKED(IDC_BTN_CAL, &CPrgEpcDlg::OnBnClickedBtnCal)
	ON_BN_CLICKED(IDC_BTN_PREP, &CPrgEpcDlg::OnBnClickedBtnPrep)
	ON_BN_CLICKED(IDC_BTN_NEXT, &CPrgEpcDlg::OnBnClickedBtnNext)
	ON_BN_CLICKED(BTN_MOVE_TO, &CPrgEpcDlg::OnBnClickedMoveTo)
	ON_BN_CLICKED(IDC_BTN_TEST, &CPrgEpcDlg::OnBnClickedBtnTest)
	ON_BN_CLICKED(IDC_BTN_Z_RESET, &CPrgEpcDlg::OnBnClickedBtnZReset)
	ON_BN_CLICKED(IDC_GET_EPC_Z1, &CPrgEpcDlg::OnBnClickedGetEpcZ1)
	ON_BN_CLICKED(IDC_MV_EPC_Z1, &CPrgEpcDlg::OnBnClickedMvEpcZ1)
	ON_BN_CLICKED(IDC_GET_EPC_Z2, &CPrgEpcDlg::OnBnClickedGetEpcZ2)
	ON_BN_CLICKED(IDC_MV_EPC_Z2, &CPrgEpcDlg::OnBnClickedMvEpcZ2)
END_MESSAGE_MAP()


// CPrgEpcDlg 消息处理程序


BOOL CPrgEpcDlg::OnInitDialog()
{
	CDialogBasEx::OnInitDialog();

	d_x1 = g_ProgDataEp.m_iEpcPosArry[0].x;
	d_y1 = g_ProgDataEp.m_iEpcPosArry[0].y;
	d_x2 = g_ProgDataEp.m_iEpcPosArry[1].x;
	d_y2 = g_ProgDataEp.m_iEpcPosArry[1].y;
	d_x3 = g_ProgDataEp.m_iEpcPosArry[2].x;
	d_y3 = g_ProgDataEp.m_iEpcPosArry[2].y;

	// TODO: 
	m_EditCurPt.SubclassDlgItem(IDC_EDIT_CURPT,this);
	m_EditTotalPt.SubclassDlgItem(IDC_EDIT_TOTAL,this);
	m_EditCols.SubclassDlgItem(IDC_EDIT_COL,this);
	m_EditRows.SubclassDlgItem(IDC_EDIT_ROW,this);
	m_EditEpcNum.SubclassDlgItem(IDC_EDIT_MODEL,this);
	m_EditEpcZBack.SubclassDlgItem(IDC_EDIT_Z_BACK, this);
	m_EditEpcZ1.SubclassDlgItem(IDC_EDIT_LEVEL,this);
	m_EditEpcZ2.SubclassDlgItem(IDC_EDIT_LEVEL2,this);
	m_EditAfTimer.SubclassDlgItem(IDC_EDIT_AFT_TIMER,this);

	vector <int> vecBtnID;

	vecBtnID.push_back(IDC_BTN_SET1);
	vecBtnID.push_back(IDC_BTN_SET2);
	vecBtnID.push_back(IDC_BTN_SET3);
	vecBtnID.push_back(IDC_BTN_MOVE1);
	vecBtnID.push_back(IDC_BTN_MOVE2);
	vecBtnID.push_back(IDC_BTN_MOVE3);
	vecBtnID.push_back(IDC_BTN_CAL);
	vecBtnID.push_back(IDC_BTN_PREP);
	vecBtnID.push_back(IDC_BTN_NEXT);
	vecBtnID.push_back(BTN_MOVE_TO);
	vecBtnID.push_back(IDC_BTN_Z_RESET);
	vecBtnID.push_back(IDC_BTN_TEST);
	vecBtnID.push_back(IDC_GET_EPC_Z1);
	vecBtnID.push_back(IDC_GET_EPC_Z2);
	vecBtnID.push_back(IDC_MV_EPC_Z1);
	vecBtnID.push_back(IDC_MV_EPC_Z2);

	

	m_iMaxBtn = vecBtnID.size();
	m_pAllBtn= new CButtonEx[m_iMaxBtn];
	for (int i=0;i<m_iMaxBtn;i++)
	{
		m_pAllBtn[i].SubclassDlgItem(vecBtnID[i],this);
	}


	m_EditRows.InitVal(g_ProgDataEp.m_iEpcRow);
	m_EditRows.SetParams(1, 9999);
	m_EditCols.InitVal(g_ProgDataEp.m_iEpcCol);
	m_EditCols.SetParams(1, 9999);

	m_EditCurPt.InitVal(1);
	m_EditCurPt.SetParams(1, 99999);

	m_EditTotalPt.InitVal(1);
	m_EditTotalPt.SetParams(1, 99999);

	m_EditEpcZBack.InitVal(0);
	m_EditEpcZBack.SetParams(0, 5000);

	m_EditEpcZ1.InitVal(0);
	m_EditEpcZ1.SetParams(0, 9999999);
	m_EditEpcZ2.InitVal(0);
	m_EditEpcZ2.SetParams(0, 9999999);

	m_EditAfTimer.InitVal(10);
	m_EditAfTimer.SetParams(5, 3600);

	m_EditEpcNum.InitVal(0);
	m_EditEpcNum.SetParams(0, 10);

	return TRUE;  
}


void CPrgEpcDlg::Update_UI()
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
	m_EditEpcNum.EnableWindow(rt1);
	m_EditEpcZBack.EnableWindow(rt1);
	m_EditEpcZ1.EnableWindow(rt1);
	m_EditAfTimer.EnableWindow(rt1);
	m_EditEpcZ2.EnableWindow(rt1);


	GetDlgItem(IDC_MV_EPC_Z1)->EnableWindow(TRUE);
	GetDlgItem(IDC_MV_EPC_Z2)->EnableWindow(TRUE);
}


void CPrgEpcDlg::OnShowWindow(BOOL bShow, UINT nStatus)
{
	CDialogBasEx::OnShowWindow(bShow, nStatus);

	if (bShow)
	{
		m_EditTotalPt.InitVal(g_ProgDataEp.GetPosTotalEpc());
		m_EditEpcNum.InitVal(g_MachDat.GetPara(MACH_EPC_NUM));
		m_EditEpcZBack.InitVal(g_MachDat.GetPara(MACH_EPC_Z_BACK));
		m_EditEpcZ1.InitVal(g_MachDat.GetPara(MACH_EPC_Z1));
		m_EditEpcZ2.InitVal(g_MachDat.GetPara(MACH_EPC_Z2));
		m_EditAfTimer.InitVal(g_MachDat.GetPara(MACH_EPC_AFTIMER));
	}
	else
	{
		int val = m_EditEpcNum.GetNval();
		g_MachDat.SetPara(MACH_EPC_NUM, val);

		val = m_EditEpcZBack.GetNval();
		g_MachDat.SetPara(MACH_EPC_Z_BACK, val);
		
		val = m_EditEpcZ1.GetNval();
		g_MachDat.SetPara(MACH_EPC_Z1, val);

		val = m_EditEpcZ2.GetNval();
		g_MachDat.SetPara(MACH_EPC_Z2, val);

		val = m_EditAfTimer.GetNval();
		g_MachDat.SetPara(MACH_EPC_AFTIMER, val);
	}

	Update_UI();
}


void CPrgEpcDlg::OnDestroy()
{
	CDialogBasEx::OnDestroy();

	if (m_pAllBtn)
	{
		delete [] m_pAllBtn;
		m_pAllBtn = NULL;
	}
}


void CPrgEpcDlg::OnBnClickedBtnSet1()
{
	d_x1 = d_run.pMtrEpTabX->GetPos();
	d_y1 = d_run.pMtrEpTabY->GetPos();
}


void CPrgEpcDlg::OnBnClickedBtnSet2()
{
	d_x2 = d_run.pMtrEpTabX->GetPos();
	d_y2 = d_run.pMtrEpTabY->GetPos();
}


void CPrgEpcDlg::OnBnClickedBtnSet3()
{
	d_x3 = d_run.pMtrEpTabX->GetPos();
	d_y3 = d_run.pMtrEpTabY->GetPos();
}


void CPrgEpcDlg::OnBnClickedBtnMove1()
{
	d_run.pMtrEpTabX->MoveAbs(d_x1);
	d_run.pMtrEpTabY->MoveAbs(d_y1);
	d_run.pMtrEpTabX->WaitStop();
	d_run.pMtrEpTabY->WaitStop();
}


void CPrgEpcDlg::OnBnClickedBtnMove2()
{
	d_run.pMtrEpTabX->MoveAbs(d_x2);
	d_run.pMtrEpTabY->MoveAbs(d_y2);
	d_run.pMtrEpTabX->WaitStop();
	d_run.pMtrEpTabY->WaitStop();
}


void CPrgEpcDlg::OnBnClickedBtnMove3()
{
	d_run.pMtrEpTabX->MoveAbs(d_x3);
	d_run.pMtrEpTabY->MoveAbs(d_y3);
	d_run.pMtrEpTabX->WaitStop();
	d_run.pMtrEpTabY->WaitStop();
}


void CPrgEpcDlg::OnBnClickedBtnCal()
{
	if(m_EditRows.GetNval() < 1 || m_EditCols.GetNval() < 1)
		return;

	g_ProgDataEp.EmptyPtEpc();
	


	int row_dx, row_dy, col_dx, col_dy;
	int rows = m_EditRows.GetNval();
	int cols = m_EditCols.GetNval();
	g_ProgDataEp.m_iEpcRow = rows;
	g_ProgDataEp.m_iEpcCol = cols;
	g_ProgDataEp.m_iEpcPosArry[0].x = d_x1;
	g_ProgDataEp.m_iEpcPosArry[0].y = d_y1;
	g_ProgDataEp.m_iEpcPosArry[1].x = d_x2;
	g_ProgDataEp.m_iEpcPosArry[1].y = d_y2;
	g_ProgDataEp.m_iEpcPosArry[2].x = d_x3;
	g_ProgDataEp.m_iEpcPosArry[2].y = d_y3;

	CString str;
	str.Format(_T("%d"), rows * cols);
	SetWndText(IDC_EDIT_TOTAL, str); 
	SetWndText(IDC_EDIT_CURPT, "1"); 

	if(cols==1)//1-2点确定行的方向
	{
		row_dx = 0;
		row_dy = 0;
	}
	else
	{
		row_dx = (d_x2-d_x1)/(cols-1);
		row_dy = (d_y2-d_y1)/(cols-1);
	}
	if(rows==1)//2-3点确定列的方向
	{
		col_dx = 0;
		col_dy = 0;
	}
	else
	{
		col_dx = (d_x3-d_x2)/(rows-1);
		col_dy = (d_y3-d_y2)/(rows-1);
	}


	d_curPt_no = g_ProgDataEp.GetPosTotalEpc()+1;
	int x, y;
	x = d_x1;
	y = d_y1;
	int i,j;
	for(i=0; i<rows; i++)
	{
		g_ProgDataEp.AddPosEpc(x, y);
		if(i%2 == 0)
		{
			for(j=1; j<cols; j++)
			{
				x += row_dx;
				y += row_dy;
				g_ProgDataEp.AddPosEpc(x, y);
			}
		}
		else
		{
			for(j=1; j<cols; j++)
			{
				x -= row_dx;
				y -= row_dy;
				g_ProgDataEp.AddPosEpc(x, y);
			}
		}

		x += col_dx;
		y += col_dy;
	}

	d_curPt_no=1;	
}


void CPrgEpcDlg::OnBnClickedBtnPrep()
{
	if (!d_run.Get_AllReadOk())
		return;

	d_run.pMtrEpTabX->WaitStop();
	d_run.pMtrEpTabY->WaitStop();

	if(d_curPt_no<=1)
	{
		d_curPt_no=1;
	}
	else
		d_curPt_no--;

	int x=0, y=0;
	g_ProgDataEp.GetPosEpc(d_curPt_no, x, y);

	d_run.pMtrEpTabX->MoveAbs(x);
	d_run.pMtrEpTabY->MoveAbs(y);
	d_run.pMtrEpTabX->WaitStop();
	d_run.pMtrEpTabY->WaitStop();

	m_EditCurPt.InitVal(d_curPt_no);
}


void CPrgEpcDlg::OnBnClickedBtnNext()
{
	if (!d_run.Get_AllReadOk())
		return;

	if(d_curPt_no >= g_ProgDataEp.GetPosTotalEpc())
	{
		d_curPt_no=g_ProgDataEp.GetPosTotalEpc();
	}
	else
		d_curPt_no++;	

	int x=0, y=0;
	g_ProgDataEp.GetPosEpc(d_curPt_no, x, y);

	d_run.pMtrEpTabX->MoveAbs(x);
	d_run.pMtrEpTabY->MoveAbs(y);
	d_run.pMtrEpTabX->WaitStop();
	d_run.pMtrEpTabY->WaitStop();

	m_EditCurPt.InitVal(d_curPt_no);
}


void CPrgEpcDlg::OnBnClickedMoveTo()
{
	if (!d_run.Get_AllReadOk())
		return;

	d_curPt_no = m_EditCurPt.GetNval();

	int x=0, y=0;
	g_ProgDataEp.GetPosEpc(d_curPt_no, x, y);

	d_run.pMtrEpTabX->MoveAbs(x);
	d_run.pMtrEpTabY->MoveAbs(y);
	d_run.pMtrEpTabX->WaitStop();
	d_run.pMtrEpTabY->WaitStop();
}


void CPrgEpcDlg::OnBnClickedBtnTest()
{
	g_AutoEp.EpoxyDropClean(TRUE);
}


void CPrgEpcDlg::OnBnClickedBtnZReset()
{
	d_run.EpzMvSafePos();
}


void CPrgEpcDlg::OnBnClickedGetEpcZ1()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditEpcZ1.InitVal(d_run.pMtrEPZ1->GetPos());
}


void CPrgEpcDlg::OnBnClickedMvEpcZ1()
{
	if (!d_run.Get_AllReadOk()) return;

	d_run.pMtrEPZ1->MoveAbs(m_EditEpcZ1.GetNval());
	d_run.pMtrEPZ1->WaitStop();
}


void CPrgEpcDlg::OnBnClickedGetEpcZ2()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditEpcZ2.InitVal(d_run.pMtrEPZ2->GetPos());
}


void CPrgEpcDlg::OnBnClickedMvEpcZ2()
{
	if (!d_run.Get_AllReadOk()) return;

	d_run.pMtrEPZ2->MoveAbs(m_EditEpcZ2.GetNval());
	d_run.pMtrEPZ2->WaitStop();
}