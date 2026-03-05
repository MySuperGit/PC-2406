// IC_Bond.h : main header file for the IC_BOND application
//

#if !defined(AFX_IC_BOND_H__D7C9D095_4204_4711_89F7_93414302EAB4__INCLUDED_)
#define AFX_IC_BOND_H__D7C9D095_4204_4711_89F7_93414302EAB4__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"       // main symbols


/////////////////////////////////////////////////////////////////////////////
// CIC_BondApp:
// See IC_Bond.cpp for the implementation of this class
//

extern int g_colorBK0;
extern int g_colorBK1;


#include "DlgMainBondWnd.h"
class CIC_BondApp : public CWinApp
{
public:
	CIC_BondApp();

public:
	void Inc_EJP_Cont();
	void Inc_Collect_Cont();
public:
	int InstallSoftDog();

	
// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CIC_BondApp)
	public:
	virtual BOOL InitInstance();
	virtual int ExitInstance();
	//}}AFX_VIRTUAL
private:
	void SomeFunction();
// Implementation
	//{{AFX_MSG(CIC_BondApp)
	afx_msg void OnAppAbout();
		// NOTE - the ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

public:
	int cur_prg;
public:
	int LoadProg(int prg);
	int LoadCurProg();
	int SaveProg(int prg);
	void InitGlobalVar();
public:
	int LogText(const char *str);
	int AfxMsgDlg(const char* str);

};

extern CIC_BondApp theApp;
extern DlgMainBondWnd *gDlgMainBondWnd;
/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_IC_BOND_H__D7C9D095_4204_4711_89F7_93414302EAB4__INCLUDED_)
