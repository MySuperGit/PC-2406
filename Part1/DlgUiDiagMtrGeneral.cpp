// DlgUiDiagMtrGeneral.cpp : 实现文件
//

#include "stdafx.h"
#include "IC_Bond.h"
#include "DlgUiDiagMtrGeneral.h"
#include "afxdialogex.h"


// DlgUiDiagMtrGeneral 对话框

IMPLEMENT_DYNAMIC(DlgUiDiagMtrGeneral, CDialogBasEx)

DlgUiDiagMtrGeneral::DlgUiDiagMtrGeneral(CWnd* pParent /*=NULL*/)
	: CDialogBasEx(DlgUiDiagMtrGeneral::IDD, pParent)
{
	m_MtrNum = 0;
}

DlgUiDiagMtrGeneral::~DlgUiDiagMtrGeneral()
{
}

void DlgUiDiagMtrGeneral::DoDataExchange(CDataExchange* pDX)
{
	CDialogBasEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(DlgUiDiagMtrGeneral, CDialogBasEx)
	ON_WM_SHOWWINDOW()
END_MESSAGE_MAP()


// DlgUiDiagMtrGeneral 消息处理程序


BOOL DlgUiDiagMtrGeneral::OnInitDialog()
{
	CDialogBasEx::OnInitDialog();
	
	int hh = 128;
	int yy = 0;
	for (int i=0;i<m_MtrNum;i++)
	{
		m_Dlg[i].Create(DlgDiagMtrBse::IDD,this);
		m_Dlg[i].MoveWindow(0,yy,1000,hh);
		yy += hh;
	}

	// TODO:  在此添加额外的初始化

	return TRUE;  // return TRUE unless you set the focus to a control
	// 异常: OCX 属性页应返回 FALSE
}


void DlgUiDiagMtrGeneral::OnShowWindow(BOOL bShow, UINT nStatus)
{
	CDialogBasEx::OnShowWindow(bShow, nStatus);

	// TODO: 在此处添加消息处理程序代码
	if (bShow)
	{
		for (int i=0;i<m_MtrNum;i++)
		{
			m_Dlg[i].ShowWindow(TRUE);
		}
	}
	else
	{
		for (int i=0;i<m_MtrNum;i++)
		{
			m_Dlg[i].ShowWindow(FALSE);
		}
	}
}


void DlgUiDiagMtrGeneral::SetMtr(CBaseMotor* pMotor[PAGE_MAX_MTR],BOOL bUserMM[PAGE_MAX_MTR],int iMode[PAGE_MAX_MTR])
{
	for (int i=0;i<PAGE_MAX_MTR;i++)
	{
		if (pMotor[i] != NULL)
		{
			m_MtrNum++;		
			m_Dlg[i].SetPara(pMotor[i],bUserMM[i],iMode[i]);				
		}
	}
}