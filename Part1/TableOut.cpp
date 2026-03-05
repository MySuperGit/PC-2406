#include "StdAfx.h"
#include "IC_Bond.h"
#include "AllWork.h"


CTableOut::CTableOut()
{
	m_step = 0;
}

CTableOut::~CTableOut()
{

}

void CTableOut::SetNextStep(int step,int ms)
{
	m_step = step;
	if (ms > 0)
	{
		m_tm.SetTimer(ms);
	}
	theApp.LogText("--09 ³ö°å---%d-------",m_step);
}


int CTableOut::Step()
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


