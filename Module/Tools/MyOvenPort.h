#ifndef MyOvenPort_H_
#define MyOvenPort_H_

#include <Windows.h>

typedef enum{
	LIGHT_START,
	//LIGHT_WfCoax,// 芯片轴光源
	//LIGHT_WhCoax,//固晶轴光源
	LIGHT_WhRing,//固晶环光源
	LIGHT_WfRing,//芯片环光源
	LIGHT_END
} LIGHT_ID;

class CMyOvenPort
{
public:
	CMyOvenPort(void);
	~CMyOvenPort(void);

public:
	BOOL InitPort(UINT nPort=1,UINT nBaud= CBR_9600,char chParity='N',UINT nDataBits=8,UINT nStopBits=1,DWORD dwCommEvents=EV_RXCHAR);
	void ClosePort();

	BOOL Out(int val, LIGHT_ID eChannel);// 方便替换代码 [2021/11/3 Pillers]
	BOOL WriteData(unsigned char *pData,unsigned int nLength);
	BOOL WriteSingleData(unsigned short sChannel,unsigned int nValue);

private:
	BOOL OpenPort(UINT nPort);

private:
	HANDLE m_hComm;
	CRITICAL_SECTION m_csCommunicationSync;
	
};

#endif