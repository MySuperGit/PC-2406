#include "StdAfx.h"
#include "IC_Bond.h"
#include "AllWork.h"


CBaseWork::CBaseWork()
{
	m_tm.SetTimer(1);
	m_id = 0;
	m_strName = "NULL";
}

CBaseWork::~CBaseWork()
{

}

void CBaseWork::SetNextStep(int step)
{
	m_step = step;
	strNext.Format("--%2d %s :%d",m_id,m_strName,m_step);
	g_Log.LogArray(strNext);
}

void CBaseWork::LogToMain(CString str)
{
	//if (oldStrToMain == str)
	//{
	//	return;
	//}
	//oldStrToMain = str;
	//strToMain.Format("...%d %s %s",m_id,m_strName,str);
	strToMain.Format("...%d %s",m_id,str);
	g_Log.LogShow(strToMain);
}

CBaseDbWork::CBaseDbWork()
{
	m_tm.SetTimer(1);
	m_id = 0;
	m_strName = "NULL";
}

CBaseDbWork::~CBaseDbWork()
{

}

void CBaseDbWork::SetNextStep( int step )
{
	m_step = step;
	strNext.Format("--%2d %s :%d",m_id,m_strName,m_step);
	g_Log.LogArrayBd(strNext);
}
