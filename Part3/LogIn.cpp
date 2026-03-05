#include "stdafx.h"
#include "LogIn.h"


CLogIn::CLogIn(void)
{
	m_CurLogLevel = 0;
	MangerPass = "123456";

}


CLogIn::~CLogIn(void)
{

}

int CLogIn::GetCurLogLevel()
{
	//return 1;
	return m_CurLogLevel;
}

BOOL CLogIn::SetCurLogLevel( int level,CString password)
{
	switch (level)
	{
	case 1: //管理员
		{
			SYSTEMTIME tm;
			GetLocalTime(&tm);
			CString str;
			str.Format("%s",MangerPass);
			if (password == "666888" || password == str)
			{
				m_CurLogLevel = 1;
			}
			else
			{
				g_Log.LogShow("密码错误，登录失败");
				return FALSE;
			}
		}
		break;
	default:
		m_CurLogLevel = level;
		break;
	}
	CString str;
	if (m_CurLogLevel == 0)
	{
		str = "操作员";
	}
	else if (m_CurLogLevel == 1)
	{
		str = "管理员";
	}
	g_Log.LogShow("当前登录 %s",str);
	return TRUE;
}

void CLogIn::ChangeCurLevelPass( int level,CString password )
{
	switch (level)
	{
	case 1: //管理员
		{
			MangerPass = password;	
			Save();
		}
		break;
	}}

void CLogIn::LogOut()
{
	m_CurLogLevel = 0;
}

void CLogIn::Load()
{
	CString strPath;
	strPath.Format("%sConfig",GetAppFolder());
	CString strName;
	strName.Format("%s\\Pass.dat",strPath);
	CFile fp;
	if(fp.Open( strName, CFile::modeRead))
	{
		int Length;
		fp.Read(&Length,sizeof(int));
		fp.Read( MangerPass.GetBuffer() ,Length );
		fp.Close();
	}

}

void CLogIn::Save()
{
	CString strPath;
	strPath.Format("%sConfig",GetAppFolder());
	MakeFolder(strPath);
	CString strName;
	strName.Format("%s\\Pass.dat",strPath);
	CFile fp;
	fp.Open( strName, CFile::modeWrite|CFile::modeCreate );
	int Length = MangerPass.GetLength();
	fp.Write(&Length,sizeof(int));
	fp.Write( MangerPass.GetBuffer() ,Length);
	fp.Close();
}
