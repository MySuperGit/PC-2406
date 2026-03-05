// DialogBaseExt.cpp : 实现文件
//

#include "stdafx.h"
#include "DialogBasExt.h"


///////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////
// 用于 Tab 页
///////////////////////////////////////////////////////////////////////////

IMPLEMENT_DYNAMIC(CDialogBasExt, CDialog)

CDialogBasExt::CDialogBasExt(UINT uid,CWnd* pParent /*=NULL*/)
	: CDialog(uid, pParent)
{
	//mBrush.CreateSolidBrush(RGB(150,211,250));
	mBrush.CreateSolidBrush(RGB(100, 211, 211));
	//mBrush.CreateSolidBrush(RGB(30, 150, 211));
    //mBrush.CreateSolidBrush(RGB(35, 180, 250)); // 天蓝色
}

CDialogBasExt::~CDialogBasExt()
{
}

void CDialogBasExt::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CDialogBasExt, CDialog)
	ON_WM_CTLCOLOR()
END_MESSAGE_MAP()


// CDialogBaseEx 消息处理程序

HBRUSH CDialogBasExt::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);

	switch(nCtlColor)
	{
	case CTLCOLOR_STATIC:
		pDC->SetTextColor(RGB(0,0,0)); 
		pDC->SetBkMode(TRANSPARENT); 
		return  mBrush;

	case CTLCOLOR_LISTBOX:
		return hbr;

	case CTLCOLOR_EDIT:
		return hbr;

	default:
		return mBrush;

	}

	return hbr;
}

BOOL CDialogBasExt::SetWndText(int nID,LPCTSTR lpszString)
{
	CWnd * pWnd = GetDlgItem(nID);
	if (!pWnd)
	{
		return FALSE;
	}
	pWnd->SetWindowText(lpszString);
	return TRUE;
}

BOOL CDialogBasExt::SetWndEnable(int nID, BOOL bEnable)
{
	CWnd* pWnd = GetDlgItem(nID);
	if (!pWnd)
	{
		return FALSE;
	}
	return pWnd->EnableWindow(bEnable);
}

BOOL CDialogBasExt::SetWndSubClass(int nID, CWnd* pUserWnd)
{
	CWnd* pWnd = GetDlgItem(nID);
	if (!pWnd)
	{
		CString str;
		str.Format(_T("对话框中不存在ID=%d的控件"), nID);
		MessageBox(str, NULL, 0);
		return FALSE;
	}

	auto iter = m_mapWndID.find(nID);
	if (iter == m_mapWndID.end())
	{
		m_mapWndID.insert(std::make_pair(nID, nID));
		return pUserWnd->SubclassDlgItem(nID, this);
	}

	CString str;
	str.Format(_T("对话框中已存在ID=%d的控件"), nID);
	MessageBox(str, NULL, 0);

	return FALSE;

}
