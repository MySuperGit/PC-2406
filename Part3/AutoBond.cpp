#include "StdAfx.h"
#include "IC_Bond.h"

UINT AutoBd1(LPVOID para)
{
	DlgMainBondWnd *pp = (DlgMainBondWnd*)para;
	while (pp->m_RunFlag)
	{
		Sleep(1);
		int rt = g_Bd1Work.Step();
		if (rt == 0)
		{
			break;
		}
	}
	return 0;
}


int AutoBond(LPVOID para)
{

	DlgMainBondWnd *pp = (DlgMainBondWnd*)para;

	AfxBeginThread(AutoBd1,para);

	return 1;
}
