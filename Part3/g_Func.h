#ifndef _G_FUNK_H
#define _G_FUNK_H

#include "IODefine.h"
#include <vector>
using std::vector;

extern void DoEvent();
extern int SleepExms(int ms,BOOL bCpu=FALSE);
extern int WaitStopMtr(CBaseMotor* pMtr,int ms=1,BOOL bCpu=TRUE);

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
	BOOL BdTabOutIsSafe(); // A#固晶可以安全下料
	BOOL BdTabOutIsSafe_B(); // B#固晶可以安全下料
	void UpdatePwmValue(); // 更新所有光源
	void AbortAllMtr(); //所有马达急停
	BOOL Get_AllReadOk(); //所有状态是否OK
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
	BOOL InBitReady(In_BitID eID);// 感应起有信号读取
	BOOL InBitIsValid(In_BitID eID);// 输入是否有效
	BOOL OutBitIsValid(Out_BitID eID);// 输出口是否有效
	
public:
#pragma region 马达
	// 1
	CBaseMotor* pMtrEPZ1;			// 点胶头Z轴
	CBaseMotor* pMtrEpTabX;			// 点胶台X轴
	CBaseMotor* pMtrEpTabY;			// 点胶台Y轴
	CBaseMotor* pMtrRcTabX;			// 跳线台X轴
	CBaseMotor* pMtrRcTabY;			// 跳线台Y轴
	CBaseMotor* pMtrPkRcY;			// 跳线取放头Y轴
	CBaseMotor* pMtrPkRcZ;			// 跳线取放头Z轴
	// 2
	CBaseMotor* pMtrCutRcY;			// 切跳线Y轴
	CBaseMotor* pMtrCutRcZ;			// 切跳线Z轴
	CBaseMotor* pMtrCilpR;			// 进跳线R轴Cilp
	// 3
	CBaseMotor* pMtrOvenTabY;		// 烤炉Y轴
	CBaseMotor* pMtrOvenTabZ;		// 烤炉Z轴
	CBaseMotor* pMtrRMagLoadY;	  	// 料盒加载Y轴（下）
	// ////////
	CBaseMotor* pMtrRMagOutY;	  	// 料盒排出Y轴（上）
	CBaseMotor* pMtrOvenOutClaw;	// 出烤炉X轴
	CBaseMotor* pMtrRMagZ;			// 料盒Z轴
	CBaseMotor* pMtrOvenPkClaw;		// 进烤炉X轴
	//------------弃用------------------------------------------
	CBaseMotor* pMtrRPushX;			// 推料入盒X轴
	CBaseMotor* pMtrSmSeparateClaw;	// 石墨分离爪Y轴
	CBaseMotor* pMtrWFY;			// 晶圆台Y轴
	CBaseMotor* pMtrWFR;			// 晶圆台R轴
	CBaseMotor* pMtrEjpZ;	  		// 顶针Z轴
	CBaseMotor* pMtrBdR;			// 大摆臂X轴
	CBaseMotor* pMtrBdZ;			// 大摆臂Z轴
	CBaseMotor* pMtrBLueTapePkR;	// 蓝膜取料爪R轴
	CBaseMotor* pMtrBLueTapeLcZ;	// 蓝膜料槽Z轴
	CBaseMotor* pMtrWHX_B;			// 固晶台X轴
	CBaseMotor* pMtrWHY_B;			// 固晶台Y轴
	CBaseMotor* pMtrWFX_B;			// 晶圆台X轴
	CBaseMotor* pMtrWFY_B;			// 晶圆台Y轴
	CBaseMotor* pMtrWFR_B;			// 晶圆台R轴
	CBaseMotor* pMtrEjpZ_B;	  		// 顶针Z轴
	CBaseMotor* pMtrBdR_B;			// 大摆臂R轴
	CBaseMotor* pMtrBdZ_B;			// 大摆臂Z轴	
	CBaseMotor* pMtrDnPkZ;			// 取料Z轴 
	CBaseMotor* pMtrDnSjTabY;		// 下片刷胶台Y轴
	CBaseMotor* pMtrDnSjTabX;		// 下片刷胶台X轴
	CBaseMotor *pMtrEPX1;			// 1点胶头X轴
	CBaseMotor *pMtrEPY1;			// 1点胶头Y轴
	CBaseMotor *pMtrEPX2;			// 2点胶头X轴
	CBaseMotor *pMtrEPY2;			// 2点胶头Y轴
	CBaseMotor *pMtrEPZ2;			// 2点胶头Z轴
	CBaseMotor* pMtrDnSjX;			// 下片刷胶X轴
	CBaseMotor* pMtrDnSjZ;			// 下片刷胶Z轴
	CBaseMotor* pMtrPkClawX;		// 取料爪X轴 
	CBaseMotor* pMtrWHX;			// 固晶台X轴
	CBaseMotor* pMtrWHY;			// 固晶台Y轴
	CBaseMotor* pMtrWFX;			// 晶圆台X轴
	CBaseMotor* pMtrSendX2;			// 出料爪X轴
#pragma endregion

public:
	CJotCtrlCard m_JotCtrlCard;
	//CInBit  *pIn_MissDie;
	CAxisInBit* pIn_MissDie;
	CAxisInBit* pIn_MissDie_B;
	CAxisInBit* pInBit[16 * (MAX_CARD+2)];
	COutBit *pOutBit[16*(MAX_CARD+2)];
	//---------------------
	COutPWM *pwm_SjLight;			//刷胶检测光源
	COutPWM* pwm_RcLight;			// 跳线检测光源
	COutPWM* pwm_EpCalLight;		//下片点胶检测光源
	COutPWM* pwm_EpLight1;			//1点胶光源
	COutPWM* pwm_EpLight2;			//2点胶光源---NULL

	COutPWM *pwm_BdLight;			//固晶台光源
	COutPWM *pwm_WfLight;			//晶圆台光源
	COutPWM* pwm_WfLight2;			//晶圆台测灯

	COutPWM* pwm_BdLight_B;			//固晶台光源
	COutPWM* pwm_WfLight_B;			//晶圆台光源
	COutPWM* pwm_WfLight2_B;		//晶圆台测灯
	
	COutBit *pOut_EjpVac;			//顶针真空
	COutBit *pOut_ColletVac;		//吸嘴真空	
	COutBit *pOut_ColletBlow;		//吸嘴吹气
	COutBit* pOut_CollectWeakBlow;	// 吸嘴弱吹

	COutBit* pOut_EjpVac_B;			//B#顶针真空
	COutBit* pOut_ColletVac_B;		//B#吸嘴真空	
	COutBit* pOut_ColletBlow_B;		//B#吸嘴吹气
	COutBit* pOut_CollectWeakBlow_B;// B#吸嘴弱吹

	/************************************************************************/
	/*                        机器状态                                      */
	/************************************************************************/
	BOOL m_bFirstHome;					//第一次开机，回位时要关闭所有输出信号
	BOOL m_bAbortError;					//急停信号触发
	int m_iAbortErrorCount;				//读三次信号才报警
	BOOL m_bAllSynError;				//总气压不足
	int m_iAllSynErrorCount;
	Led_Status ledStatus;

private:
	vector<CBaseMotor*> m_VecAllMtr;	//按序号初始化程序中所有的马达
	vector<CBaseMotor*> m_VecHomeMtr;	//按马达回零顺序
	vector<COutBit*> m_VecAllOut;		// 所有输出信号
	vector<COutPWM*> m_VecAllPwm;		// 所有光源控制

public:
	// 强吹
	void Out_ColletBlow_On();
	void Out_ColletBlow_Off();
	void Out_ColletBlow_On_B();
	void Out_ColletBlow_Off_B();

	// 吸嘴真空
	void Out_ColletVac_On();
	void Out_ColletVac_Off();
	void Out_ColletVac_On_B();
	void Out_ColletVac_Off_B();

	// 弱吹
	void Out_Collet_WeakBlow_On();
	void Out_Collet_WeakBlow_Off();
	void Out_Collet_WeakBlow_On_B();
	void Out_Collet_WeakBlow_Off_B();
};
#endif
