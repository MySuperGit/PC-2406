#ifndef _GLOBALOBH_H_
#define _GLOBALOBH_H_

#include "StdAfx.h"
#include "AllWork.h"
#include "Log.h"
#include "UserMsgBox.h"
#include "CInspectData.h"

#include "LogIn.h"
#include "HomMat2DEx.h"
#include "MySocket.h"


#define PROG_TOTAL 20


extern OvenData g_OvenData;
extern CMySocket g_MySocket;
extern CSysData g_SysData;

extern CExCute_Run d_run;
extern CLog g_Log;
extern CUserMsgBox g_UserMsgBox;

extern BOOL g_bOffLineWork;

extern CInspectData g_InsData1;
extern CInspectData g_InsData2;
extern CInspectData g_InsData3;

extern CAllFlag			g_AllFlag;
extern CAutoPkDn		g_AutoPkDn;
extern CAutoBdTab1	    g_AutoBdTab1;//02固晶台A
extern CAutoBdTab1Out  g_AutoBdTab1Out;//03固晶台出料A
extern CAutoBdTab2	    g_AutoBdTab2; // 07固晶台B
extern CAutoBdTab2Out  g_AutoBdTab2Out;//08固晶台出料B

extern CAutoWh_A		g_AutoDbWh_A;
extern CAutoDb_A		g_AutoDbDb_A;
extern CAutoWf_A	    g_AutoDbWf_A;

extern CAutoWh_B		g_AutoDbWh_B;
extern CAutoDb_B		g_AutoDbDb_B;
extern CAutoWf_B	    g_AutoDbWf_B;

extern CAutoEpTab		g_AutoEpTab;//04点胶台
extern CAutoEp			 g_AutoEp;//05点胶
extern CAutoEpTabOut g_AutoEpTabOut;//06点胶台出料


extern  CAutoRcTab			g_AutoRcTab;//11跳线台
extern CAutoCutRc			g_AutoCutRc;//12切跳线
extern CAutoRc				g_AutoRc;//13贴跳线
extern CAutoRcTabOut   g_AutoRcTabOut;//14跳线台出料

extern CAutoPkSm			g_AutoPkSm;//15取石墨
extern CAutoOven			g_AutoOvenLoop;//16烤炉循环
extern CAutoOvenOut		g_AutoOvenOut;//17出炉
extern CAutoMagOut		g_AutoMagOut;//18 出料盒

extern BOOL g_Net_Insp_Mode;// 检测模式，TRUE:网络模式，FALSE：本地模式
extern BOOL g_bCnntAppUseSocket;// 程序相互通讯模式，TRUE:网络模式，FALSE：IO模式


extern CLogIn g_LogIn;
extern CHomMat2DEx g_HomMat2D;
extern BOOL g_bEnableWfInOut;
extern CHomMat2DEx g_HomMat2D_B;
extern BOOL g_bEnableWfInOut_B;


//表示主页面的切换，例如固晶页面切换到症断页面，参数为1表示该页面显示，参数为0表示该页面要隐藏
#define WM_USER_SWITCH_SHEET (WM_USER+1000) 

//在属性页间切换，参数为1表示该页面显示，参数为0表示该页面要隐藏
#define WM_USER_SWITCH_PAGE (WM_USER+1001)

#define WM_USER_SEL_PROG (WM_USER+1002)//在程式选择页面表示选择了程式，但未必加载

#define WM_USER_END_EDIT (WM_USER+1003) //小键盘输入完毕


#define WM_USER_LOG_TO_LIST (WM_USER+1010)  //在主界面上显示LOG文件

//往自动发送消息
#define WM_USER_NOTIFY_MAIN (WM_USER+1011)  

//程式切换往主界面发消息
#define WM_USER_SWITCH_PROG (WM_USER+1012)

//主界面上一页下一页显示
#define WM_USER_MAIN_PAGE_UPDOWN (WM_USER+1013)

//主界面切换相机
#define WM_USER_MAIN_SWITCH_CAM (WM_USER+1014)

#define WM_USR_UPATE_CCD_WH		(WM_USER+1015)

#define WM_USR_UPATE_CCD_WF		(WM_USER+1016)

#define WM_USER_BDTAB2_INPUT	(WM_USER+1017)

#define WM_USER_SENDX2_MOVE  	(WM_USER+1018)

#define WM_USER_STOP_FLAG		(WM_USER+1019)
#endif//_GLOBALOBH_H_

