#ifndef INI_READ_H_
#define INI_READ_H_

class CIniRead
{
public:
	CIniRead(void);
	~CIniRead(void);
public:
	int Init(CHAR* strFileName, CHAR* strSectionName);
	CString GetFileName();
	int SetFileName(CString strFileName);
	int GetParamInt(CHAR* strName, int *nVal,const int val=0);
	int SetParamInt(CHAR* strName, int nVal);
	int GetParamDouble(CHAR* strName, double *nVal,const CHAR*txt=_T(""));
	int SetParamDouble(CHAR* strName, double nVal);
	int GetParamString(CHAR* strName, TCHAR* pStr, int nStrCnt,const CHAR*txt=_T(""));
	int SetParamString(CHAR* strName, TCHAR* pStr);
	int UpdateData(BOOL bUpdate);
protected:
private:
	CString m_strFileName;
	CString m_strSectionName;
};


#endif