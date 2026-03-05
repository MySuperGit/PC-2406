// MyDialogBar.cpp : 实现文件
//

#include "stdafx.h"
#include "MyDialogBar.h"


// CMyDialogBar 对话框
 
IMPLEMENT_DYNAMIC(CMyDialogBar, CDialogBar)

CMyDialogBar::CMyDialogBar()
{
}

CMyDialogBar::~CMyDialogBar()
{
}

void CMyDialogBar::DoDataExchange(CDataExchange* pDX)
{
	CDialogBar::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CMyDialogBar, CDialogBar)
	ON_MESSAGE(WM_INITDIALOG, OnInitDialogMsg)
END_MESSAGE_MAP()


// CMyDialogBar 消息处理程序
LONG CMyDialogBar::OnInitDialogMsg(UINT wParam, LONG lParam){
	LRESULT lRet = HandleInitDialog(wParam, lParam);
	if(!UpdateData(FALSE)){
		TRACE0("Warning, Unalbe to init update./n");
	}
	
	return OnInitDialog();
}