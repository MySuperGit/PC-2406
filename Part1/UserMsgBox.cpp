#include "stdafx.h"
#include "UserMsgBox.h"
#include "DlgMsgBox.h"
#include "DlgMsgBox2.h"
#include "DlgManualAlg.h"

DlgMsgBox dlg;
CDlgMsgBox2 dlg2;

CUserMsgBox::CUserMsgBox(void)
{
	m_bUserBoxFlag = FALSE;
	UpdateText();
}
 

CUserMsgBox::~CUserMsgBox(void)
{

}

void CUserMsgBox::UpdateText()
{
	m_sMsgArry[ MSG_NoteId ]						= "按[ 确定 ]继续，按[ 取消 ]停止";				// 按[ 确定 ]继续，按[ 取消 ]停止
	m_sMsgArry[ MSG_AbortTrig ]					= "急停保护信号触发！";				// 急停保护信号触发！
	m_sMsgArry[ MSG_InAllSynArm ]				= "正压保护信号报警！";			// 正压保护信号报警！
	m_sMsgArry[ MSG_InAllVacArm ]				= "负压保护信号报警！";			// 负压保护信号报警！
	m_sMsgArry[ MSG_AllMtrHomeFalse ]		= "电机归零失败！";		// 电机归零失败！
	m_sMsgArry[ MSG_AbortErrorArm ]			= " 机台断电急停后要重新归位！";			// 机台断电急停后要重新归位！
	m_sMsgArry[ MSG_ReAllMtrHomeArm ]		= "所有马达已归零成功，是否需要继续归零！";		// 所有马达已归零成功，是否需要继续归零！
	m_sMsgArry[ MSG_SysExitAsk ]					= " 是否确定退出系统？\r\n点击【是】退出系统，点击【否】返回";			// 是否确定退出系统？\r\n点击【是】退出系统，点击【否】返回
	m_sMsgArry[ MSG_RePowerOn ]				= "检测到机台重新上电，是否执行归位操作？";				// 检测到机台重新上电，是否执行归位操作？
	m_sMsgArry[ MSG_NoWHProgData ]			= "固晶没有编程！";			// 固晶没有编程！
	m_sMsgArry[ MSG_NoEPProgData ]			= "点胶没有编程！";			// 点胶没有编程！
	m_sMsgArry[ MSG_WFChange ]					= "请更换晶圆盘！";				// 请更换晶圆盘！
	m_sMsgArry[ MSG_WFSearchIsOff ]			= "开启了晶圆不识别模式！";			// 开启了晶圆不识别模式！
	m_sMsgArry[ MSG_ColletBlowIng ]				= "A#吸嘴吹气中......!";			// A#吸嘴吹气中......!
	m_sMsgArry[ MSG_WHReady ]					= " 固晶台有料！";				// 固晶台有料！
	m_sMsgArry[ MSG_WHNoStrip ]					= "固晶台没料！";				// 固晶台没料！
	m_sMsgArry[ MSG_WHAlgIsOff ]				= "没有开启对点功能！";			// 没有开启对点功能！
	m_sMsgArry[ MSG_WHFinished ]				= " 固晶已完成！";			// 固晶已完成！
	m_sMsgArry[ MSG_WHNotFinished ]			="固晶未完成！";			// 固晶未完成！
	m_sMsgArry[ MSG_WHChange ]					= "请更换固晶台料盘！";				// 请更换固晶台料盘！
	m_sMsgArry[ MSG_UpGTBLReady ]			= "下片刷胶台有料";			// 下片刷胶台有料！
	m_sMsgArry[ MSG_UpGTBLNoStrip ]			= "下片刷胶台没有料";			// 下片刷胶台没有料！
	m_sMsgArry[ MSG_UpGFinished ]				= "下片刷胶已完成";			// 下片刷胶已完成！
	m_sMsgArry[ MSG_UpGNotFinished ]			= "下片刷胶未完成";		// 下片刷胶未完成！
	m_sMsgArry[ MSG_UpGInspectIsOff ]			= "下片刷胶检测未开启";		// 下片刷胶检测未开启！
	m_sMsgArry[ MSG_UpGInspectFailed ]		= "检测1检测失败，继续工作，请点击【确定】按钮，否则点击其他按钮";		// 检测1检测失败，继续工作，请点击【确定】按钮，否则点击其他按钮
	m_sMsgArry[ MSG_UpPkReady ]					= "下片取料爪有料";				// 下片取料爪有料！
	m_sMsgArry[ MSG_UpPkNoStrip ]				= "下片取料爪没料";			// 下片取料爪没料！
	m_sMsgArry[ MSG_UpLCReady ]					="下片料槽有料";				// 下片料槽有料！
	m_sMsgArry[ MSG_UpLCNoStrip ]				= "下片料槽没料";			// 下片料槽没料！
	m_sMsgArry[ MSG_UpPkInFailed ]				= "下片取料失败";			// 下片取料失败！
	m_sMsgArry[ MSG_UpPkInDrop ]				= "下片料爪掉料";			// 下片料爪掉料！
	m_sMsgArry[ MSG_UpPkOutDrop ]			= "下片料爪放料掉料";			// 下片料爪放料掉料！
	m_sMsgArry[ MSG_UpSolderRunOut ]		="请添加下锡膏，添加锡膏之后继续刷胶！";		// 请添加下锡膏，添加锡膏之后继续刷胶！
	m_sMsgArry[ MSG_UpGPkFailed ]				="从刷胶台取料失败";			// 从刷胶台取料失败！
	m_sMsgArry[ MSG_UpGPkDrop ]				="刷胶台取料掉料！";				// 刷胶台取料掉料！
	m_sMsgArry[ MSG_SendClawReady ]			="出料爪有料！";			// 出料爪有料！
	m_sMsgArry[ MSG_SendClawNoStrip ]		="出料爪没料！";		// 出料爪没料！
	m_sMsgArry[ MSG_SendClawInFailed ]		="送料爪取料失败";		// 送料爪取料失败！
	m_sMsgArry[ MSG_SendClawInDrop ]		="固晶送料爪取料掉料";		// 固晶送料爪取料掉料！
	m_sMsgArry[ MSG_WH1Ready ]					= "固晶台1有料！";				// 固晶台1有料！
	m_sMsgArry[ MSG_SendClaw1Ready ]		= "出料爪1有料！";		// 出料爪1有料！
	m_sMsgArry[ MSG_SendClaw1NoStrip ]		= "出料爪1没料！";		// 出料爪1没料！
	m_sMsgArry[ MSG_WH1IsRunning ]			= "程序1正在运行！";			// 程序1正在运行！
	m_sMsgArry[ MSG_WH1InPosNot ]			= "固晶台1没在上料位！";			// 固晶台1没在上料位！
	m_sMsgArry[ MSG_WH1SafePosNot ]		= "固晶台1没在安全位！";			// 固晶台1没在安全位！
	m_sMsgArry[ MSG_EPReady ]						="点胶台有料";				// 点胶台有料！
	m_sMsgArry[ MSG_EPNoStrip ]					= "点胶台没料";				// 点胶台没料！
	m_sMsgArry[ MSG_EPFinished ]					= "点胶已完成";			// 点胶已完成！
	m_sMsgArry[ MSG_EPNotFinished ]			= "点胶未完成";			// 点胶未完成！
	m_sMsgArry[ MSG_EPInspectIsOff ]			= "检测软件未启动";		// 检测软件未启动！
	m_sMsgArry[ MSG_EPSafePosNot ]				= "点胶台没在安全位";			// 点胶台没在安全位！
	m_sMsgArry[ MSG_EPInspectNoPrgPos ]	= "点胶检测未设置点位";		// 点胶检测未设置点位！
	m_sMsgArry[ MSG_PRARMSetError ]			= "参数设置不对，请重新设置";			// 参数设置不对，请重新设置
	m_sMsgArry[MSG_MissDie]							=	"吸嘴被堵塞,请立即清洗吸嘴 !";			// 吸嘴被堵塞, 请立即清洗吸嘴！
	m_sMsgArry[ MSG_MissDieNot ]				= "吸嘴漏晶次数过多";			// 吸嘴漏晶次数过多
	m_sMsgArry[ MSG_WHStep ]						= "单步固晶中，是否继续...";				// 单步固晶中，是否继续...
	m_sMsgArry[ MSG_WFSpaceError ]				= "晶片间距不正确，请重新设置晶片间距";			// 晶片间距不正确，请重新设置晶片间距
	m_sMsgArry[ MSG_WFSearchError ]			= "没有找到晶片，请确定晶片放置是否正确";			// 没有找到晶片，请确定晶片放置是否正确
	m_sMsgArry[ MSG_WFSearchStartPosOK ]	= "晶片起点查找完成！";	// 晶片起点查找完成！
	m_sMsgArry[ MSG_WFSearchEnd ]				= " 晶片查找结束，请更换晶圆盘！";			// 晶片查找结束，请更换晶圆盘！
	m_sMsgArry[ MSG_SureGetPos ]					= "确认获取吗？";			// 确认获取吗？
	m_sMsgArry[ MSG_MotorsAreNotAllZero ] = "电机没有全部归零";					//电机没有全部归零！
	m_sMsgArry[ MSG_EmergencyStopTriggered ] 	= "急停信号触发";		//急停信号触发！
	m_sMsgArry[ MSG_InAllSynArm_EmergencyStop ] 	= "正压保护信号报警，机台急停！";		//正压保护信号报警，机台急停！
	m_sMsgArry[ MSG_WHNoStrip_No_WH ] 	= "固晶台没料，不能固晶！";				//固晶台没料，不能固晶！
	m_sMsgArry[ MSG_OutOutPawlReady ] 		= "出取料爪有料";				//出取料爪有料!
	m_sMsgArry[ MSG_WH2_Ready ] 				= "固晶台2有料！";						//固晶台2有料！
	m_sMsgArry[ MSG_Program_2_Running ] 	= "程序2正在运行！";				//程序2正在运行！
	m_sMsgArry[ MSG_SendClawNoStrip_2 ] 	="出料爪2没料！";				//出料爪2没料！
	m_sMsgArry[ MSG_Wh2NoReady ] 			= "固晶台2没在上料位！";					//固晶台2没在上料位！
	m_sMsgArry[ MSG_EPNoStripRefuse ] 		= "点胶台没料，不能点胶！";				//点胶台没料，不能点胶！
	m_sMsgArry[ MSG_EPReadyRefuse ] 			= "点胶台有料，不能上料！";					//点胶台有料，不能上料！
	m_sMsgArry[ MSG_SendClawIn1Ready_Refuse ]= "送料爪1没料，不能上料！";		//送料爪1没料，不能上料！
	m_sMsgArry[ MSG_EPNoStripRefuse_NoOut ]	= "点胶台没料，不能出料！";			//点胶台没料，不能出料！
	m_sMsgArry[ MSG_SendClawReady2 ]				= "出料爪2有料！";				//出料爪2有料！
	m_sMsgArry[ MSG_WH2SafePosNo ] 					= "固晶台2没在安全位！";					//固晶台2没在安全位！
	m_sMsgArry[ MSG_EPInspectNoOpen ]				= "点胶检测未启动！";				//点胶检测未启动！
	m_sMsgArry[ MSG_UnerasableData ] 				= "能删除正在使用的产品资料！";				//不能删除正在使用的产品资料！
	m_sMsgArry[ MSG_ResetParameters ] 			= "参数设置不对，请重新设置！";				//参数设置不对，请重新设置！
	m_sMsgArry[ MSG_RowGreater1 ] 					= "行数必须大于等于1！";					//行数必须大于等于1！
	m_sMsgArry[ MSG_COlGreater1 ] 					= "列数必须大于等于1！";					//列数必须大于等于1！
	m_sMsgArry[ MGS_PointCannotDeleted ] 		= "第一点不能删除！";			//第一点不能删除！
	m_sMsgArry[ MSG_ProgramsNumLess2 ] 		= "当前程式点位总数小于2！";				//当前程式点位总数小于2！
	m_sMsgArry[ MGS_GroupCalculatedPoint ] 	= "当前组群为0，请先计算点位！";			//当前组群为0，请先计算点位！
	m_sMsgArry[ MGS_GroupCannotDelete ] 		= "第二组群及以上才能删除！";				//第二组群及以上才能删除！
	m_sMsgArry[ MSG_GroupNum ]			 			= "当前组群为0！";						//当前组群为0！
	m_sMsgArry[ MGS_GroupNumError ] 			= "当前组群号错误！";					//当前组群号错误！
	m_sMsgArry[ MGS_ContinuousExceedance ] 	= "晶圆1连续超出极限！";			//晶圆1连续超出极限！
	m_sMsgArry[ MGS_Continuous_No_Sample ]	= "晶圆1连续正中心没有找到样本！";			//晶圆1连续正中心没有找到样本！
	m_sMsgArry[ MSG_B_No_Material ] 				= "下片料槽无料！";					//下片料槽无料！
	m_sMsgArry[ MSG_To_WH_Drop_Aterial ] 		="下片料爪放料到固晶台过程中掉料";			//下片料爪放料到固晶台过程中掉料！
	m_sMsgArry[ MSG_No_Camera_Detection ] 	= "相机检测软件没有开启运行";			//相机检测软件没有开启运行！
	m_sMsgArry[ MSG_InsApp_Busying ]				= "检测软件正在忙碌";			//检测软件正在忙碌！
	m_sMsgArry[ MSG_EpInsConnect_Fault ]		= "点胶检测通讯故障";	//点胶检测通讯故障！
	m_sMsgArry[ MSG_EPClawNoStrip ] 				= "点胶台出料爪掉料！";					//点胶台出料爪掉料！
	m_sMsgArry[ MSG_LogIn_Poss ] 					= "请输入正确的密码！";					//请输入正确的密码！
	m_sMsgArry[ MSG_LogIn_Admin ]					= "请登录管理员权限";					//请登录管理员权限！
	m_sMsgArry[ MSG_LogIn_Incorrect_Pwd ]		= "请输入6位以上的密码！";		//请输入6位以上的密码！
}


int CUserMsgBox::ShowUserMsgBox(strMSGID id,MsgMode mode /*= OK_CAN_RED*/ )
{
	g_Log.LogShow(m_sMsgArry[id]);
	m_CsDlgLock.Lock();	
	ledSts = d_run.ledStatus;
	dlg.SetMode(m_sMsgArry[id],mode);
	m_bUserBoxFlag = TRUE;
	int rt = dlg.DoModal();
	m_bUserBoxFlag = FALSE;
	d_run.LED_SetSts(ledSts);
	m_CsDlgLock.Unlock();
	return rt;
}

int CUserMsgBox::ShowUserMsgBox2(strMSGID id,MsgMode mode /*= OK_CAN_RED*/ )
{
	g_Log.LogShow(m_sMsgArry[id]);
	m_CsDlgLock.Lock();	
	ledSts = d_run.ledStatus;
	dlg2.SetMode(m_sMsgArry[id],mode);
	m_bUserBoxFlag = TRUE;
	int rt = dlg2.DoModal();
	m_bUserBoxFlag = FALSE;
	d_run.LED_SetSts(ledSts);
	m_CsDlgLock.Unlock();
	return rt;
}

int CUserMsgBox::ShowUserMsgBox( CString text,MsgMode mode /*= OK_CAN_RED*/ )
{
	g_Log.LogShow(text);
	m_CsDlgLock.Lock();	
	ledSts = d_run.ledStatus;
	dlg.SetMode(text,mode);
	m_bUserBoxFlag = TRUE;
	int rt = dlg.DoModal();
	m_bUserBoxFlag = FALSE;
	d_run.LED_SetSts(ledSts);
	m_CsDlgLock.Unlock();
	return rt;
}

int CUserMsgBox::ShowUserMsgBox2( CString text,MsgMode mode /*= OK_CAN_RED*/ )
{
	g_Log.LogShow(text);
	m_CsDlgLock.Lock();	
	ledSts = d_run.ledStatus;
	dlg2.SetMode(text,mode);
	m_bUserBoxFlag = TRUE;
	int rt = dlg2.DoModal();
	m_bUserBoxFlag = FALSE;
	d_run.LED_SetSts(ledSts);
	m_CsDlgLock.Unlock();
	return rt;
}

int CUserMsgBox::ShowManualAlgDlg(enum eCCDName ccd_id, CBaseMotor* pX,CBaseMotor* pY)
{
	m_CsDlgLock.Lock();	
	ledSts = d_run.ledStatus;
	DlgManualAlg dlgAlg;
	dlgAlg.SetMtr(pX,pY);
	dlgAlg.SetCCDID(ccd_id);
	::PostMessage(m_hwnd,WM_USER_MAIN_SWITCH_CAM,(WPARAM)0,0);
	int rt = dlgAlg.DoModal();
	d_run.LED_SetSts(ledSts);
	m_CsDlgLock.Unlock();
	return rt;
}

