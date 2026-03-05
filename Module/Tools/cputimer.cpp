#include "stdafx.h"
#include "cputimer.h"
#include <WinBase.h>
//#include "someapi.h"

__int64 ASM_RDTSC()
{
	__asm
	{
		RDTSC;
	}
	
}

double GetCpuCount()
{
	__int64 itc = ASM_RDTSC();
	double  ftc = itc * 1.0;
	return(ftc);
}


static int s_init_mark = 0;
static double s_cpu_freq = 0;//cnt per us
CCpuTimer::CCpuTimer()
{
	m_bIsValid = FALSE;
	d_elapse=0;
	d_st_cnt=0;
	if(s_init_mark==0)
	{
		s_init_mark = 1;
		double st = GetCpuCount();
		Sleep(1000);
		double ed = GetCpuCount();
		s_cpu_freq = (ed-st)/1000/1000;
	}
}
CCpuTimer::~CCpuTimer()
{
}

void CCpuTimer::SetValid(BOOL bValid)
{
	m_bIsValid = bValid;
}

void  CCpuTimer::Start() 
{
	m_bIsValid = TRUE;
	d_st_cnt = GetCpuCount();
}
int  CCpuTimer::Gets()
{
	if (!m_bIsValid)
	{
		return 0;
	}
	return Getms()/1000;
}
int  CCpuTimer::Getus()
{
	if (!m_bIsValid)
	{
		return 0;
	}
	double cnt = GetCpuCount();
	double us = (cnt-d_st_cnt)/s_cpu_freq;
	return (int)us;
}

double CCpuTimer::Getms() 
{
	if (!m_bIsValid)
	{
		return 0;
	}
	double cnt = GetCpuCount();
	double ms = (cnt-d_st_cnt)/s_cpu_freq/1000;
	return ms;
}

void  CCpuTimer::SetTimer(int ms)
{
	Start();
	d_elapse = ms*1000.0;
}
void  CCpuTimer::SetUsTimer(int us)
{
	Start();
	d_elapse = us;
}
void  CCpuTimer::SetSecTimer(int s)
{
	Start();
	d_elapse = s*1000.0*1000.0;
}
int  CCpuTimer::IsArrived()
{
	if(Getus()<d_elapse)
		return 0;
	return 1;
}

void CCpuTimer::Delay(int ms)
{
	//ASSERT(ms>0);
	SetTimer(ms);
	while(!IsArrived())
	{
		;//DoEvent();
	}
}
void CCpuTimer::Delayus(int us)
{
	//ASSERT(us>0);
	SetUsTimer(us);
	while(!IsArrived())
	{
		;//DoEvent();
	}
}
