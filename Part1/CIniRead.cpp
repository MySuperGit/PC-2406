#include "StdAfx.h"
#include "CIniRead.h"

CIniRead::CIniRead(void)
{	
}

CIniRead::~CIniRead(void)
{
}

int CIniRead::Init(CHAR* strFileName, CHAR* strSectionName)
{
	m_strFileName = strFileName;
	if(strSectionName==NULL) {
		m_strSectionName = _T("MOTOR");
	} else {
		m_strSectionName = strSectionName;
	}

	return 0;
}
CString CIniRead::GetFileName()
{
	return m_strFileName;
}
int CIniRead::SetFileName(CString strFileName)
{
	m_strFileName = strFileName;
	return 0;
}
int CIniRead::GetParamInt(CHAR* strName, int *nVal,const int val)
{
	*nVal = ::GetPrivateProfileInt(m_strSectionName, strName, val, m_strFileName);
	return 0;
}
int CIniRead::SetParamInt(CHAR* strName, int nVal)
{
	CString str;
	str.Format(_T("%d"), nVal);
	::WritePrivateProfileString(m_strSectionName, strName, str, m_strFileName);
	return 0;
}
int CIniRead::GetParamDouble(CHAR* strName, double *nVal,const CHAR*txt)
{
	CString str;
//	str.Format(_T("%d"), nVal);
	::GetPrivateProfileString(m_strSectionName, strName, txt, str.GetBuffer(MAX_PATH), MAX_PATH, m_strFileName);
	str.ReleaseBuffer();
	*nVal = _tstof(str);
	return 0;
}
int CIniRead::SetParamDouble(CHAR* strName, double nVal)
{
	CString str;
	str.Format(_T("%.03f"), nVal);
	::WritePrivateProfileString(m_strSectionName, strName, str, m_strFileName);
	return 0;
}

int CIniRead::GetParamString(CHAR* strName, CHAR* pStr, int nStrCnt,const CHAR*txt)
{
	::GetPrivateProfileString(m_strSectionName, strName, txt, pStr, nStrCnt, m_strFileName);
	return 0;
}
int CIniRead::SetParamString(CHAR* strName, TCHAR* pStr)
{
	::WritePrivateProfileString(m_strSectionName, strName, pStr, m_strFileName);
	return 0;
}

int CIniRead::UpdateData(BOOL bUpdate)
{
	return 0;
}

