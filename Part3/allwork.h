#pragma once
#include <afxmt.h>
#include "IC_Bond.h"
#include "sdata.h"

typedef enum eWorkTabPos
{
	eNone = 0,
	eReadyPos,		// 准备位置
	ePreInPos,		// 预进料位
	eInPos,			// 进料位
	eInPiecePos,
	ePreWorkPos,
	eWorkPos,
	eSjPos,
	eBdPos,
	eInsPos,
	eInSmPos,
	ePrepHpPos,
	eHpPos,
	ePreOutPos,		// 预出料位
	eOutPos,		// 出料位
	eFzInPos,
	eFzPos,
	eEpPos
};

// 全自动线程
extern UINT ThreadAllAuto(LPVOID para);
// 取料线程
extern UINT ThreadAutoPkDn(LPVOID para);

// A#固晶
extern UINT ThreadAutoBdTab1(LPVOID para);
extern UINT ThreadAutoBdTab1Out(LPVOID para);
extern UINT ThreadAutoDbWh_A(LPVOID para);
extern UINT ThreadAutoDbDb_A(LPVOID para);
extern UINT ThreadAutoDbWf_A(LPVOID para);
// B#固晶
extern UINT ThreadAutoBdTab2(LPVOID para);
extern UINT ThreadAutoBdTab2Out(LPVOID para);
extern UINT ThreadAutoDbWh_B(LPVOID para);
extern UINT ThreadAutoDbDb_B(LPVOID para);
extern UINT ThreadAutoDbWf_B(LPVOID para);

// 点胶
extern UINT ThreadEpTab(LPVOID para);
extern UINT ThreadAutoEp(LPVOID para);
extern UINT ThreadEpTabOut(LPVOID para);

// 跳线
extern UINT ThreadAutoRcTab(LPVOID para);
extern UINT ThreadAutoCutRc(LPVOID para);
extern UINT ThreadAutoBdRc(LPVOID para);
extern UINT ThreadRcTabOut(LPVOID para);

// 进炉
extern UINT ThreadAutoPkSm(LPVOID para);
// 烤炉循环
extern UINT ThreadAutoOvenLoop(LPVOID para);
// 出炉
extern UINT ThreadAutoOvenOut(LPVOID para);
// 料盒出料
extern UINT ThreadAutoMagOut(LPVOID para);

// 料带滚动
extern UINT ThreadBeltRoll(LPVOID para);

class CAllFlag
{
public:
	CAllFlag();
	~CAllFlag();

	//BOOL IsLastDelDbPt(int nPos);// 判断固晶位是否是被删 [2022-12-1 Pizhufan]
	//BOOL IsLastDelEpPt(int nPos);// 判断点胶位是否是被删 [2022-12-1 Pizhufan]

public:

#pragma region 暂停
	BOOL m_bStop;				// 暂停
	BOOL m_bAbort;				// 中止
	BOOL m_bDemoMode;			// 演示模式
	BOOL m_bRunFlag;			// 运行标志
	BOOL m_bOvenRunFlag;		// 烤炉运行标志
	BOOL m_bLastOne;			// 最后一个
	int  m_iSleepTime;			// 睡眠时间
	BOOL m_bExit;				// 退出
	BOOL m_bOvenStop;			// 停炉标志
	BOOL m_bSysStatExit;		// 系统准备退出
	BOOL m_bWaterListenFlag;	// 水流监控开关
	BOOL m_bWaterTListenFlag;	// 水温监控开关
	BOOL m_bNitrogenListenFlag;	// 氮气监控开关
	BOOL m_bOvenTListenFlag;	// 炉温监控开关
#pragma endregion 

#pragma region 单步模式
	BOOL m_bSingleDnPk;
	BOOL m_bSingleDnSj;
	BOOL m_bSingleSjTabOut;		// 单步——刷胶台出料
	BOOL m_bSingleDnSjInspect;	// 单步——刷胶检测模式
	BOOL m_bEpTabInput;			// 单步——点胶进料
	BOOL m_bSingleEpInspect;	// 单步——点胶检测模式
	BOOL m_bEpTabOutput;		// 单步——点胶出料
	BOOL m_bSingleEp;			// 单步——单个点胶
	BOOL m_bContEp;				// 单步——连续点胶
	BOOL m_bEpAlgOk;			// 点胶对点完成
	
#pragma endregion 
	

#pragma region 无感应器标志  
	BOOL m_bDnPkClawReady;		// 下片取料爪有料
	BOOL m_bDnSjTabReady;		// 下片刷胶台有料
	BOOL m_bDnSjOk;				// 下片刷胶完成
	BOOL m_bDnCurForSj;			// 下片正向刷胶
	BOOL m_bEpOk;				// 点胶完成

	// 外部标志---机台2
	BOOL m_bPart1ClawReady;		// 前段有料
	BOOL m_bEpTabReady;			// 点胶台有料
	BOOL m_bBdTab1InSafePos;	// Part2在安全位置
	BOOL m_bBdTab1RunFlag;		// Part2运行标志
	BOOL m_bPart2TabInSafePos;	// 机台4工作台在安全位置
	BOOL m_bPart2TabRunFlag;	// 机台4工作台运行标志
	BOOL m_bSinglePart2TabIn;	// 单步---机台4进料
	BOOL m_bPart1DnOk;			// Part1->Part3 正在完成情况
	BOOL m_bPart2TabReady;		// part3点胶台有料状态
	BOOL m_bPart2TabInPosReady;	// part3点胶台在上料位
#pragma endregion

#pragma region 跳线相关
	BOOL m_bRcTabReady;			// 跳线台有料
	BOOL m_bCutRcTabOk;			// 切跳线台 -- 有跳线与有切好的跳线
	BOOL m_bPkRcReady;			// 吸跳线完成
	BOOL m_bBdRcOk;				// 贴跳线完成
	BOOL m_bSingleRc;			// 单次贴跳线
	BOOL m_bContRc;				// 连续贴跳线
	BOOL m_bSingleSendRc;		// 单步---送跳线
	BOOL m_bSingleStepRc;		// 单步---贴跳线
	BOOL m_bSingleRcTabIn;		// 单步---跳线台进料
	BOOL m_bSingleRcTabOut;		// 单步---跳线台出料
	BOOL m_bFirstRcTabOk;		// 第一次手动送跳线
	BOOL m_bSingleRcInspect;	// 单步——跳线检测模式
	int m_iCutRcTabNum;			// 切跳线数
	int m_iCurBdRcGrp;			// 当前贴跳线组
	int m_iCurBdRcPt;			// 当前贴跳线点
#pragma endregion

#pragma region 烤炉相关
	int m_iCurMagSlotR;					// 右料盒当前层数
	BOOL m_bSingleSend2PutOut;			// 单步---2送料爪下料
	BOOL m_bSingleSmClawPk;				// 单步---石墨料爪取石墨
	BOOL m_bSingleSmClawOut;			// 单步---石墨料爪放石墨
	BOOL m_bSingleOvenInXPush;			// 单步---推料到炉口
	BOOL m_bSingleOvenOutXPush;			// 单步---推料到分离点
	BOOL m_bSingleSeparateClawPkStrip;	// 单步---分离爪取料片
	BOOL m_bSingleSeparateClawOutStrip;	// 单步---分离爪放料片
	BOOL m_bSingleSeparateClawPkSm;		// 单步---分离爪取石墨
	BOOL m_bSingleSeparateClawOutSm;	// 单步---分离爪放石墨
	BOOL m_bSingleMagOut;				// 单步---料盒出料
	BOOL m_bOvenSmLoopTest;				// 石墨盘预热
	BOOL m_bSmTabTripReady;				// 结合轨道有料片
	BOOL m_bSmTabSmReady;				// 结合轨道有石墨
	BOOL m_bSmClawReady;				// 石墨爪有石墨
	BOOL m_bSaveOvenInReady;			// 记忆进炉口自动进料
	BOOL m_bOvenInReady;				// 进炉口有料
	BOOL m_bOvenOutReady;				// 出炉口有料
	BOOL m_bSeparateTabTripReady;		// 分离点有料片
	BOOL m_bSeparateTabSmReady;			// 分离点有石墨
	BOOL m_bSeparateClawTripReady;		// 分离爪有料片
	BOOL m_bSeparateClawIsSafe;			// 分离爪在安全位置
	BOOL m_bSingleOvenInXPushOk;		// 推料入盒完成
	BOOL m_bOvenOutPermit;				// 出炉许可 (无石墨双片的出料)
	BOOL m_bTripExitReady;
	BOOL m_bSeparateClawSmReady;
#pragma endregion

#pragma region 固晶相关
	// A#固晶
	BOOL m_bSingleBdAlg_A;			// 固晶对点
	BOOL m_bSingleStepBd_A;			// 单步固晶
	BOOL m_bSingleBd_A;				// 单个固晶
	BOOL m_bSingleAutoBd_A;			// 连续固晶——固晶完成后退出
	BOOL m_bSingleWfSerach_A;		// 查找晶片
	BOOL m_bSingleWfNextDie_A;		// 查找下一个晶片
	BOOL m_bSingleWfTestDie_A;		// 晶片测试
	BOOL m_bSingleWfSerachStart_A;	// 查找起点
	BOOL m_bBdClawPkReady_A;		// 固晶吸嘴吸起晶片
	BOOL m_bBdAlgOk_A;				// 固晶对点完成
	BOOL m_bWHTabToReadyPos_A;
	BOOL m_bWFDieReady_A;			// 晶元台晶片准备好
	BOOL m_bSingleBdTabIn;			// 单步——固晶台进料
	BOOL m_bSingleBdTabOut;			// 单步——固晶台出料
	BOOL m_bCanBd_A;				// 固晶点到位，可以固晶
	int CurFdBonded_A;
	int CurDieBonded_A;
	int CurGroupBonded_A;
	BOOL m_bBdOk_A;
	BOOL m_bBdStripReady_A;			// 固晶工作台有料
	BOOL m_bSendClawReady_A;		// 送料爪1有料
	// B#固晶
	BOOL m_bSingleBdAlg_B;			// 固晶对点
	BOOL m_bSingleStepBd_B;			// 单步固晶
	BOOL m_bSingleBd_B;				// 单个固晶
	BOOL m_bSingleAutoBd_B;			// 连续固晶——固晶完成后退出
	BOOL m_bSingleWfSerach_B;		// 查找晶片
	BOOL m_bSingleWfNextDie_B;		// 查找下一个晶片
	BOOL m_bSingleWfTestDie_B;		// 晶片测试
	BOOL m_bSingleWfSerachStart_B;	// 查找起点
	BOOL m_bBdClawPkReady_B;		// 固晶吸嘴吸起晶片
	BOOL m_bBdAlgOk_B;				// 固晶对点完成
	BOOL m_bWHTabToReadyPos_B;
	BOOL m_bWFDieReady_B;			// 晶元台晶片准备好
	BOOL m_bSingleBdTabIn_B;		// 单步——固晶台进料
	BOOL m_bSingleBdTabOut_B;		// 单步——固晶台出料
	BOOL m_bCanBd_B;				// 固晶点到位，可以固晶
	int m_iMissDieTimes;
	int CurFdBonded_B;
	int CurDieBonded_B;
	int CurGroupBonded_B;
	BOOL m_bBdOk_B;
	BOOL m_bBdStripReady_B;			//固晶工作台有料
	BOOL m_bSendClawReady_B;		//送料爪2有料
	int m_iMissDieTimes_B;
#pragma endregion

#pragma region 变量标志  
	int m_iDnSjTimes;
	int m_iEpCurFd;
	int m_iEpCurPt;
	int m_iEpCurGrp;
	int m_iWfPt1;
	int m_iWfGrp1;

	eWorkTabPos m_eBdTabPos_B;		// 固晶台#A位置
	eWorkTabPos m_eBdTabPos_A;		// 固晶台#B位置
	eWorkTabPos m_eRcTabPos;		// 跳线台位置
	eWorkTabPos m_eEpTabPos;		// 点胶台位置
#pragma endregion                                             

#pragma region 线程运行标志  
	BOOL m_bPkDnIsRunning;
	BOOL m_bBdTabIsRunning_A; 
	BOOL m_bBdTabOutIsRuning_A;
	BOOL m_bBdTabIsRunning_B;
	BOOL m_bBdTabOutIsRuning_B;
	BOOL m_bDbWhIsRuning_A;
	BOOL m_bDbDbIsRuning_A;
	BOOL m_bDbWfIsRuning_A;
	BOOL m_bDbWhIsRuning_B;
	BOOL m_bDbDbIsRuning_B;
	BOOL m_bDbWfIsRuning_B;
	BOOL m_bEpTabIsRuning;			// 点胶台
	BOOL m_bEpIsRuning;				// 点胶
	BOOL m_bEpTabOutIsRuning;		// 点胶台出料
	BOOL m_bRcTabIsRuning;			// 跳线台
	BOOL m_bCutRcIsRuning;			// 切跳线
	BOOL m_bBdRcIsRuning;			// 取放跳线
	BOOL m_bRcTabOutIsRuning;		// 跳线台出料
	BOOL m_bPkSmIsRuning;
	BOOL m_bOvenLoopIsRuning;		// 烤炉循环
	BOOL m_bOvenOutIsRuning;
	BOOL m_bMagOutIsRuning;			// 出料到料盒
	BOOL m_bBeltIsRuning;
	BOOL m_bBeltStop;
	BOOL m_bSeparateClawSmPuting;	// 分离爪放石墨ing
	BOOL m_bSmClawPking;			// 石墨爪取石墨ing

#pragma endregion


#pragma region 产量统计 
	int m_iBdTT;					// 固晶片数
	int m_iBdCycle;
	CCpuTimer m_tmCycle;
	int m_Die_Bd_TT;				// 固晶次数统计
	int m_iMissDieCounts;
	int m_iBdTT_B;
	int m_iBdCycle_B;
	CCpuTimer m_tmCycle_B;
	int m_Die_Bd_TT_B;
	int m_iMissDieCounts_B;
	int m_iSjATimes;
	int m_iSjBTimes;
	CCpuTimer m_cutCycle;
	int m_iCutCycle;
	int m_iCutCounts;				// 裁切次数
	int m_iSmOutCounts;				// 出石墨数
	
#pragma endregion
	

public:
	//吸嘴有芯片
	void SetBAPickFlag(BOOL flag)
	{
		m_bBdClawPkReady_A = flag;
	}
	int GetBAPickFlag()
	{
		return m_bBdClawPkReady_A;
	}

	void SetBAPickFlag_B(BOOL flag)
	{
		m_bBdClawPkReady_B = flag;
	}
	int GetBAPickFlag_B()
	{
		return m_bBdClawPkReady_B;
	}
	
};


struct ClawInfo//料爪数据结构
{
	BOOL bClawReady;            // 料爪有料
	CString strUserName;				// 料爪名称

	// 料爪水平移动（二选一）
	CBaseMotor* pMtrClawX;		// 料爪X轴 
	COutBit* pSynClawX;                // 料爪左右气缸

	// 料爪上下移动（二选一）
	CBaseMotor* pMtrClawZ;		// 料爪Z轴 
	COutBit* pSynClawZ;                // 料爪Z气缸

	COutBit* pOutBitVac;                // 料爪真空
	CAxisInBit* pInBitVac;			// 料爪真空感应

	ClawInfo()
	{
		strUserName = "料爪";
		bClawReady = FALSE; // 料爪有料
		pMtrClawX = NULL;
		pSynClawX = NULL;
		pMtrClawZ = NULL;
		pSynClawZ = NULL;
		pOutBitVac = NULL;
		pInBitVac = NULL;
	}

	void ClawXSynCtrl(BOOL bOn)
	{
		if (NULL != pSynClawX)
		{
			if (bOn)
			{
				pSynClawX->On();
			}
			else
			{
				pSynClawX->Off();
			}
		}
	}

	void ClawZSynCtrl(BOOL bOn)
	{
		if (NULL != pSynClawZ)
		{
			if (bOn)
			{
				pSynClawZ->On();
			}
			else
			{
				pSynClawZ->Off();
			}
		}
	}

	void ClawVacCtrl(BOOL bOn)
	{
		if (NULL != pOutBitVac)
		{
			if (bOn)
			{
				pOutBitVac->On();
			}
			else
			{
				pOutBitVac->Off();
			}
		}
	}
};

class CBaseWork//基础动作模块
{
public:
	CBaseWork();
	~CBaseWork();

public:
	virtual int Step() = 0;
	virtual void SetNextStep(int step);
	virtual	void LogToMain(CString str);

protected:
	CString strNext;
	CString strToMain;
	CString oldStrToMain;

	int m_step;
	CCpuTimer m_tm;

	int m_id;
	CString m_strName;
};


//--01--下片取料
class CAutoPkDn : public CBaseWork
{
public:
	CAutoPkDn(void);
	~CAutoPkDn(void);
public:
	int Step();
	BOOL PkClawUpDown(BOOL bDwon);
};

//--02--固晶台1
class CAutoBdTab1 : public CBaseWork
{
public:
	CAutoBdTab1();
	~CAutoBdTab1();
public:
	int Step();
};

//--03 固晶台出料
class CAutoBdTab1Out : public CBaseWork
{
public:
	CAutoBdTab1Out();
	~CAutoBdTab1Out();
public:
	int Step();
	BOOL SendClawUpDown(BOOL bDwon);
};

//--07--固晶台1
class CAutoBdTab2 : public CBaseWork
{
public:
	CAutoBdTab2();
	~CAutoBdTab2();
public:
	int Step();
	BOOL BdTabInIsSafe();
};

//--08 固晶台出料
class CAutoBdTab2Out : public CBaseWork
{
public:
	CAutoBdTab2Out();
	~CAutoBdTab2Out();
public:
	int Step();
	BOOL SendClawUpDown(BOOL bDwon);
	void SendClawLR(BOOL bIsLeft);
};

//11--跳线台
class CAutoRcTab : public CBaseWork
{
public:
	CAutoRcTab();
	~CAutoRcTab();
public:
	int Step();
	BOOL RcTabInIsSafe();
};


//12 --切跳线
class CAutoCutRc : public CBaseWork
{
public:
	CAutoCutRc();
	~CAutoCutRc();
public:
	int Step();
	BOOL ClipClawUpDown(BOOL bDwon);
	BOOL m_bNeedZero;
	void ClipClawToStartPos();
};


//13 --贴跳线
class CAutoRc : public CBaseWork
{
public:
	CAutoRc();
	~CAutoRc();
public:
	int Step();
	BOOL RcBdLockUpDown(BOOL bDwon);
};

//14 --跳线台出料
class CAutoRcTabOut : public CBaseWork
{
public:
	CAutoRcTabOut();
	~CAutoRcTabOut();
public:
	int Step();
	BOOL SendClawUpDown(BOOL bDwon);
	void SendClawLR(BOOL bIsLeft);
	BOOL RcTabOutIsSafe();
};

//15 --烤炉进料
class CAutoPkSm : public CBaseWork
{
public:
	CAutoPkSm();
	~CAutoPkSm();
public:
	int Step();
	BOOL SendClawUpDown(BOOL bDwon);
	BOOL SendClawLR(BOOL bIsLeft);
	BOOL SmOutIsSafe();
	void OvenInxMove(int nPos); // 0:准备位置， 1：压料位置， 2：开始位置，3：结束位置
	BOOL OvenInXMtrUpDown(BOOL bDwon);

	BOOL RollTimeOut();
	void BeltRollSW(BOOL bOn);

public:
	DWORD m_dStartTime;// 循环开始时间
	BOOL m_bSmClawPking;// 取石墨中，禁止传送带启动
};



enum OvenRunStatus
{
	LOOP_WAIT,		// 等待中
	LOOP_MOVING,	// 循环操作中
	LOOP_PAUSE,		// 暂停
	LOOP_STOP,		// 停止
	OvenRunStatusEnd
};

//16 --烤炉加热循环
class CAutoOven : public CBaseWork
{
public:
	CAutoOven();
	~CAutoOven();
public:
	int Step();

	void DoAbort();
	BOOL OvenUpDown(BOOL bDwon);
	void OvenLR(BOOL bIsLeft);
	BOOL ExternalPermit();// 外部操作被允许
	void SetError(BOOL bVal) { m_bError = bVal; }

public:
	BOOL m_bError; // 异常
	CCpuTimer m_tmLoopCycle; // 循环计时器
	int m_iWorkStatus;	// LOOP_WAIT：等待中，LOOP_MOVING：循环操作中，LOOP_PAUSE：暂停
	int GetLoopStatus() { return m_iWorkStatus; }			// 炉膛状态
	void SetStartTime() { m_tmLoopCycle.Start(); };			// 开始计时
	int GetLoopTimes() { return m_tmLoopCycle.Gets(); };	// 计时器当前时间
};

//17 --烤炉出料
class CAutoOvenOut : public CBaseWork
{
public:
	CAutoOvenOut();
	~CAutoOvenOut();
public:
	int Step();

	BOOL StripClawUpDown(BOOL bDwon);// 取料片气缸上下

	BOOL SMClawUpDown(BOOL bDwon);// 取石墨气缸上下

	BOOL SendClawLR(int nPos); // 0:取料片位置， 1：放料片位置， 3：取石墨位置，3：放石墨位置

	BOOL SmOutIsSafe();

	void OvenOutXMove(int nPos); // 0：开始位置，1：结束位置

	BOOL OvenOutXMtrUpDown(BOOL bDwon);
};

//18 --料盒出料
class CAutoMagOut : public CBaseWork
{
public:
	CAutoMagOut();
	~CAutoMagOut();
public:
	int Step();

	BOOL RMagLockOnoff(BOOL bLock);// 右料盒开关，bLock=TURE表示锁定，FALSE表示松开
	BOOL IsRMagReady();// 右料盒是否准备到位
	BOOL LoadMagR();
	BOOL UnLoadMagR();
	int JustSlotR(int slot);
	BOOL OvenOutXMtrUpDown(BOOL bDwon);
	void OvenOutXMove(int nPos);
};

//-04--点胶台位置
class CAutoEpTab : public CBaseWork
{
public:
	CAutoEpTab();
	~CAutoEpTab();
public:
	int Step();
	BOOL EpTabToInPosIsSafe();
	BOOL EpTabToOutPosIsSafe();
};

//-05 --点胶
#define EPT_MAX			10000
#define EPGRP_MAX       100

class CAutoEp : public CBaseWork
{
public:
	CAutoEp();
	~CAutoEp();
public:
	int Step();

	int GroupAlg();// 对点

	BOOL AutoSearchEpt();// 预点胶搜索 [2022-12-9 Pizhufan]
	BOOL IsEP1JumpPt(int nGroup, int nPt);// 执行过检测，但是没有通过
	BOOL IsEP2JumpPt(int nGroup, int nPt);
	BOOL IsAdjPassedPt(int nGroup, int nPt);

	BOOL EpxyOffset(BOOL bAddEPOffset);// 点胶头偏移 [2022-12-9 Pizhufan]

	void ResetAdj();// 重置所有预点胶相关参数

	//*******************预滴胶排胶*****************************
	int SetTimerClean();//排胶间隔时间设定
	int GetTimerClean();//1-执行排胶
	

	int EpoxyDropClean(BOOL bForce=FALSE);//预滴胶排胶
	int m_CurDropPt;	//当前排胶点
	CCpuTimer m_tmDorpClen;
	//**********************************************************
public:
	int m_iPtArrayNumbs;//
	POINT m_pAdjStepN1[EPGRP_MAX][EPT_MAX];//1号头胶点校正值
	POINT m_pAdjStepN2[EPGRP_MAX][EPT_MAX];//2号头胶点校正值
	bool m_bIsPtAdjReadyN1[EPGRP_MAX][EPT_MAX];//1号头胶点校正结果标识,0:NG,1:OK
	bool m_bIsPtAdjReadyN2[EPGRP_MAX][EPT_MAX];//2号头胶点校正结果标识,0:NG,1:OK
	bool m_bIsPtAdjPasstedN1[EPGRP_MAX][EPT_MAX];//1号头胶点校正通过标识,0:还未执行校正，1：已经校正过了
	bool m_bIsPtAdjPasstedN2[EPGRP_MAX][EPT_MAX];//2号头胶点校正通过标识,0:还未执行校正，1：已经校正过了
	POINT m_pCheckPostPtN1[EPGRP_MAX][EPT_MAX];//1号头滴胶后的检查位置
	POINT m_pCheckPostPtN2[EPGRP_MAX][EPT_MAX];//2号头滴胶后的检查位置
	DWORD m_dCycleStartTime;
	int m_iEpCycle;// 点胶周期
};

//-06 --点胶台出料
class CAutoEpTabOut : public CBaseWork
{
public:
	CAutoEpTabOut();
	~CAutoEpTabOut();
public:
	int Step();
	BOOL SendClawUpDown(BOOL bDwon);
	void SendClawLR(BOOL bIsLeft);
};


// 固晶动作相关模块-------------------------------------------------------------------------------------------------------------------------------------------------

//基础固晶动作模块
class CBaseDbWork
{
public:
	CBaseDbWork();
	~CBaseDbWork();

public:
	virtual int Step() = 0;
	virtual void SetNextStep(int step);

protected:
	CString strNext;
	int m_step;
	CCpuTimer m_tm;

	int m_id;
	CString m_strName;
};

//01-固晶台
class CAutoWh_A : public CBaseDbWork
{
public:
	CAutoWh_A();
	~CAutoWh_A();
public:
	void SetMtr(CBaseMotor* pWHX,CBaseMotor* pWHY)
	{
		WHX = pWHX;
		WHY = pWHY;
	}
	int Step();

private:
	int m_iAlg1RefPosX;
	int m_iAlg1RefPosY;
	int m_iAlg2RefPosX;
	int m_iAlg2RefPosY;

	int m_iCurPosX;
	int m_iCurPosY;

	CBaseMotor *WHX;
	CBaseMotor *WHY;
};


//004-固晶台
class CAutoWh_B : public CBaseDbWork
{
public:
	CAutoWh_B();
	~CAutoWh_B();
public:
	void SetMtr(CBaseMotor* pWHX, CBaseMotor* pWHY)
	{
		WHX = pWHX;
		WHY = pWHY;
	}
	int Step();

private:
	int m_iAlg1RefPosX;
	int m_iAlg1RefPosY;
	int m_iAlg2RefPosX;
	int m_iAlg2RefPosY;

	int m_iCurPosX;
	int m_iCurPosY;

	CBaseMotor* WHX;
	CBaseMotor* WHY;
};


//02-固晶
class CAutoDb_A : public CBaseDbWork
{
public:
	CAutoDb_A();
	~CAutoDb_A();
public:
	void SetMtr(CBaseMotor* pBa,CBaseMotor* pBz,CBaseMotor* pEjp)
	{
		BA = pBa;
		BZ = pBz;
		EJP = pEjp;
	}
	int Step();

	time_t start_time,cur_time;

private:
	CBaseMotor *BA;
	CBaseMotor *BZ;
	CBaseMotor *EJP;

public: // 产量统计
	int m_iBdCycle;// 固晶周期
	CCpuTimer m_tmCycle;
	int m_Die_Bd_TT;// 固晶总数
	int m_iMissDieTimes;// 漏晶检测次数
	int m_iMissDieCounts;// 漏晶总数

	int m_nCurFdBonded;
	int m_nCurDieBonded;
	int m_nCurGroupBonded;
};

//005-固晶
class CAutoDb_B : public CBaseDbWork
{
public:
	CAutoDb_B();
	~CAutoDb_B();
public:
	void SetMtr(CBaseMotor* pBa, CBaseMotor* pBz, CBaseMotor* pEjp)
	{
		BA = pBa;
		BZ = pBz;
		EJP = pEjp;
	}
	int Step();

	time_t start_time, cur_time;


public: // 产量统计
	int m_iBdCycle;// 固晶周期
	CCpuTimer m_tmCycle;
	int m_Die_Bd_TT;// 固晶总数
	int m_iMissDieTimes;// 漏晶检测次数
	int m_iMissDieCounts;// 漏晶总数

	int m_nCurFdBonded;
	int m_nCurDieBonded;
	int m_nCurGroupBonded;

private:
	CBaseMotor* BA;
	CBaseMotor* BZ;
	CBaseMotor* EJP;
};

struct WFMapPos
{
	int wfx;
	int wfy;
	int flag; //0.没有1.找到未抓取2.找到已抓取3.超出极限4.精准定位未识别到
};

//03-晶圆
class CAutoWf_A : public CBaseDbWork
{
public:
	CAutoWf_A();
	~CAutoWf_A();
public:
	void SetMtr(CBaseMotor* pWFX,CBaseMotor* pWFY)
	{
		WFX = pWFX;
		WFY = pWFY;
	}
	int Step();

private:
	CBaseMotor *WFX;
	CBaseMotor *WFY;

public:

private:
	double m_Score[100];
	double m_Posx[100];
	double m_Posy[100];
	double m_Angle[100];
	double m_Time;
	int    m_Num;

	double m_dCentPixX,m_dCentPixY; //找到的样本中离图像中点最近的偏移，像素单位
	int    m_iCentPulseX,m_iCentPulseY;  //找到的样本中离图像中点最近的偏移，脉冲单位

	int   m_iWfPosX,m_iWfPosY;//计算出来，要移动的坐标
	int   m_iWfCalX,m_iWfCalY;//校正后的X,Y
	int   m_iWfNextX, m_iWfNextY;

	int   m_SearchDirX; //1右，-1左

	double DieDistX,DieDistY; //脉冲间距
	double ImgDistX,ImgDistY; //像素间距
	int row,col;
	int limitX,limitY;

	BOOL m_bRightJump;
	BOOL m_bLeftJump;
	int m_iJumpTimes; //搜晶未搜到时跳点次数
private:
	int GetImgNearPos(); //离中心最近的位置
	int GetImgNearPosOut(); //离中心最近的位置--排除中间那颗
	int GetImgCenterPos(); //判断正中心是否有样本，如果有获取正中心的位置

	void PixToPulse(double pixx,double pixy,int& posx,int &posy);//到中心

	int	 GetNextDiePos();
	int  GetImgNextDie();   //在图像上搜晶模式	
	int  GetImgRectNearPos(CRect rt); //获取矩形框内离中心最近的点--图像上

	int GetWorldTopNextDie();
	int GetWorldTopRightDie();
	int GetWorldTopLeftDie();
	int GetWorldBottomRightLine();
	int GetWorldBottomLeftLine();
	int GetWorldListDie();
	int GetWorldNextDie();  //在世界坐标上搜晶模式
	int GetWorldRectNearPos(CRect rt);

	//以中心为0，向上为正，向右为正，用间距作为间隔来搜晶
	int GetWorldRectDie(CRect rt); //判断这个矩形框内是否有晶片
	int GetWorldDirDie(int XNum,int YNum);
	int GetWorldDirNextDie(); 
	int GetWorldSearchStart(); //寻找搜晶起点，先到最上方，再到最左边


	void AddAllWFPos();	//把当前识别到的所有的点添加进链表里
	int AddWFPos(int flag, int x, int y);
	int  CheckLimit(int x, int y);  //判断点是否在圆内
	int  SetPickDieFlag(int flag, int wfx, int wfy,int Remove = 1);
public:
	CList<WFMapPos,WFMapPos&> m_MapPosList;//可用链表

public:
	void Reset();
	void ShowWfImage();
	double GetCenterPos(double& xpos, double& ypos, double& angle);
};

//06-晶圆
class CAutoWf_B : public CBaseDbWork
{
public:
	CAutoWf_B();
	~CAutoWf_B();
public:
	void SetMtr(CBaseMotor* pWFX, CBaseMotor* pWFY)
	{
		WFX = pWFX;
		WFY = pWFY;
	}
	int Step();

private:
	CBaseMotor* WFX;
	CBaseMotor* WFY;

public:

private:
	double m_Score[100];
	double m_Posx[100];
	double m_Posy[100];
	double m_Angle[100];
	double m_Time;
	int    m_Num;

	double m_dCentPixX, m_dCentPixY; //找到的样本中离图像中点最近的偏移，像素单位
	int    m_iCentPulseX, m_iCentPulseY;  //找到的样本中离图像中点最近的偏移，脉冲单位

	int   m_iWfPosX, m_iWfPosY;//计算出来，要移动的坐标
	int   m_iWfCalX, m_iWfCalY;//校正后的X,Y
	int   m_iWfNextX, m_iWfNextY;

	int   m_SearchDirX; //1右，-1左

	double DieDistX, DieDistY; //脉冲间距
	double ImgDistX, ImgDistY; //像素间距
	int row, col;
	int limitX, limitY;

	BOOL m_bRightJump;
	BOOL m_bLeftJump;
	int m_iJumpTimes; //搜晶未搜到时跳点次数
private:
	int GetImgNearPos(); //离中心最近的位置
	int GetImgNearPosOut(); //离中心最近的位置--排除中间那颗
	int GetImgCenterPos(); //判断正中心是否有样本，如果有获取正中心的位置

	void PixToPulse(double pixx, double pixy, int& posx, int& posy);//到中心

	int	 GetNextDiePos();
	int  GetImgNextDie();   //在图像上搜晶模式	
	int  GetImgRectNearPos(CRect rt); //获取矩形框内离中心最近的点--图像上

	int GetWorldTopNextDie();
	int GetWorldTopRightDie();
	int GetWorldTopLeftDie();
	int GetWorldBottomRightLine();
	int GetWorldBottomLeftLine();
	int GetWorldListDie();
	int GetWorldNextDie();  //在世界坐标上搜晶模式
	int GetWorldRectNearPos(CRect rt);

	//以中心为0，向上为正，向右为正，用间距作为间隔来搜晶
	int GetWorldRectDie(CRect rt); //判断这个矩形框内是否有晶片
	int GetWorldDirDie(int XNum, int YNum);
	int GetWorldDirNextDie();
	int GetWorldSearchStart(); //寻找搜晶起点，先到最上方，再到最左边


	void AddAllWFPos();	//把当前识别到的所有的点添加进链表里
	int AddWFPos(int flag, int x, int y);
	int  CheckLimit(int x, int y);  //判断点是否在圆内
	int  SetPickDieFlag(int flag, int wfx, int wfy, int Remove = 1);
public:
	CList<WFMapPos, WFMapPos&> m_MapPosList;//可用链表

public:
	void Reset();
	void ShowWfImage();
	double GetCenterPos(double& xpos, double& ypos, double& angle);
};




