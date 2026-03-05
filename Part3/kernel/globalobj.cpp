#include "StdAfx.h"
#include "globalobj.h"

///////////////////////
OvenData		g_OvenData;
CMySocket		g_MySocket;
CSysData		g_SysData;

CLog			g_Log;
CExCute_Run		d_run;
CUserMsgBox		g_UserMsgBox;

CInspectData	g_InsData1(1);
CInspectData	g_InsData2(2);
CInspectData	g_InsData3(3);

CAllFlag		g_AllFlag;
CAutoPkDn		g_AutoPkDn;
CAutoBdTab1	    g_AutoBdTab1;
CAutoBdTab1Out  g_AutoBdTab1Out;
CAutoBdTab2	    g_AutoBdTab2;
CAutoBdTab2Out  g_AutoBdTab2Out;

CAutoWh_A		g_AutoDbWh_A;
CAutoDb_A		g_AutoDbDb_A;
CAutoWf_A	    g_AutoDbWf_A;
CAutoWh_B		g_AutoDbWh_B;
CAutoDb_B		g_AutoDbDb_B;
CAutoWf_B	    g_AutoDbWf_B;

CAutoEpTab		g_AutoEpTab;
CAutoEp			g_AutoEp;
CAutoEpTabOut	g_AutoEpTabOut;

CAutoRcTab		g_AutoRcTab;
CAutoCutRc		g_AutoCutRc;
CAutoRc			g_AutoRc;
CAutoRcTabOut	g_AutoRcTabOut;

CAutoPkSm		g_AutoPkSm;
CAutoOven		g_AutoOvenLoop;		// 16 烤炉循环
CAutoOvenOut	g_AutoOvenOut;		// 17 出炉
CAutoMagOut		g_AutoMagOut;		// 18 出料盒

BOOL g_Net_Insp_Mode;				// 检测模式，TRUE:网络模式，FALSE：本地模式
BOOL g_bCnntAppUseSocket;			// 程序相互通讯模式，TRUE:网络模式，FALSE：IO模式

CLogIn g_LogIn;

CHomMat2DEx g_HomMat2D;
BOOL g_bEnableWfInOut;

CHomMat2DEx g_HomMat2D_B;
BOOL g_bEnableWfInOut_B;

