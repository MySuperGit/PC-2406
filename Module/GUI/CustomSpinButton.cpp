// CustomSpinButton.cpp: implementation of the CCustomSpinButton class.    
//    
//////////////////////////////////////////////////////////////////////    
   
#include "stdafx.h"    
#include "CustomSpinButton.h"    
   
//#include "colors.h"    
   
//////////////////////////////////////////////////////////////////////    
// Construction/Destruction    
//////////////////////////////////////////////////////////////////////    
   
CCustomSpinButton::CCustomSpinButton()   
{   
    m_bPressedUp = FALSE;   
    m_bPressedDown = FALSE;   
	d_color_border = ::GetSysColor(COLOR_BTNSHADOW);
	d_color_bk = ::GetSysColor(COLOR_BTNFACE);
	d_color_arrow_normal = RGB(0, 0, 0);
	d_color_arrow_active = RGB(255, 255, 255);
}   
   
CCustomSpinButton::~CCustomSpinButton(){}   

void CCustomSpinButton::SetBkColor(int color)
{
	d_color_bk = color;
}
void CCustomSpinButton::SetBorderColor(int color)
{
	d_color_border = color;
}
void CCustomSpinButton::SetArrowColor(int color)
{
	d_color_arrow_normal = color;
}
void CCustomSpinButton::SetActiveArrowColor(int color)
{
	d_color_arrow_active = color;
}
   
IMPLEMENT_DYNAMIC(CCustomSpinButton, CSpinButtonCtrl)   
   
BEGIN_MESSAGE_MAP(CCustomSpinButton, CSpinButtonCtrl)   
    //{{AFX_MSG_MAP(CCustomButton)    
    ON_WM_ERASEBKGND()   
    ON_WM_PAINT()   
    ON_WM_LBUTTONDOWN()   
    ON_WM_LBUTTONUP()   
    ON_WM_LBUTTONDBLCLK()   
    //}}AFX_MSG_MAP    
END_MESSAGE_MAP()   
   
//////////////////////////////////////////////////////////////////////////    

BOOL CCustomSpinButton::OnEraseBkgnd(CDC* pDC)    
{   
    UNREFERENCED_PARAMETER(pDC);   
    return TRUE;   
}   
   
void CCustomSpinButton::OnPaint()    
{   
    CPaintDC dc(this); // device context for painting    
   
    CRect rcClient;   
    GetWindowRect(&rcClient);   
    OffsetRect(&rcClient, -rcClient.left, -rcClient.top);   
       
    CDC memDC;   
    memDC.CreateCompatibleDC(&dc);   
    memDC.SetMapMode(dc.GetMapMode());   
   
    CBitmap bitmap;   
    bitmap.CreateCompatibleBitmap(&dc, rcClient.Width(), rcClient.Height());   
    memDC.SelectObject( &bitmap );   
       
    CWnd::DefWindowProc(WM_PAINT, (WPARAM)memDC.m_hDC , 0);   
       
    DrawFlatSpin(&memDC);   
       
    // Blt it    
    dc.BitBlt(rcClient.left, rcClient.top, rcClient.Width(), rcClient.Height(), &memDC, rcClient.left, rcClient.top, SRCCOPY);               
	
 }   
   
void CCustomSpinButton::DrawFlatSpin(CDC* pDC)   
{   
    int nSavedDC = pDC->SaveDC();   
   
    CRect rc;   
    GetWindowRect(&rc);   
    OffsetRect(&rc, -rc.left, -rc.top);   
   
    pDC->FillSolidRect(&rc, d_color_bk);   
   
    pDC->SelectStockObject(NULL_BRUSH);   
    pDC->SetBkMode(TRANSPARENT);   
   
    CPen pen(PS_SOLID, 1, d_color_border);   
    pDC->SelectObject(&pen);   
   
    GetRectUp(rc);   
    pDC->Rectangle(&rc);   
   
    GetRectDown(rc);   
    pDC->Rectangle(&rc);   
   
    DrawArrowUp(pDC, d_color_arrow_normal);   
    DrawArrowDown(pDC, d_color_arrow_normal);   
       
    if(m_bPressedUp || m_bPressedDown)   
    {   
        if(m_bPressedUp)   
        {   
            DrawArrowUp(pDC, d_color_arrow_active);   
        }   
        else   
        {   
            DrawArrowDown(pDC, d_color_arrow_active);   
        }   
    }   
   
    pDC->RestoreDC(nSavedDC);   
}   
   
void CCustomSpinButton::DrawArrowUp(CDC* pDC, COLORREF cr)   
{   
    int nSavedDC = pDC->SaveDC();   
   
    CRect rcUp;   
    GetRectUp(rcUp);   
   
    int cx = rcUp.Height() / 3 - 1;   
    CPoint pt[3];   
    pt[0] = CPoint(rcUp.Width()/2, rcUp.top + rcUp.Height() / 3);   
    pt[1] = CPoint(pt[0].x - cx, pt[0].y + cx);   
    pt[2] = CPoint(pt[0].x + cx, pt[0].y + cx);   
   
    CPen pen(PS_SOLID, 1, cr);   
    pDC->SelectObject(&pen);   
       
    CBrush brush;   
    brush.CreateSolidBrush(cr);   
    pDC->SelectObject(&brush);   
       
    pDC->Polygon(pt, 3);   
       
    pDC->RestoreDC(nSavedDC);   
}   
   
void CCustomSpinButton::DrawArrowDown(CDC* pDC, COLORREF cr)   
{   
    int nSavedDC = pDC->SaveDC();   
   
    CRect rcDown;   
    GetRectDown(rcDown);   
       
    int cx = rcDown.Height() / 3 - 1;   
       
    CPoint pt[3];   
    pt[0] = CPoint(rcDown.Width()/2, rcDown.bottom - 1 - rcDown.Height() / 3);   
    pt[1] = CPoint(pt[0].x - cx, pt[0].y - cx);   
    pt[2] = CPoint(pt[0].x + cx, pt[0].y - cx);   
       
    CPen pen(PS_SOLID, 1, cr);   
    pDC->SelectObject(&pen);   
   
    CBrush brush;   
    brush.CreateSolidBrush(cr);   
    pDC->SelectObject(&brush);   
   
    pDC->Polygon(pt, 3);   
       
    pDC->RestoreDC(nSavedDC);       
}   
   
void CCustomSpinButton::GetRectUp(CRect& rcUp)   
{   
    GetWindowRect(&rcUp);   
    OffsetRect(&rcUp, -rcUp.left, -rcUp.top);   
       
    rcUp.bottom = rcUp.top + rcUp.Height() / 2;   
}   
   
void CCustomSpinButton::GetRectDown(CRect& rcDown)   
{   
    GetWindowRect(&rcDown);   
    OffsetRect(&rcDown, -rcDown.left, -rcDown.top);   
       
    rcDown.top = rcDown.top + rcDown.Height() / 2;   
}   
   
void CCustomSpinButton::OnLButtonDown(UINT nFlags, CPoint point)   
{   
    CRect rcUp, rcDown;   
    GetRectUp(rcUp);   
    GetRectDown(rcDown);   
   
    if(rcUp.PtInRect(point))   
    {   
        m_bPressedUp = TRUE;   
        m_bPressedDown = FALSE;   
    }   
   
    if(rcDown.PtInRect(point))   
    {   
        m_bPressedUp = FALSE;   
        m_bPressedDown = TRUE;   
    }   
   
    Invalidate();   
       
    CSpinButtonCtrl::OnLButtonDown(nFlags, point);   
}   
   
void CCustomSpinButton::OnLButtonUp(UINT nFlags, CPoint point)   
{   
    m_bPressedUp = FALSE;   
    m_bPressedDown = FALSE;   
   
    Invalidate();   
       
    CSpinButtonCtrl::OnLButtonUp(nFlags, point);   
}   
   
void CCustomSpinButton::OnLButtonDblClk(UINT nFlags, CPoint point)    
{   
    m_bPressedUp = FALSE;   
    m_bPressedDown = FALSE;   
   
    Invalidate();   
       
    CSpinButtonCtrl::OnLButtonDblClk(nFlags, point);   
}   
   
void CCustomSpinButton::PreSubclassWindow()    
{   
    CSpinButtonCtrl::PreSubclassWindow();   
   
    DWORD dwExStyle = GetExStyle();   
    ModifyStyleEx(WS_EX_STATICEDGE, 0);   
}   
