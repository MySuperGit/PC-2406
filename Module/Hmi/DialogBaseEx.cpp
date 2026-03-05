// DialogBaseEx.cpp : 实现文件
//

#include "stdafx.h"
#include "DialogBaseEx.h"


///////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////
// 只用于主对话框
///////////////////////////////////////////////////////////////////////////

IMPLEMENT_DYNAMIC(CDialogBaseEx, CDialog)

CDialogBaseEx::CDialogBaseEx(UINT uid,CWnd* pParent /*=NULL*/)
	: CDialog(uid, pParent)
{
	//mBrush.CreateSolidBrush(RGB(150,211,250));
	//mBrush.CreateSolidBrush(RGB(100, 211, 211));
	//mBrush.CreateSolidBrush(RGB(30, 150, 211));
	//mBrush.CreateSolidBrush(RGB(255, 255, 255));
	//mBrush.CreateSolidBrush(RGB(158, 215, 6));
    //mBrush.CreateSolidBrush(RGB(35, 180, 250)); // 天蓝色
}

CDialogBaseEx::~CDialogBaseEx(){}

void CDialogBaseEx::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CDialogBaseEx, CDialog)
	ON_WM_CTLCOLOR()
	ON_WM_ERASEBKGND()
END_MESSAGE_MAP()


// CDialogBaseEx 消息处理程序

HBRUSH CDialogBaseEx::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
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

BOOL CDialogBaseEx::SetWndText(int nID,LPCTSTR lpszString)
{
	CWnd * pWnd = GetDlgItem(nID);
	if (!pWnd)
	{
		return FALSE;
	}
	pWnd->SetWindowText(lpszString);
	return TRUE;
}

BOOL CDialogBaseEx::SetWndEnable(int nID, BOOL bEnable)
{
	CWnd* pWnd = GetDlgItem(nID);
	if (!pWnd)
	{
		return FALSE;
	}
	return pWnd->EnableWindow(bEnable);
}

BOOL CDialogBaseEx::SetWndSubClass(int nID, CWnd* pUserWnd)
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

BOOL CDialogBaseEx::OnEraseBkgnd(CDC* pDC)
{
	CRect rect;
	GetClientRect(&rect);

	//CBrush brushTop(RGB(4, 160, 239)); // 蓝
	//CBrush brushTop(RGB(2, 128, 191)); // 暗蓝，更暗：0, 102, 153
	//CBrush brushTop(RGB(135, 206, 250)); // 淡蓝色
	CBrush brushTop(RGB(35, 180, 250)); // 天蓝色
	CBrush brushBottom(RGB(240, 240, 240));
	//mBrush.CreateSolidBrush(RGB(30, 150, 211));

	int nPos = 988;

	// 绘制978以上背景
	CRect rectTop(rect.left, rect.top, rect.right, nPos);
	pDC->FillRect(rectTop, &brushTop);

	// 978下面背景
	CRect rectBottom(rect.left, nPos, rect.right, rect.bottom);
	pDC->FillRect(rectBottom, &brushBottom);

	return TRUE;  // 返回 TRUE 表示我们已经处理了背景擦除
}