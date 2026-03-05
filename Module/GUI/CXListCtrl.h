#if !defined(AFX_CXLISTCTRL_H__1675F35E_63D3_4F75_A7EA_F50C3AC3169A__INCLUDED_)
#define AFX_CXLISTCTRL_H__1675F35E_63D3_4F75_A7EA_F50C3AC3169A__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// CXListCtrl.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CCXListCtrl window
#include "HeaderCtrlCl.h"

class CCXListCtrl : public CListCtrl
{
//    DECLARE_DYNAMIC(CCXListCtrl)
		
public:
    CCXListCtrl();
    virtual ~CCXListCtrl();
public:
	CHeaderCtrlCl m_Header;
protected:
    DECLARE_MESSAGE_MAP()
	virtual void PreSubclassWindow();
public:
    virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);
	int CCXListCtrl::InsertColumn(int nCol, LPCTSTR lpszColumnHeading, int nFormat  = LVCFMT_LEFT , int nWidth  = -1 , int nSubItem = -1);
public:
    afx_msg void OnMeasureItem(int nIDCtl, LPMEASUREITEMSTRUCT lpMeasureItemStruct);
    void MeasureItem(LPMEASUREITEMSTRUCT lpMeasureItemStruct);
	
public:
 CPtrList m_ptrListCol;  //保存列颜色
    CPtrList m_ptrListItem; //保存Item颜色表
    CPtrList m_colTextColor; //保存列字体颜色
    CPtrList m_ItemTextColor; //保存单元格字体颜色
	
    bool FindColColor(int col ,COLORREF &color); //查找列颜色
    bool FindItemColor(int col,int row,COLORREF &color);
    void SetColColor(int col,COLORREF color);  //设置列颜色
    void SetItemColor(int col,int row,COLORREF color); //设置Item颜色
    void SetColTextColor(int col,COLORREF color);   //设置列文本颜色
    void SetItemTextColor(int col,int row,COLORREF color);
	
    COLORREF m_color;
    BOOL SetTextColor(COLORREF cr);
	
public:
    // 字体高度
    int m_fontHeight;
    // 字体宽度
    int m_fontWith;
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CXLISTCTRL_H__1675F35E_63D3_4F75_A7EA_F50C3AC3169A__INCLUDED_)
