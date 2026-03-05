
#pragma once


// CButtonEx
//#define CButtonEx	CButton


class CButtonEx : public CButton
{
	DECLARE_DYNAMIC(CButtonEx)

public:
	CButtonEx();
	virtual ~CButtonEx();

protected:
	double m_fsize;
	void SetFtSize(double size);
public:
	void SetFontSize(double size=1.2);
	

protected:
	DECLARE_MESSAGE_MAP()
public:
	virtual void DrawItem(LPDRAWITEMSTRUCT /*lpDrawItemStruct*/);
	virtual void PreSubclassWindow();


public:
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	LRESULT OnMouseLeave(WPARAM wParam, LPARAM lParam);

	// 选中状态
	void SetSelected(BOOL bSelect) { m_bSelected = bSelect;	Invalidate(FALSE);}
	// 按钮的四种状态的位图：正常，悬停，按下，选中
	void SetBitmap(UINT Nor,UINT Over,UINT Down,UINT Active, UINT Disabled);
	// 正常，悬停，按下，禁用
	void SetImgPath(LPCTSTR pNor, LPCTSTR pOver, LPCTSTR pDown, LPCTSTR pDis);

	CFont Ft;
	LOGFONT logft;
	BOOL m_useBitmap;				// 是否使用位图
	BOOL m_bSelected;				// 是否选中
	BOOL m_bTracking;				// 鼠标是否在按钮上
	CBitmap m_bitmapNor;			// 正常状态
	CBitmap m_bitmapOver;			// 悬停状态
	CBitmap m_bitmapDown;			// 按下状态
	CBitmap m_bitmapActive;			// 选中状态
	CBitmap m_bitmapDisabled;		// 禁用状态
	COLORREF m_normalBgColor;		// 正常的颜色
	COLORREF m_hoverBgColor;		// 悬停的颜色
	COLORREF m_pressedBgColor;		// 选中的颜色
	COLORREF m_disabledBgColor;		// 禁用的颜色
	COLORREF m_clrBK;				// 按钮背景色
	double m_cornerRadiusPercent;	// 圆角半径的百分比：0.0 - 1.0
    CString		m_szImg[4];			// 0:Nor ,1:Over, 2:Press, 3: dis
    BOOL IsImgBtn();
    void SetBkCrl(COLORREF clr);	// 设置背景色


	void SetCornerRadius(double radius)	// 设置圆角
	{
		m_cornerRadiusPercent = radius;
		Invalidate();
	}
	/*
	* 按钮颜色自定义
	* 正常--悬停--选中--禁用
	* 可自定义，加入圆角度
	* 240619 -- YYL
	*/
	void SetBackgroundColors(COLORREF normal, COLORREF hover, COLORREF pressed, COLORREF disabled)
	{
		m_normalBgColor = (normal == CLR_INVALID) ? m_normalBgColor : normal;
		m_hoverBgColor = (hover == CLR_INVALID) ? m_hoverBgColor : hover;
		m_pressedBgColor = (pressed == CLR_INVALID) ? m_pressedBgColor : pressed;
		m_disabledBgColor = (disabled == CLR_INVALID) ? m_disabledBgColor : disabled;
		Invalidate();
	}

	void UseBitmap(BOOL useBitmap) // 设置是否使用位图
	{
		m_useBitmap = useBitmap;
		Invalidate();
	}
};


