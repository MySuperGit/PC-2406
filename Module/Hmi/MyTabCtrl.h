#pragma once


// CMyTabCtrl

class CMyTabCtrl : public CTabCtrl
{
	// Construction
public:
	CMyTabCtrl();
	// Attributes
public:
	//改变背景色
	void SetTabBk(COLORREF crColor);
	// Operations
public:
	// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMyTabCtrl)
	virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	//}}AFX_VIRTUAL
	// Implementation
public:
	virtual ~CMyTabCtrl();
	// Generated message map functions
protected:
	//{{AFX_MSG(CTabCtrlST)
	afx_msg void OnDrawItem(int nIDCtl, LPDRAWITEMSTRUCT lpDrawItemStruct);
	//}}AFX_MSG
	COLORREF m_colorBK;
	DECLARE_MESSAGE_MAP()
	void PreSubclassWindow(); // 子类化之前的自定义设置
};


