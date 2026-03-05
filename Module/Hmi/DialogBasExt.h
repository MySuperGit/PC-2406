#pragma once
#include <map>
using namespace std;

///////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////
// 用于 Tab 页
///////////////////////////////////////////////////////////////////////////

class CDialogBasExt : public CDialog
{
	DECLARE_DYNAMIC(CDialogBasExt)

public:
	CDialogBasExt(UINT uid, CWnd* pParent = NULL);   // 标准构造函数
	virtual ~CDialogBasExt();

	BOOL SetWndText(int nID, LPCTSTR lpszString);
	BOOL SetWndEnable(int nID, BOOL bEnable);
	BOOL SetWndSubClass(int nID, CWnd* pUserWnd);

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
public:
	CBrush mBrush;
	map <int, int> m_mapWndID;
};
