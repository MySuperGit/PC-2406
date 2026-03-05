// BasePr.h : main header file for the BASEPR DLL
//

#if !defined(AFX_BASEPR_H__6907B845_E820_453C_A16A_F5A9FD31B8C8__INCLUDED_)
#define AFX_BASEPR_H__6907B845_E820_453C_A16A_F5A9FD31B8C8__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"		// main symbols

/////////////////////////////////////////////////////////////////////////////
// CBasePrApp
// See BasePr.cpp for the implementation of this class
//

class CBasePrApp : public CWinApp
{
public:
	CBasePrApp();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CBasePrApp)
	//}}AFX_VIRTUAL

	//{{AFX_MSG(CBasePrApp)
		// NOTE - the ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};


/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_BASEPR_H__6907B845_E820_453C_A16A_F5A9FD31B8C8__INCLUDED_)
