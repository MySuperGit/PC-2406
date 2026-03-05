#include "StdAfx.h"
#include "IC_Bond.h"
#include "AllWork.h"


CTabIn::CTabIn()
{
	m_step = 0;

}

CTabIn::~CTabIn()
{

}

void CTabIn::SetNextStep(int step,int ms)
{
	m_step = step;
	if (ms > 0)
	{
		m_tm.SetTimer(ms);
	}
	theApp.LogText("--01 进板---%d-------",m_step);
}


int CTabIn::Step()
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
			SetNextStep(50);
		}
		break;

	case 50: //上料台有料就不上料
		{
			if (gDlgMainBondWnd->m_bStop)
			{
				SetNextStep(9999);
				break;
			}
			if (gDlgMainBondWnd->m_bTabReady1)
			{
				break;
			}
			SetNextStep(100);
		}
		break;

	case 100: //X到上料位
		{
			if (gDlgMainBondWnd->m_bStop)
			{
				SetNextStep(9999);
				break;
			}
			if (gDlgMainBondWnd->m_bTabXIsBusy) //X电机在忙，等待
			{
				break;
			}
			gDlgMainBondWnd->m_bTabXIsBusy = TRUE;
			int pos = g_MachDat.GetPara(ID_MACH_SENDIN_X);
			d_run.pMtrPickX->MoveAbs(pos);
			SetNextStep(200);
		}
		break;

	case 200: //Z到顶料位
		{
			if (d_run.pMtrPickX->IsMoving())
			{
				break;
			}
			gDlgMainBondWnd->m_bTabXIsBusy = FALSE;
			int pos = g_MachDat.GetPara(ID_MACH_INPUT_TO_TOP_POS);
			d_run.pMtrPickZ->MoveAbs(pos);
			SetNextStep(300);	
		}
		break;

	case 300: //松气缸
		{
			if (d_run.pMtrPickZ->IsMoving())
			{
				break;
			}		
			d_run.pOutBit_32[ID_OUT_PLACE_LOCATION_SYL]->Off();
			int delay = 1000;
			SetNextStep(400,delay);
		}
		break;

	case 400: //Z到上料位
		{
			int pos = g_MachDat.GetPara(ID_MACH_INPUT_TOP_LAYER_POS);
			d_run.pMtrPickZ->MoveAbs(pos);
			SetNextStep(500);
		}
		break;

	case 500: //固定气缸
		{
			if (d_run.pMtrPickZ->IsMoving())
			{
				break;
			}	
			d_run.pOutBit_32[ID_OUT_PLACE_LOCATION_SYL]->On();
			int delay = 1000;
			SetNextStep(750,delay);
		}
		break;

	case 750: //平台一有料，就等
		{
			if (gDlgMainBondWnd->m_bStop)
			{
				SetNextStep(9999);
				break;
			}
			if (gDlgMainBondWnd->m_bTabReady1)
			{
				break;
			}
			SetNextStep(800);
		}
		break;

	case 800: //X到出料位
		{
			if (gDlgMainBondWnd->m_bStop)
			{
				SetNextStep(9999);
				break;
			}
			if (gDlgMainBondWnd->m_bTabXIsBusy ||
				gDlgMainBondWnd->m_bTabX1IsBusy ||
				gDlgMainBondWnd->m_bTabX2IsBusy ||
				gDlgMainBondWnd->m_bTabX3IsBusy ||
				gDlgMainBondWnd->m_bTabX4IsBusy) //X电机在忙，等待
			{
				break;
			}
			gDlgMainBondWnd->m_bTabXIsBusy = TRUE;
			gDlgMainBondWnd->m_bTabX1IsBusy = TRUE;
			gDlgMainBondWnd->m_bTabX2IsBusy = TRUE;
			gDlgMainBondWnd->m_bTabX3IsBusy = TRUE;
			gDlgMainBondWnd->m_bTabX4IsBusy = TRUE;
			int pos = g_MachDat.GetPara(ID_MACH_SENDIN_X_OUT);
			int pos1 = g_MachDat.GetPara(ID_MACH_SENDIN_X1_OUT);
			int pos2 = g_MachDat.GetPara(ID_MACH_SENDIN_X2_OUT);
			int pos3 = g_MachDat.GetPara(ID_MACH_SENDIN_X3_OUT);
			int pos4 = g_MachDat.GetPara(ID_MACH_SENDIN_X4_OUT);
			d_run.pMtrSendX4->MoveAbs(pos4);
			d_run.pMtrSendX3->MoveAbs(pos3);
			d_run.pMtrSendX2->MoveAbs(pos2);
			d_run.pMtrSendX1->MoveAbs(pos1);
			d_run.pMtrPickX->MoveAbs(pos);
			SetNextStep(900);
		}
		break;

	case 900:
		{
			if (d_run.pMtrPickX->IsMoving() || d_run.pMtrSendX1->IsMoving() || d_run.pMtrSendX2->IsMoving() ||
				d_run.pMtrSendX3->IsMoving() || d_run.pMtrSendX4->IsMoving())
			{
				break;
			}
			gDlgMainBondWnd->m_bTabXIsBusy = FALSE;
			gDlgMainBondWnd->m_bTabX1IsBusy = FALSE;
			gDlgMainBondWnd->m_bTabX2IsBusy = FALSE;
			gDlgMainBondWnd->m_bTabX3IsBusy = FALSE;
			gDlgMainBondWnd->m_bTabX4IsBusy = FALSE;
			SetNextStep(1000);
		}
		break;

	case 1000://Z到下料位
		{
			int pos = g_MachDat.GetPara(ID_MACH_INPUT_BOTTOM_LAYER_POS);
			d_run.pMtrPickZ->MoveAbs(pos);
			SetNextStep(700);
		}
		break;

	case 1100: //
		{
			if (d_run.pMtrPickZ->IsMoving())
			{
				break;
			}	
			SetNextStep(1200);
		}
		break;

	case 1200: //上料完成
		{
			gDlgMainBondWnd->m_bTabReady = FALSE;
			gDlgMainBondWnd->m_bTabReady1 = TRUE;
			SetNextStep(1300);	
		}
		break;		

	case 1300:
		{
			if (gDlgMainBondWnd->m_bSingleInput)
			{
				SetNextStep(9999);
				break;
			}
			SetNextStep(0);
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
	

