#ifndef _MY_COLOR_SMARTEDIT_H_
#define _MY_COLOR_SMARTEDIT_H_

#include "MySmartEdit.h"
#define WM_USER_END_EDIT (WM_USER+1003) //小键盘输入完毕

class CMyColorSmartEdit: public CMySmartEdit
{
public:
	CMyColorSmartEdit();
	virtual ~CMyColorSmartEdit();
	virtual BOOL  PreTranslateMessage(MSG* pMsg);
protected:
	//{{AFX_MSG(CMyColorSmartEdit)
	afx_msg HBRUSH CtlColor(CDC* pDC, UINT nCtlColor);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
	//
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
	
public:
	void SetActive(int flag);
	void SetBkClr(COLORREF clr);
	int fReadyOnly; //0=w/r, 1=readonly
	int fEditType;
	BOOL m_bEditing; //正在编辑
protected:
	COLORREF m_ClrText;
	COLORREF m_ClrBk;
	CBrush m_BrBk;

public:
	BOOL m_bPass;
	void SetPassword();
};

#endif//_MY_SMARTEDIT_H_
