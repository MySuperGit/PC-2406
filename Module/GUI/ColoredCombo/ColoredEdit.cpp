// ColoredEdit.cpp : implementation file
//

#include "stdafx.h"
#include "ColoredEdit.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CColoredEdit

CColoredEdit::CColoredEdit()
{
	m_clrBk = RGB(255, 255, 255);
	m_clrText = RGB(0, 0, 0);
	m_Brush.CreateSolidBrush( m_clrBk );
}

CColoredEdit::~CColoredEdit()
{
}


BEGIN_MESSAGE_MAP(CColoredEdit, CEdit)
	//{{AFX_MSG_MAP(CColoredEdit)
	ON_WM_CTLCOLOR_REFLECT()
//	ON_WM_CTLCOLOR()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CColoredEdit message handlers

HBRUSH CColoredEdit::CtlColor(CDC* pDC, UINT nCtlColor) 
{
	// TODO: Change any attributes of the DC here
   pDC->SetBkColor( m_clrBk );
	pDC->SetTextColor(  m_clrText );
	
	// TODO: Return a non-NULL brush if the parent's handler should not be called
	return m_Brush;
}
/*
HBRUSH CColoredEdit::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) 
{
	HBRUSH hbr = CEdit::OnCtlColor(pDC, pWnd, nCtlColor);
	
	// TODO: Change any attributes of the DC here
   pDC->SetBkColor( m_clrBk );
	pDC->SetTextColor(  m_clrText );
	
	// TODO: Return a non-NULL brush if the parent's handler should not be called
	return m_Brush;
	
	// TODO: Return a different brush if the default is not desired
	return hbr;
}
*/
