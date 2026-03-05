#pragma once

#include <afxsock.h>

#if 1
#define PART1_IP        _T("192.168.0.1")
#define PART2_IP        _T("192.168.0.2")
#define PART2_IP_2      _T("192.168.0.3")
#define PART3_IP        _T("192.168.0.4")
#else
#define PART1_IP        _T("127.0.0.1")
#define PART2_IP        _T("127.0.0.1")
#define PART2_IP_2      _T("127.0.0.1")
#define PART3_IP        _T("127.0.0.1")
#endif

#define PART1_PORT    	6900
#define PART2_PORT    	6901
#define PART2_PORT_2  	6902
#define PART3_PORT    	6903


#define HEAD_INFO     _T("PPSOCKET ")
#define SOCKET_ACK   200// 指令回执，value=指令id

enum SOCKET_CMMDID
{
	SOCKET_CMMDID_START = 0,
	SOCKET_EPTAB_IN_OUT_POS,		// 点胶台在下料位
	SOCKET_EPTAB_RUN_FLAG,			// 点胶台程序正在运行
	//SOCKET_EPTAB_OUT_CLAW_READY,	// 点胶台出料爪有料
	SOCKET_EPTAB_PK_OVER,			// 点胶台料片被取走
	SOCKET_BDTAB2_IN_SAFE_POS,		// 固晶台2在安全位
	SOCKET_BDTAB2_RUN_FLAG,			// 固晶台2程序正在运行
	SOCKET_BDTAB2_OUT_POS_READY,	// 固晶台2到上料位了
	SOCKET_REQ_BDTAB2_MOVE,			// 请求固晶台2移动，VALUE=1出料位置，2预出料位置
	SOCKET_REQ_SENDX2_MOVE			// 请求送料爪2移动，Value=0进料位置，1出料位置，2安全位置
	, SOCKET_BDTAB2_IN_POS_READY	// 固晶台2到下料位了

	, SOCKET_DB2_OUT_CLAW			// Part1出料爪状态, 0无料，1有料. 有料时Part3需要点胶台接料 004
	, SOCKET_BDTAB2_OUT_CLAW_OK		// Part1->Part3 正在出料过程
	, SOCKET_BDTAB2_READY			// 点胶台有料状态, 0无料，1有料 004
	, SOCKET_EPTAB_IN_SAFE_POS		// Part3点胶台在上料位, 1上料位，0其他位置
	//, SOCKET_PART3_EPTAB_READY		// Part3点胶台状态, 

	, SOCKET_CMMDID_END
};

enum SENDX2_POS
{
	SENDX2_IN_POS = 0,	//送料爪2 X#轴进料位置
	SENDX2_OUT_POS,		//送料爪2 X#轴出料位置
	SENDX2_SAFE_POS,	//送料爪2 X#轴安全位置
	SENDX2_POS_END
};

// 通讯数据命令格式：HEAD_INFO+SOCKET_CMMDID+逗号+VALUE
// 例子：_T("PPSOCKET 10,0")
// 


typedef void (*CallbackReceive)(LPSTR psz, LPVOID para);

// CMySocket 命令目标

class CMySocket : public CSocket
{
public:
	CMySocket();
	virtual ~CMySocket();

	// 注册接收消息回调函数
	void RegisterCallbackReceive(CallbackReceive proc, LPVOID para);
	//nLocalPort:本地端口，nPeerPort：远程端口，lpszPeerAddress：远程地址
	BOOL CreatSocket(UINT nLocalPort, UINT nPeerPort, LPCTSTR lpszPeerAddress);
	// 发送SOCKET_CMMDID消息
	int DoSendMsg(int nIndex, int nValue);
	// 是否有效
	BOOL IsVailed();
	// 是否检验
	BOOL IsAcked(int nIndex);
	// 设置检验状态
	void SetAckStatus(int nIndex, BOOL bStatus);


public:
	virtual void OnReceive(int nErrorCode);
	// 发送消息 nLen：字符串长度
	int SendMsg(LPCTSTR pMsg, int nLen);

public:
	BOOL m_bAckArry[SOCKET_CMMDID_END];
	CString m_sPeerAddress;//存放消息来源的IP地址
	UINT m_nLocaPort;//存放本地端口号
	UINT m_nPeerPort;//存放远程端口号
	static CallbackReceive m_pCallBackReceive;
	static LPVOID m_para;
	BOOL m_bLocCnnt;
};


