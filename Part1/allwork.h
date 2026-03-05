#pragma once
#include <afxmt.h>
#include "IC_Bond.h"
#include "sdata.h"

typedef enum eWorkTabPos
{
	eNone = 0,
	eReadyPos,
	ePreInPos,
	eInPos,
	eInPiecePos,
	ePreWorkPos,
	eWorkPos,
	eSjPos,
	eBdPos,
	eInsPos,
	eInSmPos,
	ePrepHpPos,
	eHpPos,
	ePreOutPos,
	eOutPos,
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

// 晶圆上下料
extern UINT ThreadAutoWfInOut(LPVOID para);

// 点胶
extern UINT ThreadEpTab(LPVOID para);
extern UINT ThreadAutoEp(LPVOID para);
extern UINT ThreadEpTabOut(LPVOID para);

class CAllFlag
{
public:
	CAllFlag();
	~CAllFlag();

public:

#pragma region 暂停
	BOOL m_bStop;
	BOOL m_bAbort;
	BOOL m_bDemoMode; 
	BOOL m_bRunFlag; // 运行标志
	BOOL m_bLastOne;
	BOOL m_bLastOne_B;
	int  m_iSleepTime;
	BOOL m_bExit;
	BOOL m_bAllAuto;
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
	
#pragma region 感应标志
#pragma endregion

#pragma region 无感应器标志  
	BOOL m_bDnSjTabReady;   // 下片刷胶台有料
	BOOL m_bDnSjOk;			// 下片刷胶完成
	BOOL m_bDnCurForSj;     // 下片正向刷胶
	BOOL m_bEpTabReady;		// 点胶台有料 
	BOOL m_bEpOk;			// 点胶完成
	
	BOOL m_bBdDnOK;			// 固晶台下料完成

	// 接驳标志---机台2
	BOOL m_bPart2TabInSafePos;	// 机台2工作台在安全位置（显示--接收）----NULL
	BOOL m_bPart2TabRunFlag;	// 机台2工作台运行标志（不显示--接收）	
	BOOL m_bPart1TabRunFlag;	
	BOOL m_bPart3TabRunFlag;	// Part3点胶台在上料位 004
	BOOL m_bSinglePart2TabIn;	// 单步---机台2进料
	BOOL m_bPart1DnOk;			// part1下料正在过程1
	BOOL m_bPart1InOutPos;		// part1下料有料状态1
	BOOL m_bPart2TabReady;		// part3点胶台有料1
	BOOL m_bPart2TabInPosReady;	// part3点胶台在上料位1
#pragma endregion

#pragma region 固晶相关
	int m_iMissBondTimes_A;		// A#漏固检测次数
	int m_iMissBondTimes_B;		// B#漏固检测次数
	BOOL m_bSingleWfInPut1;		// A#晶圆台进料
	BOOL m_bSingleWfOutPut1;	// A#晶圆台出料
	BOOL m_bSingleWfInPut2;		// B#晶圆台进料
	BOOL m_bSingleWfOutPut2;	// B#晶圆台出料
#pragma endregion

#pragma region 变量标志  
	eWorkTabPos m_eEpTabPos;
	int m_iDnSjTimes;  

	int m_iEpCurFd;
	int m_iEpCurPt;
	int m_iEpCurGrp;

	int m_iWfPt1;
	int m_iWfGrp1;
#pragma endregion                                             

#pragma region 线程运行标志  
	BOOL m_bPkDnIsRunning;
	BOOL m_bBdTabIsRunning_A;
	BOOL m_bBdTabOutIsRuning_A;
	BOOL m_bBdTabIsRunning_B;
	BOOL m_bBdTabOutIsRuning_B;

	//BOOL m_bDbWhIsRuning_A;
	BOOL m_bDbDbIsRuning_A;
	BOOL m_bDbWfIsRuning_A;

	BOOL m_bWfInOutIsRuning;

	//BOOL m_bDbWhIsRuning_B;
	BOOL m_bDbDbIsRuning_B;
	BOOL m_bDbWfIsRuning_B;

	BOOL m_bEpTabIsRuning;
	BOOL m_bEpIsRuning;
	BOOL m_bEpTabOutIsRuning;
#pragma endregion


#pragma region 产量统计 
	int m_iSjATimes;
	int m_iSjBTimes;
	
#pragma endregion
};

//料爪数据结构
struct ClawInfo
{
	CString strUserName;		// 料爪名称
	BOOL	bClawReady;			// 料爪有料

	// 料爪水平移动: 气缸运动或轴运动（二选一）
	COutBit*	pSynClawX;		// 料爪左右气缸
	CBaseMotor* pMtrClawX;		// 料爪X轴 

	// 料爪上下移动: 气缸运动或轴运动（二选一）
	COutBit*	pSynClawZ;		// 料爪Z气缸
	CBaseMotor* pMtrClawZ;		// 料爪Z轴 

	COutBit*	pOutBitVac;		// 料爪真空
	CAxisInBit* pInBitVac;		// 料爪真空感应

	ClawInfo()
	{
		strUserName = "料爪";
		bClawReady = FALSE;		// 料爪有料
		pMtrClawX = NULL;
		pSynClawX = NULL;
		pMtrClawZ = NULL;
		pSynClawZ = NULL;
		pOutBitVac = NULL;
		pInBitVac = NULL;
	}

	// 料爪左右移动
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

	// 料爪上下移动 TRUE: 下降，FALSE：上升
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

	// 料爪真空 TRUE: 吸，FALSE：破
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

// 基础动作模块
class CBaseWork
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
	ClawInfo* m_pClaw;
private:
	//int m_iCnt; // 重复取料片计数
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
	void SendClawLR(int nPos);// 0:左，1：右，2：安全位置

public:
	ClawInfo* m_pClaw;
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
	void SendClawLR(int nPos);// 0:左，1：右，2：安全位置
	
public:
	DWORD m_iStartTime;
	ClawInfo* m_pClaw;
};

//-09 晶圆上下料
class CAutoWfInOut : public CBaseWork
{
public:
	CAutoWfInOut();
	~CAutoWfInOut();
	BOOL BluerapeLCYInOut(BOOL bOut);
	BOOL BluerapeClawUpDwon(BOOL bDwon);
	BOOL WFTabOpen(BOOL bOpen, int nTabID);
	BOOL WFTabThimble(BOOL bOpen, int nTabID); // 顶针
public:
	int Step();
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
};



//-05 --点胶
#define EPT_MAX			10000
#define EPGRP_MAX       100

class CAutoEp : public CBaseWork
{
public:
	enum
	{
		EP_READY=0,//  点胶准备工作 [2022-11-29 Pizhufan]

		WAIT_EPTAB_REDAY=50,// // 等待点胶工作台有料

		START_EP_CURR_PT=100,// 开始处理点胶当前点位

		ADJ_PREPT=150,// 滴胶位置校正

		EPTAB_TO_CURRPT=200,// 移动点胶当前点位

		EPXY_OFFSET=210,// 点胶头偏移

		EZ_TO_EPPOS=220,// 点胶头移动到点胶高度

		TRIG_EP=300,// 触发点胶

		EZ_TO_REDAY=400,// 点胶头回到准备高度

		CAL_NEXT_PT=500,// 计算出下一个点位

		JUDGE_CONTINUE=600,// 判断是否继续点胶

		END_EP=9999
	};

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
};


// 固晶动作相关模块-------------------------------------------------------------------------------------------------------------------------------------------------
class CAutoDb_A;
class CHomMat2DEx;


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
	void Init(DB_PAGEID eDbID);

	int Step();

	int GetAlgMode();

private:
	DB_PAGEID m_eDbID;
	eCCDName m_eCcdid;
	CAutoDb_A *m_pAutoDb;// DB自动流程控制
	int m_iAlg1RefPosX;
	int m_iAlg1RefPosY;
	int m_iAlg2RefPosX;
	int m_iAlg2RefPosY;

	int m_iCurPosX;
	int m_iCurPosY;

	CBaseMotor *WHX;
	CBaseMotor *WHY;
};

//02-固晶
class CAutoDb_A : public CBaseDbWork
{
public:
	CAutoDb_A();
	~CAutoDb_A();
public:
	int GetMissdieMode();
	void Init(DB_PAGEID eDbID);
	void Out_ColletBlow_On(BOOL bOn); // bOn 吸嘴强吹开关，TRUE：打开
	void Out_ColletVac_On(BOOL bOn); // bOn 吸嘴真空开关，TRUE：打开
	void Out_Collet_WeakBlow_On(BOOL bOn); // bOn 吸嘴弱吹开关，TRUE：打开
	int GetPara(enum MachID id);
	void SetPara(enum MachID id, int val);
	int ShowUserMsgBox(CString text, MsgMode mode = OK_CAN_RED);
	void LogShow(CString text);
	void LogShow(const char* strOutput, ...);
	void LogShow2(CString text);
	void LogShow2(const char* strOutput, ...);
	int Step();
	BOOL CanPkWF();

	time_t start_time,cur_time;

public:
	DB_PAGEID m_eDbID;
	COutBit* pOut_EjpVac;		    // 顶针真空
	COutBit* pOut_ColletVac;	    // 吸嘴真空	
	COutBit* pOut_ColletBlow;	    // 吸嘴吹气
	COutBit* pOut_CollectWeakBlow;  // 吸嘴弱吹
	CProgData* m_pProgData;         // 编程数据

public:
	BOOL m_bBdOk;                   // A#固晶已完成
	BOOL m_bBdStripReady;           // 固晶工作台有料
	BOOL m_bBdClawPkReady;          // 固晶吸嘴吸起晶片（NULL）
	BOOL m_bCanBd;                  // 固晶料片已就绪，可以固晶
	BOOL m_bBdAlgOk;                // 固晶对点完成

	BOOL m_bWHTabToReadyPos;        // 固晶台固晶位置已准备好
	BOOL m_bWFDieReady;             // 晶圆台晶片位置已准备好

	BOOL m_bSingleBdAlg;            // 固晶对点
	BOOL m_bSingleStepBd;           // 单步固晶
	BOOL m_bSingleBd;               // 单个固晶
	BOOL m_bSingleAutoBd;           // 连续固晶——固晶完成后退出
	BOOL m_bSingleBdTabIn;          // 单步——固晶台进料
	BOOL m_bSingleBdTabOut;         // 单步——固晶台出料
	eWorkTabPos m_eBdTabPos;        // 固晶台位置

	
public: // 产量统计
	int m_iBdCycle;// 固晶周期
	CCpuTimer m_tmCycle;
	int m_Die_Bd_TT;// 固晶总数
	int m_iMissDieTimes;// 漏晶检测次数
	int m_iMissDieCounts;// 漏晶总数

	int m_nCurFdBonded;
	int m_nCurDieBonded;
	int m_nCurGroupBonded;

public:
	BOOL m_bDbWhIsRuning;
	

private:
	CBaseMotor *BA;
	CBaseMotor *BZ;
	CBaseMotor *EJP;
	CAxisInBit* pIn_MissDie;
	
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
	void Init(DB_PAGEID eDbID);

	int Step();
	BOOL WFAutoInOutIsOpen();
	BOOL SetFindMode(BOOL bMod);//bMod：TRUE，临时设置几何模式，FALSE=还原成当前模式
private:
	CBaseMotor* WFX;
	CBaseMotor* WFY;
	CBaseMotor* pMtrWFR;
	CHomMat2DEx* pHomMat2DEx;
	DB_PAGEID m_eDbID;
	eCCDName m_eCcdid;
	CAutoDb_A* m_pAutoDb;// DB自动流程控制

public:
	BOOL m_bFirst;
	int m_iSaveFindMode;// 保存查找模式，校正时用几何，校正完成后还原成灰度模式
	int m_iSaveRoiW, m_iSaveRoiH;// 识别区域宽度
	BOOL m_bChangeRoi;

	BOOL m_bSingleWfSerach;// 查找晶片
	BOOL m_bSingleWfNextDie;// 查找下一个晶片
	BOOL m_bSingleWfTestDie;// 晶片测试
	BOOL m_bSingleWfSerachStart;// 查找起点

	BOOL m_bWfTabReady; //晶圆台有晶圆盘
	BOOL m_bWfTabOver;// 晶圆已用完

	BOOL m_bEjpInUpPos; //顶针顶起
	int  m_iWfInsTimes;// 蓝膜检测点位统计
	int  m_iWfAngleCalTimes;// 角度计算次数
	BOOL m_bCalAngle;//  是否计算角度
	BOOL m_nOnePosAlgTimes;// 同一个点位转动角度次数

private:
	double m_Score[100];
	double m_Posx[100];
	double m_Posy[100];
	double m_Angle[100];
	double m_Time;
	int    m_Num;

	double m_dCentPixX, m_dCentPixY, m_dCentAngle; //找到的样本中离图像中点最近的偏移，像素单位
	int    m_iCentPulseX, m_iCentPulseY;  //找到的样本中离图像中点最近的偏移，脉冲单位

	int   m_iWfPosX, m_iWfPosY;//计算出来，要移动的坐标
	int   m_iWfCalX, m_iWfCalY;//校正后的X,Y
	int   m_iWfNextX, m_iWfNextY;

	int   m_SearchDirX; //1右，-1左

	double DieDistX, DieDistY; //脉冲间距
	double ImgDistX, ImgDistY; //像素间距
	int row, col;
	int limitX, limitY;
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
	double GetWfPara(enum MachIdF id);
	int GetMacIntPara(enum MachID id);
	void Reset();
	void ShowWfImage();
	double GetCenterPos(double& xpos, double& ypos, double& angle);
};




