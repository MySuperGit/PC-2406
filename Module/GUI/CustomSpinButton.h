// CustomSpinButton.h: interface for the CCustomSpinButton class. 
// 
////////////////////////////////////////////////////////////////////// 
 
#if !defined(AFX_CUSTOMSPINBUTTON_H__B1CAB23F_10B2_4123_A873_C2AB67CAD417__INCLUDED_) 
#define AFX_CUSTOMSPINBUTTON_H__B1CAB23F_10B2_4123_A873_C2AB67CAD417__INCLUDED_ 
 
#if _MSC_VER > 1000 
#pragma once 
#endif // _MSC_VER > 1000 
 
class CCustomSpinButton : public CSpinButtonCtrl   
{ 
    DECLARE_DYNAMIC(CCustomSpinButton) 
		 
public: 
	CCustomSpinButton(); 
	virtual ~CCustomSpinButton(); 
public:
	void SetBkColor(int color);
	void SetBorderColor(int color);
	void SetArrowColor(int color);
	void SetActiveArrowColor(int color);
 
 
	// ClassWizard generated virtual function overrides 
    //{{AFX_VIRTUAL(CCustomSpinButton) 
protected: 
 	virtual void PreSubclassWindow(); 
	//}}AFX_VIRTUAL 
	 
protected: 
	void DrawFlatSpin(CDC* pDC); 
	 
	void GetRectUp(CRect& rcUp); 
	void GetRectDown(CRect& rcDown); 
 
	void DrawArrowUp(CDC* pDC, COLORREF cr); 
	void DrawArrowDown(CDC* pDC, COLORREF cr); 
 
	BOOL m_bPressedUp; 
	BOOL m_bPressedDown; 
	 
	//{{AFX_MSG(CCustomSpinButton) 
	afx_msg BOOL OnEraseBkgnd(CDC* pDC); 
	afx_msg void OnPaint(); 
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point); 
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point); 
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point); 
	//}}AFX_MSG 
	DECLARE_MESSAGE_MAP() 
protected:
	int d_color_bk;
	int d_color_border;
	int d_color_arrow_normal;
	int d_color_arrow_active;
}; 
 
#endif // !defined(AFX_CUSTOMSPINBUTTON_H__B1CAB23F_10B2_4123_A873_C2AB67CAD417__INCLUDED_) 


