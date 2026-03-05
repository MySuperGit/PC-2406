#pragma once

enum strMSGID
{
	MSG_NoteId,//按[确定]继续，按[取消]停止！
	MSG_AbortTrig,//急停保护信号触发！
	MSG_InAllSynArm,//正压保护信号报警！
	MSG_InAllVacArm,//负压保护信号报警！
	MSG_AllMtrHomeFalse,//电机归零失败！
	MSG_AbortErrorArm,//机台断电急停后要重新归位！
	MSG_ReAllMtrHomeArm,//所有马达已归零成功，是否需要继续归零！
	MSG_SysExitAsk,//是否确定退出系统？\r\n点击【是】退出系统，点击【否】返回！
	MSG_RePowerOn,//检测到机台重新上电，是否执行归位操作？
	MSG_NoWHProgData,//固晶没有编程！
	MSG_NoEPProgData,//点胶没有编程！
	MSG_WFChange,//请更换晶圆盘！
	MSG_WFSearchIsOff,//开启了晶圆不识别模式！
	MSG_ColletBlowIng,//A#吸嘴吹气中......
	MSG_WHReady,//固晶台有料！
	MSG_WHNoStrip,//固晶台没料！
	MSG_WHAlgIsOff,//没有开启对点功能！
	MSG_WHFinished,//固晶已完成！
	MSG_WHNotFinished,//固晶未完成！
	MSG_WHChange,//请更换固晶台料盘！

	MSG_DownGTBLReady,//下片刷胶台有料！
	MSG_DownGTBLNoStrip,//下片刷胶台没有料！
	MSG_DownGFinished,//下片刷胶已完成！
	MSG_DownGNotFinished,//下片刷胶未完成！
	MSG_DownGInspectIsOff,//下片刷胶检测未开启！
	MSG_DownGInspectFailed,//检测1检测失败，继续工作，请点击【确定】按钮，否则点击其他按钮！
	MSG_DownPkReady,//下片取料爪有料！
	MSG_DownPkNoStrip,//下片取料爪没料！
	MSG_DownLCReady,//下片料槽有料！
	MSG_DownLCNoStrip,//下片料槽没料！
	MSG_DownPkInFailed,//下片取料失败！
	MSG_DownPkInDrop,//下片料爪掉料！
	MSG_DownPkOutDrop,//下片料爪放料掉料！
	MSG_DownSolderRunOut,//请添加下锡膏，添加锡膏之后继续刷胶！
	MSG_DownGPkFailed,//从刷胶台取料失败！
	MSG_DownGPkDrop,//刷胶台取料掉料！

	MSG_SendClawReady,//出料爪有料！
	MSG_SendClawNoStrip,//出料爪没料！
	MSG_SendClawInFailed,//送料爪取料失败！
	MSG_SendClawInDrop,//固晶送料爪取料掉料！

	MSG_WH2Ready,//固晶台2有料！
	MSG_SendClaw2Ready,//出料爪2有料！
	MSG_SendClaw2NoStrip,//出料爪2没料！
	MSG_WH2IsRunning,//程序2正在运行！
	MSG_WH2InPosNot,//固晶台2没在上料位！
	MSG_WH2SafePosNot,//固晶台2没在安全位！

	MSG_EPReady,//点胶台有料！
	MSG_EPNoStrip,//点胶台没料！
	MSG_EPFinished,//点胶已完成！
	MSG_EPNotFinished,//点胶未完成！
	MSG_EPInspectIsOff,//检测软件未启动！
	MSG_EPSafePosNot,//点胶台没在安全位！
	MSG_EPInspectNoPrgPos,		//点胶检测未设置点位！

	MSG_PRARMSetError,			//参数设置不对，请重新设置
	MSG_MissDie,				//吸嘴被堵塞,请立即清洗吸嘴！
	MSG_MissDieNot,				//吸嘴漏晶次数过多！
	MSG_WHStep,					//单步固晶中，是否继续...
	MSG_WFSpaceError,			//晶片间距不正确，请重新设置晶片间距！
	MSG_WFSearchError,			//没有找到晶片,请确定晶片放置是否正确！
	MSG_WFSearchStartPosOK,		//晶片起点查找完成！
	MSG_WFSearchEnd,			//晶片查找结束，请更换晶圆盘！
	MSG_SureGetPos,				//确认获取吗？

	MSG_UpGTBLReady,			//下片刷胶台有料！
	MSG_UpGTBLNoStrip,			//下片刷胶台没有料！
	MSG_UpGFinished,			//下片刷胶已完成！
	MSG_UpGNotFinished,			//下片刷胶未完成！
	MSG_UpGInspectIsOff,		//下片刷胶检测未开启！
	MSG_UpGInspectFailed,		//检测1检测失败，继续工作，请点击【确定】按钮，否则点击其他按钮
	MSG_UpPkReady,				//下片取料爪有料！
	MSG_UpPkNoStrip,			//下片取料爪没料！
	MSG_UpLCReady,				//下片料槽有料！
	MSG_UpLCNoStrip,			//下片料槽没料！
	MSG_UpPkInFailed,			//下片取料失败！
	MSG_UpPkInDrop,				//下片料爪掉料！
	MSG_UpPkOutDrop,			//下片料爪放料掉料！
	MSG_UpSolderRunOut,			//请添加下锡膏，添加锡膏之后继续刷胶！
	MSG_UpGPkFailed,			//从刷胶台取料失败
	MSG_UpGPkDrop,				//刷胶台取料掉料！
	MSG_WH1Ready,				//固晶台1有料！
	MSG_SendClaw1Ready,			//出料爪1有料！
	MSG_SendClaw1NoStrip,		//出料爪1没料！
	MSG_WH1IsRunning,			//程序1正在运行！
	MSG_WH1InPosNot,			//固晶台1没在上料位！
	MSG_WH1SafePosNot,			//固晶台1没在安全位！
	//归零与复位(之后再用工具全部转换成大写，定义把报警规范)
	MSG_MotorsAreNotAllZero,			//电机没有全部归零！
	MSG_EmergencyStopTriggered,			//急停信号触发！
	MSG_InAllSynArm_EmergencyStop,		//正压保护信号报警，机台急停！
	MSG_WHNoStrip_No_WH,				//固晶台没料，不能固晶！
	MSG_OutOutPawlReady,				//出取料爪有料!
	MSG_WH2_Ready,						//固晶台2有料！
	MSG_Program_2_Running,				//程序2正在运行！
	MSG_SendClawNoStrip_2,				//出料爪2没料！
	MSG_Wh2NoReady,						//固晶台2没在上料位！
	MSG_EPNoStripRefuse,				//点胶台没料，不能点胶！
	MSG_EPReadyRefuse,					//点胶台有料，不能上料！
	MSG_SendClawIn1Ready_Refuse,		//送料爪1没料，不能上料！
	MSG_EPNoStripRefuse_NoOut,			//点胶台没料，不能出料！
	MSG_SendClawReady2,					//出料爪2有料！
	MSG_WH2SafePosNo,					//固晶台2没在安全位！
	MSG_EPInspectNoOpen,				//点胶检测未启动！
	MSG_UnerasableData,					//不能删除正在使用的产品资料！
	MSG_ResetParameters,				//参数设置不对，请重新设置！
	MSG_RowGreater1,					//行数必须大于等于1！
	MSG_COlGreater1,					//列数必须大于等于1！
	MGS_PointCannotDeleted,				//第一点不能删除！
	MSG_ProgramsNumLess2,				//当前程式点位总数小于2！
	MGS_GroupCalculatedPoint,			//当前组群为0，请先计算点位！
	MGS_GroupCannotDelete,				//第二组群及以上才能删除！
	MSG_GroupNum,						//当前组群为0！
	MGS_GroupNumError,					//当前组群号错误！
	MGS_ContinuousExceedance,			//晶圆1连续超出极限！
	MGS_Continuous_No_Sample,			//晶圆1连续正中心没有找到样本！
	MSG_B_No_Material,					//下片料槽无料！
	MSG_To_WH_Drop_Aterial,				//下片料爪放料到固晶台过程中掉料！
	MSG_No_Camera_Detection,			//相机检测软件没有开启运行！
	MSG_InsApp_Busying,					//检测软件正在忙碌！
	MSG_EpInsConnect_Fault,				//点胶检测通讯故障！
	MSG_EPClawNoStrip,					//点胶台出料爪掉料！
	MSG_LogIn_Poss,						//请输入正确的密码！
	MSG_LogIn_Admin,					//请登录管理员权限！
	MSG_LogIn_Incorrect_Pwd,			//请输入6位以上的密码！

	MSG_EendId
};

class CUserMsgBox
{
public:
	CUserMsgBox(void);
	~CUserMsgBox(void);
	void UpdateText();

public:
	int ShowUserMsgBox(strMSGID id, MsgMode mode =  OK_CAN_RED);
	int ShowUserMsgBox2(strMSGID id, MsgMode mode = OK_CAN_RED );
	int ShowUserMsgBox(CString text, MsgMode mode =  OK_CAN_RED);
	int ShowUserMsgBox2(CString text, MsgMode mode = OK_CAN_RED );


	int ShowManualAlgDlg(enum eCCDName ccd_id,CBaseMotor* pX,CBaseMotor* pY);
	void SetHwnd(HWND hwnd) {m_hwnd = hwnd;}
	BOOL GetUserMsgFlag() {return m_bUserBoxFlag;}

private:
	CCriticalSection m_CsDlgLock;
	HWND m_hwnd;
	BOOL m_bUserBoxFlag;

	CString m_sMsgArry[MSG_EendId];

	Led_Status ledSts;
};

