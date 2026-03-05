// stdafx.h : include file for standard system include files,
//  or project specific include files that are used frequently, but
//      are changed infrequently
//

#if !defined(AFX_STDAFX_H__44E2B38C_692A_406C_A36E_82A10C67D283__INCLUDED_)
#define AFX_STDAFX_H__44E2B38C_692A_406C_A36E_82A10C67D283__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define VC_EXTRALEAN		// Exclude rarely-used stuff from Windows headers

#include <afxwin.h>         // MFC core and standard components
#include <afxext.h>         // MFC extensions
#include <afxdisp.h>        // MFC Automation classes
#include <afxdtctl.h>		// MFC support for Internet Explorer 4 Common Controls
#ifndef _AFX_NO_AFXCMN_SUPPORT
#include <afxcmn.h>			// MFC support for Windows Common Controls
#endif // _AFX_NO_AFXCMN_SUPPORT


#if _MSC_VER<1300
#define _tstof(xx)	atof(xx)
#endif	

#pragma comment(linker,"/manifestdependency:\"type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='x86' publicKeyToken='6595b64144ccf1df' language='*'\"")

#include "MiniDumper.h"
CMiniDumper g_minidump(false);


#define CCD_W	640	
#define CCD_H	480
#define ROTATE_PULSE 500 		//旋转台一度多少个脉冲

#include "DialogBaseEx.h"		// 注意先后顺序
#include "DialogBasEx.h"
#include "DialogBasExt.h"
#include "IC_Bond.rc2"

#define SIG_CAN_FLAG	0
#include "MyImage.h"
#include "OvenData.h"
#pragma comment (lib,"COvenCtrl.lib")

#include "BaseMotor.h"
#include "JotMotor8.h"
#include "JotCtrlCard.h"
#pragma comment (lib,"mduMotion.lib")

#include "tools.h"
#pragma comment(lib,"mdu_Tools.lib")
#include <math.h>
#include "kernel//progdata.h"

#include "g_Func.h"
#include "MachineData.h"
#include "ButtonEx.h"
#include "CXListCtrl.h"
#include "AutoRepeatButton.h"
#include "JogButton.h"
#include "IoCheckButton.h"
#include "MyColorSmartEdit.h"
#include "kernel//sysdata.h"
#include "kernel//globalobj.h"
#include <afxcontrolbars.h>

#include "ins.h"
#include "ImageView.h"
#pragma comment(lib,"BasePr.lib")
#include "Inspect_C.h"
#pragma comment(lib,"Inspect_C.lib")


#define CV_TO_I(XX)		static_cast<long>(XX)

#define GetChk(X1)  ((CButton*)GetDlgItem(X1))->GetCheck()
#define SetChk(X2,Y2)  ((CButton*)GetDlgItem(X2))->SetCheck(Y2)


const int NT220_DB_KEY= 9996;
#define NT220_DB_NAM	"NT220_DB"

const int CD220_DB_KEY= 9997;
#define CD220_DB_NAM	"CD220_DB"

#include "LangId.h"


//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_STDAFX_H__44E2B38C_692A_406C_A36E_82A10C67D283__INCLUDED_)
