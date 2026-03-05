// dlgImageShow.cpp : 实现文件
//

#include "stdafx.h"
#include "IC_Bond.h"
#include "dlgImageShow.h"
#include "afxdialogex.h"


// dlgImageShow 对话框

IMPLEMENT_DYNAMIC(dlgImageShow, CDialogEx)

dlgImageShow::dlgImageShow(CWnd* pParent /*=NULL*/)
	: CDialogEx(dlgImageShow::IDD, pParent)
{

}

dlgImageShow::~dlgImageShow()
{
}

void dlgImageShow::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(dlgImageShow, CDialogEx)
	ON_WM_SHOWWINDOW()
END_MESSAGE_MAP()


// dlgImageShow 消息处理程序


void dlgImageShow::OnShowWindow(BOOL bShow, UINT nStatus)
{
	CDialogEx::OnShowWindow(bShow, nStatus);

	if (bShow)
	{
		m_StcImg.Start();
	}
	else
	{
		m_StcImg.Stop();
	}
}


BOOL dlgImageShow::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	MoveWindow(0,0,1280+10,1024+10);

	CRect rc;
	GetDlgItem(IDC_STC_IMG_SHOW)->MoveWindow(0,0,1280,1024);
	m_StcImg.SubclassDlgItem(IDC_STC_IMG_SHOW,this);
	m_StcImg.MoveWindow(0,0,CCD_W,CCD_H);
	
	m_StcImg.SetImgType(CH_WH);

	m_StcImg.GetClientRect(rc);
	m_StcImg.SetWndSize(rc.Width(),rc.Height());
	m_StcImg.ResetBasePT();
	m_StcImg.SetDrawTxtFlag(1);

	return TRUE;  
}
