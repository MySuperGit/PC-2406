// DlgSysTmpCfg.cpp: 实现文件
//

#include "stdafx.h"
#include "IC_Bond.h"
#include "DlgSysTmpCfg.h"

// DlgSysTmpCfg 对话框

IMPLEMENT_DYNAMIC(DlgSysTmpCfg, CDialogBasEx)

DlgSysTmpCfg::DlgSysTmpCfg(CWnd* pParent /*=nullptr*/)
	: CDialogBasEx(IDD_SYS_TMP_CFG, pParent)
{
	m_bSetting = FALSE;
}

DlgSysTmpCfg::~DlgSysTmpCfg(){}

void DlgSysTmpCfg::DoDataExchange(CDataExchange* pDX)
{
	CDialogBasEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_CB_PORT, m_CbComPort);
}


BEGIN_MESSAGE_MAP(DlgSysTmpCfg, CDialogBasEx)
	ON_WM_SHOWWINDOW()
	ON_WM_TIMER()
	ON_MESSAGE(WM_USER_END_EDIT, &DlgSysTmpCfg::OnEndEdit)
	ON_BN_CLICKED(IDC_BUTTON_OPEN_PORT, &DlgSysTmpCfg::OnBnClickedButtonOpenPort)
	ON_CBN_SELCHANGE(IDC_CB_PORT, &DlgSysTmpCfg::OnCbnSelchangeCbPort)
	ON_BN_CLICKED(IDC_BUTTON_OPEN_SET, &DlgSysTmpCfg::OnBnClickedButtonOpenSet)
	ON_BN_CLICKED(IDC_BUTTON_OVER_SET, &DlgSysTmpCfg::OnBnClickedButtonOverSet)
	ON_BN_CLICKED(IDC_RADIO_AT_1, &DlgSysTmpCfg::OnBnClickedRadioAt1)
	ON_BN_CLICKED(IDC_RADIO_AT_2, &DlgSysTmpCfg::OnBnClickedRadioAt2)
	ON_BN_CLICKED(IDC_RADIO_AT_3, &DlgSysTmpCfg::OnBnClickedRadioAt3)
	ON_BN_CLICKED(IDC_RADIO_AT_4, &DlgSysTmpCfg::OnBnClickedRadioAt4)
	ON_BN_CLICKED(IDC_RADIO_AT_5, &DlgSysTmpCfg::OnBnClickedRadioAt5)
	ON_BN_CLICKED(IDC_RADIO_AT_6, &DlgSysTmpCfg::OnBnClickedRadioAt6)
	ON_BN_CLICKED(IDC_RADIO_AT_7, &DlgSysTmpCfg::OnBnClickedRadioAt7)
	ON_BN_CLICKED(IDC_RADIO_AT_8, &DlgSysTmpCfg::OnBnClickedRadioAt8)
	ON_BN_CLICKED(IDC_RADIO_AT_9, &DlgSysTmpCfg::OnBnClickedRadioAt9)
	ON_BN_CLICKED(IDC_RADIO_AT_10, &DlgSysTmpCfg::OnBnClickedRadioAt10)
	ON_BN_CLICKED(IDC_RADIO_OP_11, &DlgSysTmpCfg::OnBnClickedRadioOp11)
	ON_BN_CLICKED(IDC_RADIO_OP_12, &DlgSysTmpCfg::OnBnClickedRadioOp12)
	ON_BN_CLICKED(IDC_RADIO_OP_13, &DlgSysTmpCfg::OnBnClickedRadioOp13)
	ON_BN_CLICKED(IDC_RADIO_OP_14, &DlgSysTmpCfg::OnBnClickedRadioOp14)
	ON_BN_CLICKED(IDC_RADIO_OP_15, &DlgSysTmpCfg::OnBnClickedRadioOp15)
	ON_BN_CLICKED(IDC_RADIO_OP_16, &DlgSysTmpCfg::OnBnClickedRadioOp16)
	ON_BN_CLICKED(IDC_RADIO_OP_17, &DlgSysTmpCfg::OnBnClickedRadioOp17)
	ON_BN_CLICKED(IDC_RADIO_OP_18, &DlgSysTmpCfg::OnBnClickedRadioOp18)
	ON_BN_CLICKED(IDC_RADIO_OP_19, &DlgSysTmpCfg::OnBnClickedRadioOp19)
	ON_BN_CLICKED(IDC_RADIO_OP_20, &DlgSysTmpCfg::OnBnClickedRadioOp20)
END_MESSAGE_MAP()

BOOL DlgSysTmpCfg::OnInitDialog()
{
	CDialogBasEx::OnInitDialog();
	m_CbComPort.AddString("COM1");
	m_CbComPort.AddString("COM2");
	m_CbComPort.AddString("COM3");
	m_CbComPort.AddString("COM4");
	m_CbComPort.AddString("COM5");
	m_CbComPort.AddString("COM6");

	m_CbComPort.SetCurSel(0);


	for (size_t i = 0; i < HOT_AREA_MAX; i++)
	{
		m_sEditCurrT[i].SubclassDlgItem(IDC_EDIT_CUR_T_1 + i, this);
		m_sEditCurrT[i].SetParams(500.0, -100.0, "%.1f");
		m_sEditCurrT[i].InitVal(0.0);

		m_sEditSetT[i].SubclassDlgItem(IDC_EDIT_SET_T_11 + i, this);
		m_sEditSetT[i].SetParams(500.0, -50.00, "%.1f");
		m_sEditSetT[i].InitVal(0.0);

		m_sEditOffSetT[i].SubclassDlgItem(IDC_EDIT_OFFSET_T_21 + i, this);
		m_sEditOffSetT[i].SetParams(50.0, -50.0, "%.1f");
		m_sEditOffSetT[i].InitVal(0.0);

		m_sEditMaxT[i].SubclassDlgItem(IDC_EDIT_MAX_31 + i, this);
		m_sEditMaxT[i].SetParams(50.0, -50.0, "%.1f");
		m_sEditMaxT[i].InitVal(0.0);

		m_sEditMinT[i].SubclassDlgItem(IDC_EDIT_MIN_41 + i, this);
		m_sEditMinT[i].SetParams(50.0, -50.0, "%.1f");
		m_sEditMinT[i].InitVal(0.0);

		m_sRadioAT[i].SubclassDlgItem(IDC_RADIO_AT_1 + i, this);
		m_sRadioOP[i].SubclassDlgItem(IDC_RADIO_OP_11 + i, this);
	}
	m_BtnOpenPort.SubclassDlgItem(IDC_BUTTON_OPEN_PORT, this);
	m_BtnStartSet.SubclassDlgItem(IDC_BUTTON_OPEN_SET, this);
	m_BtnStopSet.SubclassDlgItem(IDC_BUTTON_OVER_SET, this);

	SetTimer(113, 500, 0);
	return TRUE;  
}

void DlgSysTmpCfg::UpdateUI()
{
	BOOL bEnable;// 是否有效
	if (!g_OvenData.IsOpen() || g_LogIn.GetCurLogLevel() < 1)// 串口关闭
	{
		bEnable = FALSE;
		for (int i = 0; i < HOT_AREA_MAX; i++)
		{
			m_sEditCurrT[i].EnableWindow(bEnable);
			m_sEditSetT[i].EnableWindow(bEnable);
			m_sEditOffSetT[i].EnableWindow(bEnable);
			m_sRadioAT[i].EnableWindow(bEnable);
			if (!g_OvenData.IsOpen())
			{
				m_sRadioOP[i].EnableWindow(bEnable);
			}
			m_sEditMaxT[i].EnableWindow(bEnable);
			m_sEditMinT[i].EnableWindow(bEnable);
		}
		GetDlgItem(IDC_BUTTON_OPEN_SET)->EnableWindow(bEnable);
		GetDlgItem(IDC_BUTTON_OVER_SET)->EnableWindow(bEnable);
	}
	else
	{
		
		if (m_bSetting)
		{
			bEnable = TRUE;
			for (int i = 0; i < HOT_AREA_MAX; i++)
			{
				m_sEditSetT[i].EnableWindow(bEnable);
				m_sEditOffSetT[i].EnableWindow(bEnable);
				m_sRadioAT[i].EnableWindow(bEnable);
				m_sRadioOP[i].EnableWindow(TRUE);
				m_sEditMaxT[i].EnableWindow(bEnable);
				m_sEditMinT[i].EnableWindow(bEnable);
			}

			GetDlgItem(IDC_BUTTON_OPEN_SET)->EnableWindow(FALSE);
			GetDlgItem(IDC_BUTTON_OVER_SET)->EnableWindow(TRUE);
		}
		else
		{
			bEnable = FALSE;
			for (int i = 0; i < HOT_AREA_MAX; i++)
			{
				m_sEditSetT[i].EnableWindow(bEnable);
				m_sEditOffSetT[i].EnableWindow(bEnable);
				m_sRadioAT[i].EnableWindow(bEnable);
				m_sRadioOP[i].EnableWindow(TRUE);
				m_sEditMaxT[i].EnableWindow(bEnable);
				m_sEditMinT[i].EnableWindow(bEnable);
			}
			GetDlgItem(IDC_BUTTON_OPEN_SET)->EnableWindow(TRUE);
			GetDlgItem(IDC_BUTTON_OVER_SET)->EnableWindow(FALSE);
		}
	}

	if (g_LogIn.GetCurLogLevel() < 1)
	{
		m_BtnOpenPort.EnableWindow(FALSE);
		m_CbComPort.EnableWindow(FALSE);
	}
	else
	{
		m_BtnOpenPort.EnableWindow(TRUE);
		m_CbComPort.EnableWindow(TRUE);
	}
}

void DlgSysTmpCfg::AutoRefreshData()
{
	for (int i = 0; i < HOT_AREA_MAX; i++)
	{
		m_sEditCurrT[i].InitVal(g_OvenData.GetCurT(i));
		m_sEditSetT[i].InitVal(g_OvenData.GetSetT(i));
		m_sEditOffSetT[i].InitVal(g_OvenData.GetOffSetT(i));
	}
	RefreshAT();
}

void DlgSysTmpCfg::RefreshAT()
{
	for (int i = 0; i < HOT_AREA_MAX; i++)
	{
		m_sRadioAT[i].SetCheck(g_OvenData.GetAT(i));
		m_sRadioOP[i].SetCheck(g_OvenData.GetOP(i)==0?1:0);
	}
}


void DlgSysTmpCfg::OnShowWindow(BOOL bShow, UINT nStatus)
{
	CDialogBasEx::OnShowWindow(bShow, nStatus);
	if (bShow)
	{
		UpdateUI();
		m_CbComPort.SetCurSel(g_MachDat.GetPara(MACH_OVEN_COM_PORT));
		AutoRefreshData();
		for (int i = 0; i < HOT_AREA_MAX; i++)
		{
			m_sEditMaxT[i].InitVal(g_OvenData.GetMaxT(i));
			m_sEditMinT[i].InitVal(g_OvenData.GetMinT(i));
		}
	}
	else
	{
		m_bSetting = FALSE;
		g_OvenData.PauseSend(FALSE);
		g_MachDat.SetPara(MACH_OVEN_COM_PORT, m_CbComPort.GetCurSel());
	}
}


void DlgSysTmpCfg::OnTimer(UINT_PTR nIDEvent)
{
	if (!m_bSetting)
	{
		AutoRefreshData();
	}
	SetDlgItemText(IDC_BUTTON_OPEN_PORT, g_OvenData.IsOpen() ? "关闭串口" : "打开串口");
	
	CDialogBasEx::OnTimer(nIDEvent);
}


void DlgSysTmpCfg::OnBnClickedButtonOpenPort()
{
	if (g_OvenData.IsOpen())
	{
		g_OvenData.ClosePort();
	}
	else
	{
		g_OvenData.OpenPort(m_CbComPort.GetCurSel() + 1);
	}
	UpdateUI();
}


void DlgSysTmpCfg::OnCbnSelchangeCbPort()
{
	//int nPort = m_CbComPort.GetCurSel() + 1;
}


void DlgSysTmpCfg::OnBnClickedButtonOpenSet()
{
	/*int i = -10;
	USHORT ch = abs(i);
	ch = ~ch;
	ch += 1;

	USHORT a = ch -1;
	a = ~a;

	int b = -a;*/

	m_bSetting = TRUE;
	g_OvenData.PauseSend(TRUE);
	UpdateUI();
}


void DlgSysTmpCfg::OnBnClickedButtonOverSet()
{
	m_bSetting = FALSE;
	g_OvenData.PauseSend(FALSE);
	UpdateUI();
}



LRESULT DlgSysTmpCfg::OnEndEdit(WPARAM wp, LPARAM lp)
{
	UINT id = wp;

	if (id >= IDC_EDIT_SET_T_11 && id <= IDC_EDIT_SET_T_20)
	{
		int nIndex = id - IDC_EDIT_SET_T_11;
		g_OvenData.SendSP(nIndex, m_sEditSetT[nIndex].GetFval());
	}
	else if (id >= IDC_EDIT_OFFSET_T_21 && id <= IDC_EDIT_OFFSET_T_30)
	{
		int nIndex = id - IDC_EDIT_OFFSET_T_21;
		g_OvenData.SendSC(nIndex, m_sEditOffSetT[nIndex].GetFval());
	}
	else if (id >= IDC_EDIT_MAX_31 && id <= IDC_EDIT_MAX_40)
	{
		int nIndex = id - IDC_EDIT_MAX_31;
		g_OvenData.SetMax(nIndex, m_sEditMaxT[nIndex].GetFval());
	}
	else if (id >= IDC_EDIT_MIN_41 && id <= IDC_EDIT_MIN_50)
	{
		int nIndex = id - IDC_EDIT_MIN_41;
		g_OvenData.SetMin(nIndex, m_sEditMinT[nIndex].GetFval());
	}
	else
	{
		//
	}
	return 0;
}

void DlgSysTmpCfg::DoClickedRadioAt(int nIndex)
{
	int nCheck = g_OvenData.GetAT(nIndex);
	if (0 == nCheck)
	{
		nCheck = 1;
	}
	else
	{
		nCheck = 0;
	}

	g_OvenData.SendAT(nIndex, 1 == nCheck ? TRUE : FALSE);
	//g_OvenData.ATSwitch(nIndex, nCheck);
	//g_OvenData.SendSetCmd(eSetCmdID(nIndex + Set_Mac1_AT1), nCheck);
	RefreshAT();
}

void DlgSysTmpCfg::OnBnClickedRadioAt1()
{
	DoClickedRadioAt(0);
}


void DlgSysTmpCfg::OnBnClickedRadioAt2()
{
	DoClickedRadioAt(1);
}


void DlgSysTmpCfg::OnBnClickedRadioAt3()
{
	DoClickedRadioAt(2);
}


void DlgSysTmpCfg::OnBnClickedRadioAt4()
{
	DoClickedRadioAt(3);
}


void DlgSysTmpCfg::OnBnClickedRadioAt5()
{
	DoClickedRadioAt(4);
}


void DlgSysTmpCfg::OnBnClickedRadioAt6()
{
	DoClickedRadioAt(5);
}


void DlgSysTmpCfg::OnBnClickedRadioAt7()
{
	DoClickedRadioAt(6);
}


void DlgSysTmpCfg::OnBnClickedRadioAt8()
{
	DoClickedRadioAt(7);
}


void DlgSysTmpCfg::OnBnClickedRadioAt9()
{
	DoClickedRadioAt(8);
}


void DlgSysTmpCfg::OnBnClickedRadioAt10()
{
	DoClickedRadioAt(9);
}

void DlgSysTmpCfg::DoClickedRadioOp(int nIndex)
{
	int nCheck = g_OvenData.GetOP(nIndex);
	if (0 == nCheck)
	{
		nCheck = 1;
	}
	else
	{
		nCheck = 0;
	}
	g_OvenData.PauseSend(TRUE);
	g_OvenData.SendOP(nIndex, 0==nCheck?TRUE:FALSE);
	Sleep(200);
	g_OvenData.PauseSend(FALSE);
	//g_OvenData.SendSetCmd(eSetCmdID(nIndex + Set_Mac1_OP1), nCheck);
	RefreshAT();
}


void DlgSysTmpCfg::OnBnClickedRadioOp11()
{
	DoClickedRadioOp(0);
}


void DlgSysTmpCfg::OnBnClickedRadioOp12()
{
	DoClickedRadioOp(1);
}


void DlgSysTmpCfg::OnBnClickedRadioOp13()
{
	DoClickedRadioOp(2);
}


void DlgSysTmpCfg::OnBnClickedRadioOp14()
{
	DoClickedRadioOp(3);
}


void DlgSysTmpCfg::OnBnClickedRadioOp15()
{
	DoClickedRadioOp(4);
}


void DlgSysTmpCfg::OnBnClickedRadioOp16()
{
	DoClickedRadioOp(5);
}


void DlgSysTmpCfg::OnBnClickedRadioOp17()
{
	DoClickedRadioOp(6);
}


void DlgSysTmpCfg::OnBnClickedRadioOp18()
{
	DoClickedRadioOp(7);
}


void DlgSysTmpCfg::OnBnClickedRadioOp19()
{
	DoClickedRadioOp(8);
}


void DlgSysTmpCfg::OnBnClickedRadioOp20()
{
	DoClickedRadioOp(9);
}
