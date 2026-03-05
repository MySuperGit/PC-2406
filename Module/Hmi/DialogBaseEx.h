#pragma once
#include <map>
using namespace std;

///////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////
// 只用于主对话框
///////////////////////////////////////////////////////////////////////////

class CDialogBaseEx : public CDialog
{
	DECLARE_DYNAMIC(CDialogBaseEx)

protected:
	CDialogBaseEx(UINT uid, CWnd* pParent = NULL);   // 标准构造函数
	virtual ~CDialogBaseEx();

	BOOL SetWndText(int nID, LPCTSTR lpszString);
	BOOL SetWndEnable(int nID, BOOL bEnable);
	BOOL SetWndSubClass(int nID, CWnd* pUserWnd);

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持
	//virtual BOOL OnInitDialog();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);// 分层绘制
	DECLARE_MESSAGE_MAP()
public:
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
public:
	CBrush mBrush;
	map <int, int> m_mapWndID;
};
