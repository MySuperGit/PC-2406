#include "StdAfx.h"
#include "LogFile.h"

CLogFile::CLogFile(void)
{
}


CLogFile::~CLogFile(void)
{
}

//获取日志文件名
CString CLogFile::GetFileName()
{
	CString strFileName;
	strFileName = CTime::GetCurrentTime().Format(_T("%Y-%m-%d")) + _T(".txt");

	return strFileName;
}

//获取应用程序所在的路径
CString CLogFile::GetFilePath()
{
	CString strFilePath;
	GetModuleFileName(NULL, strFilePath.GetBufferSetLength(MAX_PATH+1), MAX_PATH);
	strFilePath.ReleaseBuffer();

	int nPosIndex;
	nPosIndex = strFilePath.ReverseFind(_T('\\'));
	strFilePath = strFilePath.Left(nPosIndex) + _T("\\log\\");

	return strFilePath;
}

BOOL CLogFile::WriteLog(CString strLogText)
{
	try
	{
		CFile File;
		CStdioFile SFile;
		CFileFind FileFind;
		CString strErrMsg;
		CString strFileName = GetFileName();
		CString strFilePath = GetFilePath();
		CString strCurrTime = CTime::GetCurrentTime().Format(_T("%Y-%m-%d %X"));

		strErrMsg = strCurrTime + _T("\t");
		strErrMsg += strLogText + _T("\r\n");

		if (!FileFind.FindFile(strFilePath))
		{
			CreateDirectory(strFilePath, NULL);
		}

		CString fname = strFilePath+ _T("\\") + strFileName;
		if (!SFile.Open(fname, CFile::modeReadWrite))
		{
			int rt = SFile.Open(fname,CFile::modeCreate | CFile::modeNoTruncate | CFile::modeWrite); 
			
		}
		SFile.SeekToEnd();
		SFile.WriteString(strErrMsg);;
		SFile.Close();
	}
	catch (CFileException fException)
	{
		return FALSE;
	}

	return TRUE;
}


