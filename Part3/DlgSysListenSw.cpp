// DlgSysListenSw.cpp: 实现文件
//

#include "stdafx.h"
#include "IC_Bond.h"
#include "DlgSysListenSw.h"
#include "afxdialogex.h"


// DlgSysListenSw 对话框

IMPLEMENT_DYNAMIC(DlgSysListenSw, CDialogBasEx)

DlgSysListenSw::DlgSysListenSw(CWnd* pParent /*=nullptr*/)
	: CDialogBasEx(IDD_SYS_LISTEN_SW, pParent)
{

}

DlgSysListenSw::~DlgSysListenSw()
{
}

void DlgSysListenSw::DoDataExchange(CDataExchange* pDX)
{
	CDialogBasEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(DlgSysListenSw, CDialogBasEx)
	ON_BN_CLICKED(IDCANCLE, &DlgSysListenSw::OnBnClickedOk)
	ON_BN_CLICKED(IDC_CHK_WATER_ERROR_SW, &DlgSysListenSw::OnBnClickedChkWaterErrorSw)
	ON_WM_SHOWWINDOW()
	ON_WM_DESTROY()
END_MESSAGE_MAP()


// DlgSysListenSw 消息处理程序


void DlgSysListenSw::OnBnClickedOk()
{
	// TODO: 在此添加控件通知处理程序代码
	CDialogBasEx::OnCancel();
}


void DlgSysListenSw::OnBnClickedChkWaterErrorSw()
{
	// TODO: 在此添加控件通知处理程序代码
}


void DlgSysListenSw::OnShowWindow(BOOL bShow, UINT nStatus)
{
	CDialogBasEx::OnShowWindow(bShow, nStatus);

	if (bShow)
	{
		CheckDlgButton(IDC_CHK_WATER_ERROR_SW, g_AllFlag.m_bWaterListenFlag);
		CheckDlgButton(IDC_CHK_WATERT_ERROR_SW, g_AllFlag.m_bWaterTListenFlag);
		CheckDlgButton(IDC_CHK_Nitrogen_ERROR_SW, g_AllFlag.m_bNitrogenListenFlag);
		CheckDlgButton(IDC_CHK_OVENT_ERROR_SW, g_AllFlag.m_bOvenTListenFlag);
	}
	else
	{
		
	}
}

void DlgSysListenSw::OnDestroy()
{
	CDialogBasEx::OnDestroy();

	g_AllFlag.m_bWaterListenFlag = IsDlgButtonChecked(IDC_CHK_WATER_ERROR_SW);
	g_AllFlag.m_bWaterTListenFlag = IsDlgButtonChecked(IDC_CHK_WATERT_ERROR_SW);
	g_AllFlag.m_bNitrogenListenFlag = IsDlgButtonChecked(IDC_CHK_Nitrogen_ERROR_SW);
	g_AllFlag.m_bOvenTListenFlag = IsDlgButtonChecked(IDC_CHK_OVENT_ERROR_SW);

	/*g_MachDat.SetPara(MACH_WATER_ERROR_SW, IsDlgButtonChecked(IDC_CHK_WATER_ERROR_SW));
	g_MachDat.SetPara(MACH_WATERT_ERROR_SW, IsDlgButtonChecked(IDC_CHK_WATERT_ERROR_SW));
	g_MachDat.SetPara(MACH_NITROGEN_ERROR_SW, IsDlgButtonChecked(IDC_CHK_Nitrogen_ERROR_SW));
	g_MachDat.SetPara(MACH_OVENT_ERROR_SW, IsDlgButtonChecked(IDC_CHK_OVENT_ERROR_SW));*/
}
