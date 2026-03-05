#pragma once
#include <map>
using namespace std;

///////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////
// 主对话框下的子页，如主界面
///////////////////////////////////////////////////////////////////////////

class CDialogBasEx : public CDialog
{
	DECLARE_DYNAMIC(CDialogBasEx)

public:
	CDialogBasEx(UINT uid, CWnd* pParent = NULL);   // 标准构造函数
	virtual ~CDialogBasEx();

	BOOL SetWndText(int nID, LPCTSTR lpszString);
	BOOL SetWndEnable(int nID, BOOL bEnable);
	BOOL SetWndSubClass(int nID, CWnd* pUserWnd);

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持
	void OnGetMinMaxInfo(MINMAXINFO* lpMMI);
	DECLARE_MESSAGE_MAP()
public:
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
public:
	CBrush mBrush;
	map <int, int> m_mapWndID;
};
