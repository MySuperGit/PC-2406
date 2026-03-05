// stdafx.h : include file for standard system include files,
//  or project specific include files that are used frequently, but
//      are changed infrequently
//

#if !defined(AFX_STDAFX_H__1A1EEFE6_B672_4537_AAC0_1CA4711365CF__INCLUDED_)
#define AFX_STDAFX_H__1A1EEFE6_B672_4537_AAC0_1CA4711365CF__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define VC_EXTRALEAN		// Exclude rarely-used stuff from Windows headers

#include <afxwin.h>         // MFC core and standard components
#include <afxext.h>         // MFC extensions

#ifndef _AFX_NO_OLE_SUPPORT
#include <afxole.h>         // MFC OLE classes
#include <afxodlgs.h>       // MFC OLE dialog classes
#include <afxdisp.h>        // MFC Automation classes
#endif // _AFX_NO_OLE_SUPPORT


#ifndef _AFX_NO_DB_SUPPORT
#include <afxdb.h>			// MFC ODBC database classes
#endif // _AFX_NO_DB_SUPPORT

#ifndef _AFX_NO_DAO_SUPPORT
#include <afxdao.h>			// MFC DAO database classes
#endif // _AFX_NO_DAO_SUPPORT

#include <afxdtctl.h>		// MFC support for Internet Explorer 4 Common Controls
#ifndef _AFX_NO_AFXCMN_SUPPORT
#include <afxcmn.h>			// MFC support for Windows Common Controls
#endif // _AFX_NO_AFXCMN_SUPPORT


#include "mil.h"
#include "cputimer.h"
#include <afxcontrolbars.h>
//#include <afxcontrolbars.h>
#pragma comment(lib,"Mil.lib")
#pragma comment(lib,"Milpat.lib")
#pragma comment(lib,"Milmod.lib")
#pragma comment(lib,"Milblob.lib")
#pragma comment(lib,"Milim.lib")

#include "..\\exh\\CCDFunc.h"
#pragma comment(lib,"..\\exlib\\BaseCam.lib")

#include "..\\exh\\BaseMotor.h"
#include "..\\exh\\JotMotor8.h"
#include "..\\exh\\JotCtrlCard.h"
#pragma comment (lib,"..\\exlib\\mduMotion.lib")

#include "sdata.h"

// 语言类型
typedef enum{
	LANG_CHS,	// 中文--简体
	LANG_ENG,	// 英文
	LANG_CHT,	// 中文--繁体
	LANG_END
} LANG_NAME;

#define CCD_W 640
#define CCD_H 480
#define ROTATE_PULSE 500 //旋转台一度多少个脉冲

#define CV_TO_INT(xx)	static_cast<int>(xx)
#define CV_TO_I(xx)	static_cast<int>(xx)


//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_STDAFX_H__1A1EEFE6_B672_4537_AAC0_1CA4711365CF__INCLUDED_)
