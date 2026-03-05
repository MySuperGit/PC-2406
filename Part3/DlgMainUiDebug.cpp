// DlgMainUiDebug.cpp: 实现文件
//

#include "stdafx.h"
#include "afxdialogex.h"
#include "DlgMainUiDebug.h"


// DlgMainUiDebug 对话框

IMPLEMENT_DYNAMIC(DlgMainUiDebug, CDialogBasEx)

DlgMainUiDebug::DlgMainUiDebug(CWnd* pParent /*=nullptr*/)
	: CDialogBasEx(IDD_MAIN_UI_DEBUG, pParent)
{

}

DlgMainUiDebug::~DlgMainUiDebug()
{
}

void DlgMainUiDebug::DoDataExchange(CDataExchange* pDX)
{
	CDialogBasEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(DlgMainUiDebug, CDialogBasEx)
END_MESSAGE_MAP()


// DlgMainUiDebug 消息处理程序
