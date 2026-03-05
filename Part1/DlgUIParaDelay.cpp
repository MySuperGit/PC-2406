// DlgUIParaDelay.cpp : 实现文件
//

#include "stdafx.h"
#include "IC_Bond.h"
#include "DlgUIParaDelay.h"
#include "afxdialogex.h"


// DlgUIParaDelay 对话框

IMPLEMENT_DYNAMIC(DlgUIParaDelay, CDialogBasEx)

DlgUIParaDelay::DlgUIParaDelay(CWnd* pParent /*=NULL*/)
	: CDialogBasEx(DlgUIParaDelay::IDD, pParent)
{

}

DlgUIParaDelay::~DlgUIParaDelay()
{
}

void DlgUIParaDelay::DoDataExchange(CDataExchange* pDX)
{
	CDialogBasEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(DlgUIParaDelay, CDialogBasEx)
	ON_WM_PAINT()
	ON_WM_SHOWWINDOW()
	ON_BN_CLICKED(IDC_CHECK_ALG_MODE, &DlgUIParaDelay::OnBnClickedCheckAlgMode)
	ON_BN_CLICKED(IDC_CHECK_PT_ADJ, &DlgUIParaDelay::OnBnClickedCheckPtAdj)
	ON_BN_CLICKED(IDC_CHECK_MISSDIE_OPEN, &DlgUIParaDelay::OnBnClickedCheckMissdieOpen)
	ON_BN_CLICKED(IDC_CHECK_DIE_BOND_DEMO, &DlgUIParaDelay::OnBnClickedCheckDieBondDemo)
END_MESSAGE_MAP()


// DlgUIParaDelay 消息处理程序

BOOL DlgUIParaDelay::OnInitDialog() 
{
	//CDialogBasEx::OnInitDialog();

	int EditID[MACH_BD_DELAY_END-MACH_BD_DELAY_START-1] = {IDC_EDIT1,
		IDC_EDIT2,IDC_EDIT3,IDC_EDIT4,IDC_EDIT5,IDC_EDIT6,
		IDC_EDIT7,IDC_EDIT8,IDC_EDIT9,IDC_EDIT10,IDC_EDIT11,
		IDC_EDIT12,IDC_EDIT13/*,IDC_EDIT14,IDC_EDIT_EJP_CNT,IDC_EDIT_COLLET_CNT/*,IDC_EDIT15,IDC_EDIT16,
		IDC_EDIT17,IDC_EDIT18/*,IDC_EDIT19,IDC_EDIT20,IDC_EDIT21,
		IDC_EDIT22,IDC_EDIT23,IDC_EDIT24,IDC_EDIT25,IDC_EDIT26,
		IDC_EDIT27,IDC_EDIT33,IDC_EDIT34,IDC_EDIT35,IDC_EDIT36,
		IDC_EDIT37,IDC_EDIT38,IDC_EDIT39,IDC_EDIT40,IDC_EDIT41*/
	};
	int EditID_B[MACH_BD_DELAY_END - MACH_BD_DELAY_START - 1] = { IDC_BD_DELAY_1,
		IDC_BD_DELAY_2,IDC_BD_DELAY_3,IDC_BD_DELAY_4,IDC_BD_DELAY_5,IDC_BD_DELAY_6,
		IDC_BD_DELAY_7,IDC_BD_DELAY_8,IDC_BD_DELAY_9,IDC_BD_DELAY_10,IDC_BD_DELAY_11,
		IDC_BD_DELAY_12,IDC_BD_DELAY_13
	};

	int nMin=-1,nVal=0,nMax = 10000000;

	for (int i=0;i<MACH_BD_DELAY_END-MACH_BD_DELAY_START-1;i++)
	{
		m_Edit[i].SubclassDlgItem(EditID[i],this);
		m_Edit[i].InitVal(nVal);
		m_Edit[i].SetParams(nMax,nMin);

		m_Edit_B[i].SubclassDlgItem(EditID_B[i], this);
		m_Edit_B[i].InitVal(nVal);
		m_Edit_B[i].SetParams(nMax, nMin);
	}

	m_EditMissBondCtsA.SubclassDlgItem(IDC_EDIT_MISS_BOND_CNT_A, this);
	m_EditMissBondCtsA.SetParams(100, 0);
	m_EditMissBondCtsA.InitVal(nVal);
	m_EditMissBondCtsB.SubclassDlgItem(IDC_EDIT_MISS_BOND_CNT_B, this);
	m_EditMissBondCtsB.SetParams(100, 0);
	m_EditMissBondCtsB.InitVal(nVal);

	m_Combo.SubclassDlgItem(IDC_COMBO_MODE,this);

	m_Combo.AddString("不校正"); // 不校正
	m_Combo.AddString("组群对点"); // 组群对点
	m_Combo.AddString("单次校正"); // 单次校正

	m_Combo_B.SubclassDlgItem(IDC_COMBO_MODE_B, this);

	m_Combo_B.AddString("不校正"); // 不校正
	m_Combo_B.AddString("组群对点"); // 组群对点
	m_Combo_B.AddString("单次校正"); // 单次校正

	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}

void DlgUIParaDelay::OnPaint() 
{
	CPaintDC dc(this); // device context for painting

	// TODO: Add your message handler code here

	// Do not call CDialog::OnPaint() for painting messages
}


void DlgUIParaDelay::OnShowWindow(BOOL bShow, UINT nStatus) 
{
	CDialog::OnShowWindow(bShow, nStatus);

	if (bShow)
	{
		Update_UI();
		for (int i=0;i<MACH_BD_DELAY_END-MACH_BD_DELAY_START-1;i++)
		{
			m_Edit[i].InitVal(g_MachDat.GetPara((MachID)(MACH_BD_DELAY_START+i+1)));

			m_Edit_B[i].InitVal(g_MachDat.GetPageXPara((MachID)(MACH_BD_DELAY_START + i + 1),1));
		}

		m_Combo.SetCurSel(g_MachDat.GetPara(MACH_BD_ALG_MODE));
		CheckDlgButton(IDC_CHECK_MISSDIE_OPEN, g_MachDat.GetPara(MACH_ENABLE_MISSDIE));

		m_Combo_B.SetCurSel(g_MachDat.GetPara(MACH_BD_ALG_MODE_B));
		CheckDlgButton(IDC_CHECK_MISSDIE_OPEN_B, g_MachDat.GetPara(MACH_ENABLE_MISSDIE_B));

		m_EditMissBondCtsA.InitVal(g_MachDat.GetPara(MACH_MISSBOND_CNT_A));
		m_EditMissBondCtsB.InitVal(g_MachDat.GetPara(MACH_MISSBOND_CNT_B));

	}
	else
	{
		for (int i=0;i<MACH_BD_DELAY_END-MACH_BD_DELAY_START-1;i++)
		{
			g_MachDat.SetPara((MachID)(MACH_BD_DELAY_START+i+1),m_Edit[i].GetNval());

			g_MachDat.SetPageXPara((MachID)(MACH_BD_DELAY_START + i + 1), m_Edit_B[i].GetNval(),1);
		}	
		g_MachDat.SetPara(MACH_BD_ALG_MODE,m_Combo.GetCurSel());
		g_MachDat.SetPara(MACH_ENABLE_MISSDIE, IsDlgButtonChecked(IDC_CHECK_MISSDIE_OPEN));

		g_MachDat.SetPara(MACH_BD_ALG_MODE_B, m_Combo_B.GetCurSel());
		g_MachDat.SetPara(MACH_ENABLE_MISSDIE_B, IsDlgButtonChecked(IDC_CHECK_MISSDIE_OPEN_B));

		g_MachDat.SetPara(MACH_MISSBOND_CNT_A, m_EditMissBondCtsA.GetNval());
		g_MachDat.SetPara(MACH_MISSBOND_CNT_B, m_EditMissBondCtsB.GetNval());

		g_MachDat.Save();
	}
	
}

void DlgUIParaDelay::Update_UI()
{
	BOOL bEnable = FALSE;

	if (g_LogIn.GetCurLogLevel() > 0)
	{
		bEnable = TRUE;
	}

	SetWndEnable(IDC_CHECK_MISSDIE_OPEN, bEnable);
	SetWndEnable(IDC_EDIT_MISS_BOND_CNT_A, bEnable);
	SetWndEnable(IDC_COMBO_MODE, bEnable);
	SetWndEnable(IDC_CHECK_MISSDIE_OPEN_B, bEnable);
	SetWndEnable(IDC_EDIT_MISS_BOND_CNT_B, bEnable);
	SetWndEnable(IDC_COMBO_MODE_B, bEnable);
}


void DlgUIParaDelay::OnBnClickedCheckAlgMode()
{
	//int alg_mode=0;
	//alg_mode = ((CButton*)GetDlgItem(IDC_CHECK_ALG_MODE))->GetCheck();

	//g_ProgDataBd.SetPara(PROG_ALG_MODE,alg_mode);
	//g_ProgDataBd.SaveParaDB();

}


void DlgUIParaDelay::OnBnClickedCheckPtAdj()
{
	//int adj_mode=0;
	//adj_mode = ((CButton*)GetDlgItem(IDC_CHECK_PT_ADJ))->GetCheck();
	//g_ProgDataBd.SetPara(PROG_ADJ_MODE,adj_mode);
	//g_ProgDataBd.SaveParaDB();

}


void DlgUIParaDelay::OnBnClickedCheckMissdieOpen()
{
	//;//IDC_CHECK_MISSDIE_OPEN
	//int mode = ((CButton*)GetDlgItem(IDC_CHECK_MISSDIE_OPEN))->GetCheck();
	//g_ProgDataBd.SetPara(PROG_CHECK_DIE,mode);
	//g_ProgDataBd.SaveParaDB();

}


void DlgUIParaDelay::OnBnClickedCheckDieBondDemo()
{
	//int demo_mode = ((CButton*)GetDlgItem(IDC_CHECK_DIE_BOND_DEMO))->GetCheck();
	//g_ProgDataBd.SetPara(PROG_RUN_MODE,demo_mode);
	//g_ProgDataBd.SaveParaDB();

}
