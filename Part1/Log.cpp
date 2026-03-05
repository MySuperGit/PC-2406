#include "stdafx.h"
#include "Log.h"


CLog::CLog(void)
{
	m_hwnd = NULL;
	m_idShow = 0;
	m_idArray = 0;
	m_idFile = 0;

	preShowLength = 0;
	preArrayLength = 0;

//	m_ArrayShow.SetSize(50000);
//	m_ArrayLog.SetSize(50000);
}


CLog::~CLog(void)
{
}

void CLog::LogShow( CString str )
{
	if (m_hwnd)
	{
		m_CsSHow.Lock();
		m_idShow++;
		SYSTEMTIME tm;
		GetLocalTime(&tm);

		m_strShow.Format("[ID%05d-%02d-%02d-%02d]:%s",m_idShow,tm.wHour,tm.wMinute,tm.wSecond,str);
	
		::PostMessage(m_hwnd,WM_USER_LOG_TO_LIST,0,(LPARAM)&m_strShow);
		m_ArrayShow.Add(m_strShow);
		if (m_idShow > 50000)
		{
			m_ArrayShow.RemoveAll();
			m_idShow = 0;
		}
		m_CsSHow.Unlock();
	}
}

void CLog::LogShow( const char* strOutput,... )
{
	if (m_hwnd)
	{
		m_CsSHow.Lock();
		m_idShow++;
		SYSTEMTIME tm;
		GetLocalTime(&tm);		

		char strBuffer[4096]={0};
		va_list vlArgs;
		va_start(vlArgs,strOutput);
		_vsnprintf(strBuffer,sizeof(strBuffer)-1,strOutput,vlArgs);
		va_end(vlArgs);

		m_strShow.Format("[ID%05d-%02d-%02d-%02d]:%s",m_idShow,tm.wHour,tm.wMinute,tm.wSecond,strBuffer);
	
		::PostMessage(m_hwnd,WM_USER_LOG_TO_LIST,0,(LPARAM)&m_strShow);
		m_ArrayShow.Add(m_strShow);
		if (m_idShow > 50000)
		{
			m_ArrayShow.RemoveAll();
			m_idShow = 0;
		}
		m_CsSHow.Unlock();
	}
}


void CLog::LogShow2( CString str )
{
	if (m_hwnd)
	{
		m_CsSHow.Lock();
		m_idShow++;
		SYSTEMTIME tm;
		GetLocalTime(&tm);

		m_strShow.Format("[ID%05d-%02d-%02d-%02d]:%s",m_idArray,tm.wHour,tm.wMinute,tm.wSecond,str);

		::SendMessage(m_hwnd,WM_USER_LOG_TO_LIST,0,(LPARAM)&m_strShow);
		m_ArrayShow.Add(m_strShow);
		if (m_idShow > 50000)
		{
			m_ArrayShow.RemoveAll();
			m_idShow = 0;
		}
		m_CsSHow.Unlock();
	}
}

void CLog::LogShow2( const char* strOutput,... )
{
	if (m_hwnd)
	{
		m_CsSHow.Lock();
		m_idShow++;
		SYSTEMTIME tm;
		GetLocalTime(&tm);		

		char strBuffer[4096]={0};
		va_list vlArgs;
		va_start(vlArgs,strOutput);
		_vsnprintf(strBuffer,sizeof(strBuffer)-1,strOutput,vlArgs);
		va_end(vlArgs);

		m_strShow.Format("[ID%05d-%02d-%02d-%02d]:%s",m_idShow,tm.wHour,tm.wMinute,tm.wSecond,strBuffer);

		::SendMessage(m_hwnd,WM_USER_LOG_TO_LIST,0,(LPARAM)&m_strShow);
		m_ArrayShow.Add(m_strShow);
		if (m_idShow > 50000)
		{
			m_ArrayShow.RemoveAll();
			m_idShow = 0;
		}
		m_CsSHow.Unlock();
	}
}

void CLog::SaveShow()
{
	m_CsSHow.Lock();

	//if (preShowLength != m_ArrayShow.GetCount())
	{
		LogInfo(&m_ArrayShow,"1-");
		preShowLength = m_ArrayShow.GetCount();
	}

	m_CsSHow.Unlock();
}

void CLog::clearShow()
{
	m_CsSHow.Lock();

	m_ArrayShow.RemoveAll();
	m_idShow = 0;

	m_CsSHow.Unlock();
}

void CLog::LogArray( CString str )
{
	m_CsArray.Lock();
	m_idArray++;
	SYSTEMTIME tm;
	GetLocalTime(&tm);

	m_strArray.Format("[ID%05d-%02d-%02d-%02d]:%s",m_idArray,tm.wHour,tm.wMinute,tm.wSecond,str);
	m_ArrayLog.Add(m_strArray);
	if (m_ArrayLog.GetCount() > 50000)
	{
		m_ArrayLog.RemoveAll();
		m_idArray = 0;
	}
	m_CsArray.Unlock();
}

void CLog::LogArray( const char* strOutput,... )
{
	m_CsArray.Lock();
	m_idArray++;
	SYSTEMTIME tm;
	GetLocalTime(&tm);

	char strBuffer[4096]={0};
	va_list vlArgs;
	va_start(vlArgs,strOutput);
	_vsnprintf(strBuffer,sizeof(strBuffer)-1,strOutput,vlArgs);
	va_end(vlArgs);

	m_strArray.Format("[ID%05d-%02d-%02d-%02d]:%s",m_idArray,tm.wHour,tm.wMinute,tm.wSecond,strBuffer);
	m_ArrayLog.Add(m_strArray);
	if (m_ArrayLog.GetCount() > 50000)
	{
		m_ArrayLog.RemoveAll();
		m_idArray = 0;
	}
	m_CsArray.Unlock();
}

void CLog::SaveArray()
{
	m_CsArray.Lock();

	//if (preArrayLength != m_ArrayLog.GetCount())
	{
		LogInfo(&m_ArrayLog,"2-");
		preArrayLength = m_ArrayLog.GetCount();
	}

	m_CsArray.Unlock();
}

void CLog::clearArray()
{
	m_CsArray.Lock();

	m_ArrayLog.RemoveAll();
	m_idArray = 0;

	m_CsArray.Unlock();
}

void CLog::LogArrayBd( CString str )
{
	m_CsArrayBd.Lock();
	m_idArrayBd++;
	SYSTEMTIME tm;
	GetLocalTime(&tm);

	m_strArrayBd.Format("[ID%05d-%02d-%02d-%02d-%3d]:%s",m_idArrayBd,tm.wHour,tm.wMinute,tm.wSecond,tm.wMilliseconds,str);
	m_ArrayLogBd.Add(m_strArrayBd);
	if (m_ArrayLogBd.GetCount() > 50000)
	{
		m_ArrayLogBd.RemoveAll();
		m_idArrayBd = 0;
	}
	m_CsArrayBd.Unlock();
}

void CLog::LogArrayBd( const char* strOutput,... )
{
	m_CsArrayBd.Lock();
	m_idArrayBd++;
	SYSTEMTIME tm;
	GetLocalTime(&tm);

	char strBuffer[4096]={0};
	va_list vlArgs;
	va_start(vlArgs,strOutput);
	_vsnprintf(strBuffer,sizeof(strBuffer)-1,strOutput,vlArgs);
	va_end(vlArgs);

	m_strArrayBd.Format("[ID%05d-%02d-%02d-%02d-%03d]:%s",m_idArrayBd,tm.wHour,tm.wMinute,tm.wSecond,tm.wMilliseconds,strBuffer);
	m_ArrayLogBd.Add(m_strArrayBd);
	if (m_ArrayLogBd.GetCount() > 50000)
	{
		m_ArrayLogBd.RemoveAll();
		m_idArrayBd = 0;
	}
	m_CsArrayBd.Unlock();
}

void CLog::SaveArrayBd()
{
	m_CsArrayBd.Lock();

	//if (preArrayLength != m_ArrayLogBd.GetCount())
	{
		LogInfo(&m_ArrayLogBd,"Bd-");
		preArrayLength = m_ArrayLogBd.GetCount();
	}

	m_CsArrayBd.Unlock();
}

void CLog::clearArrayBd()
{
	m_CsArrayBd.Lock();

	m_ArrayLogBd.RemoveAll();
	m_idArrayBd = 0;

	m_CsArrayBd.Unlock();
}


void CLog::LogFile( CString str )
{

}

void CLog::LogFile( const char* strOutput,... )
{

}

void CLog::SetHwnd( HWND hwnd )
{
	m_hwnd = hwnd;
}
