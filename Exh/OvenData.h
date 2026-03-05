#ifndef _OVEN_DATA_H_
#define _OVEN_DATA_H_

#include "MemDC.h"
#include "MyFont.h"

#include <afxmt.h>
#include <vector>
using std::vector;


#ifdef _USRDLL
#define DLLCALSS_EXT __declspec(dllexport)
#else
#ifdef USRDLLSRC  // 使用源文件
#define DLLCALSS_EXT 
#else
#define DLLCALSS_EXT __declspec(dllimport)
#endif
#endif

#define WM_USER_SHOW_UART_DATA (WM_USER+21198) // 显示串口数据


#define HOT_AREA_MAX	10	// 加热区域个数
#define COOL_AREA_MAX   3	// 冷却区域个数
#define AREA_MAX		13	// 总区域个数
#define READ_MAX		50

enum eMacAddrID// 机器号
{
	MacAddrStart,
	MacAddr_1,
	MacAddr_2,
	MacAddr_3,
	MacAddrEnd
};

enum eSendCmdID// 发送03读取指令
{
	ReadState_Start=1,
	ReadPV_Mac1= ReadState_Start,// 读取1号机的1~4路的当前温度
	ReadPV_Mac2,// 读取2号机的1~4路的当前温度
	ReadPV_Mac3,// 读取3号机的1~4路的当前温度

	ReadSP_Mac1,// 读取设定温度
	ReadSP_Mac2,
	ReadSP_Mac3,

	ReadSC_Mac1,// 读取补偿温度
	ReadSC_Mac2,
	ReadSC_Mac3,

	ReadAT_Mac1,// 读取整定状态
	ReadAT_Mac2,
	ReadAT_Mac3,

	ReadOP_Mac1,// 读取加热开关状态
	ReadOP_Mac2,
	ReadOP_Mac3,
	ReadState_End,
};

enum eSetCmdID// 发送06设置指令
{
	Set_Mac1_SP1,// 设定温度1号机
	Set_Mac1_SP2,//
	Set_Mac1_SP3,//
	Set_Mac1_SP4,//

	Set_Mac2_SP1,// 设定温度2号机
	Set_Mac2_SP2,//
	Set_Mac2_SP3,//
	Set_Mac2_SP4,//

	Set_Mac3_SP1,// 设定温度3号机
	Set_Mac3_SP2,//
	Set_Mac3_SP3,//
	Set_Mac3_SP4,//

	Set_Mac1_SC1,// 补偿温度1号机
	Set_Mac1_SC2,//
	Set_Mac1_SC3,//
	Set_Mac1_SC4,//

	Set_Mac2_SC1,// 补偿温度2号机
	Set_Mac2_SC2,//
	Set_Mac2_SC3,//
	Set_Mac2_SC4,//

	Set_Mac3_SC1,// 补偿温度3号机
	Set_Mac3_SC2,//
	Set_Mac3_SC3,//
	Set_Mac3_SC4,//

	Set_Mac1_AT1,// 自整定1号机
	Set_Mac1_AT2,//
	Set_Mac1_AT3,//
	Set_Mac1_AT4,//

	Set_Mac2_AT1,// 自整定2号机
	Set_Mac2_AT2,//
	Set_Mac2_AT3,//
	Set_Mac2_AT4,//

	Set_Mac3_AT1,// 自整定3号机
	Set_Mac3_AT2,//
	Set_Mac3_AT3,//
	Set_Mac3_AT4,//

	Set_Mac1_OP1,// 加热棒1号机
	Set_Mac1_OP2,//
	Set_Mac1_OP3,//
	Set_Mac1_OP4,//

	Set_Mac2_OP1,// 加热棒2号机
	Set_Mac2_OP2,//
	Set_Mac2_OP3,//
	Set_Mac2_OP4,//

	Set_Mac3_OP1,// 加热棒3号机
	Set_Mac3_OP2,//
	Set_Mac3_OP3,//
	Set_Mac3_OP4,//
};

enum eFirstAddrID// 起始地址
{
	PV1_Addr	= 0x00,	// 当前温度
	PV2_Addr,
	PV3_Addr,
	PV4_Addr,
	AT_Addr		= 0x0A,	// 自整定开关
	OP_Addr		= 0x0B,	// 加热棒开关
	SP1_Addr	= 0x0C,	// 设定温度
	SP2_Addr,
	SP3_Addr,
	SP4_Addr,
	SC1_Addr	= 0x36,	// 补偿温度
	SC2_Addr,
	SC3_Addr,
	SC4_Addr,

	FirstAddrEnd
};

enum StripStatus
{
	eNoStrip,		// 没料
	eAutoReady,		// 有料
	eManualReady,	// 手动放料
	StripStatusEnd
};



struct HotArea
{
	double dCurT;// 当前温度
	double dSetT;// 设定温度
	double dOffsetT;// 补偿温度
	double dMaxOffset;// 最大温度偏差
	double dMinOffset;// 最小温度偏差
	int nAt;// 自镇定开关，1：打开，0：关闭
	int nStatus[2];// 料片状态
	int nOP;// 加热开关 0:打开，1：关闭

	HotArea()
	{
		dCurT = 0.0;
		dSetT = 0.0;
		dOffsetT = 0.0;
		dMaxOffset = 0.0;
		dMinOffset = 0.0;
		nAt = 0;
		nStatus[0] = 0;
		nStatus[1] = 0;
		nOP = 1;
	}
};

class DLLCALSS_EXT OvenData
{
public:
	OvenData();
	~OvenData();

	void SetEvenStrip(BOOL bEven) { m_bIsEvenStrip = bEven; }// 设置双料片模式，TURE：双料片，FALSE：单料片

	int LoadConfig();// 加载配置文件
	int SaveConfig();// 保存配置文件

	BOOL IsAram(int nIndex);
	BOOL IsAllAram();// 
	void PushBack(int nStatus);// 烤炉料片前推, nStatus入料状态

	void SetStauts(int id, int nStatus, int nChildId=0);
	int GetStatus(int nIndex, int nChildId = 0);// 获取料片状态, nIndex：区域序号，nChildId：该区域料片id

	void SetAT(int id, int nVal);
	int GetAT(int nIndex);// 获取AT状态

	void SetOP(int id, int nVal);
	int GetOP(int nIndex);// 获取OP状态

	void SetMax(int id, double dVal);
	double GetMaxT(int nIndex);

	double GetMinT(int nIndex);
	void SetMin(int id, double dVal);

	double GetCurT(int nIndex);

	double GetSetT(int nIndex);

	double GetOffSetT(int nIndex);
	
	void EmptyStatus(); // 清空所有料片

	BOOL AllOPIsOpen(); // 所有加热棒是打开状态

	void ReadAllState();// 查询炉子当前所有状态，包括：当前温度、设定温度、整定状态和加热开关

private:
	char* GetAppFolder();
	HotArea m_HotAreas[AREA_MAX];
	BOOL  m_bIsEvenStrip;// 是否双料片，TURE:双料片，FALSE：单料片
	char m_szExePath[MAX_PATH];// 最后带'\'

// Modbus 串口相关代码-------------------------------------------------------------------------------------
public:
	BOOL OpenPort(int nPort, int nBuad = CBR_9600);// 打开串口
	void ClosePort();// 关闭串口

	void SetWnd(HWND hWnd);// 更新指定窗口
	BOOL IsOpen();// 串口是否已打开
	void PauseSend(BOOL bPause);// 暂停自动发送消息
	void PushbackCmd(eSendCmdID id);// 将发送命令加入发送队列

	void SendOP(int nOp, BOOL bOn);// 加热棒开关
	void SendAT(int nAt, BOOL bOn);//   AT开关
	void SendSP(int nSp, double dVal);// 设置当前温度
	void SendSC(int nSc, double dVal);// 设置补偿温度

private:
	void SerialWriteThread();
	static void CallSerialWriteThread(LPVOID lpParameter);// 写串口-线程
	
	void SerialReadThread();
	static void CallSerialReadThread(LPVOID lpParameter);// 读串口-线程

	BOOL SendReadCmd(eSendCmdID id);// id 发送指令,详见枚举eSendCmdID
	BOOL SendSetCmd(eSetCmdID id, double dValue);// 发送设定命令
	BOOL WriteData(UCHAR* pMsg, DWORD dLen);// 写串口
	void InvertUint8(unsigned char* dBuf, unsigned char* srcBuf);
	void InvertUint16(unsigned short* dBuf, unsigned short* srcBuf);
	USHORT ModebusCRC16(PUCHAR puchMsg, int usDataLen);// 计算CRC16值

	UCHAR GetUshortLo(USHORT uShorSrc);

	UCHAR GetUshortHi(USHORT uShorSrc);

	USHORT MakeUshort(UCHAR uchHi, UCHAR uchLo);

	double GetDoubleData(UCHAR uchHi, UCHAR uchLo);
	USHORT DoubleToUsh(double dValue);

private:
	UCHAR m_ReadBuf[FILENAME_MAX];
	DWORD m_dwNumOfBytesRead;
	USHORT m_uStartAddrID;// 发送消息中的起始地址
	vector <eSendCmdID> m_vecSendID;

private:
	HANDLE m_hWriteEvent;// 写串口事件句柄
	HANDLE m_hComm;// 串口句柄
	HANDLE m_hSerialReadThread; // 读串口数据线程
	HANDLE m_hSerialWriteThread; // 写串口数据线程
	BOOL m_bStop; // 读串口数据线程退出标志
	BOOL m_bPauseSend;// 暂停发送


// 炉温曲线图------------------------------------------------------------------------------------
public:// 炉温曲线图相关函数
	void UpdatePolyBezierRect(HWND hWnd);// 无效炉温曲线图区域，激活OnPaint
	void DrawPolyBezierT(HDC hdc);
	void SetBkColor(COLORREF clr);
	LPCRECT GetShowRect();
	void SetShowRect(int x, int y, int w, int h);
	void FillRectColor(HDC hDC, CRect rt, COLORREF clr);

private: // 炉温曲线图相关参数
	HWND m_hWnd;// 显示窗口
	int m_iWidth;// 曲线图宽
	int m_iHeight;// 曲线图高
	CMyMemDC m_hMemDC;//
	CMyFont* m_pFont;// 曲线图文字
	COLORREF m_clrBK;// 背景色
	CRect m_rtShowMap; // 曲线图显示区域
//--------------------------------------------------------------------------------------------------------

};
#endif//_OVEN_DATA_H_

