// DlgUiSysDnPk.cpp : 实现文件
//

#include "stdafx.h"
#include "IC_Bond.h"
#include "DlgUiSysDnPk.h"
#include "afxdialogex.h"


// DlgUiSysDnPk 对话框

IMPLEMENT_DYNAMIC(DlgUiSysDnPk, CDialogBasEx)

DlgUiSysDnPk::DlgUiSysDnPk(CWnd* pParent /*=NULL*/)
	: CDialogBasEx(DlgUiSysDnPk::IDD, pParent)
{

}

DlgUiSysDnPk::~DlgUiSysDnPk()
{
	if (m_pAllBtn)
	{
		delete [] m_pAllBtn;
	}
}

void DlgUiSysDnPk::DoDataExchange(CDataExchange* pDX)
{
	CDialogBasEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_COM_SJ_ROLLBACK_SPEED, m_comRollbackSpeed);
}


BEGIN_MESSAGE_MAP(DlgUiSysDnPk, CDialogBasEx)
	ON_WM_SHOWWINDOW()
	ON_BN_CLICKED(IDC_GET_PK_Z_READY_POS, &DlgUiSysDnPk::OnBnClickedGetPkZReadyPos)
	ON_BN_CLICKED(IDC_MV_PK_Z_READY_POS, &DlgUiSysDnPk::OnBnClickedMvPkZReadyPos)
	ON_BN_CLICKED(IDC_GET_SJTAB_PK_Y_POS, &DlgUiSysDnPk::OnBnClickedGetSjtabPkYPos)
	ON_BN_CLICKED(IDC_MV_SJTAB_PK_Y_POS, &DlgUiSysDnPk::OnBnClickedMvSjtabPkYPos)
	ON_BN_CLICKED(IDC_GET_SJTAB_PUT_Y_POS, &DlgUiSysDnPk::OnBnClickedGetSjtabPutYPos)
	ON_BN_CLICKED(IDC_MV_SJTAB_PUT_Y_POS, &DlgUiSysDnPk::OnBnClickedMvSjtabPutYPos)
	ON_BN_CLICKED(IDC_GET_PK_PREP_PUT_Z_POS, &DlgUiSysDnPk::OnBnClickedGetPkPrepPutZPos)
	ON_BN_CLICKED(IDC_MV_PK_PREP_PUT_Z_POS, &DlgUiSysDnPk::OnBnClickedMvPkPrepPutZPos)
	ON_BN_CLICKED(IDC_GET_PK_PUT_Z_POS, &DlgUiSysDnPk::OnBnClickedGetPkPutZPos)
	ON_BN_CLICKED(IDC_MV_PK_PUT_Z_POS, &DlgUiSysDnPk::OnBnClickedMvPkPutZPos)
	ON_BN_CLICKED(IDC_GET_BDTAB_PUT_Y_POS, &DlgUiSysDnPk::OnBnClickedGetBdtabPutYPos)
	ON_BN_CLICKED(IDC_MV_BDTAB_PUT_Y_POS, &DlgUiSysDnPk::OnBnClickedMvBdtabPutYPos)
	ON_BN_CLICKED(IDC_GET_BD_PREP_PUT_Z_POS, &DlgUiSysDnPk::OnBnClickedGetBdPrepPutZPos)
	ON_BN_CLICKED(IDC_MV_BD_PREP_PUT_Z_POS, &DlgUiSysDnPk::OnBnClickedMvBdPrepPutZPos)
	ON_BN_CLICKED(IDC_GET_BD_PUT_Z_POS, &DlgUiSysDnPk::OnBnClickedGetBdPutZPos)
	ON_BN_CLICKED(IDC_MV_BD_PUT_Z_POS, &DlgUiSysDnPk::OnBnClickedMvBdPutZPos)
	ON_BN_CLICKED(IDC_GET_SJ_READY_Z_POS, &DlgUiSysDnPk::OnBnClickedGetSjReadyZPos)
	ON_BN_CLICKED(IDC_MV_SJ_READY_Z_POS, &DlgUiSysDnPk::OnBnClickedMvSjReadyZPos)
	ON_BN_CLICKED(IDC_GET_SJ_SJ_Z_POS, &DlgUiSysDnPk::OnBnClickedGetSjSjZPos)
	ON_BN_CLICKED(IDC_MV_SJ_SJ_Z_POS, &DlgUiSysDnPk::OnBnClickedMvSjSjZPos)
	ON_BN_CLICKED(IDC_MV_SJ_START_X_POS, &DlgUiSysDnPk::OnBnClickedMvSjStartXPos)
	ON_BN_CLICKED(IDC_GET_SJ_END_X_POS, &DlgUiSysDnPk::OnBnClickedGetSjEndXPos)
	ON_BN_CLICKED(IDC_MV_SJ_END_X_POS, &DlgUiSysDnPk::OnBnClickedMvSjEndXPos)
	ON_BN_CLICKED(IDC_GET_SJTAB_IN_Y_POS, &DlgUiSysDnPk::OnBnClickedGetSjtabInYPos)
	ON_BN_CLICKED(IDC_MV_SJTAB_IN_Y_POS, &DlgUiSysDnPk::OnBnClickedMvSjtabInYPos)
	ON_BN_CLICKED(IDC_GET_SJTAB_SJ_Y_POS, &DlgUiSysDnPk::OnBnClickedGetSjtabSjYPos)
	ON_BN_CLICKED(IDC_MV_SJTAB_SJ_Y_POS, &DlgUiSysDnPk::OnBnClickedMvSjtabSjYPos)
	ON_BN_CLICKED(IDC_GET_SJ_START_X_POS, &DlgUiSysDnPk::OnBnClickedGetSjStartXPos)
	ON_BN_CLICKED(IDC_GET_SJTAB_GET_Z_POS, &DlgUiSysDnPk::OnBnClickedGetSjtabGetZPos)
	ON_BN_CLICKED(IDC_MV_SJTAB_GET_Z_POS, &DlgUiSysDnPk::OnBnClickedMvSjtabGetZPos)
	ON_BN_CLICKED(IDC_BTN_SJ_ZERO_SET, &DlgUiSysDnPk::OnBnClickedBtnSjZeroSet)
	ON_BN_CLICKED(IDC_GET_SJTAB_IN_X_POS, &DlgUiSysDnPk::OnBnClickedGetSjtabInXPos)
	ON_BN_CLICKED(IDC_MV_SJTAB_IN_X_POS, &DlgUiSysDnPk::OnBnClickedMvSjtabInXPos)
	ON_BN_CLICKED(IDC_GET_SJTAB_SJ_X_POS, &DlgUiSysDnPk::OnBnClickedGetSjtabSjXPos)
	ON_BN_CLICKED(IDC_MV_SJTAB_SJ_X_POS, &DlgUiSysDnPk::OnBnClickedMvSjtabSjXPos)
	ON_BN_CLICKED(IDC_GET_PRPE_INS_PK_Y_POS, &DlgUiSysDnPk::OnBnClickedGetPrpeInsPkYPos)
	ON_BN_CLICKED(IDC_MV_PRPE_INS_PK_Y_POS, &DlgUiSysDnPk::OnBnClickedMvPrpeInsPkYPos)
	ON_BN_CLICKED(IDC_MV_SJ_ROLLBACK_Z_TEST, &DlgUiSysDnPk::OnBnClickedMvSjRollbackZTest)
END_MESSAGE_MAP()


// DlgUiSysDnPk 消息处理程序

BOOL DlgUiSysDnPk::OnInitDialog()
{
	CDialogBasEx::OnInitDialog();
	m_EditPkZReadyPos.SubclassDlgItem(IDC_EDIT_PK_Z_READY_POS,this);
	m_EditSjTabPkYPos.SubclassDlgItem(IDC_EDIT_SJTAB_PK_Y_POS,this);
	m_EditPkZOffPos.SubclassDlgItem(IDC_EDIT_PK_Z_OFF_POS,this);
	m_EditSjtabPutYPos.SubclassDlgItem(IDC_EDIT_SJTAB_PUT_Y_POS,this);
	m_EditPkPrepPutZPos.SubclassDlgItem(IDC_EDIT_PK_PREP_PUT_Z_POS,this);
	m_EditPkPutZPos.SubclassDlgItem(IDC_EDIT_PK_PUT_Z_POS,this);
	m_EditBdtabPutYPos.SubclassDlgItem(IDC_EDIT_BDTAB_PUT_Y_POS,this);
	m_EditBdPrepPutZPos.SubclassDlgItem(IDC_EDIT_BD_PREP_PUT_Z_POS,this);
	m_EditBdPutZPos.SubclassDlgItem(IDC_EDIT_BD_PUT_Z_POS,this);
	m_EditSjReadyZPos.SubclassDlgItem(IDC_EDIT_SJ_READY_Z_POS,this);
	m_EditSjSjZPos.SubclassDlgItem(IDC_EDIT_SJ_SJ_Z_POS,this);
	m_EditSjStartXPos.SubclassDlgItem(IDC_EDIT_SJ_START_X_POS,this);
	m_EditSjEndXPos.SubclassDlgItem(IDC_EDIT_SJ_END_X_POS,this);
	m_EditSjTimes.SubclassDlgItem(IDC_EDIT_SJ_TIMNES,this);
	m_EditSjtabInXPos.SubclassDlgItem(IDC_EDIT_SJTAB_IN_X_POS,this);
	m_EditSjtabInYPos.SubclassDlgItem(IDC_EDIT_SJTAB_IN_Y_POS, this);
	m_EditSjtabSjXPos.SubclassDlgItem(IDC_EDIT_SJTAB_SJ_X_POS,this);	
	m_EditSjtabSjYPos.SubclassDlgItem(IDC_EDIT_SJTAB_SJ_Y_POS, this);
	m_IoChkDnPkVac.SubclassDlgItem(IDC_CHK_DNPK_VAC,this);
	m_IoChkSendVac.SubclassDlgItem(IDC_CHK_SEND_VAC,this);
	m_IoChkDnPkSyn.SubclassDlgItem(IDC_CHK_DNPK_UD_SYN, this);
	m_IoChkSendSyn.SubclassDlgItem(IDC_CHK_SEND_UD_SYN, this);
	m_IoChkSjSyn1.SubclassDlgItem(IDC_CHK_SJ_SYN1, this);
	m_IoChkSjSyn2.SubclassDlgItem(IDC_CHK_SJ_SYN2, this);
	m_EditSjTabGetZPos.SubclassDlgItem(IDC_EDIT_SJTAB_GET_Z_POS,this);
	m_EditSJ_MAX_TIMES.SubclassDlgItem(IDC_EDIT_SJ_MAX_TIMES,this);
	m_EditSJ_CUR_TIMES.SubclassDlgItem(IDC_EDIT_SJ_CUR_TIMES,this);
	m_EditWbATimes.SubclassDlgItem(IDC_EDIT_WB_A_TIMES, this);
	m_EditWbBTimes.SubclassDlgItem(IDC_EDIT_WB_B_TIMES, this);
	m_EditPrepInsPkYPos.SubclassDlgItem(IDC_EDIT_PRPE_INS_PK_Y_POS, this);
	m_EsitSJRollbackPos.SubclassDlgItem(IDC_EDIT_SJ_ROLLBACK_POS, this);		// 脱胶高度
	m_EsitSJRollbackTime.SubclassDlgItem(IDC_EDIT_SJ_ROLLBACK_TIME, this);
	m_EsitSJRollbackNum.SubclassDlgItem(IDC_EDIT_SJ_ROLLBACK_NUM, this);


	int nMin=-200000,nVal=0,nMax = 200000000;
	m_EditPkZReadyPos.SetParams(nMax,nMin);
	m_EditSjTabPkYPos.SetParams(nMax,nMin);
	m_EditPkZOffPos.SetParams(nMax,nMin);
	m_EditSjtabPutYPos.SetParams(nMax,nMin);
	m_EditPkPrepPutZPos.SetParams(nMax,nMin);
	m_EditPkPutZPos.SetParams(nMax,nMin);
	m_EditBdtabPutYPos.SetParams(nMax,nMin);
	m_EditBdPrepPutZPos.SetParams(nMax,nMin);
	m_EditBdPutZPos.SetParams(nMax,nMin);
	m_EditSjReadyZPos.SetParams(nMax,nMin);
	m_EditSjSjZPos.SetParams(nMax,nMin);
	m_EditSjStartXPos.SetParams(nMax,nMin);
	m_EditSjEndXPos.SetParams(nMax,nMin);
	m_EditSjtabInXPos.SetParams(nMax,nMin);
	m_EditSjtabInYPos.SetParams(nMax, nMin);
	m_EditSjtabSjXPos.SetParams(nMax, nMin);
	m_EditSjtabSjYPos.SetParams(nMax,nMin);
	m_EditSjTabGetZPos.SetParams(nMax,nMin);
	m_EditSJ_MAX_TIMES.SetParams(nMax,0);
	m_EditSJ_CUR_TIMES.SetParams(nMax,0);
	m_EditWbATimes.SetParams(nMax, 0);
	m_EditWbBTimes.SetParams(nMax, 0);
	m_EditPrepInsPkYPos.SetParams(nMax, 0);
	m_EsitSJRollbackPos.SetParams(nMax, 0);
	nMax = 20,nMin = 0;
	m_EditSjTimes.SetParams(nMax,nMin);
	m_EditSjTimes.SetParams(5000,0);
	m_EditSjTimes.SetParams(5,0);
	m_VecBtnID.push_back(IDC_GET_PK_Z_READY_POS);
	m_VecBtnID.push_back(IDC_GET_SJTAB_PK_Y_POS);
	m_VecBtnID.push_back(IDC_GET_SJTAB_PUT_Y_POS);
	m_VecBtnID.push_back(IDC_GET_PK_PREP_PUT_Z_POS);
	m_VecBtnID.push_back(IDC_GET_PK_PUT_Z_POS);
	m_VecBtnID.push_back(IDC_GET_BDTAB_PUT_Y_POS);
	m_VecBtnID.push_back(IDC_GET_BD_PREP_PUT_Z_POS);
	m_VecBtnID.push_back(IDC_GET_BD_PUT_Z_POS);
	m_VecBtnID.push_back(IDC_MV_PK_Z_READY_POS);
	m_VecBtnID.push_back(IDC_MV_SJTAB_PK_Y_POS);
	m_VecBtnID.push_back(IDC_MV_SJTAB_PUT_Y_POS);
	m_VecBtnID.push_back(IDC_MV_PK_PREP_PUT_Z_POS);
	m_VecBtnID.push_back(IDC_MV_PK_PUT_Z_POS);
	m_VecBtnID.push_back(IDC_MV_BDTAB_PUT_Y_POS);
	m_VecBtnID.push_back(IDC_MV_BD_PREP_PUT_Z_POS);
	m_VecBtnID.push_back(IDC_MV_BD_PUT_Z_POS);
	m_VecBtnID.push_back(IDC_GET_SJ_READY_Z_POS);
	m_VecBtnID.push_back(IDC_GET_SJ_SJ_Z_POS);
	m_VecBtnID.push_back(IDC_GET_SJ_START_X_POS);
	m_VecBtnID.push_back(IDC_GET_SJ_END_X_POS);
	m_VecBtnID.push_back(IDC_GET_SJTAB_IN_X_POS);
	m_VecBtnID.push_back(IDC_GET_SJTAB_IN_Y_POS);
	m_VecBtnID.push_back(IDC_GET_SJTAB_SJ_X_POS);
	m_VecBtnID.push_back(IDC_GET_SJTAB_SJ_Y_POS);
	m_VecBtnID.push_back(IDC_MV_SJ_READY_Z_POS);
	m_VecBtnID.push_back(IDC_MV_SJ_SJ_Z_POS);
	m_VecBtnID.push_back(IDC_MV_SJ_START_X_POS);
	m_VecBtnID.push_back(IDC_MV_SJ_END_X_POS);
	m_VecBtnID.push_back(IDC_MV_SJTAB_IN_X_POS);
	m_VecBtnID.push_back(IDC_MV_SJTAB_IN_Y_POS);
	m_VecBtnID.push_back(IDC_MV_SJTAB_SJ_X_POS);
	m_VecBtnID.push_back(IDC_MV_SJTAB_SJ_Y_POS);
	m_VecBtnID.push_back(IDC_GET_SJTAB_GET_Z_POS);
	m_VecBtnID.push_back(IDC_MV_SJTAB_GET_Z_POS);
	m_VecBtnID.push_back(IDC_BTN_SJ_ZERO_SET);
	m_VecBtnID.push_back(IDC_GET_PRPE_INS_PK_Y_POS);
	m_VecBtnID.push_back(IDC_MV_PRPE_INS_PK_Y_POS);// 取料爪回退距离

	m_iMaxBtn = m_VecBtnID.size();
	m_pAllBtn= new CButtonEx[m_iMaxBtn];
	for (int i=0;i<m_iMaxBtn;i++)
	{
		m_pAllBtn[i].SubclassDlgItem(m_VecBtnID[i],this);
	}

	m_ComboSj.SubclassDlgItem(IDC_COMBO_SJ, this);
	m_ComboSj.AddString("A网板");
	m_ComboSj.AddString("B网板");
	m_comRollbackSpeed.AddString("关闭脱胶");
	m_comRollbackSpeed.AddString("速度 1");
	m_comRollbackSpeed.AddString("速度 2");
	m_comRollbackSpeed.AddString("速度 3");
	m_comRollbackSpeed.AddString("速度 4");
	m_comRollbackSpeed.AddString("速度 5");
	return TRUE;  // return TRUE unless you set the focus to a control
	// 异常: OCX 属性页应返回 FALSE
}


void DlgUiSysDnPk::OnShowWindow(BOOL bShow, UINT nStatus)
{
	CDialogBasEx::OnShowWindow(bShow, nStatus);
	if (bShow)
	{
		Update_UI();
		m_EditPkZReadyPos.InitVal(g_MachDat.GetPara(MACH_DN_PK_Z_READY_POS));
		m_EditSjTabPkYPos.InitVal(g_MachDat.GetPara(MACH_DN_SJTAB_PK_Y_POS));
		m_EditPkZOffPos.InitVal(g_MachDat.GetPara(MACH_DN_PK_Z_OFF_POS));
		m_EditSjtabPutYPos.InitVal(g_MachDat.GetPara(MACH_DN_SJTAB_PUT_Y_POS));
		m_EditPkPrepPutZPos.InitVal(g_MachDat.GetPara(MACH_DN_PK_PREP_PUT_Z_POS));
		m_EditPkPutZPos.InitVal(g_MachDat.GetPara(MACH_DN_PK_PUT_Z_POS));
		m_EditBdtabPutYPos.InitVal(g_MachDat.GetPara(MACH_DN_BDTAB_PUT_Y_POS));
		m_EditBdPrepPutZPos.InitVal(g_MachDat.GetPara(MACH_DN_BD_PREP_PUT_Z_POS));
		m_EditBdPutZPos.InitVal(g_MachDat.GetPara(MACH_DN_BD_PUT_Z_POS));
		m_EditSjReadyZPos.InitVal(g_MachDat.GetPara(MACH_DN_SJ_READY_Z_POS));
		m_EditSjSjZPos.InitVal(g_MachDat.GetPara(MACH_DN_SJ_SJ_Z_POS));
		m_EditSjStartXPos.InitVal(g_MachDat.GetPara(MACH_DN_SJ_START_X_POS));
		m_EditSjEndXPos.InitVal(g_MachDat.GetPara(MACH_DN_SJ_END_X_POS));
		m_EditSjTimes.InitVal(g_MachDat.GetPara(MACH_DN_SJ_TIMES));
		m_EditSjtabInXPos.InitVal(g_MachDat.GetPara(MACH_DN_SJTAB_IN_X_POS));
		m_EditSjtabInYPos.InitVal(g_MachDat.GetPara(MACH_DN_SJTAB_IN_Y_POS));
		m_EditSjtabSjXPos.InitVal(g_MachDat.GetPara(MACH_DN_SJTAB_SJ_X_POS));
		m_EditSjtabSjYPos.InitVal(g_MachDat.GetPara(MACH_DN_SJTAB_SJ_Y_POS));

		// 取料爪----------------------------------------------------------------------------------------------------
		/*m_IoChkDnPkVac.Init(d_run.pOutBit[OUT_PK_CLAW_VAC]);
		m_IoChkDnPkSyn.Init(d_run.pOutBit[OUT_PK_CLAW_UD_SYN]);*/
		if (g_AutoPkDn.m_pClaw)
		{
			m_IoChkDnPkVac.SetWindowTextA(g_AutoPkDn.m_pClaw->strUserName + "真空");
			m_IoChkDnPkVac.Init(g_AutoPkDn.m_pClaw->pOutBitVac);

			m_IoChkDnPkSyn.SetWindowTextA(g_AutoPkDn.m_pClaw->strUserName + "气缸");
			if (g_AutoPkDn.m_pClaw->pSynClawZ != NULL)
			{
				m_IoChkDnPkSyn.Init(g_AutoPkDn.m_pClaw->pSynClawZ);
			}
			else
			{
				m_IoChkDnPkSyn.ShowWindow(FALSE);
			}
		}
		else
		{
			m_IoChkDnPkVac.ShowWindow(FALSE);
			m_IoChkDnPkSyn.ShowWindow(FALSE);
		}

		
		// 1#送料爪----------------------------------------------------------------------------------------------------
		m_IoChkSendVac.Init(d_run.pOutBit[OUT_SEND_CLAW1_VAC]);
		m_IoChkSendSyn.Init(d_run.pOutBit[OUT_SEND1_UD_SYN]);

		m_IoChkSjSyn1.Init(d_run.pOutBit[OUT_SJ_SYN1]);
		m_IoChkSjSyn2.Init(d_run.pOutBit[OUT_SJ_SYN2]);

		m_EditSjTabGetZPos.InitVal(g_MachDat.GetPara(MACH_DN_SJTAB_GET_Z_POS));

		m_EditSJ_MAX_TIMES.InitVal(g_MachDat.GetPara(MACH_DN_SJ_MAX_TIMES));
		m_EditSJ_CUR_TIMES.InitVal(g_MachDat.GetPara(MACH_DN_SJ_CUR_TIMES));

		m_ComboSj.SetCurSel(g_MachDat.GetPara(MACH_SJ_MODE));
		m_comRollbackSpeed.SetCurSel(g_MachDat.GetPara(MACH_PRPE_SJ_ROLLBACK_SPEED));

		m_EditWbATimes.InitVal(g_MachDat.GetPara(MACH_WB_A_MAX_TIMES));
		m_EditWbBTimes.InitVal(g_MachDat.GetPara(MACH_WB_B_MAX_TIMES));

		m_EditPrepInsPkYPos.InitVal(g_MachDat.GetPara(MACH_PRPE_INS_PK_Y_POS));
		m_EsitSJRollbackPos.InitVal(g_MachDat.GetPara(MACH_PRPE_SJ_ROLLBACK_POS));
	}
	else
	{
		g_MachDat.SetPara(MACH_DN_PK_Z_READY_POS,m_EditPkZReadyPos.GetNval());
		g_MachDat.SetPara(MACH_DN_SJTAB_PK_Y_POS,m_EditSjTabPkYPos.GetNval());
		g_MachDat.SetPara(MACH_DN_PK_Z_OFF_POS,m_EditPkZOffPos.GetNval());
		g_MachDat.SetPara(MACH_DN_SJTAB_PUT_Y_POS,m_EditSjtabPutYPos.GetNval());
		g_MachDat.SetPara(MACH_DN_PK_PREP_PUT_Z_POS,m_EditPkPrepPutZPos.GetNval());
		g_MachDat.SetPara(MACH_DN_PK_PUT_Z_POS,m_EditPkPutZPos.GetNval());
		g_MachDat.SetPara(MACH_DN_PK_PUT_Z_POS,m_EditPkPutZPos.GetNval());
		g_MachDat.SetPara(MACH_DN_BDTAB_PUT_Y_POS,m_EditBdtabPutYPos.GetNval());
		g_MachDat.SetPara(MACH_DN_BD_PREP_PUT_Z_POS,m_EditBdPrepPutZPos.GetNval());
		g_MachDat.SetPara(MACH_DN_BD_PUT_Z_POS,m_EditBdPutZPos.GetNval());


		g_MachDat.SetPara(MACH_DN_SJ_READY_Z_POS,m_EditSjReadyZPos.GetNval());
		g_MachDat.SetPara(MACH_DN_SJ_SJ_Z_POS,m_EditSjSjZPos.GetNval());
		g_MachDat.SetPara(MACH_DN_SJ_START_X_POS,m_EditSjStartXPos.GetNval());
		g_MachDat.SetPara(MACH_DN_SJ_END_X_POS,m_EditSjEndXPos.GetNval());
		g_MachDat.SetPara(MACH_DN_SJ_TIMES,m_EditSjTimes.GetNval());

		g_MachDat.SetPara(MACH_DN_SJTAB_IN_X_POS,m_EditSjtabInXPos.GetNval());
		g_MachDat.SetPara(MACH_DN_SJTAB_IN_Y_POS, m_EditSjtabInYPos.GetNval());
		g_MachDat.SetPara(MACH_DN_SJTAB_SJ_X_POS, m_EditSjtabSjXPos.GetNval());
		g_MachDat.SetPara(MACH_DN_SJTAB_SJ_Y_POS,m_EditSjtabSjYPos.GetNval());

		g_MachDat.SetPara(MACH_DN_SJTAB_GET_Z_POS,m_EditSjTabGetZPos.GetNval());

		g_MachDat.SetPara(MACH_DN_SJ_MAX_TIMES,m_EditSJ_MAX_TIMES.GetNval());
		g_MachDat.SetPara(MACH_DN_SJ_CUR_TIMES,m_EditSJ_CUR_TIMES.GetNval());

		g_MachDat.SetPara(MACH_SJ_MODE, m_ComboSj.GetCurSel());
		g_MachDat.SetPara(MACH_PRPE_SJ_ROLLBACK_SPEED, m_comRollbackSpeed.GetCurSel());

		g_MachDat.SetPara(MACH_WB_A_MAX_TIMES, m_EditWbATimes.GetNval());
		g_MachDat.SetPara(MACH_WB_B_MAX_TIMES, m_EditWbBTimes.GetNval());

		g_MachDat.SetPara(MACH_PRPE_INS_PK_Y_POS, m_EditPrepInsPkYPos.GetNval());
		g_MachDat.SetPara(MACH_PRPE_SJ_ROLLBACK_POS, m_EsitSJRollbackPos.GetNval());

		d_run.pMtrDnPkZ->MoveAbs(g_MachDat.GetPara(MACH_DN_PK_Z_READY_POS));
		d_run.pMtrDnSjZ->MoveAbs(g_MachDat.GetPara(MACH_DN_SJ_READY_Z_POS));
		g_MachDat.Save();
		d_run.pMtrDnPkZ->WaitStop();
		d_run.pMtrDnSjZ->WaitStop();
	}
}

void DlgUiSysDnPk::Update_UI()
{
	int rt = g_LogIn.GetCurLogLevel();
	BOOL rt1 = FALSE;
	if (rt <= 0)
	{
		rt1 = TRUE;
	}

	m_EditPkZReadyPos.SetReadOnly(rt1);
	m_EditSjTabPkYPos.SetReadOnly(rt1);
	m_EditPkZOffPos.SetReadOnly(rt1);
	m_EditSjtabPutYPos.SetReadOnly(rt1);
	m_EditPkPrepPutZPos.SetReadOnly(rt1);
	m_EditPkPutZPos.SetReadOnly(rt1);
	m_EditBdtabPutYPos.SetReadOnly(rt1);
	m_EditBdPrepPutZPos.SetReadOnly(rt1);
	m_EditBdPutZPos.SetReadOnly(rt1);
	m_EditSjReadyZPos.SetReadOnly(rt1);
	m_EditSjSjZPos.SetReadOnly(rt1);
	m_EditSjStartXPos.SetReadOnly(rt1);
	m_EditSjEndXPos.SetReadOnly(rt1);
	m_EditSjTimes.SetReadOnly(rt1);
	m_EditSjtabInXPos.SetReadOnly(rt1);
	m_EditSjtabInYPos.SetReadOnly(rt1);
	m_EditSjtabSjXPos.SetReadOnly(rt1);
	m_EditSjtabSjYPos.SetReadOnly(rt1);
	m_EditSjTabGetZPos.SetReadOnly(rt1);
	m_EditSJ_MAX_TIMES.SetReadOnly(rt1);
	m_EditSJ_CUR_TIMES.SetReadOnly(rt1);
	m_EditPrepInsPkYPos.SetReadOnly(rt1);
	m_EsitSJRollbackPos.SetReadOnly(rt1);
	rt1=!rt1;

	GetDlgItem(IDC_GET_PK_Z_READY_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_SJTAB_PK_Y_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_SJTAB_PUT_Y_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_PK_PREP_PUT_Z_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_PK_PUT_Z_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_BDTAB_PUT_Y_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_BD_PREP_PUT_Z_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_BD_PUT_Z_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_SJ_READY_Z_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_SJ_SJ_Z_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_SJ_START_X_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_SJ_END_X_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_SJTAB_IN_Y_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_SJTAB_SJ_Y_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_SJTAB_IN_X_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_SJTAB_SJ_X_POS)->EnableWindow(rt1);

	GetDlgItem(IDC_GET_SJTAB_GET_Z_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_BTN_SJ_ZERO_SET)->EnableWindow(rt1);

	GetDlgItem(IDC_COMBO_SJ)->EnableWindow(rt1);
	GetDlgItem(IDC_COM_SJ_ROLLBACK_SPEED)->EnableWindow(rt1);
	GetDlgItem(IDC_EDIT_WB_A_TIMES)->EnableWindow(rt1);
	GetDlgItem(IDC_EDIT_WB_B_TIMES)->EnableWindow(rt1);
	
	GetDlgItem(IDC_GET_PRPE_INS_PK_Y_POS)->EnableWindow(rt1);
	GetDlgItem(IDC_GET_PRPE_INS_PK_Y_POS)->EnableWindow(rt1);
}

void DlgUiSysDnPk::OnBnClickedGetPkZReadyPos()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditPkZReadyPos.InitVal(d_run.pMtrDnPkZ->GetPos());
}


void DlgUiSysDnPk::OnBnClickedMvPkZReadyPos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrDnPkZ->MoveAbs(m_EditPkZReadyPos.GetNval());
	d_run.pMtrDnPkZ->WaitStop();
}


void DlgUiSysDnPk::OnBnClickedGetSjtabPkYPos()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditSjTabPkYPos.InitVal(g_AutoPkDn.m_pClaw->pMtrClawX->GetPos());
}


void DlgUiSysDnPk::OnBnClickedMvSjtabPkYPos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrDnPkZ->MoveAbs(m_EditPkZReadyPos.GetNval());
	d_run.pMtrDnPkZ->WaitStop();

	g_AutoPkDn.m_pClaw->pMtrClawX->MoveAbs(m_EditSjTabPkYPos.GetNval());
	g_AutoPkDn.m_pClaw->pMtrClawX->WaitStop();
}


void DlgUiSysDnPk::OnBnClickedGetSjtabPutYPos()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditSjtabPutYPos.InitVal(g_AutoPkDn.m_pClaw->pMtrClawX->GetPos());
}


void DlgUiSysDnPk::OnBnClickedMvSjtabPutYPos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrDnPkZ->MoveAbs(m_EditPkZReadyPos.GetNval());
	d_run.pMtrDnPkZ->WaitStop();

	g_AutoPkDn.m_pClaw->pMtrClawX->MoveAbs(m_EditSjtabPutYPos.GetNval());
	g_AutoPkDn.m_pClaw->pMtrClawX->WaitStop();
}


void DlgUiSysDnPk::OnBnClickedGetPkPrepPutZPos()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditPkPrepPutZPos.InitVal(d_run.pMtrDnPkZ->GetPos());
}


void DlgUiSysDnPk::OnBnClickedMvPkPrepPutZPos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrDnPkZ->MoveAbs(m_EditPkPrepPutZPos.GetNval());
	d_run.pMtrDnPkZ->WaitStop();
}


void DlgUiSysDnPk::OnBnClickedGetPkPutZPos()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditPkPutZPos.InitVal(d_run.pMtrDnPkZ->GetPos());
}


void DlgUiSysDnPk::OnBnClickedMvPkPutZPos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrDnPkZ->MoveAbs(m_EditPkPutZPos.GetNval());
	d_run.pMtrDnPkZ->WaitStop();
}


void DlgUiSysDnPk::OnBnClickedGetSjtabGetZPos()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditSjTabGetZPos.InitVal(d_run.pMtrDnPkZ->GetPos());
}


void DlgUiSysDnPk::OnBnClickedMvSjtabGetZPos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrDnPkZ->MoveAbs(m_EditSjTabGetZPos.GetNval());
	d_run.pMtrDnPkZ->WaitStop();
}



void DlgUiSysDnPk::OnBnClickedGetBdtabPutYPos()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditBdtabPutYPos.InitVal(g_AutoPkDn.m_pClaw->pMtrClawX->GetPos());
}


void DlgUiSysDnPk::OnBnClickedMvBdtabPutYPos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrDnPkZ->MoveAbs(m_EditPkZReadyPos.GetNval());
	d_run.pMtrDnPkZ->WaitStop();

	g_AutoPkDn.m_pClaw->pMtrClawX->MoveAbs(m_EditBdtabPutYPos.GetNval());
	g_AutoPkDn.m_pClaw->pMtrClawX->WaitStop();
}


void DlgUiSysDnPk::OnBnClickedGetBdPrepPutZPos()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditBdPrepPutZPos.InitVal(d_run.pMtrDnPkZ->GetPos());
}


void DlgUiSysDnPk::OnBnClickedMvBdPrepPutZPos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrDnPkZ->MoveAbs(m_EditBdPrepPutZPos.GetNval());
	d_run.pMtrDnPkZ->WaitStop();
}


void DlgUiSysDnPk::OnBnClickedGetBdPutZPos()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditBdPutZPos.InitVal(d_run.pMtrDnPkZ->GetPos());
}

void DlgUiSysDnPk::OnBnClickedMvBdPutZPos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrDnPkZ->MoveAbs(m_EditBdPutZPos.GetNval());
	d_run.pMtrDnPkZ->WaitStop();
}


void DlgUiSysDnPk::OnBnClickedGetSjReadyZPos()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditSjReadyZPos.InitVal(d_run.pMtrDnSjZ->GetPos());
}


void DlgUiSysDnPk::OnBnClickedMvSjReadyZPos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrDnSjZ->MoveAbs(m_EditSjReadyZPos.GetNval());
	d_run.pMtrDnSjZ->WaitStop();
}


void DlgUiSysDnPk::OnBnClickedGetSjSjZPos()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditSjSjZPos.InitVal(d_run.pMtrDnSjZ->GetPos());
}


void DlgUiSysDnPk::OnBnClickedMvSjSjZPos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrDnSjZ->MoveAbs(m_EditSjSjZPos.GetNval());
	d_run.pMtrDnSjZ->WaitStop();
}

void DlgUiSysDnPk::OnBnClickedGetSjStartXPos()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditSjStartXPos.InitVal(d_run.pMtrDnSjX->GetPos());
}



void DlgUiSysDnPk::OnBnClickedMvSjStartXPos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrDnSjZ->MoveAbs(m_EditSjReadyZPos.GetNval());
	d_run.pMtrDnSjZ->WaitStop();

	d_run.pMtrDnSjX->MoveAbs(m_EditSjStartXPos.GetNval());
	d_run.pMtrDnSjX->WaitStop();
}

void DlgUiSysDnPk::OnBnClickedGetSjEndXPos()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditSjEndXPos.InitVal(d_run.pMtrDnSjX->GetPos());
}

void DlgUiSysDnPk::OnBnClickedMvSjEndXPos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrDnSjZ->MoveAbs(m_EditSjReadyZPos.GetNval());
	d_run.pMtrDnSjZ->WaitStop();

	d_run.pMtrDnSjX->MoveAbs(m_EditSjEndXPos.GetNval());
	d_run.pMtrDnSjX->WaitStop();
}

void DlgUiSysDnPk::OnBnClickedGetSjtabInXPos()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos,  OK_CAN_YEW)) return;
	m_EditSjtabInXPos.InitVal(d_run.pMtrDnSjTabX->GetPos());
}


void DlgUiSysDnPk::OnBnClickedMvSjtabInXPos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrDnPkZ->MoveAbs(m_EditPkZReadyPos.GetNval());
	d_run.pMtrDnPkZ->WaitStop();
	d_run.pMtrDnSjZ->MoveAbs(m_EditSjReadyZPos.GetNval());
	d_run.pMtrDnSjZ->WaitStop();

	d_run.pMtrDnSjTabX->MoveAbs(m_EditSjtabInXPos.GetNval());
	d_run.pMtrDnSjTabX->WaitStop();
}

void DlgUiSysDnPk::OnBnClickedGetSjtabInYPos()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditSjtabInYPos.InitVal(d_run.pMtrDnSjTabY->GetPos());
}


void DlgUiSysDnPk::OnBnClickedMvSjtabInYPos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrDnPkZ->MoveAbs(m_EditPkZReadyPos.GetNval());
	d_run.pMtrDnPkZ->WaitStop();
	d_run.pMtrDnSjZ->MoveAbs(m_EditSjReadyZPos.GetNval());
	d_run.pMtrDnSjZ->WaitStop();

	d_run.pMtrDnSjTabY->MoveAbs(m_EditSjtabInYPos.GetNval());
	d_run.pMtrDnSjTabY->WaitStop();
}

void DlgUiSysDnPk::OnBnClickedGetSjtabSjXPos()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos,  OK_CAN_YEW)) return;
	m_EditSjtabSjXPos.InitVal(d_run.pMtrDnSjTabX->GetPos());
}


void DlgUiSysDnPk::OnBnClickedMvSjtabSjXPos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrDnPkZ->MoveAbs(m_EditPkZReadyPos.GetNval());
	d_run.pMtrDnPkZ->WaitStop();
	d_run.pMtrDnSjZ->MoveAbs(m_EditSjReadyZPos.GetNval());
	d_run.pMtrDnSjZ->WaitStop();

	d_run.pMtrDnSjTabX->MoveAbs(m_EditSjtabSjXPos.GetNval());
	d_run.pMtrDnSjTabX->WaitStop();
}

void DlgUiSysDnPk::OnBnClickedGetSjtabSjYPos()
{
	if(IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos, OK_CAN_YEW)) return;
	m_EditSjtabSjYPos.InitVal(d_run.pMtrDnSjTabY->GetPos());
}


void DlgUiSysDnPk::OnBnClickedMvSjtabSjYPos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrDnPkZ->MoveAbs(m_EditPkZReadyPos.GetNval());
	d_run.pMtrDnPkZ->WaitStop();
	d_run.pMtrDnSjZ->MoveAbs(m_EditSjReadyZPos.GetNval());
	d_run.pMtrDnSjZ->WaitStop();

	d_run.pMtrDnSjTabY->MoveAbs(m_EditSjtabSjYPos.GetNval());
	d_run.pMtrDnSjTabY->WaitStop();
}





void DlgUiSysDnPk::OnBnClickedBtnSjZeroSet()
{
	int cnt = 0;
	m_EditSJ_CUR_TIMES.InitVal(cnt);
	g_MachDat.SetPara(MACH_DN_SJ_CUR_TIMES,cnt);

}

void DlgUiSysDnPk::OnBnClickedGetPrpeInsPkYPos()
{
	if (IDCANCEL == g_UserMsgBox.ShowUserMsgBox(MSG_SureGetPos,  OK_CAN_YEW)) return;
	m_EditPrepInsPkYPos.InitVal(g_AutoPkDn.m_pClaw->pMtrClawX->GetPos());
}


void DlgUiSysDnPk::OnBnClickedMvPrpeInsPkYPos()
{
	if (!d_run.Get_AllReadOk()) return;
	d_run.pMtrDnPkZ->MoveAbs(m_EditPkZReadyPos.GetNval());
	d_run.pMtrDnPkZ->WaitStop();

	g_AutoPkDn.m_pClaw->pMtrClawX->MoveAbs(m_EditPrepInsPkYPos.GetNval());
	g_AutoPkDn.m_pClaw->pMtrClawX->WaitStop();
}

void DlgUiSysDnPk::OnBnClickedMvSjRollbackZTest()
{
	if (!d_run.Get_AllReadOk()) return;

	int iMoveSpeed = g_MachDat.GetPara(MACH_PRPE_SJ_ROLLBACK_SPEED),
		iRollbackPOs = g_MachDat.GetPara(MACH_PRPE_SJ_ROLLBACK_POS),
		iGoalsPos = g_MachDat.GetPara(MACH_DN_SJ_SJ_Z_POS) - iRollbackPOs,
		iWaitTime = 0, iAtPos = 0;

	if (iMoveSpeed > 0) // 小于0时，不运行脱胶动作
	{
		BOOL  bRet = TRUE;
		CCpuTimer tm;
		tm.Start();
		while (bRet)
		{
			tm.Start();
			iAtPos = d_run.pMtrDnSjZ->GetPos();
			d_run.pMtrDnSjZ->MoveAbs(iAtPos - 20);		// 毎次回退 -20Pulse
			//d_run.pMtrDnSjZ->ConstMove(iAtPos - 20);	// 毎次回退 -20Pulse
			d_run.pMtrDnSjZ->WaitStop();
			iWaitTime = 100 + 100 * iMoveSpeed;
			Sleep(iWaitTime);							// 根据ID计算等待Z#升起的延时

			//if (iAtPos  ) bRet = FALSE;
			if (iAtPos < iGoalsPos) bRet = FALSE;		// 当前位置小于(刷胶高度 - 脱胶高度)时，退出循环
			if (tm.Getms() > 2 * iWaitTime) bRet = FALSE;	// 超时退出
		}
	}
}
