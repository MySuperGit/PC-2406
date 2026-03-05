#include "StdAfx.h"
#include "IC_Bond.h"
#include "AllWork.h"

//筛盘1工作类
CBd4Work::CBd4Work()
{
	m_step = 0;
	m_curGrp = 1;
	m_curPt  = 1;
	m_curSpNum = 1;
}

CBd4Work::~CBd4Work()
{

}

void CBd4Work::SetNextStep(int step,int ms)
{
	m_step = step;
	if (ms > 0)
	{
		m_tm.SetTimer(ms);
	}
	theApp.LogText("--08 跳线---%d-------",m_step);
}

int CBd4Work::Step()
{
	if (!m_tm.IsArrived())
	{
		return 1;
	}
	int rt = 1;

	switch (m_step)
	{
	case 0:
		{

		}
		break;

	case 9999:
		{
			rt = 0;
		}
		break;
	}

	return rt;
}



