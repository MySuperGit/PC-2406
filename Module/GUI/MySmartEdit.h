#ifndef _MY_SMARTEDIT_H_
#define _MY_SMARTEDIT_H_

#include "SmartEdit.h"

/*
 *	由smartedit派生，### 需要做如下改进 ###
 对于不同类型的输入的屏蔽要做的更完善，例如数字输入-，只能第一个且最多一个等等(待完善)
 对于参数设置中，不使用原接口，cint之类，毫无意义，本来传递的就是值而非指针或引用
 增加是否使用范围判断检查数据
 增加对回车esc等特殊键的响应
 */
#define WM_END_MYEDIT (WM_USER+1111)

class CMySmartEdit: public CSmartEdit
{
public:
	CMySmartEdit();
	void InitVal(CString strVal);
	void InitVal(int val);
	void InitVal(double fval);
	virtual ~CMySmartEdit();
public:
	bool SetParams(int imax, int imin);
	bool SetParams(double dmax, double dmin, const char* fmt);

	int GetNval();
	double GetFval();

	void SetFvalFlag(int flag);

public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);

protected:
	void CheckData();
	void UpdateEditContent();
protected:
	//{{AFX_MSG(CMySmartEdit)
	afx_msg void OnKillFocus(CWnd* pNewWnd);
	afx_msg void OnChar(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
protected:
	bool d_check_range;
	CString m_strInitText;
	int m_bVK_ESCAPE;
	char d_format[20];
};

#endif//_MY_SMARTEDIT_H_
