#include "StdAfx.h"
#include "IC_Bond.h"
#include "AllWork.h"

//筛盘1工作类
CBd3Work::CBd3Work()
{
	m_step = 0;
	m_curGrp = 1;
	m_curPt  = 1;
	m_curSpNum = 1; //从1开始计数
}

CBd3Work::~CBd3Work()
{

}

void CBd3Work::SetNextStep(int step,int ms)
{
	m_step = step;
	if (ms > 0)
	{
		m_tm.SetTimer(ms);
	}
	theApp.LogText("--07 焊片B---%d-------",m_step);
}

int CBd3Work::Step()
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



