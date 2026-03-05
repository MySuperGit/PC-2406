#include "StdAfx.h"
#include "globalobj.h"

///////////////////////
CMySocket g_MyCnntMac3Socket;
CMySocket g_MySocket;
CSysData g_SysData;

CExCute_Run d_run;
CLog g_Log;
CUserMsgBox g_UserMsgBox;

BOOL g_bOffLineWork = FALSE;// 是否离线运行
int g_iBlowMode = 0;// 吸嘴吹气模式，0：弱吹，1：强吹

CInspectData g_InsData1(1);
CInspectData g_InsData2(2);
CInspectData g_InsData3(3);

CInspectData g_InsDataWf_A(8);
CInspectData g_InsDataWf_B(9);

CAllFlag		g_AllFlag;
CAutoPkDn		g_AutoPkDn;
CAutoBdTab1	    g_AutoBdTab1;
CAutoBdTab1Out  g_AutoBdTab1Out;
CAutoBdTab2	    g_AutoBdTab2;
CAutoBdTab2Out  g_AutoBdTab2Out;
CAutoWfInOut    g_AutoWfInOut;

CAutoWh_A		g_AutoDbWh_A;
CAutoDb_A		g_AutoDbDb_A;
CAutoWf_A	    g_AutoDbWf_A;

CAutoWh_A		g_AutoDbWh_B;
CAutoDb_A		g_AutoDbDb_B;
CAutoWf_A	    g_AutoDbWf_B;

CAutoEpTab		g_AutoEpTab;
CAutoEp			g_AutoEp;
CAutoEpTabOut	g_AutoEpTabOut;


BOOL g_Net_Insp_Mode = FALSE;// 检测模式，	TRUE:网络模式，FALSE：本地模式
BOOL g_bCnntAppUseSocket = FALSE; //程序相互通讯模式，TRUE:网络模式，FALSE：IO模式

CLogIn g_LogIn;

CHomMat2DEx g_HomMat2D_A;
BOOL g_bEnableWfInOut;

CHomMat2DEx g_HomMat2D_B;
BOOL g_bEnableWfInOut_B;

