#pragma once

class CLogFile
{
public:
	CLogFile(void);
	~CLogFile(void);
public:
	static CString GetFileName();
	static CString GetFilePath();
	static BOOL WriteLog(CString strLogText);

};


