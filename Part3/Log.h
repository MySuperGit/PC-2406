#pragma once

#include <afxmt.h>

class CLog
{
public:
	CLog(void);
	~CLog(void);

public:
	//在界面上显示
	void LogShow(CString str);
	void LogShow(const char* strOutput,...);
	void LogShow2(CString str);
	void LogShow2(const char* strOutput,...);
	void SaveShow();
	void clearShow();

	//保存到数组
	void LogArray(CString str);
	void LogArray(const char* strOutput,...);
	void SaveArray();
	void clearArray();

	//保存到数组--固晶专用
	void LogArrayBd(CString str);
	void LogArrayBd(const char* strOutput,...);
	void SaveArrayBd();
	void clearArrayBd();

	//保存到文件
	void LogFile(CString str);
	void LogFile(const char* strOutput,...);

	void SetHwnd(HWND hwnd);


private:
	HWND m_hwnd;

	CString m_strShow;
	CString m_strArray;
	CString m_strArrayBd;

	CStringArray m_ArrayShow;
	CStringArray m_ArrayLog;
	CStringArray m_ArrayLogBd;

	CCriticalSection m_CsSHow;
	CCriticalSection m_CsArray;
	CCriticalSection m_CsFile;
	CCriticalSection m_CsArrayBd;

	int m_idShow;
	int m_idArray;
	int m_idFile;
	int m_idArrayBd;

	int preShowLength;
	int preArrayLength;
};

