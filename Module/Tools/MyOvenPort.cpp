#include "stdafx.h"
#include "MyOvenPort.h"


CMyOvenPort::CMyOvenPort(void)
{
	m_hComm = INVALID_HANDLE_VALUE;
	InitializeCriticalSection(&m_csCommunicationSync);
}


CMyOvenPort::~CMyOvenPort(void)
{
	ClosePort();
	DeleteCriticalSection(&m_csCommunicationSync);
}


BOOL CMyOvenPort::InitPort(UINT nPort,UINT nBaud,char chParity,UINT nDataBits,UINT nStopBits,DWORD dwCommEvents)
{
	char chDCBParam[50];
	memset(chDCBParam,0,50);

	if(!OpenPort(nPort))
		return FALSE;

	EnterCriticalSection(&m_csCommunicationSync);

	BOOL bIsSuccess = TRUE;
	COMMTIMEOUTS  CommTimeouts;
	CommTimeouts.ReadIntervalTimeout = 300;//设定读超时
	CommTimeouts.ReadTotalTimeoutMultiplier = 500;
	CommTimeouts.ReadTotalTimeoutConstant = 500;
	CommTimeouts.WriteTotalTimeoutMultiplier = 300;//设定写超时
	CommTimeouts.WriteTotalTimeoutConstant = 400;

	if(bIsSuccess)
		bIsSuccess = SetCommTimeouts(m_hComm,&CommTimeouts);

	DCB tempDCB;
	if(bIsSuccess)
	{
		GetCommState(m_hComm,&tempDCB); 
		tempDCB.BaudRate = nBaud;
		tempDCB.ByteSize = nDataBits; 
		tempDCB.Parity = NOPARITY; 
		tempDCB.StopBits = ONESTOPBIT; 
		bIsSuccess = SetCommState(m_hComm,&tempDCB); 
	}

	PurgeComm(m_hComm, PURGE_RXCLEAR | PURGE_TXCLEAR | PURGE_RXABORT | PURGE_TXABORT);
	LeaveCriticalSection(&m_csCommunicationSync);

	return bIsSuccess;
}


BOOL CMyOvenPort::OpenPort(UINT nPort)
{
	EnterCriticalSection(&m_csCommunicationSync);

	char chPort[100];
	memset(chPort,0,20);
	sprintf(chPort,_T("COM%d"),nPort);

	m_hComm = CreateFileA(chPort,GENERIC_READ | GENERIC_WRITE,0,NULL,OPEN_EXISTING,0,0);
	if(m_hComm == INVALID_HANDLE_VALUE)
	{
		LeaveCriticalSection(&m_csCommunicationSync);
		return FALSE;
	}

	LeaveCriticalSection(&m_csCommunicationSync);

	return TRUE;
}


void CMyOvenPort::ClosePort()
{
	if(m_hComm != INVALID_HANDLE_VALUE)
	{
		CloseHandle(m_hComm);
		m_hComm = INVALID_HANDLE_VALUE;
	}
}


BOOL CMyOvenPort::WriteData(unsigned char *pData,unsigned int nLength)
{
	BOOL bResult = TRUE;
	DWORD dwReturnBytes = 0;

	if(m_hComm == INVALID_HANDLE_VALUE)
		return FALSE;

	EnterCriticalSection(&m_csCommunicationSync);

	PurgeComm(m_hComm, PURGE_TXABORT| PURGE_RXABORT|PURGE_TXCLEAR|PURGE_RXCLEAR);
	bResult = WriteFile(m_hComm,pData,nLength,&dwReturnBytes,NULL);
	if(!bResult)
	{
		DWORD dwError = GetLastError();
		PurgeComm(m_hComm, PURGE_RXCLEAR | PURGE_RXABORT);
	}

	LeaveCriticalSection(&m_csCommunicationSync);

	return bResult;
}

BOOL CMyOvenPort::Out(int val, LIGHT_ID eChannel)
{
	return WriteSingleData(eChannel, val);
}

BOOL CMyOvenPort::WriteSingleData(unsigned short sChannel,unsigned int nValue)
{
	BOOL bResult = TRUE;
	DWORD dwReturnBytes = 0;

	if(m_hComm == INVALID_HANDLE_VALUE)
		return FALSE;

	CString strCmd = _T("");

	switch ( sChannel)
	{
	default:
	case LIGHT_WhRing:
		strCmd.Format(_T("SA%04d#"),nValue);
		break;
	case LIGHT_WfRing:
		strCmd.Format(_T("SB%04d#"),nValue);
		break;

	//case LIGHT_WfCoax:
	//	strCmd.Format(_T("SC%04d#"),nValue);
	//	break;
	//case LIGHT_WhCoax:
	//	strCmd.Format(_T("SD%04d#"),nValue);
	//	break;
	}



	EnterCriticalSection(&m_csCommunicationSync);
	PurgeComm(m_hComm, PURGE_TXABORT| PURGE_RXABORT|PURGE_TXCLEAR|PURGE_RXCLEAR);
	bResult = WriteFile(m_hComm,strCmd,7,&dwReturnBytes,NULL);
	if(!bResult)
	{
		DWORD dwError = GetLastError();
		PurgeComm(m_hComm, PURGE_RXCLEAR | PURGE_RXABORT);
	}
	LeaveCriticalSection(&m_csCommunicationSync);

	return bResult;
}

