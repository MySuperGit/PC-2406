#include "stdafx.h"
#include "someapi.h"

void DoEvent()
{
	MSG s_msg;
	if(PeekMessage(&s_msg, NULL, 0, 0,PM_NOREMOVE))
	{
		if (GetMessage(&s_msg, NULL, 0, 0))
		{
			TranslateMessage(&s_msg);
			DispatchMessage(&s_msg);
		}
	}
	
}

