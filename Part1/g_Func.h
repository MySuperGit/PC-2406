#ifndef _G_FUNK_H
#define _G_FUNK_H

#include "IODefine.h"
#include <vector>
using std::vector;

extern void DoEvent();
extern int SleepExms(int ms,BOOL bCpu=FALSE);
extern int WaitStopMtr(CBaseMotor* pMtr,int ms=1,BOOL bCpu=TRUE);

struct ClawInfo;

class CExCute_Run
{
public:
	CExCute_Run();
	~CExCute_Run();

public:
	int Init_MtrLib();// 马达赋值，马达初始化在构造函数中已完成 [2022-9-27 Pizhufan]
	int Exit_MtrSys();
	void UpDateText();
	void LoadIOSetting();
	void InitClawList();// 初始化料爪：不能放构造函数中调用，运行对象可能还没有创建
	BOOL WfTabIsReady(int TabId);// 芯片台有蓝膜
	BOOL BdTabOutIsSafe(); // A固晶可以安全下料
	BOOL BdTabOutIsSafe_B(); // B固晶可以安全下料
	void UpdatePwmValue(); // 更新所有光源
	void AbortAllMtr(); //所有马达急停
	BOOL Get_AllReadOk();//所有状态是否OK
	BOOL IsAllMtrHomeOK();//马达是否全部回零
	BOOL AllMotorHome();//所有马达回零
	void CloseAllOutPut(); // 关闭所有输出
	void CloseAllSyn();// 关闭所有上下气缸

	void LED_Red();
	void LED_Green();
	void LED_Yellow();

	void LED_SetSts(Led_Status sts);

	BOOL EpzMvSafePos();
	void EpxyMoveToBasePos();//所有点胶头移至相机拍照基础位置

	BOOL MtrGoHome(CBaseMotor* pMtr);// 马达归零 
	BOOL InBitReady(In_BitID eID);// 感应器有信号读取
	BOOL InBitReady(CAxisInBit* pAxisInBit);// 感应信号读取
	BOOL InBitIsValid(In_BitID eID);// 输入是否有效
	BOOL OutBitIsValid(Out_BitID eID);// 输出口是否有效

public:
#pragma region 马达
	//---1卡
	CBaseMotor* pMtrDnPkY;			// 取料Y轴 
	CBaseMotor* pMtrDnSjX;			// 下片刷胶X轴
	CBaseMotor* pMtrDnSjZ;			// 下片刷胶Z轴
	CBaseMotor* pMtrDnSjTabY;		// 下片刷胶台Y轴
	CBaseMotor* pMtrDnSjTabX;		// 下片刷胶台X轴
	CBaseMotor* pMtrBLueTapePkR;	// 蓝膜取料爪R轴
	CBaseMotor* pMtrWFR;			// 晶圆台R轴
	CBaseMotor* pMtrBdR_B;			// 大摆臂R轴

	//---2卡
	CBaseMotor *pMtrWFX;			// 晶圆台X轴
	CBaseMotor *pMtrWFY;			// 晶圆台Y轴
	CBaseMotor* pMtrEjpZ;	  		// 顶针Z轴
	CBaseMotor* pMtrWHX;			// 固晶台X轴
	CBaseMotor* pMtrWHY;			// 固晶台Y轴
	CBaseMotor *pMtrBdR;			// 大摆臂R轴
	CBaseMotor *pMtrBdZ;			// 大摆臂Z轴
	CBaseMotor* pMtrSend1X;			// 送料爪1X轴
	//CBaseMotor* pMtrBLueTapeLcZ;	// 蓝膜料槽Z轴
	
	//---3卡
	CBaseMotor* pMtrSend2X;			// 送料爪2X轴
	CBaseMotor* pMtrBdZ_B;			// 大摆臂Z轴
	CBaseMotor* pMtrEjpZ_B;	  		// 顶针Z轴
	CBaseMotor* pMtrWHX_B;			// 固晶台X轴
	CBaseMotor* pMtrWHY_B;			// 固晶台Y轴
	CBaseMotor* pMtrWFX_B;			// 晶圆台X轴
	CBaseMotor* pMtrWFY_B;			// 晶圆台Y轴
	CBaseMotor* pMtrWFR_B;			// 晶圆台R轴
	
	//------------弃用------------------------------------------
	CBaseMotor *pMtrEPX1;			// 1点胶头X轴
	CBaseMotor *pMtrEPY1;			// 1点胶头Y轴
	CBaseMotor *pMtrEPX2;			// 2点胶头X轴
	CBaseMotor *pMtrEPY2;			// 2点胶头Y轴
	CBaseMotor* pMtrEPZ1;			// 1点胶头Z轴
	CBaseMotor *pMtrEPZ2;			// 2点胶头Z轴
	CBaseMotor* pMtrEpTabX;			// 点胶台X轴
	CBaseMotor* pMtrEpTabY;			// 点胶台Y轴
	CBaseMotor* pMtrDnPkZ;			// 取料Z轴 
	
#pragma endregion

public:
	CJotCtrlCard m_JotCtrlCard;
	//CInBit  *pIn_MissDie;
	CAxisInBit* pIn_MissDie;
	CAxisInBit* pIn_MissDie_B;
	CAxisInBit* pInBit[16 * MAX_CARD];
	COutBit *pOutBit[16*MAX_CARD];
	//---------------------
	COutPWM *pwm_SjLight;	    // 刷胶检测光源
	COutPWM *pwm_BdLight;	    // 固晶台光源
	COutPWM *pwm_WfLight;	    // 晶圆台光源
	COutPWM* pwm_WfLight2;      // 晶圆台测灯

	COutPWM* pwm_EpCalLight;    // 下片点胶检测光源
	COutPWM* pwm_EpLight1;      // 1点胶光源
	COutPWM* pwm_EpLight2;      // 2点胶光源---NULL

	COutPWM* pwm_BdLight_B;	    // 固晶台光源
	COutPWM* pwm_WfLight_B;	    // 晶圆台光源
	COutPWM* pwm_WfLight2_B;    // 晶圆台测灯
	
	ClawInfo* m_pClawList[MAX_CLAW];// 料爪列表

	COutBit *pOut_EjpVac;		//顶针真空
	COutBit *pOut_ColletVac;	//吸嘴真空	
	COutBit *pOut_ColletBlow;	//吸嘴吹气
	COutBit* pOut_CollectWeakBlow;// 吸嘴弱吹

	COutBit* pOut_EjpVac_B;		//B顶针真空
	COutBit* pOut_ColletVac_B;	//B吸嘴真空	
	COutBit* pOut_ColletBlow_B;	//B吸嘴吹气
	COutBit* pOut_CollectWeakBlow_B;// B吸嘴弱吹

	/************************************************************************/
	/*                        机器状态                                      */
	/************************************************************************/
	BOOL m_bFirstHome;			//第一次开机，回位时要关闭所有输出信号
	BOOL m_bAbortError;		    //急停信号触发
	int m_iAbortErrorCount;    //读三次信号才报警

	BOOL m_bAllSynError;		//总气压不足
	int m_iAllSynErrorCount;

	Led_Status ledStatus;

private:
	vector<CBaseMotor*> m_VecAllMtr;  //按序号初始化程序中所有的马达
	vector<CBaseMotor*> m_VecHomeMtr; //按马达回零顺序
	vector<COutBit*> m_VecAllOut;  // 所有输出信号
	vector<COutPWM*> m_VecAllPwm; // 所有光源控制
};


#endif
