#include "StdAfx.h"
#include "IC_Bond.h"
#include "AllWork.h"

//筛盘1工作类
CBd1Work::CBd1Work()
{
	m_step = 0;
	m_curGrp = 1;
	m_curPt  = 1;
	m_curSpNum = 1;

	m_bSpTableReady = FALSE;
	m_bBdReady = FALSE;
}

CBd1Work::~CBd1Work()
{

}

void CBd1Work::SetNextStep(int step,int ms)
{
	m_step = step;
	if (ms > 0)
	{
		m_tm.SetTimer(ms);
	}
	theApp.LogText("--03 焊片A---%d-------",m_step);
}

int CBd1Work::Step()
{
	if (!m_tm.IsArrived())
	{
		return 1;
	}
	int rt = 1;

	switch (m_step)
	{
	case 0:		//筛盘1上料
		{
			if (m_bSpTableReady) //晒盘台有料
			{
				SetNextStep(1000);
				break;
			}
			if (m_curSpNum > 3)
			{
				if (IDOK == theApp.AfxMsgDlg("更换筛盘"))
				{
					SetNextStep(50);
					break;					
				}
				else
				{
					SetNextStep(9999);
					break;
				}
				break;
			}	

			SetNextStep(50);
		}
		break;

	case 50:
		{
			d_run.pOutBit_32[ID_OUT_SP_PUSH_SYL11]->Off();	
			d_run.pOutBit_32[ID_OUT_SP_LOCATION_SYL1]->Off();
			d_run.pOutBit_32[ID_OUT_SP_FIX_SYL1]->Off();
			d_run.pOutBit_32[ID_OUT_SP_PUSH_SYL12]->Off();
			SetNextStep(100,1000);
		}
		break;

	case 100:		//晒盘1Z到送料位
		{
			int bottom = g_MachDat.GetPara(ID_MACH_SP1_BOTTOM_LAYER);
			int dist = g_MachDat.GetPara(ID_MACH_SP1_LAYER_DIST);
			int posz = bottom + dist*(m_curSpNum-1);
			d_run.pMtrSpZ1->MoveAbs(posz);
			theApp.LogText("晒盘Z到送料位：%d,最底层：%d,层间距:%d,当前层数:%d",posz,bottom,dist,m_curSpNum);
			SetNextStep(200);
		}
		break;

	case 200:		//晒盘1X到送料位
		{
			if (d_run.pMtrSpZ1->IsMoving())
			{
				break;
			}		
			int posx = g_MachDat.GetPara(ID_MACH_SP1_PICK_X);
			d_run.pMtrSpX1->MoveAbs(posx);
			SetNextStep(250);
		}
		break;

	case 250: //晒盘Y到取料位
		{
			if (d_run.pMtrSpX1->IsMoving())
			{
				break;
			}
			int posy = g_MachDat.GetPara(ID_MACH_SP1_PICK_Y);
			d_run.pMtrSpY1->MoveAbs(posy);
			SetNextStep(300);
		}
		break;
		

	case 300:	//开前推气缸1
		{
			if (d_run.pMtrSpY1->IsMoving())
			{
				break;
			}
			d_run.pOutBit_32[ID_OUT_SP_PUSH_SYL11]->On();		
		
			SetNextStep(350,1000);
		}
		break;	
		
	case 350: //Y到取料位1
		{
			int posy = g_MachDat.GetPara(ID_MACH_SP1_SEND_Y1);
			d_run.pMtrSpY1->MoveAbs(posy);
			SetNextStep(400);
		}
		break;


	case 400: //关闭前推气缸1，打开前推气缸2
		{
			if (d_run.pMtrSpY1->IsMoving())
			{
				break;
			}
			d_run.pOutBit_32[ID_OUT_SP_PUSH_SYL11]->Off();
			d_run.pOutBit_32[ID_OUT_SP_PUSH_SYL12]->On();
	
			int delay = 1000;
			SetNextStep(500,delay);		
		}
		break;

	case 500:	//晒盘Y到送料位2
		{
			int posy = g_MachDat.GetPara(ID_MACH_SP1_SEND_Y2);
			d_run.pMtrSpY1->MoveAbs(posy);
			SetNextStep(600);	
		}
		break;

	case 600: //打开固定气缸
		{
			if (d_run.pMtrSpY1->IsMoving())
			{
				break;
			}
			d_run.pOutBit_32[ID_OUT_SP_FIX_SYL1]->On();
			
			SetNextStep(700,1000);
		}

	case 700:	//关闭退料气缸2
		{
			d_run.pOutBit_32[ID_OUT_SP_PUSH_SYL12]->Off();
			SetNextStep(800,1000);

		}
		break;

	case  800: //筛盘上料完成 -- 晒盘台1有料
		{	
			m_bSpTableReady = TRUE;
			m_curGrp = 1;
			m_curPt  = 1;
			m_curSpNum++;
			if (gDlgMainBondWnd->m_bSigleSp1Input)
			{
				SetNextStep(9999);
				break;
			}
		
		}
		break;

//开始点胶
	case 1000:
		{
			//if (m_bBdReady) //点胶已完成
			//{
			//	theApp.LogText("点胶已完成,退出");
			//	SetNextStep(9999);
			//	break;
			//}
			SetNextStep(1100);
		}
		break;

	case 1100: //贴合Z1到准备位
		{
			int pos = g_MachDat.GetPara(ID_MACH_BD1_BD_READY_Z);
			d_run.pMtrPkDieZ1->MoveAbs(pos);
			SetNextStep(1200);
		}
		break;

	case 1200: //到贴合编程位
		{
			if (d_run.pMtrPkDieZ1->IsMoving())
			{
				break;
			}
			if (m_curPt > g_ProgData.GetPosTotal() ||
				m_curGrp > g_ProgData.GetGroupTotal())
			{			
				if (gDlgMainBondWnd->m_bCoutZjBd1) //连续粘胶贴合
				{
					m_curGrp = 1;
					m_curPt = 1;
					SetNextStep(1250);		
					break;
				}
				theApp.LogText("贴装已完成,组群= %d，点位 = %d",m_curGrp,m_curPt);
				SetNextStep(9999);
				break;
			}
			SetNextStep(1250);		
		}
		break;

	case 1250:
		{
			int posx,posy;
			g_ProgData.GetPos(m_curGrp,m_curPt,posx,posy);
			d_run.pMtrSpX1->MoveAbs(posx);
			d_run.pMtrPkDieY1->MoveAbs(posy);

			SetNextStep(1300);
		}
		break;

	case 1300: //Z到取料高度
		{
			if (d_run.pMtrSpX1->IsMoving())
			{
				break;
			}
			if (d_run.pMtrPkDieY2->IsMoving())
			{
				break;
			}

			int pos = g_MachDat.GetPara(ID_MACH_BD1_PICK_Z);
			d_run.pMtrPkDieZ1->MoveAbs(pos);

			SetNextStep(1400);
		}
		break;

	case 1400: //取料延时
		{
			if (d_run.pMtrPkDieZ1->IsMoving())
			{
				break;
			}
			int delay = 1000;
			SetNextStep(1500,delay);
		}
		break;

	case 1500: //Z到准备高度
		{
			int pos = g_MachDat.GetPara(ID_MACH_BD1_BD_READY_Z);
			d_run.pMtrPkDieZ1->MoveAbs(pos);
			SetNextStep(1550);
		}
		break;

	case 1550: //等Z停止
		{
			if (d_run.pMtrPkDieZ1->IsMoving())
			{
				break;
			}
			SetNextStep(1600);
		}

	case 1600: //等粘完胶后过去贴
		{			
			if (gDlgMainBondWnd->m_bStop)
			{
				SetNextStep(9999);
				break;
			}
			//单步贴合和连续只贴合，直接过去贴
			if (gDlgMainBondWnd->m_bSigleBd1 || gDlgMainBondWnd->m_bCoutBd1) 
			{
				SetNextStep(1650);
			}

			//单步贴合粘胶，要等粘完胶再过去贴
			if (gDlgMainBondWnd->m_bSingleBdEp1 )
			{
				if (g_Zj1Work.m_bEpReady1 || g_Zj1Work.m_bEpReady2)
				{
					SetNextStep(1650);
				}	
			}
			if (gDlgMainBondWnd->m_bCoutZjBd1)
			{
				if (g_Zj1Work.m_bEpReady1)
				{
					SetNextStep(1650);
				}	
			}
	
		}
		break;

	case  1650:	//Y到贴合位
		{
			int pos = g_MachDat.GetPara(ID_MACH_BD1_BD_Y);
			d_run.pMtrPkDieY1->MoveAbs(pos);
			SetNextStep(1700);
		}

	case 1700: //Z到贴合高度
		{
			if (d_run.pMtrPkDieY1->IsMoving())
			{
				break;
			}
			int pos = g_MachDat.GetPara(ID_MACH_BD1_BD_Z);
			d_run.pMtrPkDieZ1->MoveAbs(pos);
			SetNextStep(1800);
		}
		break;

	case 1800: //贴合延时
		{
			if (d_run.pMtrPkDieZ1->IsMoving())
			{
				break;
			}
			int delay = 1000;
			SetNextStep(1900,delay);
		}
		break;

	case 1900: //Z到准备高度
		{
			int pos = g_MachDat.GetPara(ID_MACH_BD1_BD_READY_Z);
			d_run.pMtrPkDieZ1->MoveAbs(pos);
			SetNextStep(2000);
		}
		break;

	case 2000: //贴合完成
		{
			if (d_run.pMtrPkDieZ1->IsMoving())
			{
				break;
			}
			m_bBdReady = TRUE;
			m_curPt++;
			SetNextStep(2100);
		}

	case 2100: //Y去下一个点的位置
		{
			if (m_curPt > g_ProgData.GetPosTotal())
			{
				m_curGrp++;
				m_curPt = 1;
				if (m_curGrp > g_ProgData.GetGroupTotal())
				{
					if (gDlgMainBondWnd->m_bCoutZjBd1)
					{
						m_curGrp = 1;
						m_curPt = 1;
						SetNextStep(2150);
						break;
					}
					d_run.pMtrPkDieY1->MoveAbs(0);
					theApp.LogText("贴装已完成,组群= %d，点位 = %d",m_curGrp,m_curPt);
					SetNextStep(9999);
					break;
				}
			}
			SetNextStep(2150);
		}
		break;

	case 2150:
		{
			int posx,posy;
			g_ProgData.GetPos(m_curGrp,m_curPt,posx,posy);
			d_run.pMtrPkDieY1->MoveAbs(posy);

			if (gDlgMainBondWnd->m_bCoutZjBd1)
			{
				g_Zj1Work.m_bEpReady1 = FALSE; //需要重新点胶
			}

			SetNextStep(2200);

		}
		break;

	case 2200: //如果是单步就贴合停了
		{
			if (d_run.pMtrPkDieY1->IsMoving())
			{
				break;
			}
			SetNextStep(2300);
		}
		break;

	case 2300:
		{
			//单步贴合 和单步粘胶贴合，都退出
			if (gDlgMainBondWnd->m_bSigleBd1 || gDlgMainBondWnd->m_bSingleBdEp1) 
			{
				SetNextStep(9999);
				break;				
			}
			if (gDlgMainBondWnd->m_bCoutBd1 || gDlgMainBondWnd->m_bCoutZjBd1) //连续贴合
			{
				SetNextStep(1000);
				break;		
			}
		}
		break;


//筛盘出料动作
	case 7000: //关闭定位气缸
		{
			if (!m_bSpTableReady) //晒盘台没料了，不用出料
			{
				SetNextStep(9999);
				break;
			}
			d_run.pOutBit_32[ID_OUT_SP_LOCATION_SYL1]->Off();
			SetNextStep(7100);
		}
		break;

	case 7100:	//晒盘1Z到送料位
		{
			int bottom = g_MachDat.GetPara(ID_MACH_SP1_BOTTOM_LAYER);
			int dist = g_MachDat.GetPara(ID_MACH_SP1_LAYER_DIST);
			int posz = bottom + dist*(m_curSpNum-1);
			d_run.pMtrSpZ1->MoveAbs(posz);
			theApp.LogText("晒盘Z到送料位：%d,最底层：%d,层间距:%d,当前层数:%d",posz,bottom,dist,m_curSpNum);
			SetNextStep(7200);
		}
		break;

	case 7200:	//晒盘1X到送料位
		{
			if (d_run.pMtrSpZ1->IsMoving())
			{
				break;
			}
			int posx = g_MachDat.GetPara(ID_MACH_SP1_PICK_X);
			d_run.pMtrSpX1->MoveAbs(posx);
			SetNextStep(7300);
		}
		break;

	case 7300:	//晒盘Y到送料位2
		{
			if (d_run.pMtrSpX1->IsMoving())
			{
				break;
			}
			int posy = g_MachDat.GetPara(ID_MACH_SP1_SEND_Y2);
			d_run.pMtrSpY1->MoveAbs(posy);
			SetNextStep(7400,1000);
		}
		break;

	case 7400: //关闭固定气缸
		{
			if (d_run.pMtrSpY1->IsMoving())
			{
				break;
			}
			d_run.pOutBit_32[ID_OUT_SP_FIX_SYL1]->Off();
			SetNextStep(7500,1000);
		}
		break;

	case 7500: //打开退料气缸2
		{
			d_run.pOutBit_32[ID_OUT_SP_PUSH_SYL12]->On();
			SetNextStep(7600,1000);
		}
		break;

	case 7600:	//Y到取料位1
		{
			int posy = g_MachDat.GetPara(ID_MACH_SP1_SEND_Y1);
			d_run.pMtrSpY1->MoveAbs(posy);
			SetNextStep(7700);
		}
		break;

	case 7700:	//打开退料气缸1，关闭退料气缸2
		{
			if (d_run.pMtrSpY1->IsMoving())
			{
				break;
			}
			d_run.pOutBit_32[ID_OUT_SP_PUSH_SYL11]->On();
			d_run.pOutBit_32[ID_OUT_SP_PUSH_SYL12]->Off();
	
			SetNextStep(7800,1000);
		}
		break;

	case 7800:	//晒盘Y到取料位
		{
			int posy = g_MachDat.GetPara(ID_MACH_SP1_PICK_Y);
			d_run.pMtrSpY1->MoveAbs(posy);
			SetNextStep(7900);
		}
		break;

	case 7900: //关闭前推气缸1
		{
			if (d_run.pMtrSpY1->IsMoving())
			{
				break;
			}
			d_run.pOutBit_32[ID_OUT_SP_PUSH_SYL11]->Off();
			SetNextStep(8000,1000);
		}
		break;

	case 8000: //筛盘下料完成
		{
			m_curSpNum++;
			if (m_curSpNum > 3)
			{
				m_curSpNum = 1;
			}
			m_bSpTableReady = FALSE;

			if (gDlgMainBondWnd->m_bSigleSp1Output)
			{
				SetNextStep(9999);
				break;
			}
		}

	case 9999:
		{
			rt = 0;
		}
		break;
	}

	return rt;
}
	


