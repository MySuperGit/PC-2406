// DlgMainUiBond.cpp : implementation file
//

#include "stdafx.h"
#include "ic_bond.h"
#include "DlgMainUiBond.h"
#include "DialogKeybd.h"
#include "DialogKeybdt.h"
#include "math.h"
#include "Takescreen.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// DlgMainUiBond dialog


void DlgMainUiBond::DoRecSocketData(LPSTR pBuf, LPVOID para)
{
	//g_UserMsgBox.ShowUserMsgBox(_T("网络: 进入成功!"));

	if (!g_bCnntAppUseSocket) return;// 非网络模式，只接受不处理

	DlgMainUiBond* dlg = (DlgMainUiBond*)para;
	if (NULL == pBuf && g_AllFlag.m_bExit)
	{
		return;
	}
	int nHeadLen = sizeof(HEAD_INFO) - 1;
	CString strMsg, str;
	strMsg.Format(_T("%s"), pBuf);
	if (strMsg.GetLength() < nHeadLen)
	{
		return;
	}

	str = strMsg.Left(nHeadLen);
	if (str != HEAD_INFO)
	{
		return;
	}

	// 去掉包头
	strMsg = strMsg.Right(strMsg.GetLength() - nHeadLen);

	int nPos = strMsg.Find(',');
	if (nPos < 1)
	{
		return;
	}
	int nIndex = _ttoi(strMsg.Left(nPos));
	int nValue = _ttoi(strMsg.Right(strMsg.GetLength() - nPos - 1));

	switch (nIndex)
	{
	case  SOCKET_DB2_OUT_CLAW:			// Part1->Part3 出料过程中
		g_AllFlag.m_bPart1ClawReady		= nValue;
		break;
	case SOCKET_EPTAB_IN_SAFE_POS:		// Part3点胶台在上料位, 1上料位，0其他位置
		g_AllFlag.m_bPart2TabInPosReady = nValue;
		break;
	case SOCKET_BDTAB2_READY:			// 点胶台有料状态, 0无料，1有料 004
		//g_AllFlag.m_bEpTabReady			= nValue;
		break;
	case SOCKET_BDTAB2_OUT_CLAW_OK:		// 接收到Part1有料信号，直接去上料
		g_AllFlag.m_bPart1DnOk			= nValue;
		// 同步
		//::SendMessage(dlg->GetSafeHwnd(), WM_USER_NOTIFY_MAIN, DO_RECEIVE_STRIP, 1);
		//gDlgMainBondWnd->PostMessage(WM_USER_SENDX2_MOVE, nValue, 0);
		break;
	case SOCKET_ACK:
		g_MySocket.SetAckStatus(nValue, TRUE);
		break;
	default:
		break;
	}
}

UINT ThreadReadData(LPVOID para)
{
	DlgMainUiBond* pDlgMainUiBond = (DlgMainUiBond*)para;
	Sleep(1000);
	while (1)
	{
		if (g_AllFlag.m_bExit) break;

		if (!g_bCnntAppUseSocket)
		{
			static BOOL bRx = FALSE;// 接收1号机下料信号
			if (d_run.pInBit[IN_RX_PART2]->Get())// 接收2号机下料开始信号
			{
				bRx = TRUE;
			}
			else// 接收2号机下料结束信号
			{
				if (bRx)
				{
					bRx = FALSE;
					//pDlgMainUiBond->DoRXPart2PutOutFinished();
				}
			}
		}
		else
		{
			//g_MySocket.DoSendMsg(SOCKET_EPTAB_RUN_FLAG, g_AllFlag.m_bRunFlag);// Part3运行标志---发送给机台2
			if (d_run.pInBit[IN_SJ_TAB_READY]->Get())
			{
				g_MySocket.DoSendMsg(SOCKET_BDTAB2_READY, 1);
			}
			else
			{
				g_MySocket.DoSendMsg(SOCKET_BDTAB2_READY, 0);
			}
			//g_MySocket.DoSendMsg(SOCKET_BDTAB2_PK_CLAW_READY, g_AllFlag.m_bSendClawReady_A);
		}

	
		////停止状态下，发送安全位置给part2
		//if (!g_AllFlag.m_bRunFlag || g_AllFlag.m_bStop)
		//{ 
		//	int nVal = 0;
		//	/*if (d_run.pMtrWHX_B->GetEncPos() < g_MachDat.GetPageXPara(MACH_BDTAB_PREP_OUTPUT_X,1) + 100)
		//	{
		//		nVal = 1;
		//	}
		//	else
		//	{
		//		nVal = 0;
		//	}
		//	g_MySocket.DoSendMsg(SOCKET_EPTAB_IN_SAFE_POS, nVal);*/
		//	nVal = 0;
		//	if (abs(d_run.pMtrEpTabX->GetEncPos() - g_MachDat.GetPara(MACH_EPTAB_INPUT_X)) < 100 && abs(d_run.pMtrEpTabY->GetEncPos() - g_MachDat.GetPara(MACH_EPTAB_INPUT_Y)) < 100)
		//	{
		//		if (!d_run.pInBit[IN_SJ_TAB_READY]->Get())
		//		{
		//			nVal = 1;
		//		}
		//	}
		//	
		//	if (!g_bCnntAppUseSocket)
		//	{
		//		if (nVal == 1)
		//		{
		//			d_run.pOutBit[OUT_TX_PART2]->On();//输出到2号机——3号机开始上料
		//		}
		//		else
		//		{
		//			d_run.pOutBit[OUT_TX_PART2]->Off();//输出到2号机——3号机结束上料
		//		}
		//	}
		//	else
		//	{
		//		g_MySocket.DoSendMsg(SOCKET_EPTAB_IN_SAFE_POS, nVal);// 机台3在上料位置---发送给机台2
		//	}
		//}
		

		Sleep(100);
	}
	return 0;
}

UINT ThreadTrigCam(LPVOID para)
{
	Sleep(5000);
	while (1)
	{
		if (g_AllFlag.m_bExit)
		{
			break;
		}
		if (!g_AllFlag.m_bRunFlag)
		{
			for (int i=0;i<eCCD_END;i++)
			{
				//g_Ins.SoftTrig((eCCDName)i);
			}
		}
		Sleep(50);
	}
	return 0;
}

UINT ThreadTrigKey(LPVOID para)
{
	DlgMainUiBond* pDlgMainUiBond = (DlgMainUiBond*)para;

	DWORD dwTimeCount[INBIT_INDEX_END] = { 0 };
	int nGet[INBIT_INDEX_END] = { 0 };
	int nKeyID = 0;

	Sleep(15000);
	while (TRUE)
	{
		if (g_AllFlag.m_bExit)
		{
			break;
		}
		if (!d_run.IsAllMtrHomeOK() || g_bOffLineWork)
		{
			Sleep(50);
			continue;
		}

		// 软件启动
		nKeyID = IN_AUTO_START_KEY;
		if (d_run.pInBit[nKeyID]->Get())
		{
			if (nGet[nKeyID] == 0)
			{
				nGet[nKeyID] = 1;
				dwTimeCount[nKeyID] = 0;
			}
			else
			{
				dwTimeCount[nKeyID]++;
			}
		}
		else
		{
			nGet[nKeyID] = 0;
			dwTimeCount[nKeyID] = 0;
		}

		// 软件停止键
		nKeyID = IN_AUTO_STOP_KEY;
		if (d_run.pInBit[nKeyID]->Get())
		{
			if (nGet[nKeyID] == 0)
			{
				nGet[nKeyID] = 1;
				dwTimeCount[nKeyID] = 0;
			}
			else
			{
				dwTimeCount[nKeyID]++;
			}
		}
		else
		{
			nGet[nKeyID] = 0;
			dwTimeCount[nKeyID] = 0;
		}


		if (dwTimeCount[IN_AUTO_START_KEY] == 2)// 软件启动
		{
			if ( !g_AllFlag.m_bRunFlag)
			{
				if (pDlgMainUiBond && !g_UserMsgBox.GetUserMsgFlag())
				{
					if (gDlgMainBondWnd)
					{
						gDlgMainBondWnd->SwitchWnd(0);// 先回主界面
					}
					pDlgMainUiBond->OnBtnStart();
				}
			}
		}
		else if (dwTimeCount[IN_AUTO_STOP_KEY] == 2)// 软件停止键
		{
			if (pDlgMainUiBond && !g_UserMsgBox.GetUserMsgFlag())
			{
				pDlgMainUiBond->OnBtnStop();
			}
		}
		else
		{
			//...
		}
		Sleep(50);
	}
	return 0;
}

// 状态检测
UINT ThreadRcSns(LPVOID para)
{
	Sleep(1000);
	BOOL bMove = FALSE;
	CCpuTimer m_ctmTemp;
	while (1)
	{
		if (g_AllFlag.m_bExit) break; // 退出

		// 炉子运行中，出炉卡料
		if (/*g_AllFlag.m_bRunFlag && */g_AllFlag.m_bOvenRunFlag) {
			if (d_run.pMtrOvenOutClaw->IsMoving() && d_run.pInBit[IN_RMAG_PUSH_READY]->Get()) {

				d_run.pMtrOvenOutClaw->StopMove();
				d_run.pOutBit[OUT_OVEN_OUT_VAC]->Off(); // 气缸复位并停止出炉X轴

				bMove = FALSE;
				g_AllFlag.m_bStop = TRUE; // 停机/停炉
				g_AllFlag.m_bOvenStop = TRUE;

				if (!g_UserMsgBox.GetUserMsgFlag())
				{
					g_UserMsgBox.ShowUserMsgBox("出炉卡料，停机/停炉处理！\n 确定后“出炉X轴”自动归零!", OK_CAN_YEW);
					g_AllFlag.m_bOvenStop = TRUE;
				}
				else
				{
					g_Log.LogShow("出炉卡料，停机处理！\n 确定后“出炉X轴”自动归零!");
					g_AllFlag.m_bOvenStop = TRUE;

				}
				d_run.pMtrOvenOutClaw->HomeZero();

			}
		}
		else
		{
			if (bMove)
			{
				d_run.pMtrOvenOutClaw->StopMove();
				bMove = FALSE;
			}
		}

		if (g_AllFlag.m_bRunFlag && d_run.IsAllMtrHomeOK())// 马达复位后，切程序在运行状态下开始滚料
		{
			if (!d_run.pMtrCilpR->IsMoving() && !d_run.pInBit[IN_CLIP_SEND_READY]->Get())
			{

				d_run.pMtrCilpR->HomeZero();
				m_ctmTemp.Start();
				d_run.pMtrCilpR->MoveAbs((d_run.pMtrCilpR->GetLimitP()) / 2);
				bMove = TRUE;

				while (d_run.pMtrCilpR->IsMoving())
				{
					if (d_run.pInBit[IN_CLIP_SEND_READY]->Get())// 看到信号结束
					{
						bMove = FALSE;
						d_run.pMtrCilpR->StopMove();
						break;
					}

					if (m_ctmTemp.Getms() > 3000/*g_MachDat.GetPara(MACH_CCD_FREQ_DELAY)*/)// 跳线圏带超时，
					{
						d_run.pMtrCilpR->StopMove();
						bMove = FALSE;
						g_AllFlag.m_bStop = TRUE;
						if (!g_UserMsgBox.GetUserMsgFlag())
						{
							g_UserMsgBox.ShowUserMsgBox("送跳线料带圏卡料, 程序运动暂停！", OK_RED);
						}
						else
						{
							g_Log.LogShow("送跳线料带圏卡料, 程序运动暂停！");
						}
					}
					Sleep(50);
				}// end while (d_run.pMtrCilpR->IsMoving())
			}
		}
		else
		{
			if (bMove)
			{
				d_run.pMtrCilpR->StopMove();
				bMove = FALSE;
			}
		}
		Sleep(10);
	}// end while(1)
	return 0;
}


enum eBtnStartThrID
{
	BtnStartThrID,
	BTN_DBSig_THRID,
	BtnSingleDnPk_THRID,
	BtnSingleDnSj_THRID,
	BtnSginleSjtabOut_THRID,
	BtnSingleBdtabInput_THRID,
	BtnSingleBdtabOutput_THRID,
	BtnSingleBdtab2Input_THRID,
	BtnSingleDnSjInspect_THRID,
	BtnWfSrch_THRID,
	BtnWfSrchStart_THRID,
	BtnNextWf_THRID,
	BtnWfSrchTest_THRID,
	BtnDieBdStep_THRID,
	BtnDieBdStep_THRID_B,
	BtnDieBdAuto_THRID,
	BtnEpTabInput_THRID,
	BtnEpTabOutput_THRID,
	BtnSingleEp_THRID,
	BtnEpAuto_THRID,
	BtnDieBdAuto_THRID_B,// B#连续固晶
	BtnSingleDnEpInspect_THRID,
	BtnSignleStepBdRc_THRID,
	BtnContBdRc_THRID,

	BtnEndThrID
};

UINT ThreadStartSingle(LPVOID para)
{
	DlgMainUiBond *pDlgMainUiBond = (DlgMainUiBond *)para;
	if (pDlgMainUiBond!=NULL)
	{
		switch (pDlgMainUiBond->m_iSingleBtn)
		{
		case BtnSingleDnEpInspect_THRID:
			pDlgMainUiBond->BtnSingleDnEpInspect();
			break;
		case BtnSignleStepBdRc_THRID:
			pDlgMainUiBond->BtnSignleStepBdRc();
			break;
		case BtnContBdRc_THRID:
			pDlgMainUiBond->BtnContBdRc();
			break;
		case BtnEpAuto_THRID:
			pDlgMainUiBond->BtnEpAuto();
			break;
		case BtnSingleEp_THRID:
			pDlgMainUiBond->BtnSingleEp();
			break;
		case BtnEpTabOutput_THRID:
			pDlgMainUiBond->BtnEpTabOutput();
			break;
		case BtnEpTabInput_THRID:
			pDlgMainUiBond->BtnEpTabInput();
			break;
		case BtnDieBdAuto_THRID:
			pDlgMainUiBond->BtnDieBdAuto();
			break;
		case BtnDieBdAuto_THRID_B:
			pDlgMainUiBond->BtnDieBdAuto_B();
			break;
		case BtnDieBdStep_THRID:
			pDlgMainUiBond->BtnDieBdStep();
			break;
		case BtnDieBdStep_THRID_B:
			pDlgMainUiBond->BtnDieBdStep_B();
			break;
		case BtnWfSrchTest_THRID:
			pDlgMainUiBond->BtnWfSrchTest();
			break;
		case BtnNextWf_THRID:
			pDlgMainUiBond->BtnNextWf();
			break;
		case BTN_DBSig_THRID:
			pDlgMainUiBond->DieBdSig();
			break;
		case BtnSingleDnPk_THRID:
			pDlgMainUiBond->BtnSingleDnPk();
			break;
		case BtnSingleDnSj_THRID:
			pDlgMainUiBond->BtnSingleDnSj();
			break;
		case BtnSginleSjtabOut_THRID:
			pDlgMainUiBond->BtnSginleSjtabOut();
			break;
		case BtnSingleBdtabInput_THRID:
			pDlgMainUiBond->BtnSingleBdtabInput();
			break;
		case BtnSingleBdtabOutput_THRID:
			pDlgMainUiBond->BtnSingleBdtabOutput();
			break;
		case BtnSingleBdtab2Input_THRID:
			pDlgMainUiBond->BtnSingleBdtab2Input();
			break;
		case BtnSingleDnSjInspect_THRID:
			pDlgMainUiBond->BtnSingleDnSjInspect();
			break;
		case BtnWfSrch_THRID:
			pDlgMainUiBond->BtnWfSrch();
			break;
		case BtnWfSrchStart_THRID:
			pDlgMainUiBond->BtnWfSrchStart();
			break;
		default:
			break;
		}
	}
	return 0;
}


DlgMainUiBond::DlgMainUiBond(CWnd* pParent /*=NULL*/)
	: CDialogBasEx(DlgMainUiBond::IDD, pParent)
{
	//{{AFX_DATA_INIT(DlgMainUiBond)
	//}}AFX_DATA_INIT
	m_iMaxBtn = 0;
	m_iEpCenterSel = 0;


}

DlgMainUiBond::~DlgMainUiBond()
{
	if (m_pAllBtn)
	{
		delete [] m_pAllBtn;
		m_pAllBtn = NULL;
	}

	for (size_t i = 0; i < m_pVecOvenBtn.size(); i++)
	{
		if (m_pVecOvenBtn[i]!=NULL)
			delete m_pVecOvenBtn[i];
	}

	if (m_pAllChkSns)
	{
		delete [] m_pAllChkSns;
		m_pAllChkSns = NULL;
	}
	if (m_pAllChk)
	{
		delete[] m_pAllChk;
		m_pAllChk = NULL;
	}
}


void DlgMainUiBond::DoDataExchange(CDataExchange* pDX)
{
	CDialogBasEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST_LOG, m_listboxLog);

	//{{AFX_DATA_MAP(DlgMainUiBond)
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(DlgMainUiBond, CDialogBasEx)
	//{{AFX_MSG_MAP(DlgMainUiBond)
	ON_WM_SIZE()
	ON_WM_SHOWWINDOW()
	ON_WM_TIMER()
	//}}AFX_MSG_MAP
	ON_MESSAGE(WM_USER_NOTIFY_MAIN,OnUserNotifyMain)
	ON_MESSAGE(WM_USER_END_EDIT,&DlgMainUiBond::OnEndEdit)

	ON_BN_CLICKED(IDC_BTN_START, OnBtnStart)
	ON_BN_CLICKED(IDC_BTN_STOP, OnBtnStop)
	ON_BN_CLICKED(IDC_CHECK_DEMO, &DlgMainUiBond::OnBnClickedCheckDemo)
	ON_BN_CLICKED(IDC_CHK_LASTONE, &DlgMainUiBond::OnBnClickedChkLastone)

	ON_BN_CLICKED(IDC_BTN_BD_PRPE_GRP, &DlgMainUiBond::OnBnClickedBtnBdPrpeGrp)
	ON_BN_CLICKED(IDC_BTN_BD_NEXT_GRP, &DlgMainUiBond::OnBnClickedBtnBdNextGrp)
	ON_BN_CLICKED(IDC_BTN_BD_PREP_PT, &DlgMainUiBond::OnBnClickedBtnBdPrepPt)
	ON_BN_CLICKED(IDC_BTN_BD_NEXT_PT, &DlgMainUiBond::OnBnClickedBtnBdNextPt)
	ON_BN_CLICKED(IDC_BTN_BD_PREP_FD, &DlgMainUiBond::OnBnClickedBtnBdPrepFd)
	ON_BN_CLICKED(IDC_BTN_BD_NEXT_FD, &DlgMainUiBond::OnBnClickedBtnBdNextFd)

	ON_BN_CLICKED(IDC_BTN_BD_PRPE_GRP_B, &DlgMainUiBond::OnBnClickedBtnBdPrpeGrp_B)
	ON_BN_CLICKED(IDC_BTN_BD_NEXT_GRP_B, &DlgMainUiBond::OnBnClickedBtnBdNextGrp_B)
	ON_BN_CLICKED(IDC_BTN_BD_PREP_PT_B, &DlgMainUiBond::OnBnClickedBtnBdPrepPt_B)
	ON_BN_CLICKED(IDC_BTN_BD_NEXT_PT_B, &DlgMainUiBond::OnBnClickedBtnBdNextPt_B)
	ON_BN_CLICKED(IDC_BTN_BD_PREP_FD_B, &DlgMainUiBond::OnBnClickedBtnBdPrepFd_B)
	ON_BN_CLICKED(IDC_BTN_BD_NEXT_FD_B, &DlgMainUiBond::OnBnClickedBtnBdNextFd_B)
	

	ON_BN_CLICKED(IDC_CHK_DN_PK_CLAW_READY, &DlgMainUiBond::OnBnClickedChkDnPkClawReady)
	ON_BN_CLICKED(IDC_CHK_SEND_CLAW_READY, &DlgMainUiBond::OnBnClickedChkSendClawReady)
	ON_BN_CLICKED(IDC_CHK_SEND_CLAW2_READY, &DlgMainUiBond::OnBnClickedChkSendClaw2Ready)

	ON_BN_CLICKED(IDC_CHK_SJTAB_READY, &DlgMainUiBond::OnBnClickedChkSjtabReady)
	ON_BN_CLICKED(IDC_CHK_DN_CUR_FOR_SJ, &DlgMainUiBond::OnBnClickedChkDnCurForSj)
	ON_BN_CLICKED(IDC_CHK_DN_SJ_OK, &DlgMainUiBond::OnBnClickedChkDnSjOk)
	ON_BN_CLICKED(IDC_CHK_DN_SJ_INS_OK, &DlgMainUiBond::OnBnClickedChkDnSjInsOk)
	ON_BN_CLICKED(IDC_CHK_BDTAB_READY, &DlgMainUiBond::OnBnClickedChkBdtabReady)
	ON_BN_CLICKED(IDC_CHK_BD_OK, &DlgMainUiBond::OnBnClickedChkBdOk)
	ON_BN_CLICKED(IDC_CHK_BDTAB2_IN_SAFE_POS, &DlgMainUiBond::OnBnClickedChkBdtab2InSafePos)
	ON_BN_CLICKED(IDC_CHK_BDTAB2_IN_INPUT_POS, &DlgMainUiBond::OnBnClickedChkBdtab2InInputPos)


	ON_BN_CLICKED(IDC_BTN_WF_CHG, &DlgMainUiBond::OnBnClickedBtnWfChg)
	ON_BN_CLICKED(IDC_BTN_WF_SRCH, &DlgMainUiBond::OnBnClickedBtnWfSrch)
	ON_BN_CLICKED(IDC_BTN_WF_SRCH_START, &DlgMainUiBond::OnBnClickedBtnWfSrchStart)
	ON_BN_CLICKED(IDC_BTN_NEXT_WF, &DlgMainUiBond::OnBnClickedBtnNextWf)
	ON_BN_CLICKED(IDC_BTN_WF_SRCH_TEST, &DlgMainUiBond::OnBnClickedBtnWfSrchTest)
	ON_BN_CLICKED(IDC_BTN_CLEAR_COLLET, &DlgMainUiBond::OnBnClickedBtnClearCollet)
	ON_BN_CLICKED(IDC_BTN_WH_REALG, &DlgMainUiBond::OnBnClickedBtnWhRealg)
	ON_BN_CLICKED(IDC_BTN_DIE_BD_STEP, &DlgMainUiBond::OnBnClickedBtnDieBdStep)
	ON_BN_CLICKED(IDC_BTN_DIE_BD_SIG, &DlgMainUiBond::OnBnClickedBtnDieBdSig)
	ON_BN_CLICKED(IDC_BTN_DIE_BD_AUTO, &DlgMainUiBond::OnBnClickedBtnDieBdAuto)
	ON_BN_CLICKED(IDC_BTN_CHANGE_BDTAB, &DlgMainUiBond::OnBnClickedBtnChangeBdtab)
	ON_BN_CLICKED(IDC_BTN_DIE_BD_AUTO3, &DlgMainUiBond::OnBnClickedBtnDieBdAuto3)
	ON_BN_CLICKED(IDC_BTN_DIE_BD_AUTO4, &DlgMainUiBond::OnBnClickedBtnDieBdAuto4)
	ON_BN_CLICKED(IDC_BTN_DIE_BD_AUTO5, &DlgMainUiBond::OnBnClickedBtnDieBdAuto5)


	ON_BN_CLICKED(IDC_BTN_SINGLE_DN_PK, &DlgMainUiBond::OnBnClickedBtnSingleDnPk)
	ON_BN_CLICKED(IDC_BTN_SINGLE_DN_SJ, &DlgMainUiBond::OnBnClickedBtnSingleDnSj)
	ON_BN_CLICKED(IDC_BTN_SINGLE_DN_SJ_INSPECT, &DlgMainUiBond::OnBnClickedBtnSingleDnSjInspect)
	ON_BN_CLICKED(IDC_BTN_SGINLE_SJTAB_OUT, &DlgMainUiBond::OnBnClickedBtnSginleSjtabOut)
	ON_BN_CLICKED(IDC_BTN_SINGLE_BDTAB_INPUT, &DlgMainUiBond::OnBnClickedBtnSingleBdtabInput)
	ON_BN_CLICKED(IDC_BTN_SINGLE_BDTAB_OUTPUT, &DlgMainUiBond::OnBnClickedBtnSingleBdtabOutput)
	ON_BN_CLICKED(IDC_BTN_BDTAD_TO_SAFE_POS, &DlgMainUiBond::OnBnClickedBtnBdtadToSafePos)
	ON_BN_CLICKED(IDC_BTN_SINGLE_BDTAB2_INPUT, &DlgMainUiBond::OnBnClickedBtnSingleBdtab2Input)
	ON_BN_CLICKED(IDC_BTN_SINGLE_BDTAB2_OUTPUT, &DlgMainUiBond::OnBnClickedBtnSingleBdtab2Output)
	
	ON_BN_CLICKED(IDC_BTN_ANGLE_CAL, &DlgMainUiBond::OnBnClickedBtnAngleCal)
	ON_BN_CLICKED(IDC_BTN_ANGLE_P, &DlgMainUiBond::OnBnClickedBtnAngleP)
	ON_BN_CLICKED(IDC_BTN_ANGLE_N, &DlgMainUiBond::OnBnClickedBtnAngleN)
	ON_BN_CLICKED(IDC_BTN_CHANGE_WB, &DlgMainUiBond::OnBnClickedBtnChangeWb)
	ON_BN_CLICKED(IDC_BTN_EP_AUTO, &DlgMainUiBond::OnBnClickedBtnEpAuto)
	ON_BN_CLICKED(IDC_BTN_EP_PRPE_GRP, &DlgMainUiBond::OnBnClickedBtnEpPrpeGrp)
	ON_BN_CLICKED(IDC_BTN_EP_NEXT_GRP, &DlgMainUiBond::OnBnClickedBtnEpNextGrp)
	ON_BN_CLICKED(IDC_BTN_EP_PREP_PT, &DlgMainUiBond::OnBnClickedBtnEpPrepPt)
	ON_BN_CLICKED(IDC_BTN_EP_NEXT_PT, &DlgMainUiBond::OnBnClickedBtnEpNextPt)
	ON_BN_CLICKED(IDC_BTN_EP_PREP_FD, &DlgMainUiBond::OnBnClickedBtnEpPrepFd)
	ON_BN_CLICKED(IDC_BTN_EP_NEXT_FD, &DlgMainUiBond::OnBnClickedBtnEpNextFd)
	ON_BN_CLICKED(IDC_BTN_SINGLE_EP, &DlgMainUiBond::OnBnClickedBtnSingleEp)
	ON_BN_CLICKED(IDC_CHK_EPTAB_READY, &DlgMainUiBond::OnBnClickedChkEptabReady)
	ON_BN_CLICKED(IDC_CHK_EP_OK, &DlgMainUiBond::OnBnClickedChkEpOk)
	ON_BN_CLICKED(IDC_BTN_EP_TAB_INPUT, &DlgMainUiBond::OnBnClickedBtnEpTabInput)
	ON_BN_CLICKED(IDC_BTN_EP_TAB_OUTPUT, &DlgMainUiBond::OnBnClickedBtnEpTabOutput)
	ON_BN_CLICKED(IDC_CHK_BDTAB2_REDAY, &DlgMainUiBond::OnBnClickedChkBdtab2Reday)
	ON_BN_CLICKED(IDC_BTN_EP_TEST, &DlgMainUiBond::OnBnClickedBtnEpTest)
	ON_BN_CLICKED(IDC_BTN_EP_REALG, &DlgMainUiBond::OnBnClickedBtnEpRealg)
	ON_BN_CLICKED(IDC_BTN_EPTAB_TRIGPOS, &DlgMainUiBond::OnBnClickedBtnEpTabTrigPos)
	ON_BN_CLICKED(IDC_BTN_SINGLE_DN_EP_INSPECT, &DlgMainUiBond::OnBnClickedBtnSingleDnEpInspect)
	ON_BN_CLICKED(IDC_CHK_EP_TRIG, &DlgMainUiBond::OnBnClickedChkEpTrig)
	ON_BN_CLICKED(IDC_RADIO_CAMERA, &DlgMainUiBond::OnBnClickedRadioCamera)
	ON_BN_CLICKED(IDC_RADIO_EPXY, &DlgMainUiBond::OnBnClickedRadioEpxy)
	ON_CBN_SELCHANGE(IDC_COMBO_TYPE, &DlgMainUiBond::OnCbnSelchangeComboType)
	ON_BN_CLICKED(IDC_CHK_BDTAB_READY_B, &DlgMainUiBond::OnBnClickedChkBdtabReadyB)
	ON_BN_CLICKED(IDC_BTN_WF_CHG_B, &DlgMainUiBond::OnBnClickedBtnWfChgB)
	ON_BN_CLICKED(IDC_CHK_BD_OK_B, &DlgMainUiBond::OnBnClickedChkBdOkB)
	ON_BN_CLICKED(IDC_BTN_WF_SRCH_B, &DlgMainUiBond::OnBnClickedBtnWfSrchB)
	ON_BN_CLICKED(IDC_BTN_WF_SRCH_START_B, &DlgMainUiBond::OnBnClickedBtnWfSrchStartB)
	ON_BN_CLICKED(IDC_BTN_NEXT_WF_B, &DlgMainUiBond::OnBnClickedBtnNextWfB)
	ON_BN_CLICKED(IDC_BTN_CLEAR_COLLET_B, &DlgMainUiBond::OnBnClickedBtnClearColletB)
		ON_BN_CLICKED(IDC_BTN_DIE_BD_STEP_B, &DlgMainUiBond::OnBnClickedBtnDieBdStepB)
		ON_BN_CLICKED(IDC_BTN_DIE_BD_SIG_B, &DlgMainUiBond::OnBnClickedBtnDieBdSigB)
		ON_BN_CLICKED(IDC_BTN_DIE_BD_AUTO_B, &DlgMainUiBond::OnBnClickedBtnDieBdAutoB)
		ON_BN_CLICKED(IDC_BUTTON19, &DlgMainUiBond::OnBnClickedButton19)
		ON_BN_CLICKED(IDC_BTN_SIGNLE_STEP_BD_RC, &DlgMainUiBond::OnBnClickedBtnSignleStepBdRc)
		ON_BN_CLICKED(IDC_CHK_BD_RC_OK, &DlgMainUiBond::OnBnClickedChkBdRcOk)
		ON_BN_CLICKED(IDC_CHK_PK_RC_READY, &DlgMainUiBond::OnBnClickedChkPkRcReady)
		ON_BN_CLICKED(IDC_CHK_RCTAB_READY, &DlgMainUiBond::OnBnClickedChkRctabReady)
		ON_BN_CLICKED(IDC_BTN_MANUAL_PUT_RC, &DlgMainUiBond::OnBnClickedBtnManualPutRc)
		ON_BN_CLICKED(IDC_BTN_SINGLE_RCTAB_IN, &DlgMainUiBond::OnBnClickedBtnSingleRctabIn)
		ON_BN_CLICKED(IDC_BTN_SINGLE_SEND_RC, &DlgMainUiBond::OnBnClickedBtnSingleSendRc)
		ON_BN_CLICKED(IDC_BTN_CONT_BD_RC, &DlgMainUiBond::OnBnClickedBtnContBdRc)
		ON_BN_CLICKED(IDC_CHK_SMCLAW_READY, &DlgMainUiBond::OnBnClickedChkSmclawReady)
		ON_BN_CLICKED(IDC_BTN_SIGNLE_BD_RC, &DlgMainUiBond::OnBnClickedBtnSignleBdRc)
		ON_BN_CLICKED(IDC_BTN_SINGLE_RCTAB_OUT, &DlgMainUiBond::OnBnClickedBtnSingleRctabOut)
		ON_BN_CLICKED(IDC_CHK_SMTAB_READY2, &DlgMainUiBond::OnBnClickedChkSmtabReady2)
		ON_BN_CLICKED(IDC_CHK_SMTAB_READY, &DlgMainUiBond::OnBnClickedChkSmtabReady)
		ON_BN_CLICKED(IDC_BTN_SINGLE_SEND2_PUTOUT, &DlgMainUiBond::OnBnClickedBtnSingleSend2Putout)
		ON_BN_CLICKED(IDC_BTN_SINGLE_SM_PK, &DlgMainUiBond::OnBnClickedBtnSingleSmPk)
		ON_BN_CLICKED(IDC_BTN_SINGLE_SM_OUT, &DlgMainUiBond::OnBnClickedBtnSingleSmOut)
		ON_BN_CLICKED(IDC_BTN_SINGLE_OVEN_IN_X_PUSH, &DlgMainUiBond::OnBnClickedBtnSingleOvenInXPush)
		ON_BN_CLICKED(IDC_CHK_OVEN_ENTRANCE_READY, &DlgMainUiBond::OnBnClickedChkOvenEntranceReady)
		ON_BN_CLICKED(IDC_BTN_SINGLE_OVEN_OUT_X_PUSH, &DlgMainUiBond::OnBnClickedBtnSingleOvenOutXPush)
		ON_BN_CLICKED(IDC_CHK_OVEN_EXIT_READY, &DlgMainUiBond::OnBnClickedChkOvenExitReady)
		ON_BN_CLICKED(IDC_BTN_SINGLE_OVEN_LOOP, &DlgMainUiBond::OnBnClickedBtnSingleOvenLoop)
		ON_BN_CLICKED(IDC_BTN_SINGLE_SEPARATE_PK_STRIP, &DlgMainUiBond::OnBnClickedBtnSingleSeparatePkStrip)
		ON_BN_CLICKED(IDC_BTN_SINGLE_SEPARATE_OUT_STRIP, &DlgMainUiBond::OnBnClickedBtnSingleSeparateOutStrip)
		ON_BN_CLICKED(IDC_BTN_SINGLE_SEPARATE_PK_SM, &DlgMainUiBond::OnBnClickedBtnSingleSeparatePkSm)
		ON_BN_CLICKED(IDC_BTN_SINGLE_SEPARATE_OUT_SM, &DlgMainUiBond::OnBnClickedBtnSingleSeparateOutSm)
		ON_BN_CLICKED(IDC_CHK_SEPARATE_TAB_STRIP_READY, &DlgMainUiBond::OnBnClickedChkSeparateTabStripReady)
		ON_BN_CLICKED(IDC_CHK_SEPARATE_TAB_SM_READY, &DlgMainUiBond::OnBnClickedChkSeparateTabSmReady)
		ON_BN_CLICKED(IDC_CHK_SEPARATE_CLAW_STRIP_READY, &DlgMainUiBond::OnBnClickedChkSeparateClawStripReady)
		ON_BN_CLICKED(IDC_CHK_SEPARATE_CLAW_SM_READY, &DlgMainUiBond::OnBnClickedChkSeparateClawSmReady)
		ON_BN_CLICKED(IDC_CHK_STRIP_EXIT_READY, &DlgMainUiBond::OnBnClickedChkStripExitReady)
		ON_BN_CLICKED(IDC_BTN_SINGLE_RMAG_OUT, &DlgMainUiBond::OnBnClickedBtnSingleRmagOut)
		ON_BN_CLICKED(IDC_BTN_RMAG_LOAD, &DlgMainUiBond::OnBnClickedBtnRmagLoad)
		ON_BN_CLICKED(IDC_BTN_RMAG_UNLOAD, &DlgMainUiBond::OnBnClickedBtnRmagUnload)
		ON_BN_CLICKED(IDC_BTN_SLOT_PRE_R, &DlgMainUiBond::OnBnClickedBtnSlotPreR)
		ON_BN_CLICKED(IDC_BTN_SLOT_NEXT_R, &DlgMainUiBond::OnBnClickedBtnSlotNextR)
		ON_BN_CLICKED(IDC_BTN_OVEN_STOP, &DlgMainUiBond::OnBnClickedBtnOvenStop)
		ON_BN_CLICKED(IDC_BTN_SINGLE_INSPECT3, &DlgMainUiBond::OnBnClickedBtnSingleInspect3)
		ON_BN_CLICKED(IDC_CHK_INS3_OK, &DlgMainUiBond::OnBnClickedChkIns3Ok)	
		ON_BN_CLICKED(IDC_BTN_SAVE, &DlgMainUiBond::OnBnClickedBtnSave)
		ON_MESSAGE(WM_USER_LOG_TO_LIST, OnLogToList)
		ON_BN_CLICKED(IDC_BTN_LOG_CLR, OnStcLogClr)
		ON_BN_CLICKED(IDC_BUT_OVEN_CYCLE, &DlgMainUiBond::OnBnClickedButOvenCycle)
		ON_BN_CLICKED(IDC_CHK_RX_PART2_PUTOUT, &DlgMainUiBond::OnBnClickedChkRxPart2Putout)
		END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// DlgMainUiBond message handlers

void DlgMainUiBond::OnSize(UINT nType, int cx, int cy) 
{
	CDialog::OnSize(nType, cx, cy);	
}

void DlgMainUiBond::UpdateEpCenterRadio()
{
	CButton *pBtn = NULL;
	if (m_iEpCenterSel == 0)
	{
		pBtn = (CButton *)GetDlgItem(IDC_RADIO_CAMERA);
	}
	else
	{
		pBtn = (CButton *)GetDlgItem(IDC_RADIO_EPXY);
	}
	if (pBtn!=NULL)
	{
		pBtn->SetCheck(1);
	}
}

void DlgMainUiBond::CreateOvenBtn(int id)
{
	CButtonEx* pBtn = new CButtonEx;
	pBtn->SubclassDlgItem(id, this);
	m_pVecOvenBtn.push_back(pBtn);
}

BOOL DlgMainUiBond::OnInitDialog() 
{
	CDialogBasEx::OnInitDialog();

	// 初始化网络
	if (!g_MySocket.CreatSocket(PART3_PORT, PART1_PORT, PART1_IP)) // 程序3和程序1通信
	{
		g_Log.LogShow(L"网络3创建失败...");
	}
	g_MySocket.RegisterCallbackReceive(DoRecSocketData, this);
	//if (!g_MySocket.CreatSocket(PART3_PORT, PART2_PORT_2, PART2_IP_2)) // 程序3和程序2通信
	UpdateEpCenterRadio();
	
	m_ComBoxType.SubclassDlgItem(IDC_COMBO_TYPE, this);
	m_ComBoxType.AddString("中文");	// 中文
	m_ComBoxType.AddString("English");	// 英文
	int nLan = DataSwapSys(2, SWAPDATA_LAN_ID, 0);
	if (LANG_CHS!= nLan)
	{
		nLan = LANG_ENG ;
	}
	m_ComBoxType.SetCurSel(nLan);

	SetWndSubClass(IDC_BTN_START, &m_BtnStart);
	SetWndSubClass(IDC_BTN_STOP, &m_BtnStop);
	SetWndSubClass(IDC_BTN_OVEN_STOP, &m_BtnOvenStop);

	m_VecBtnID.push_back(IDC_BTN_BD_PRPE_GRP);
	m_VecBtnID.push_back(IDC_BTN_BD_NEXT_GRP);
	m_VecBtnID.push_back(IDC_BTN_BD_PREP_PT);
	m_VecBtnID.push_back(IDC_BTN_BD_NEXT_PT);
	m_VecBtnID.push_back(IDC_BTN_BD_PREP_FD);
	m_VecBtnID.push_back(IDC_BTN_BD_NEXT_FD);

	m_VecBtnID.push_back(IDC_BTN_BD_PRPE_GRP_B);
	m_VecBtnID.push_back(IDC_BTN_BD_NEXT_GRP_B);
	m_VecBtnID.push_back(IDC_BTN_BD_PREP_PT_B);
	m_VecBtnID.push_back(IDC_BTN_BD_NEXT_PT_B);
	m_VecBtnID.push_back(IDC_BTN_BD_PREP_FD_B);
	m_VecBtnID.push_back(IDC_BTN_BD_NEXT_FD_B);

	m_VecBtnID.push_back(IDC_BTN_EP_PRPE_GRP);
	m_VecBtnID.push_back(IDC_BTN_EP_NEXT_GRP);
	m_VecBtnID.push_back(IDC_BTN_EP_PREP_PT);
	m_VecBtnID.push_back(IDC_BTN_EP_NEXT_PT);
	m_VecBtnID.push_back(IDC_BTN_EP_PREP_FD);
	m_VecBtnID.push_back(IDC_BTN_EP_NEXT_FD);

	m_VecBtnID.push_back(IDC_BTN_SINGLE_DN_PK);
	m_VecBtnID.push_back(IDC_BTN_SINGLE_DN_SJ);
	m_VecBtnID.push_back(IDC_BTN_SINGLE_DN_SJ_INSPECT);
	m_VecBtnID.push_back(IDC_BTN_SINGLE_DN_EP_INSPECT);
	m_VecBtnID.push_back(IDC_BTN_EPTAB_TRIGPOS);
	m_VecBtnID.push_back(IDC_BTN_EP_TEST);
	m_VecBtnID.push_back(IDC_BTN_SGINLE_SJTAB_OUT);	
	m_VecBtnID.push_back(IDC_BTN_SINGLE_BDTAB_INPUT);
	m_VecBtnID.push_back(IDC_BTN_SINGLE_BDTAB_OUTPUT);
	m_VecBtnID.push_back(IDC_BTN_BDTAD_TO_SAFE_POS);
	m_VecBtnID.push_back(IDC_BTN_SINGLE_BDTAB2_INPUT);
	m_VecBtnID.push_back(IDC_BTN_SINGLE_BDTAB2_OUTPUT);
	m_VecBtnID.push_back(IDC_BTN_CHANGE_WB);

	m_VecBtnID.push_back(IDC_BTN_WF_CHG);
	m_VecBtnID.push_back(IDC_BTN_WF_CHG_B);
	m_VecBtnID.push_back(IDC_BTN_WF_SRCH);
	m_VecBtnID.push_back(IDC_BTN_WF_SRCH_B);
	m_VecBtnID.push_back(IDC_BTN_WF_SRCH_START);
	m_VecBtnID.push_back(IDC_BTN_WF_SRCH_START_B);
	m_VecBtnID.push_back(IDC_BTN_NEXT_WF);
	m_VecBtnID.push_back(IDC_BTN_NEXT_WF_B);
	m_VecBtnID.push_back(IDC_BTN_WF_SRCH_TEST);

	m_VecBtnID.push_back(IDC_BTN_CLEAR_COLLET);
	m_VecBtnID.push_back(IDC_BTN_CLEAR_COLLET_B);
	
	m_VecBtnID.push_back(IDC_BTN_WH_REALG);
	m_VecBtnID.push_back(IDC_BTN_DIE_BD_STEP);
	m_VecBtnID.push_back(IDC_BTN_DIE_BD_STEP_B);
	m_VecBtnID.push_back(IDC_BTN_DIE_BD_SIG);
	m_VecBtnID.push_back(IDC_BTN_DIE_BD_SIG_B);
	m_VecBtnID.push_back(IDC_BTN_DIE_BD_AUTO);
	m_VecBtnID.push_back(IDC_BTN_DIE_BD_AUTO_B);
	m_VecBtnID.push_back(IDC_BTN_CHANGE_BDTAB);
	m_VecBtnID.push_back(IDC_BTN_DIE_BD_AUTO3);
	m_VecBtnID.push_back(IDC_BTN_DIE_BD_AUTO4);
	m_VecBtnID.push_back(IDC_BTN_DIE_BD_AUTO5);
	

	m_VecBtnID.push_back(IDC_BTN_ANGLE_CAL);
	m_VecBtnID.push_back(IDC_BTN_EP_REALG);
	m_VecBtnID.push_back(IDC_BTN_EP_AUTO);
	m_VecBtnID.push_back(IDC_BTN_EP_TAB_INPUT);
	m_VecBtnID.push_back(IDC_BTN_EP_TAB_OUTPUT);
	m_VecBtnID.push_back(IDC_BTN_SINGLE_EP);
	m_VecBtnID.push_back(IDC_BTN_SINGLE_SEND_RC);
	m_VecBtnID.push_back(IDC_BTN_SIGNLE_BD_RC);
	m_VecBtnID.push_back(IDC_BTN_SIGNLE_STEP_BD_RC);
	m_VecBtnID.push_back(IDC_BTN_CONT_BD_RC);
	m_VecBtnID.push_back(IDC_BTN_SINGLE_RCTAB_IN);
	m_VecBtnID.push_back(IDC_BTN_SINGLE_RCTAB_OUT);
	m_VecBtnID.push_back(IDC_BTN_SINGLE_SEND2_PUTOUT);
	m_VecBtnID.push_back(IDC_BTN_MANUAL_PUT_RC);
	m_VecBtnID.push_back(IDC_BTN_SINGLE_SM_PK);
	m_VecBtnID.push_back(IDC_BTN_SINGLE_SM_OUT);
	m_VecBtnID.push_back(IDC_BTN_SINGLE_OVEN_IN_X_PUSH);
	m_VecBtnID.push_back(IDC_BTN_SINGLE_INSPECT3);
	m_VecBtnID.push_back(IDC_BUT_OVEN_CYCLE); // 炉膛循环
	m_VecBtnID.push_back(IDC_BTN_SINGLE_RMAG_OUT);
	m_VecBtnID.push_back(IDC_BTN_RMAG_LOAD);
	m_VecBtnID.push_back(IDC_BTN_RMAG_UNLOAD);


	// 烤炉相关按钮
	CreateOvenBtn(IDC_BTN_SINGLE_OVEN_OUT_X_PUSH);
	CreateOvenBtn(IDC_BTN_SINGLE_SEPARATE_PK_STRIP);
	CreateOvenBtn(IDC_BTN_SINGLE_SEPARATE_OUT_STRIP);
	CreateOvenBtn(IDC_BTN_SINGLE_SEPARATE_PK_SM);
	CreateOvenBtn(IDC_BTN_SINGLE_SEPARATE_OUT_SM);
		//CreateOvenBtn(IDC_BTN_SINGLE_RMAG_OUT);
		//CreateOvenBtn(IDC_BTN_RMAG_LOAD);
		//CreateOvenBtn(IDC_BTN_RMAG_UNLOAD);
	CreateOvenBtn(IDC_BTN_SLOT_PRE_R);
	CreateOvenBtn(IDC_BTN_SLOT_NEXT_R);

	m_iMaxBtn = m_VecBtnID.size();
	m_pAllBtn= new CButtonEx[m_iMaxBtn];
	for (int i=0;i<m_iMaxBtn;i++)
	{
		m_pAllBtn[i].SubclassDlgItem(m_VecBtnID[i],this);
	}

	// 感应信号-------------------------------------------------------------
	m_VecChkSnsID.push_back(IDC_CHK_DN_PK_CLAW_READY);// 取料爪有料感应
	m_VecChkSnsID.push_back(IDC_CHK_SEND_CLAW_READY);// 送料爪1有料感应
	m_VecChkSnsID.push_back(IDC_CHK_SEND_CLAW2_READY);// 送料2有料感应（第一部分出料爪）
	m_VecChkSnsID.push_back(IDC_CHK_BDTAB2_IN_SAFE_POS);// 第二部分工作台在安全位置
	//m_VecChkSnsID.push_back(IDC_CHK_BDTAB2_IN_INPUT_POS);// 第二部分工作台在进料位置
	m_VecChkSnsID.push_back(IDC_CHK_BDTAB2_REDAY);// 第二部分工作台有料感应
	m_VecChkSnsID.push_back(IDC_CHK_BDTAB_READY);// A#固晶台有料感应
	m_VecChkSnsID.push_back(IDC_CHK_BDTAB_READY_B);// B#固晶台有料感应
	m_VecChkSnsID.push_back(IDC_CHK_SJTAB_READY);// 刷胶台有料感应
	m_VecChkSnsID.push_back(IDC_CHK_RCTAB_READY);//跳线台有料感应
	m_VecChkSnsID.push_back(IDC_CHK_EPTAB_READY);
	m_VecChkSnsID.push_back(IDC_CHK_SMCLAW_READY);// 石墨爪有石墨
	m_VecChkSnsID.push_back(IDC_CHK_SMTAB_READY);// 结合轨道有石墨
	m_VecChkSnsID.push_back(IDC_CHK_SEPARATE_TAB_SM_READY);// 分离点有石墨
	m_VecChkSnsID.push_back(IDC_CHK_SEPARATE_CLAW_STRIP_READY);// 分离爪有料片
	m_VecChkSnsID.push_back(IDC_CHK_SEPARATE_CLAW_SM_READY);// 分离爪有石墨
	m_VecChkSnsID.push_back(IDC_CHK_STRIP_EXIT_READY);// 推料轨道有料
	m_VecChkSnsID.push_back(IDC_CHK_OVEN_ENTRANCE_READY);// 进炉口有料
	m_VecChkSnsID.push_back(IDC_CHK_OVEN_EXIT_READY);// 出炉口有料
	//m_VecChkSnsID.push_back(IDC_CHK_RX_PART2_PUTOUT);// 前段出料
	m_iMaxChkSns = m_VecChkSnsID.size();
	m_pAllChkSns = new CButton[m_iMaxChkSns];
	for (int i=0;i<m_iMaxChkSns;i++)
	{
		m_pAllChkSns[i].SubclassDlgItem(m_VecChkSnsID[i],this);
	}
	
	// 手动信号-------------------------------------------------------------
	m_VecChkID.push_back(IDC_CHK_DN_CUR_FOR_SJ);
	m_VecChkID.push_back(IDC_CHK_DN_SJ_OK);
	m_VecChkID.push_back(IDC_CHK_DN_SJ_INS_OK);	
	m_VecChkID.push_back(IDC_CHK_INS3_OK);
	m_VecChkID.push_back(IDC_CHK_BD_OK);
	m_VecChkID.push_back(IDC_CHK_BD_OK_B);
	m_VecChkID.push_back(IDC_CHK_EP_OK); 

	m_VecChkID.push_back(IDC_CHK_SMTAB_READY2);// 结合轨道有料片
	m_VecChkID.push_back(IDC_CHK_PK_RC_READY);
	m_VecChkID.push_back(IDC_CHK_BD_RC_OK);
	m_VecChkID.push_back(IDC_CHECK_DEMO);
	m_VecChkID.push_back(IDC_CHK_SEPARATE_TAB_STRIP_READY);// 分离点有料片

	m_iMaxChk = m_VecChkID.size();
	m_pAllChk = new CButton[m_iMaxChk];
	for (int i = 0; i < m_iMaxChk; i++)
	{
		m_pAllChk[i].SubclassDlgItem(m_VecChkID[i], this);
	}


	m_EditCurBdGrp.SubclassDlgItem(IDC_EDIT_CUR_BD_GRP,this);
	m_EditCurBdPt.SubclassDlgItem(IDC_EDIT_CUR_BD_PT,this);
	m_EditCurBdFd.SubclassDlgItem(IDC_EDIT_CUR_BD_FD,this);

	m_EditCurBdGrp_B.SubclassDlgItem(IDC_EDIT_CUR_BD_GRP2, this);
	m_EditCurBdPt_B.SubclassDlgItem(IDC_EDIT_CUR_BD_PT2, this);
	m_EditCurBdFd_B.SubclassDlgItem(IDC_EDIT_CUR_BD_FD2, this);

	m_EditCurEpGrp.SubclassDlgItem(IDC_EDIT_CUR_EP_GRP, this);
	m_EditCurEpPt.SubclassDlgItem(IDC_EDIT_CUR_EP_PT, this);
	m_EditCurEpFd.SubclassDlgItem(IDC_EDIT_CUR_EP_FD, this);

	m_EditCurSlotR.SubclassDlgItem(IDC_EDIT_CURMAGSLOT_R, this);

	//pMtrContRotateP.SubclassDlgItem(IDC_BTN_ANGLE_P,this);
	//pMtrContRotateN.SubclassDlgItem(IDC_BTN_ANGLE_N, this);

	//pMtrContRotateP.SetMotor(d_run.pMtrWFR);
	//pMtrContRotateP.SetDir(1);
	//pMtrContRotateN.SetMotor(d_run.pMtrWFR);
	//pMtrContRotateN.SetDir(-1);


	LoadCurPtPos();


	// 开始与停止按钮  使用位图
	//m_BtnStart.SetBackgroundColors(RGB(0, 255, 0), RGB(255, 200, 100), RGB(255, 200, 100), RGB(240,240,240));
	//m_BtnStop.SetBackgroundColors(RGB(255, 100, 100), RGB(255, 200, 100), RGB(255, 200, 100), RGB(240, 240, 240));
	m_BtnStart.UseBitmap(TRUE);
	m_BtnStop.UseBitmap(TRUE);
	//m_BtnStop.SetFontSize(2.0);
	//m_BtnStart.SetFontSize(2.0);
	m_BtnStart.SetBitmap(IDB_BMP_START_NOR, IDB_BMP_START_DOWN, IDB_BMP_START_DOWN, IDB_BMP_START_DOWN, IDB_BMP_START_DIS);
	m_BtnStop.SetBitmap(IDB_BMP_STOP_NOR, IDB_BMP_STOP_DOWN, IDB_BMP_STOP_DOWN, IDB_BMP_STOP_DOWN, IDB_BMP_START_DIS);

	//m_BtnStart.SetImgPath(_T("res/StartNor.png"), _T("res/StartTrack.png"), _T("res/StartHot.png"), _T("res/StartDis.png"));
	//m_BtnStop.SetImgPath(_T("res/StopNor.png"), _T("res/StopTrack.png"), _T("res/StopHot.png"), _T("res/StopDis.png"));
	////m_BtnStart.SetBitmap(IDB_BITMAP_ACTIVE,IDB_BITMAP_HOT,IDB_BITMAP_DOWN,IDB_BITMAP_ACTIVE);
	////m_BtnStop.SetBitmap(IDB_BITMAP_RED,IDB_BITMAP_HOT,IDB_BITMAP_DOWN,IDB_BITMAP_ACTIVE);
	//////m_BtnOvenStop.SetBitmap(IDB_BITMAP_RED, IDB_BITMAP_HOT, IDB_BITMAP_DOWN, IDB_BITMAP_ACTIVE);
	//m_BtnStart.SetFontSize(2.0);
	//m_BtnStop.SetFontSize(2.0);

	SetTimer(1001,100,0);
	SetTimer(1007,100,0);

	AfxBeginThread(ThreadReadData, this);
	AfxBeginThread(ThreadTrigCam, NULL);
	AfxBeginThread(ThreadTrigKey, this);// 实体触发按键
	if (!g_bOffLineWork)
	{
		AfxBeginThread(ThreadRcSns, this->GetSafeHwnd());
		SetTimer(1008, 1000, 0);
	}

	g_AutoDbWh_A.SetMtr(d_run.pMtrWHX,d_run.pMtrWHY);
	g_AutoDbDb_A.SetMtr(d_run.pMtrBdR,d_run.pMtrBdZ,d_run.pMtrEjpZ);
	g_AutoDbWf_A.SetMtr(d_run.pMtrWFX,d_run.pMtrWFY);

	g_AutoDbWh_B.SetMtr(d_run.pMtrWHX_B, d_run.pMtrWHY_B);
	g_AutoDbDb_B.SetMtr(d_run.pMtrBdR_B, d_run.pMtrBdZ_B, d_run.pMtrEjpZ_B);
	g_AutoDbWf_B.SetMtr(d_run.pMtrWFX_B, d_run.pMtrWFY_B);

	// 日志记录，右下角开始，Y轴向上偏移30
	CRect logRect;
	g_Log.SetHwnd(GetSafeHwnd()); // 日志窗口句柄
	this->GetClientRect(&logRect);
	int x = logRect.left + 466 + 310;
	int y = logRect.bottom - (501 + 30);
	m_listboxLog.MoveWindow(x, y, 466, 500);
	m_listBgColor.CreateSolidBrush(RGB(240, 240, 240)); // 背景灰色

	return TRUE;
}

void DlgMainUiBond::OnShowWindow(BOOL bShow, UINT nStatus) 
{
	CDialogBasEx::OnShowWindow(bShow, nStatus);
	if (bShow)
	{
		if (g_LogIn.GetCurLogLevel() && !g_AllFlag.m_bRunFlag)
		{
			GetDlgItem(IDC_CHECK_DEMO)->EnableWindow(TRUE);
		}
		else
		{
			GetDlgItem(IDC_CHECK_DEMO)->EnableWindow(FALSE);
		}

		if (gDlgMainBondWnd)
		{
			gDlgMainBondWnd->m_pImageView[eCCD_WH1].SetID(eCCD_WH1, ePR_PT);
		}
		
		SetEditParams();
		ManualRefresh();
	}
	else
	{
		SaveCurPtPos();
	}
}

void DlgMainUiBond::SetEditParams()
{
	/*m_EditCurBdGrp.SetParams(g_ProgDataBd.GetGroupTotal(),1);
	m_EditCurBdPt.SetParams(g_ProgDataBd.GetPosTotal(),1);*/
	m_EditCurBdGrp.SetParams(g_ProgBdRc.GetGroupTotal(),1);
	m_EditCurBdPt.SetParams(g_ProgBdRc.GetPosTotal(),1);
	m_EditCurBdFd.SetParams(g_ProgDataBd.m_iTTFd,1);

	m_EditCurBdGrp_B.SetParams(g_ProgDataBd_B.GetGroupTotal(), 1);
	m_EditCurBdPt_B.SetParams(g_ProgDataBd_B.GetPosTotal(), 1);
	m_EditCurBdFd_B.SetParams(g_ProgDataBd_B.m_iTTFd, 1);

	m_EditCurEpGrp.SetParams(g_ProgDataEp.GetGroupTotal(), 1);
	m_EditCurEpPt.SetParams(g_ProgDataEp.GetPosTotal(), 1);
	m_EditCurEpFd.SetParams(g_ProgDataEp.m_iTTFd, 0);

	m_EditCurSlotR.SetParams(g_MachDat.GetPara(MACH_RMAG_Z_LAYERS), 1);

	/*m_EditCurBdGrp.InitVal(g_AllFlag.CurGroupBonded_A);
	m_EditCurBdPt.InitVal(g_AllFlag.CurDieBonded_A);*/
	m_EditCurBdGrp.InitVal(g_AllFlag.m_iCurBdRcGrp);
	m_EditCurBdPt.InitVal(g_AllFlag.m_iCurBdRcPt);
	m_EditCurBdFd.InitVal(g_AllFlag.CurFdBonded_A);

	m_EditCurBdGrp_B.InitVal(g_AllFlag.CurGroupBonded_B);
	m_EditCurBdPt_B.InitVal(g_AllFlag.CurDieBonded_B);
	m_EditCurBdFd_B.InitVal(g_AllFlag.CurFdBonded_B);

	m_EditCurEpGrp.InitVal(g_AllFlag.m_iEpCurGrp);
	m_EditCurEpPt.InitVal(g_AllFlag.m_iEpCurPt);
	m_EditCurEpFd.InitVal(g_AllFlag.m_iEpCurFd);

	m_EditCurSlotR.InitVal(g_AllFlag.m_iCurMagSlotR);

}

void DlgMainUiBond::LoadCurPtPos()
{
	g_AllFlag.m_iEpCurGrp = max(g_MachDat.GetPara(MACH_EP_CUR_GRP), 1);
	g_AllFlag.m_iEpCurPt = max(g_MachDat.GetPara(MACH_EP_CUR_PT), 1);
	g_AllFlag.m_iEpCurFd = max(g_MachDat.GetPara(MACH_EP_CUR_FD), 1);

	g_AllFlag.CurGroupBonded_A = max(g_MachDat.GetPara(MACH_CUR_GROUP),1);
	g_AllFlag.CurDieBonded_A = max(g_MachDat.GetPara(MACH_CUR_PT),1);
	g_AllFlag.CurFdBonded_A = max(g_MachDat.GetPara(MACH_CUR_FD),1);

	g_AllFlag.CurGroupBonded_B = max(g_MachDat.GetPageXPara(MACH_CUR_GROUP,1), 1);
	g_AllFlag.CurDieBonded_B = max(g_MachDat.GetPageXPara(MACH_CUR_PT,1), 1);
	g_AllFlag.CurFdBonded_B = max(g_MachDat.GetPageXPara(MACH_CUR_FD,1), 1);

	g_AllFlag.m_iCurBdRcGrp = max(g_MachDat.GetPara(MACH_RC_CUR_GRP), 1);
	g_AllFlag.m_iCurBdRcPt = max(g_MachDat.GetPara(MACH_RC_CUR_PT), 1);
}

void DlgMainUiBond::SaveCurPtPos()
{
	g_MachDat.SetPara(MACH_EP_CUR_GRP, g_AllFlag.m_iEpCurGrp);
	g_MachDat.SetPara(MACH_EP_CUR_PT, g_AllFlag.m_iEpCurPt);
	g_MachDat.SetPara(MACH_EP_CUR_FD, g_AllFlag.m_iEpCurFd);

	g_MachDat.SetPara(MACH_CUR_GROUP,g_AllFlag.CurGroupBonded_A);
	g_MachDat.SetPara(MACH_CUR_PT,g_AllFlag.CurDieBonded_A);
	g_MachDat.SetPara(MACH_CUR_FD,g_AllFlag.CurFdBonded_A);

	g_MachDat.SetPageXPara(MACH_CUR_GROUP, g_AllFlag.CurGroupBonded_B,1);
	g_MachDat.SetPageXPara(MACH_CUR_PT, g_AllFlag.CurDieBonded_B,1);
	g_MachDat.SetPageXPara(MACH_CUR_FD, g_AllFlag.CurFdBonded_B,1);

	g_MachDat.SetPara(MACH_RC_CUR_GRP, g_AllFlag.m_iCurBdRcGrp);
	g_MachDat.SetPara(MACH_RC_CUR_PT, g_AllFlag.m_iCurBdRcPt);
}

void DlgMainUiBond::OnTimer(UINT nIDEvent) 
{
	if (1001 == nIDEvent) AutoRefresh();
	if (1007 == nIDEvent) ReadSns();
	if (1008 == nIDEvent) CheckAbort();
	CDialogBasEx::OnTimer(nIDEvent);
}

double DlgMainUiBond::GetCenterPos( double& posx,double& posy )
{
	CTRealPoint RpCenter(CCD_W/2,CCD_H/2);
	CTRealPoint RpTemp;
	double dist1 = 10000;
	double dist = 0;
	for (int i=0;i<m_Num;i++)
	{
		RpTemp.Set(m_Posx[i],m_Posy[i]);
		dist = RpCenter.CalDist(RpTemp);
		if (dist < dist1)
		{
			dist1 = dist;
			posx = m_Posx[i] - CCD_W/2;
			posy = m_Posy[i] - CCD_H/2;
		}
	}
	return dist1;
}

double DlgMainUiBond::GetCenterPos(double& xpos, double& ypos, double& angle)
{
	CTRealPoint RpCenter(CCD_W / 2, CCD_H / 2);
	CTRealPoint RpTemp;
	double dist1 = 10000;
	double dist = 0;
	double tmpAngle = 0;
	for (int i = 0; i < m_Num; i++)
	{
		RpTemp.Set(m_Posx[i], m_Posy[i]);
		dist = RpCenter.CalDist(RpTemp);
		if (dist < dist1)
		{
			xpos = m_Posx[i];
			ypos = m_Posy[i];
			dist1 = dist;
			tmpAngle = m_Angle[i];
		}
	}
	if (tmpAngle > 180)
	{
		tmpAngle = tmpAngle - 360;
	}
	angle = tmpAngle;
	return dist1;
}


void DlgMainUiBond::AutoRefresh() //运行时自动刷新
{
	//CheckDlgButton(IDC_CHK_BDTAB2_IN_SAFE_POS, g_AllFlag.m_bPart2TabInSafePos);

	if (!g_AllFlag.m_bRunFlag)
		return;

	ManualRefresh();// 非运行时，不更新
}

void DlgMainUiBond::ManualRefresh() //手动 或运行时更新，空闲时不更新
{
	/*m_EditCurBdGrp.InitVal(g_AllFlag.CurGroupBonded_A);
	m_EditCurBdPt.InitVal(g_AllFlag.CurDieBonded_A);*/
	m_EditCurBdGrp.InitVal(g_AllFlag.m_iCurBdRcGrp);
	m_EditCurBdPt.InitVal(g_AllFlag.m_iCurBdRcPt);
	m_EditCurBdFd.InitVal(g_AllFlag.CurFdBonded_A);
	m_EditCurBdGrp_B.InitVal(g_AllFlag.CurGroupBonded_B);
	m_EditCurBdPt_B.InitVal(g_AllFlag.CurDieBonded_B);
	m_EditCurBdFd_B.InitVal(g_AllFlag.CurFdBonded_B);
	m_EditCurEpGrp.InitVal(g_AllFlag.m_iEpCurGrp);
	m_EditCurEpPt.InitVal(g_AllFlag.m_iEpCurPt);
	m_EditCurEpFd.InitVal(g_AllFlag.m_iEpCurFd);
	m_EditCurSlotR.InitVal(g_AllFlag.m_iCurMagSlotR);
	CheckDlgButton(IDC_CHK_DN_CUR_FOR_SJ,g_AllFlag.m_bDnCurForSj);	
	CheckDlgButton(IDC_CHK_DN_SJ_OK,g_AllFlag.m_bDnSjOk);
	CheckDlgButton(IDC_CHK_INS3_OK, g_InsData3.m_bInspectOk);
	CheckDlgButton(IDC_CHK_BD_OK,g_AllFlag.m_bBdOk_A);
	CheckDlgButton(IDC_CHK_BD_OK_B, g_AllFlag.m_bBdOk_B);
	CheckDlgButton(IDC_CHK_EP_OK, g_AllFlag.m_bEpOk);
	CheckDlgButton(IDC_CHK_PK_RC_READY, g_AllFlag.m_bPkRcReady);
	CheckDlgButton(IDC_CHK_BD_RC_OK, g_AllFlag.m_bBdRcOk);
	CheckDlgButton(IDC_CHK_SMTAB_READY2, g_AllFlag.m_bSmTabTripReady);// 结合轨道有料片
	CheckDlgButton(IDC_CHK_SEPARATE_TAB_STRIP_READY, g_AllFlag.m_bSeparateTabTripReady);// 分离点有料片
	CheckDlgButton(IDC_CHK_EPTAB_READY, g_AllFlag.m_bEpTabReady);// 点胶台有料
	CheckDlgButton(IDC_CHK_RCTAB_READY, g_AllFlag.m_bRcTabReady);// 跳线台有料
	CheckDlgButton(IDC_CHK_SEND_CLAW_READY, g_AllFlag.m_bSendClawReady_A);
	CheckDlgButton(IDC_CHK_SEND_CLAW2_READY, g_AllFlag.m_bSendClawReady_B);
	CheckDlgButton(IDC_CHK_OVEN_ENTRANCE_READY, g_AllFlag.m_bOvenInReady);// 进炉口有料
	CheckDlgButton(IDC_CHK_OVEN_EXIT_READY, g_AllFlag.m_bOvenOutReady);// 出炉口有料
	CheckDlgButton(IDC_CHK_DN_SJ_INS_OK, g_InsData2.m_bInspectOk);

	RefreshSns();
}

void DlgMainUiBond::RefreshSns()// 感应信号——运行时和空闲时都需要更新
{
	//CheckDlgButton(IDC_CHK_SJTAB_READY, g_AllFlag.m_bDnSjTabReady);// 刷胶台有料
	CheckDlgButton(IDC_CHK_BDTAB_READY, g_AllFlag.m_bBdStripReady_A);// A#固晶台有料
	CheckDlgButton(IDC_CHK_BDTAB_READY_B, g_AllFlag.m_bBdStripReady_B);// B#固晶台有料
	CheckDlgButton(IDC_CHK_SMTAB_READY, g_AllFlag.m_bSmTabSmReady);// 结合轨道有石墨
	CheckDlgButton(IDC_CHK_SEPARATE_TAB_STRIP_READY, g_AllFlag.m_bSeparateTabTripReady);// 分离点有料片
	CheckDlgButton(IDC_CHK_SEPARATE_TAB_SM_READY, g_AllFlag.m_bSeparateTabSmReady);// 分离点有石墨
	CheckDlgButton(IDC_CHK_SEPARATE_CLAW_STRIP_READY, g_AllFlag.m_bSeparateClawTripReady);// 分离爪有料片
	CheckDlgButton(IDC_CHK_SEPARATE_CLAW_SM_READY, g_AllFlag.m_bSeparateClawSmReady);// 分离爪有石墨
	CheckDlgButton(IDC_CHK_STRIP_EXIT_READY, g_AllFlag.m_bTripExitReady);// 出料口有料
	CheckDlgButton(IDC_CHK_DN_PK_CLAW_READY, g_AllFlag.m_bDnPkClawReady);
	CheckDlgButton(IDC_CHK_SMCLAW_READY, g_AllFlag.m_bSmClawReady);// 石墨爪有石墨

	// 实时感应
	if (!g_bCnntAppUseSocket)
	{
		//CheckDlgButton(IDC_CHK_RX_PART2_PUTOUT, d_run);
		CheckDlgButton(IDC_CHK_BDTAB2_IN_INPUT_POS, d_run.pInBit[IN_RX_PART2]->Get());
	}
	else {
		CheckDlgButton(IDC_CHK_RX_PART2_PUTOUT, g_AllFlag.m_bPart1ClawReady);
		CheckDlgButton(IDC_CHK_BDTAB2_IN_INPUT_POS, g_AllFlag.m_bPart2TabInPosReady);
	}
}

void DlgMainUiBond::ReadSns()//空闲状态读取感应器状态
{
	if ((!g_AllFlag.m_bRunFlag || g_AllFlag.m_bStop) && !g_AllFlag.m_bDemoMode)//空闲状态读取感应器状态
	{
		//g_AllFlag.m_bBdStripReady_A = d_run.pInBit[IN_BD_TAB1_REDAY]->Get(); //A固晶工作台有料
		//g_AllFlag.m_bBdStripReady_B = d_run.pInBit[IN_BD_TAB2_REDAY]->Get();  //B固晶工作台有料
		//g_AllFlag.m_bSmTabSmReady = d_run.pInBit[IN_OVEN_SM_READY]->Get();  // 结合轨道有石墨
		//g_AllFlag.m_bSmTabTripReady = g_AllFlag.m_bSmTabSmReady;
		g_AllFlag.m_bEpTabReady = d_run.pInBit[IN_SJ_TAB_READY]->Get(); //点胶台有料感应
		g_AllFlag.m_bRcTabReady = d_run.pInBit[IN_RC_TAB_READY]->Get();  // 跳线台有料
		g_AllFlag.m_bSendClawReady_A = d_run.pInBit[IN_SEND_CLAW_READY]->Get(); //点胶中转料爪有料
		g_AllFlag.m_bSendClawReady_B = d_run.pInBit[IN_SEND_CLAW2_READY]->Get(); //送料爪2有料

		//if (g_AutoOvenLoop.GetLoopStatus() == LOOP_WAIT)// 炉子空闲时才能感应，防止料片顶起的时候读不到
		//{
		//	g_AllFlag.m_bOvenInReady = d_run.pInBit[IN_OVEN_IN_A_READY]->Get() || d_run.pInBit[IN_OVEN_IN_B_READY]->Get();  // 进炉口有料
		//	g_AllFlag.m_bOvenOutReady = d_run.pInBit[IN_OVEN_OUT_B_READY]->Get();  // 出炉口有料
		//}
		//
		//if (g_AutoOvenLoop.GetLoopStatus() == LOOP_STOP)
		//{
		//	//g_AllFlag.m_bSeparateTabSmReady = d_run.pInBit[IN_SEPARATE_TRACK_SM_READY]->Get();  // 分离点有石墨
		//	if (!g_AllFlag.m_bSeparateTabSmReady) g_AllFlag.m_bSeparateTabTripReady = FALSE;
		//	//g_AllFlag.m_bSeparateClawTripReady = d_run.pInBit[IN_SEPARATE_CLAW_TRIP_READY]->Get();  // 分离爪有料片
		//	//g_AllFlag.m_bSeparateClawSmReady = d_run.pInBit[IN_SEPARATE_CLAW_SM_READY]->Get();  // 分离爪有石墨
		//	//g_AllFlag.m_bTripExitReady = d_run.pInBit[IN_RMAG_PUSH_TRACK_READY]->Get();  // 出料口有料
		//	//g_AllFlag.m_bSmClawReady = d_run.pInBit[IN_SM_CLAW_READY]->Get();  // 石墨爪有石墨
		//	//g_AllFlag.m_bDnPkClawReady = d_run.pInBit[IN_DN_PK_CLAW_READY]->Get();  //上片取料爪有料
		//}
		RefreshSns();
	}
}


void DlgMainUiBond::CheckAbort()
{
	if (g_bOffLineWork) return;// 离线状态不检查
	
	if (g_UserMsgBox.GetUserMsgFlag()) return; //弹出框了，不能再弹

	if (d_run.m_bAbortError)   // 急停信号触发了
	{
		if (!d_run.pInBit[IN_ABORT]->Get()) //急停信号
		{
			int rtn = g_UserMsgBox.ShowUserMsgBox(MSG_RePowerOn, OK_CAN_RED);
			if (IDOK == rtn)
			{
				if (gDlgMainBondWnd)
				{
					gDlgMainBondWnd->OnBnClickedBtnAllHome();
					d_run.m_iAbortErrorCount = 0;
					d_run.m_bAbortError = FALSE;
				}
			}
		}
	}

	if (d_run.pInBit[IN_ABORT]->Get()) //急停信号 
	{
		if (!d_run.m_bAbortError)
		{
			d_run.m_iAbortErrorCount++;
			if (d_run.m_iAbortErrorCount >= 3)
			{
				d_run.m_bAbortError = TRUE;
				g_AllFlag.m_bAbort = TRUE;
				g_AllFlag.m_bStop = TRUE;
				g_AllFlag.m_bOvenStop = TRUE;
				d_run.AbortAllMtr();
				g_AutoOvenLoop.DoAbort();
				g_UserMsgBox.ShowUserMsgBox("扫描--急停信号触发！", OK_ABORT);
			}
		}
	}
	else
	{
		d_run.m_bAbortError = FALSE;
		d_run.m_iAbortErrorCount = 0;
	}

	if (!g_AllFlag.m_bRunFlag) return;// 非运行状态不检查
		
	if (d_run.pInBit[IN_ALL_SYN]->Get()) //
	{
		if (!d_run.m_bAllSynError)
		{
			d_run.m_iAllSynErrorCount++;
			if (d_run.m_iAllSynErrorCount >= 3)
			{
				d_run.m_bAllSynError = TRUE;
				g_AllFlag.m_bAbort = TRUE;
				g_AllFlag.m_bStop = TRUE;
				g_AllFlag.m_bOvenStop = TRUE;
				d_run.AbortAllMtr();
				g_AutoOvenLoop.DoAbort();
				g_UserMsgBox.ShowUserMsgBox("扫描--正压保护信号报警！", OK_RED);
			}
		}
	}
	else
	{
		d_run.m_bAllSynError = FALSE;
		d_run.m_iAllSynErrorCount = 0;
	}
	static int nAvcErrorCount = 0;
	if (d_run.pInBit[IN_ALL_VAC]->Get()) //
	{
		nAvcErrorCount++;
		if (nAvcErrorCount == 3)
		{
			g_AllFlag.m_bStop = TRUE;
			g_AllFlag.m_bOvenStop = TRUE;
			d_run.AbortAllMtr();
			g_AutoOvenLoop.DoAbort();
			g_UserMsgBox.ShowUserMsgBox("扫描--负压保护信号报警！", OK_RED);
		}
	}
	else
	{
		nAvcErrorCount = 0;
	}

	static int nWaterErrorCount = 0;
	if (d_run.pInBit[IN_WATER_REDAY]->Get() && g_AllFlag.m_bWaterListenFlag) //
	{
		nWaterErrorCount++;
		if (nWaterErrorCount == 3)
		{
			g_AllFlag.m_bStop = TRUE;
			//g_AllFlag.m_bOvenStop = TRUE;
			g_UserMsgBox.ShowUserMsgBox("扫描--水流量报警！", OK_RED);
		}	
	}
	else
	{
		nWaterErrorCount = 0;
	}

	static int nWaterTErrorCount = 0;
	if (d_run.pInBit[IN_WATER_T_READY]->Get() && g_AllFlag.m_bWaterTListenFlag) //
	{
		nWaterTErrorCount++;
		if (nWaterTErrorCount == 3)
		{
			g_AllFlag.m_bStop = TRUE;
			//g_AllFlag.m_bOvenStop = TRUE;
			g_UserMsgBox.ShowUserMsgBox("扫描--水温报警！", OK_RED);
		}
	}
	else
	{
		nWaterTErrorCount = 0;
	}

	static int nNitrogenErrorCount = 0;
	if (!d_run.pInBit[IN_OVEN_NITROGEN]->Get() && g_AllFlag.m_bNitrogenListenFlag) //
	{
		nNitrogenErrorCount++;
		if (nNitrogenErrorCount == 3)
		{
			g_AllFlag.m_bStop = TRUE;
			//g_AllFlag.m_bOvenStop = TRUE;
			g_UserMsgBox.ShowUserMsgBox("扫描--氮气异常报警！", OK_RED);
		}
	}
	else
	{
		nNitrogenErrorCount = 0;
	}

	static int iAllOvenAramCount = 0;
	if (g_OvenData.IsAllAram() && g_AllFlag.m_bOvenTListenFlag)// 炉温报警
	{
		iAllOvenAramCount++;
		if (iAllOvenAramCount == 3)
		{
			g_AllFlag.m_bStop = TRUE;
			//g_AllFlag.m_bOvenStop = TRUE;
			g_UserMsgBox.ShowUserMsgBox("扫描--炉温异常！！", OK_RED);
		}
	}
	else
	{
		iAllOvenAramCount = 0;
	}


}

void DlgMainUiBond::OnPaint() 
{
	CPaintDC dc(this);
}


// 
void DlgMainUiBond::DoRXPart2PutOutFinished()
{
	//if (g_bCnntAppUseSocket)
	//{
	//	g_MySocket.DoSendMsg(SOCKET_ACK, SOCKET_BDTAB2_OUT_CLAW_OK);// ACK
	//}
	
	g_AllFlag.m_iEpCurPt = 1;
	g_AllFlag.m_iEpCurGrp = 1;
	g_AllFlag.m_iEpCurFd = 1;
	g_AllFlag.m_eEpTabPos = eEpPos;
	g_AllFlag.m_bEpOk = FALSE;
	g_InsData2.m_bInspectOk = FALSE;


	if (g_AllFlag.m_bPart1DnOk)
	{
		Sleep(200);
		if (g_AllFlag.m_bPart1DnOk) {

			g_AllFlag.m_bEpTabReady = TRUE;

			int x, y;
			g_ProgDataEp.GetPos(1, 1, x, y);
			d_run.pMtrEpTabX->MoveAbs(x);
			d_run.pMtrEpTabY->MoveAbs(y);
			d_run.pMtrEpTabX->WaitStop();
			d_run.pMtrEpTabY->WaitStop();
			Sleep(g_MachDat.GetPara(MACH_SJ_TAB_VAC_DELAY));
			d_run.pOutBit[OUT_EPTABLE_VAC]->On();// 
			if (g_bCnntAppUseSocket)
			{
				g_MySocket.DoSendMsg(SOCKET_EPTAB_IN_SAFE_POS, 0); // 发送消息给Part1——Part3不在上料位置
				Sleep(20);
				g_MySocket.DoSendMsg(SOCKET_BDTAB2_READY, 1); // 发送消息给Part2——Part3有料
			}
			else
			{
				d_run.pOutBit[OUT_TX_PART2]->Off();//输出到2号机——3号机上料结束
			}
			ManualRefresh();
			g_MySocket.DoSendMsg(SOCKET_BDTAB2_OUT_CLAW_OK, 0); // 上料完成重置信号
			g_Log.LogShow("Part3点胶台接料后检测到料片");

		}
		else
		{
			g_AllFlag.m_bEpTabReady = FALSE;
			g_AllFlag.m_bStop = TRUE;
			ManualRefresh();
			//if (!g_UserMsgBox.GetUserMsgFlag())
			if (g_AllFlag.m_bEpTabReady)
				g_UserMsgBox.ShowUserMsgBox("Part3点胶台接料后没有检测到料片！", OK_RED);
		}
	}
}

LRESULT DlgMainUiBond::OnUserNotifyMain( WPARAM wParam,LPARAM lParam )
{
	MainMsgMode mode = (MainMsgMode)wParam;
	switch (mode)
	{
		case ENABLE_ALL_BTN:
		{
				EnableAllBtn(lParam);
		}
		break;
		case DO_RECEIVE_STRIP:// 接收到Part1放料到点胶台的信号
		{
				DoRXPart2PutOutFinished();
		}
		break;
	}

	return 0;
}

LRESULT DlgMainUiBond::OnEndEdit(WPARAM wp,LPARAM lp)
{
	UINT iID = wp;
	switch (iID)
	{
	case IDC_EDIT_CUR_EP_GRP:
		g_AllFlag.m_iEpCurGrp = m_EditCurEpGrp.GetNval();
		MoveToEpPt();
		break;
	case IDC_EDIT_CUR_EP_PT:
		g_AllFlag.m_iEpCurPt = m_EditCurEpPt.GetNval();
		MoveToEpPt();
		break;
	case IDC_EDIT_CUR_EP_FD:
		g_AllFlag.m_iEpCurFd = m_EditCurEpFd.GetNval();
		MoveToEpPt();
		break;
	case IDC_EDIT_CUR_BD_GRP:
		//g_AllFlag.CurGroupBonded_A = m_EditCurBdGrp.GetNval();
		g_AllFlag.m_iCurBdRcGrp = m_EditCurBdGrp.GetNval();
		MoveToBdPt();
		break;
	case IDC_EDIT_CUR_BD_PT:
		//g_AllFlag.CurDieBonded_A = m_EditCurBdPt.GetNval();
		g_AllFlag.m_iCurBdRcPt = m_EditCurBdPt.GetNval();
		MoveToBdPt();
		break;
	case IDC_EDIT_CUR_BD_FD:
		g_AllFlag.CurFdBonded_A = m_EditCurBdFd.GetNval();
		MoveToBdPt();
		break;
	case IDC_EDIT_CUR_BD_GRP2:
		g_AllFlag.CurGroupBonded_B = m_EditCurBdGrp_B.GetNval();
		MoveToBdPt_B();
		break;
	case IDC_EDIT_CUR_BD_PT2:
		g_AllFlag.CurDieBonded_B = m_EditCurBdPt_B.GetNval();
		MoveToBdPt_B();
		break;
	case IDC_EDIT_CUR_BD_FD2:
		g_AllFlag.CurFdBonded_B = m_EditCurBdFd_B.GetNval();
		MoveToBdPt_B();
		break;
	case IDC_EDIT_CURMAGSLOT_R:
		g_AllFlag.m_iCurMagSlotR = m_EditCurSlotR.GetNval();
		g_AutoMagOut.JustSlotR(--g_AllFlag.m_iCurMagSlotR);
		break;
	}

	ManualRefresh();
	return 0;
}


void DlgMainUiBond::EnableAllBtn(BOOL bEnable)
{
	if (gDlgMainBondWnd)
	{
		gDlgMainBondWnd->EnableALlBtn(bEnable);
	}

	//pMtrContRotateP.EnableWindow(bEnable);
	//pMtrContRotateN.EnableWindow(bEnable);

	m_EditCurBdGrp.EnableWindow(bEnable);
	m_EditCurBdPt.EnableWindow(bEnable);
	m_EditCurBdFd.EnableWindow(bEnable);
	m_EditCurBdGrp_B.EnableWindow(bEnable);
	m_EditCurBdPt_B.EnableWindow(bEnable);
	m_EditCurBdFd_B.EnableWindow(bEnable);
	m_EditCurEpGrp.EnableWindow(bEnable);
	m_EditCurEpPt.EnableWindow(bEnable);
	m_EditCurEpFd.EnableWindow(bEnable);
	m_EditCurSlotR.EnableWindow(bEnable);
	m_BtnStart.EnableWindow(bEnable);

	for (int i=0;i<m_iMaxBtn;i++)
	{
		m_pAllBtn[i].EnableWindow(bEnable);
	}

	for (int i = 0; i < m_iMaxChk; i++)
	{
		m_pAllChk[i].EnableWindow(bEnable);
	}

	if (bEnable)
	{
		if (g_AutoOvenLoop.GetLoopStatus() == LOOP_STOP)// 烤炉相关线程停止后才显示
		{
			for (size_t i = 0; i < m_pVecOvenBtn.size(); i++)
			{
				m_pVecOvenBtn[i]->EnableWindow(bEnable);
			}
		}

		if (g_AllFlag.m_bDemoMode)
		{
			for (int i=0;i<m_iMaxChkSns;i++)
			{
				m_pAllChkSns[i].EnableWindow(bEnable);
			}
		}
		GetDlgItem(IDC_CHECK_DEMO)->EnableWindow(g_LogIn.GetCurLogLevel());
	}
	else
	{
		
		for (size_t i = 0; i < m_pVecOvenBtn.size(); i++)
		{
			m_pVecOvenBtn[i]->EnableWindow(bEnable);
		}
		
		for (int i=0;i<m_iMaxChkSns;i++)
		{
			m_pAllChkSns[i].EnableWindow(bEnable);
		}
		GetDlgItem(IDC_CHECK_DEMO)->EnableWindow(FALSE);
	}


	if (bEnable)
	{
		ManualRefresh();
	}
}

void DlgMainUiBond::OnBtnStart() 
{
	if (!d_run.Get_AllReadOk())
		return;

	if (g_AllFlag.m_bFirstRcTabOk == FALSE && g_MachDat.GetPara(MACH_JUMP_RC) == FALSE)
	{
		g_UserMsgBox.ShowUserMsgBox("第一次送跳线，请使用《手动放跳线》功能放好料带！");
		return;
	}

	if (g_ProgBdRc.GetPosTotal() == 0)
	{
		g_UserMsgBox.ShowUserMsgBox("跳线台没有编程", OK_RED);
		return ;
	}

	//// 废料筒判断
	//if (d_run.InBitIsValid(IN_SKIP_READY) && !d_run.InBitReady(IN_SKIP_READY) && !g_bOffLineWork)
	//{
	//	g_UserMsgBox.ShowUserMsgBox("未检测到废料筒");
	//	return;
	//}
	//if (d_run.InBitIsValid(IN_SKIP_FULL_READY) && d_run.InBitReady(IN_SKIP_FULL_READY) && !g_bOffLineWork)
	//{
	//	g_UserMsgBox.ShowUserMsgBox("废料筒已满！");
	//	return;
	//}

	if (g_ProgDataEp.GetPosTotal() == 0)
	{
		g_UserMsgBox.ShowUserMsgBox(MSG_NoEPProgData, OK_RED);
		return;
	}

	g_Log.LogArray("手动开始-------------------------------------------\\r\n\r\n");
	g_Log.LogShow("手动开始-------------------------------------------\\r\n\r\n");

	AfxBeginThread(ThreadAllAuto,this);

}

void DlgMainUiBond::OnBtnStop() 
{
	g_Log.LogArray("手动停止------------------------------\r\n\r\n");
	g_Log.LogShow("手动停止------------------------------\r\n\r\n");
	g_AllFlag.m_bStop = TRUE;
	//g_AllFlag.m_bAbort = TRUE;
}

void DlgMainUiBond::OnBnClickedCheckDemo()
{
	g_AllFlag.m_bDemoMode = IsDlgButtonChecked(IDC_CHECK_DEMO);
	if (g_AllFlag.m_bDemoMode)
	{
		for (int i=0;i<m_iMaxChkSns;i++)
		{
			m_pAllChkSns[i].EnableWindow(TRUE);
		}
	}
	else
	{
		for (int i=0;i<m_iMaxChkSns;i++)
		{
			m_pAllChkSns[i].EnableWindow(FALSE);
		}
	}
}

void DlgMainUiBond::OnBnClickedChkLastone()
{
	//g_AllFlag.m_bLastOne = IsDlgButtonChecked(IDC_CHK_LASTONE);
}

void DlgMainUiBond::OnBnClickedBtnBdPrpeGrp_B()
{
	--g_AllFlag.CurGroupBonded_B;
	g_AllFlag.CurDieBonded_B = 1;
	MoveToBdPt_B();
}


void DlgMainUiBond::OnBnClickedBtnBdNextGrp_B()
{
	++g_AllFlag.CurGroupBonded_B;
	g_AllFlag.CurDieBonded_B = 1;
	MoveToBdPt_B();
}


void DlgMainUiBond::OnBnClickedBtnBdPrepPt_B()
{
	--g_AllFlag.CurDieBonded_B;
	MoveToBdPt_B();
}


void DlgMainUiBond::OnBnClickedBtnBdNextPt_B()
{
	++g_AllFlag.CurDieBonded_B;
	MoveToBdPt_B();
}


void DlgMainUiBond::OnBnClickedBtnBdPrepFd_B()
{
	if (!g_ProgDataBd_B.m_bEnableFd)
	{
		return;
	}

	g_AllFlag.CurFdBonded_B -= 1;
	if (g_AllFlag.CurFdBonded_B < 1)
	{
		g_AllFlag.CurFdBonded_B = g_ProgDataBd_B.m_iTTFd;
		g_AllFlag.CurDieBonded_B -= 1;
		if (g_AllFlag.CurDieBonded_B < 1)
		{
			g_AllFlag.CurGroupBonded_B -= 1;
			if (g_AllFlag.CurGroupBonded_B < 1)
			{
				g_AllFlag.CurGroupBonded_B = 1;
				g_AllFlag.CurDieBonded_B = 1;
				g_AllFlag.CurFdBonded_B = 1;
			}
			else
			{
				g_AllFlag.CurDieBonded_B = g_ProgDataBd_B.GetPosTotal();
			}
		}
	}
	MoveToBdPt_B();
}

void DlgMainUiBond::OnBnClickedBtnBdNextFd_B()
{
	if (!g_ProgDataBd_B.m_bEnableFd)
	{
		return;
	}

	g_AllFlag.CurFdBonded_B += 1;
	if (g_AllFlag.CurFdBonded_B> g_ProgDataBd_B.m_iTTFd)
	{
		g_AllFlag.CurFdBonded_B = 1;
		g_AllFlag.CurDieBonded_B += 1;
		if (g_AllFlag.CurDieBonded_B > g_ProgDataBd_B.GetPosTotal())
		{
			g_AllFlag.CurGroupBonded_B += 1;
			if (g_AllFlag.CurGroupBonded_B > g_ProgDataBd_B.GetGroupTotal())
			{
				g_AllFlag.CurGroupBonded_B = g_ProgDataBd_B.GetGroupTotal();
				g_AllFlag.CurDieBonded_B = g_ProgDataBd_B.GetPosTotal();
			}
			else
			{
				g_AllFlag.CurDieBonded_B = 1;
			}
		}
	}

	MoveToBdPt_B();
}


void DlgMainUiBond::OnBnClickedBtnBdPrpeGrp()
{
	/*--g_AllFlag.CurGroupBonded_A;
	g_AllFlag.CurDieBonded_A = 1;*/
	--g_AllFlag.m_iCurBdRcGrp;
	g_AllFlag.m_iCurBdRcPt = 1;
	MoveToBdPt();
}


void DlgMainUiBond::OnBnClickedBtnBdNextGrp()
{
	/*++g_AllFlag.CurGroupBonded_A;
	g_AllFlag.CurDieBonded_A = 1;*/
	++g_AllFlag.m_iCurBdRcGrp;
	g_AllFlag.m_iCurBdRcPt = 1;
	MoveToBdPt();
}


void DlgMainUiBond::OnBnClickedBtnBdPrepPt()
{
	//--g_AllFlag.CurDieBonded_A;
	--g_AllFlag.m_iCurBdRcPt;
	MoveToBdPt();
}


void DlgMainUiBond::OnBnClickedBtnBdNextPt()
{
	//++g_AllFlag.CurDieBonded_A;
	++g_AllFlag.m_iCurBdRcPt;
	MoveToBdPt();
}



void DlgMainUiBond::OnBnClickedBtnBdPrepFd()
{
	if (!g_ProgDataBd.m_bEnableFd)
	{
		return;
	}

	g_AllFlag.CurFdBonded_A-=1;
	if (g_AllFlag.CurFdBonded_A < 1)
	{
		g_AllFlag.CurFdBonded_A = g_ProgDataBd.m_iTTFd;
		g_AllFlag.CurDieBonded_A-=1;
		if (g_AllFlag.CurDieBonded_A <1)
		{
			g_AllFlag.CurGroupBonded_A-=1;
			if (g_AllFlag.CurGroupBonded_A <1)
			{
				g_AllFlag.CurGroupBonded_A=1;
				g_AllFlag.CurDieBonded_A =1;
				g_AllFlag.CurFdBonded_A=1;
			}
			else
			{
				g_AllFlag.CurDieBonded_A = g_ProgDataBd.GetPosTotal();
			}
		}
	}
	MoveToBdPt();
}

void DlgMainUiBond::OnBnClickedBtnBdNextFd()
{
	if (!g_ProgDataBd.m_bEnableFd)
	{
		return;
	}

	g_AllFlag.CurFdBonded_A+=1;
	if (g_AllFlag.CurFdBonded_A > g_ProgDataBd.m_iTTFd)
	{
		g_AllFlag.CurFdBonded_A = 1;
		g_AllFlag.CurDieBonded_A+=1;
		if (g_AllFlag.CurDieBonded_A > g_ProgDataBd.GetPosTotal())
		{
			g_AllFlag.CurGroupBonded_A+=1;
			if (g_AllFlag.CurGroupBonded_A > g_ProgDataBd.GetGroupTotal())
			{
				g_AllFlag.CurGroupBonded_A=g_ProgDataBd.GetGroupTotal();
				g_AllFlag.CurDieBonded_A =g_ProgDataBd.GetPosTotal();
			}
			else
			{
				g_AllFlag.CurDieBonded_A =1;
			}
		}
	}

	MoveToBdPt();
}


void DlgMainUiBond::MoveToBdPt()
{
	if (g_ProgBdRc.GetPosTotal() <= 0)
	{
		g_AllFlag.m_iCurBdRcGrp = 1;
		g_AllFlag.m_iCurBdRcPt = 1;
		g_UserMsgBox.ShowUserMsgBox("贴跳线没有编程");
		return ;
	}

	if (g_AllFlag.m_iCurBdRcPt < 1)
	{
		g_AllFlag.m_iCurBdRcGrp--;
		if (g_AllFlag.m_iCurBdRcGrp >= 1)
		{
			g_AllFlag.m_iCurBdRcPt = g_ProgBdRc.GetPosTotal();
		}
		else
		{
			g_AllFlag.m_iCurBdRcPt = 1;
		}
	}

	if (g_AllFlag.m_iCurBdRcPt > g_ProgBdRc.GetPosTotal())
	{
		g_AllFlag.m_iCurBdRcGrp++;
		if (g_AllFlag.CurGroupBonded_A <= g_ProgBdRc.GetGroupTotal())
		{
			g_AllFlag.m_iCurBdRcPt = 1;
		}
		else
		{
			g_AllFlag.m_iCurBdRcPt = g_ProgBdRc.GetPosTotal();
		}

	}
	if (g_AllFlag.m_iCurBdRcGrp < 1)
	{
		g_AllFlag.m_iCurBdRcGrp = 1;
	}
	if (g_AllFlag.m_iCurBdRcGrp > g_ProgBdRc.GetGroupTotal())
	{
		g_AllFlag.m_iCurBdRcGrp = g_ProgBdRc.GetGroupTotal();
	}
	ManualRefresh();

	d_run.pMtrPkRcZ->MoveAbs(0);
	d_run.pMtrPkRcZ->WaitStop();

	int x,y;
	g_ProgBdRc.GetPos(g_AllFlag.m_iCurBdRcGrp,g_AllFlag.m_iCurBdRcPt,x,y);
	g_Log.LogShow2("当前组群:%d,当前点位:%d，x坐标:%d,y坐标:%d",
		g_AllFlag.m_iCurBdRcGrp,g_AllFlag.m_iCurBdRcPt,x,y);

	x += g_ProgBdRc.m_iBdOffX;
	y += g_ProgBdRc.m_iBdOffY;

	d_run.pMtrRcTabX->MoveAbs(x);
	d_run.pMtrRcTabY->MoveAbs(y);
	d_run.pMtrRcTabX->WaitStop();
	d_run.pMtrRcTabY->WaitStop();
}


void DlgMainUiBond::MoveToBdPt_B()
{
	if (g_ProgDataBd_B.GetPosTotal() <= 0)
	{
		g_AllFlag.CurFdBonded_B = 1;
		g_AllFlag.CurDieBonded_B = 1;
		g_AllFlag.CurGroupBonded_B = 1;
		g_UserMsgBox.ShowUserMsgBox("固晶没有编程");
		return;
	}
	if (g_AllFlag.CurFdBonded_B > g_ProgDataBd_B.m_iTTFd)
	{
		g_AllFlag.CurFdBonded_B = g_ProgDataBd_B.m_iTTFd;
	}
	if (g_AllFlag.CurFdBonded_B < 1)
	{
		g_AllFlag.CurFdBonded_B = 1;
	}

	if (g_AllFlag.CurDieBonded_B < 1)
	{
		g_AllFlag.CurGroupBonded_B--;
		if (g_AllFlag.CurGroupBonded_B >= 1)
		{
			g_AllFlag.CurDieBonded_B = g_ProgDataBd_B.GetPosTotal();
		}
		else
		{
			g_AllFlag.CurDieBonded_B = 1;
		}
	}
	if (g_AllFlag.CurDieBonded_B > g_ProgDataBd_B.GetPosTotal())
	{
		g_AllFlag.CurGroupBonded_B++;
		if (g_AllFlag.CurGroupBonded_B <= g_ProgDataBd_B.GetGroupTotal())
		{
			g_AllFlag.CurDieBonded_B = 1;
		}
		else
		{
			g_AllFlag.CurDieBonded_B = g_ProgDataBd_B.GetPosTotal();
		}

	}
	if (g_AllFlag.CurGroupBonded_B < 1)
	{
		g_AllFlag.CurGroupBonded_B = 1;
	}
	if (g_AllFlag.CurGroupBonded_B > g_ProgDataBd_B.GetGroupTotal())
	{
		g_AllFlag.CurGroupBonded_B = g_ProgDataBd_B.GetGroupTotal();
	}
	ManualRefresh();

	d_run.pMtrBdZ_B->MoveAbs(0);
	d_run.pMtrBdZ_B->WaitStop();

	int x, y;
	g_ProgDataBd_B.GetPos(g_AllFlag.CurGroupBonded_B, g_AllFlag.CurDieBonded_B, x, y);
	g_Log.LogShow2("当前组群:%d,当前点位:%d，x坐标:%d,y坐标:%d",
		g_AllFlag.CurGroupBonded_B, g_AllFlag.CurDieBonded_B, x, y);

	x += g_ProgDataBd_B.m_iBdOffX;
	y += g_ProgDataBd_B.m_iBdOffY;

	double mmx, mmy;
	int Fdx = 0, Fdy = 0;
	if (g_ProgDataBd_B.m_bEnableFd)
	{
		g_ProgDataBd_B.GetFdPos(g_AllFlag.CurFdBonded_B, mmx, mmy);
		Fdx = d_run.pMtrWHX_B->MmToPulse(mmx);
		Fdy = d_run.pMtrWHY_B->MmToPulse(mmy);
	}

	d_run.pMtrWHX_B->MoveAbs(x + Fdx);
	d_run.pMtrWHY_B->MoveAbs(y + Fdy);
	d_run.pMtrWHX_B->WaitStop();
	d_run.pMtrWHY_B->WaitStop();
}

void DlgMainUiBond::OnBnClickedChkDnPkClawReady()
{
	if (!g_AllFlag.m_bDemoMode) return;
	g_AllFlag.m_bDnPkClawReady = IsDlgButtonChecked(IDC_CHK_DN_PK_CLAW_READY);
}

// 1送料爪有料
void DlgMainUiBond::OnBnClickedChkSendClawReady()
{
	if (!g_AllFlag.m_bDemoMode) return;
	g_AllFlag.m_bSendClawReady_A = IsDlgButtonChecked(IDC_CHK_SEND_CLAW_READY);
	//DataSwapSys(1, SWAPdATA_BDTAB1_OUT_CLAW_READY, g_AllFlag.m_bSendClawReady);
}

// 2送料爪有料
void DlgMainUiBond::OnBnClickedChkSendClaw2Ready()
{
	if (!g_AllFlag.m_bDemoMode) return;
	g_AllFlag.m_bSendClawReady_B = IsDlgButtonChecked(IDC_CHK_SEND_CLAW2_READY);
	g_MySocket.DoSendMsg(SOCKET_DB2_OUT_CLAW, g_AllFlag.m_bSendClawReady_B);
}

void DlgMainUiBond::OnBnClickedChkSjtabReady()
{
	//if (!g_AllFlag.m_bDemoMode) return;
	g_AllFlag.m_bDnSjTabReady = IsDlgButtonChecked(IDC_CHK_SJTAB_READY);
	if (g_AllFlag.m_bDnSjTabReady)
	{
		d_run.pOutBit[OUT_SJ_TAB_VAC]->On();
	}
	else
	{
		d_run.pOutBit[OUT_SJ_TAB_VAC]->Off();
	}
}

void DlgMainUiBond::OnBnClickedChkDnCurForSj()
{
	g_AllFlag.m_bDnCurForSj = IsDlgButtonChecked(IDC_CHK_DN_CUR_FOR_SJ);
}

void DlgMainUiBond::OnBnClickedChkDnSjOk()
{
	g_AllFlag.m_bDnSjOk = IsDlgButtonChecked(IDC_CHK_DN_SJ_OK);
}

void DlgMainUiBond::OnBnClickedChkDnSjInsOk()
{
	g_InsData2.m_bInspectOk = IsDlgButtonChecked(IDC_CHK_DN_SJ_INS_OK);
}

void DlgMainUiBond::OnBnClickedChkBdtabReady()
{
//	if (!g_AllFlag.m_bDemoMode) return;
	g_AllFlag.m_bBdStripReady_A = IsDlgButtonChecked(IDC_CHK_BDTAB_READY);
	if (g_AllFlag.m_bBdStripReady_A)
	{
		d_run.pOutBit[OUT_BD_TAB_VAC]->On();
	}
	else
	{
		d_run.pOutBit[OUT_BD_TAB_VAC]->Off();
	}

}


void DlgMainUiBond::OnBnClickedChkBdOk()
{
	g_AllFlag.m_bBdOk_A = IsDlgButtonChecked(IDC_CHK_BD_OK);
}

// 固晶台2在预进料位置check
void DlgMainUiBond::OnBnClickedChkBdtab2InSafePos()
{
	if (!g_AllFlag.m_bDemoMode) return;
	g_AllFlag.m_bPart2TabInSafePos = IsDlgButtonChecked(IDC_CHK_BDTAB2_IN_SAFE_POS);

	g_MySocket.DoSendMsg(SOCKET_BDTAB2_IN_SAFE_POS, g_AllFlag.m_bPart2TabInSafePos);
}

// 固晶台2在上料位check
void DlgMainUiBond::OnBnClickedChkBdtab2InInputPos()
{
	if (!g_AllFlag.m_bDemoMode) return;
	g_AllFlag.m_bPart2TabInPosReady = IsDlgButtonChecked(IDC_CHK_BDTAB2_IN_INPUT_POS);

	g_MySocket.DoSendMsg(SOCKET_EPTAB_IN_SAFE_POS, g_AllFlag.m_bPart2TabInPosReady);
}


void DlgMainUiBond::OnBnClickedBtnWfChg()
{
}

void DlgMainUiBond::OnBnClickedBtnWfChgB()
{
}


void DlgMainUiBond::BtnWfSrch()
{
	g_AllFlag.m_bSingleWfSerach_A = TRUE;
	g_AllFlag.m_bRunFlag = TRUE;
	g_AllFlag.m_bAbort = FALSE;
	g_AllFlag.m_bStop = FALSE;
	EnableAllBtn(FALSE);

	g_AutoDbWf_A.Reset();

	AfxBeginThread(ThreadAutoDbWf_A,NULL);

	Sleep(100);


	int rt = 1;
	while (rt)
	{	
		rt = 0;
		rt += g_AllFlag.m_bDbWfIsRuning_A;
		DoEvent();
		Sleep(100);
	}
	EnableAllBtn(TRUE);

	g_AllFlag.m_bRunFlag = FALSE;
	g_AllFlag.m_bSingleWfSerach_A = FALSE;
}

void DlgMainUiBond::OnBnClickedBtnWfSrch()
{
	if (!d_run.Get_AllReadOk()) return ;

	m_iSingleBtn = BtnWfSrch_THRID;
	AfxBeginThread(ThreadStartSingle, this);
}

void DlgMainUiBond::BtnWfSrchStart()
{
	g_AllFlag.m_bSingleWfSerachStart_A = TRUE;
	g_AllFlag.m_bRunFlag = TRUE;
	g_AllFlag.m_bAbort = FALSE;
	g_AllFlag.m_bStop = FALSE;
	EnableAllBtn(FALSE);


	AfxBeginThread(ThreadAutoDbWf_A, NULL);

	Sleep(100);


	int rt = 1;
	while (rt)
	{
		rt = 0;
		rt += g_AllFlag.m_bDbWfIsRuning_A;
		DoEvent();
		Sleep(100);
	}
	EnableAllBtn(TRUE);

	g_AllFlag.m_bRunFlag = FALSE;
	g_AllFlag.m_bSingleWfSerachStart_A = FALSE;

	g_AutoDbWf_A.Reset();
}

void DlgMainUiBond::OnBnClickedBtnWfSrchStart()
{
	if (!d_run.Get_AllReadOk()) return;

	if (g_MachDat.GetPara(MACH_WF_SRH_MODE) == 0)
	{
		g_UserMsgBox.ShowUserMsgBox(MSG_WFSearchIsOff, OK_YEW);
		return;
	}
	m_iSingleBtn = BtnWfSrchStart_THRID;
	AfxBeginThread(ThreadStartSingle, this);
}

void DlgMainUiBond::BtnNextWf()
{
	g_AllFlag.m_bSingleWfNextDie_A = TRUE;
	g_AllFlag.m_bRunFlag = TRUE;
	g_AllFlag.m_bAbort = FALSE;
	g_AllFlag.m_bStop = FALSE;
	EnableAllBtn(FALSE);


	AfxBeginThread(ThreadAutoDbWf_A, NULL);

	Sleep(100);


	int rt = 1;
	while (rt)
	{
		rt = 0;
		rt += g_AllFlag.m_bDbWfIsRuning_A;
		DoEvent();
		Sleep(100);
	}
	EnableAllBtn(TRUE);

	g_AllFlag.m_bRunFlag = FALSE;
	g_AllFlag.m_bSingleWfNextDie_A = FALSE;
}

void DlgMainUiBond::OnBnClickedBtnNextWf()
{
	if (!d_run.Get_AllReadOk()) return;

	if (g_MachDat.GetPara(MACH_WF_SRH_MODE) == 0)
	{
		g_UserMsgBox.ShowUserMsgBox(MSG_WFSearchIsOff, OK_YEW);
		return;
	}

	m_iSingleBtn = BtnNextWf_THRID;
	AfxBeginThread(ThreadStartSingle, this);
}

void DlgMainUiBond::BtnWfSrchTest()
{
	g_AllFlag.m_bSingleWfTestDie_A = TRUE;
	g_AllFlag.m_bRunFlag = TRUE;
	g_AllFlag.m_bAbort = FALSE;
	g_AllFlag.m_bStop = FALSE;
	EnableAllBtn(FALSE);


	AfxBeginThread(ThreadAutoDbWf_A,NULL);

	Sleep(100);


	int rt = 1;
	while (rt)
	{	
		rt = 0;
		rt += g_AllFlag.m_bDbWfIsRuning_A;
		DoEvent();
		Sleep(100);
	}
	EnableAllBtn(TRUE);

	g_AllFlag.m_bRunFlag = FALSE;
	g_AllFlag.m_bSingleWfTestDie_A = FALSE;
}

void DlgMainUiBond::OnBnClickedBtnWfSrchTest()
{
	if (!d_run.Get_AllReadOk()) return ;

	if (g_MachDat.GetPara(MACH_WF_SRH_MODE) == 0)
	{
		g_UserMsgBox.ShowUserMsgBox(MSG_WFSearchIsOff,OK_YEW);
		return;
	}
	
	m_iSingleBtn = BtnWfSrchTest_THRID;
	AfxBeginThread(ThreadStartSingle, this);
}

void DlgMainUiBond::OnBnClickedBtnClearCollet()
{	
	if (!d_run.Get_AllReadOk()) return;

	d_run.pMtrBdZ->ConstMove(0,5);
	d_run.pMtrBdZ->WaitStop();

	d_run.pMtrBdR->ConstMove(g_MachDat.GetPara(MACH_BA_CLEAR_POS), 5);
	while(d_run.pMtrBdR->IsMoving());
	Sleep(100);
	g_AllFlag.SetBAPickFlag(FALSE);
	d_run.Out_ColletBlow_On();
	Sleep(100);
	d_run.Out_ColletBlow_Off();
	Sleep(100);
	d_run.Out_ColletBlow_On();
	Sleep(100);
	d_run.Out_ColletBlow_Off();
	Sleep(100);
	d_run.Out_ColletBlow_On();

	int rtn = g_UserMsgBox.ShowUserMsgBox("A#吸嘴吹气中......!");
	d_run.Out_ColletBlow_Off();
}

void DlgMainUiBond::OnBnClickedBtnWhRealg()
{
	if (!d_run.Get_AllReadOk()) return ;
	if (!g_AllFlag.m_bBdStripReady_A)
	{
		g_UserMsgBox.ShowUserMsgBox("A固晶台没料", OK_YEW);
		return;
	}

	if (g_MachDat.GetPara(MACH_BD_ALG_MODE) == 0) //
	{
		g_UserMsgBox.ShowUserMsgBox(MSG_WHAlgIsOff,OK_YEW);
		return;
	}

	g_AllFlag.m_bSingleBdAlg_A = TRUE;
	g_AllFlag.m_bRunFlag = TRUE;
	g_AllFlag.m_bAbort = FALSE;
	g_AllFlag.m_bStop = FALSE;
	EnableAllBtn(FALSE);


	AfxBeginThread(ThreadAutoDbWh_A,NULL);

	Sleep(100);


	int rt = 1;
	while (rt)
	{	
		rt = 0;
		rt += g_AllFlag.m_bDbWhIsRuning_A;
		DoEvent();
		Sleep(100);
	}
	EnableAllBtn(TRUE);

	g_AllFlag.m_bRunFlag = FALSE;
	g_AllFlag.m_bSingleBdAlg_A = FALSE;
}

void DlgMainUiBond::BtnDieBdStep()
{
	g_AllFlag.m_bSingleStepBd_A = TRUE;
	g_AllFlag.m_bRunFlag = TRUE;
	g_AllFlag.m_bAbort = FALSE;
	g_AllFlag.m_bStop = FALSE;
	g_AllFlag.m_bCanBd_A = TRUE;
	EnableAllBtn(FALSE);

	AfxBeginThread(ThreadAutoDbWh_A,NULL);
	AfxBeginThread(ThreadAutoDbDb_A,NULL);
	AfxBeginThread(ThreadAutoDbWf_A,NULL);

	Sleep(100);


	int rt = 1;
	while (rt)
	{	
		Sleep(100);
		rt = 0;
		rt += g_AllFlag.m_bDbWhIsRuning_A;
		rt += g_AllFlag.m_bDbDbIsRuning_A;
		rt += g_AllFlag.m_bDbWfIsRuning_A;
		DoEvent();
	}
	EnableAllBtn(TRUE);

	g_AllFlag.m_bRunFlag = FALSE;
	g_AllFlag.m_bSingleStepBd_A = FALSE;
}

void DlgMainUiBond::OnBnClickedBtnDieBdStep()
{
	if (!d_run.Get_AllReadOk()) return ;
	if (g_ProgDataBd.GetPosTotal() == 0) 
	{
		g_UserMsgBox.ShowUserMsgBox("A固晶没有编程！",OK_YEW);
		return ;
	}
	if (!g_AllFlag.m_bBdStripReady_A)
	{
		g_UserMsgBox.ShowUserMsgBox("A固晶没有料片！",OK_YEW);
		return;
	}
	if (g_AllFlag.m_bBdOk_A)
	{
		g_UserMsgBox.ShowUserMsgBox(" A固晶已完成！");
		return;
	}
	
	m_iSingleBtn = BtnDieBdStep_THRID;
	AfxBeginThread(ThreadStartSingle, this);
}


void DlgMainUiBond::DieBdSig()
{
	g_AllFlag.m_bSingleBd_A = TRUE;
	g_AllFlag.m_bRunFlag = TRUE;
	g_AllFlag.m_bAbort = FALSE;
	g_AllFlag.m_bStop = FALSE;
	g_AllFlag.m_bCanBd_A = TRUE;
	EnableAllBtn(FALSE);

	AfxBeginThread(ThreadAutoDbWh_A,NULL);
	AfxBeginThread(ThreadAutoDbDb_A,NULL);
	AfxBeginThread(ThreadAutoDbWf_A,NULL);

	Sleep(100);

	int rt = 1;
	while (rt)
	{	
		Sleep(300);
		rt = 0;
		rt += g_AllFlag.m_bDbWhIsRuning_A;
		rt += g_AllFlag.m_bDbDbIsRuning_A;
		rt += g_AllFlag.m_bDbWfIsRuning_A;
		DoEvent();
	}
	EnableAllBtn(TRUE);

	g_AllFlag.m_bRunFlag = FALSE;
	g_AllFlag.m_bSingleBd_A = FALSE;
}

void DlgMainUiBond::OnBnClickedBtnDieBdSig()
{
	if (!d_run.Get_AllReadOk()) return;
	if (g_ProgDataBd.GetPosTotal() == 0)
	{
		g_UserMsgBox.ShowUserMsgBox("A固晶没有编程！", OK_YEW);
		return;
	}
	if (!g_AllFlag.m_bBdStripReady_A)
	{
		g_UserMsgBox.ShowUserMsgBox("A固晶没有料片！", OK_YEW);
		return;
	}
	if (g_AllFlag.m_bBdOk_A)
	{
		g_UserMsgBox.ShowUserMsgBox(" A固晶已完成！");
		return;
	}

	m_iSingleBtn = BTN_DBSig_THRID;
	AfxBeginThread(ThreadStartSingle, this);
	return;
}

void DlgMainUiBond::BtnDieBdAuto()
{
	d_run.LED_Green();
	g_AllFlag.m_bSingleAutoBd_A = TRUE;
	g_AllFlag.m_bRunFlag = TRUE;
	g_AllFlag.m_bAbort = FALSE;
	g_AllFlag.m_bStop = FALSE;
	g_AllFlag.m_bCanBd_A = TRUE;
	EnableAllBtn(FALSE);

	AfxBeginThread(ThreadAutoDbWh_A,NULL);
	AfxBeginThread(ThreadAutoDbDb_A,NULL);
	AfxBeginThread(ThreadAutoDbWf_A,NULL);

	Sleep(100);


	int rt = 1;
	while (rt)
	{	
		Sleep(100);
		rt = 0;
		rt += g_AllFlag.m_bDbWhIsRuning_A;
		rt += g_AllFlag.m_bDbDbIsRuning_A;
		rt += g_AllFlag.m_bDbWfIsRuning_A;
		DoEvent();
	}
	EnableAllBtn(TRUE);

	d_run.LED_Yellow();

	g_AllFlag.m_bRunFlag = FALSE;
	g_AllFlag.m_bSingleAutoBd_A = FALSE;
}

void DlgMainUiBond::OnBnClickedBtnDieBdAuto()
{
	if (!d_run.Get_AllReadOk()) return;
	if (g_ProgDataBd.GetPosTotal() == 0)
	{
		g_UserMsgBox.ShowUserMsgBox("A固晶没有编程！", OK_YEW);
		return;
	}
	if (!g_AllFlag.m_bBdStripReady_A)
	{
		g_UserMsgBox.ShowUserMsgBox("A固晶没有料片！", OK_YEW);
		return;
	}
	if (g_AllFlag.m_bBdOk_A)
	{
		g_UserMsgBox.ShowUserMsgBox(" A固晶已完成！");
		return;
	}

	m_iSingleBtn = BtnDieBdAuto_THRID;
	AfxBeginThread(ThreadStartSingle, this);
}

void DlgMainUiBond::OnBnClickedBtnChangeBdtab()
{
	d_run.pMtrWHX->MoveAbs(g_MachDat.GetPara(MACH_BDTAB_INPUT_X));
	d_run.pMtrWHY->MoveAbs(g_MachDat.GetPara(MACH_BDTAB_INPUT_Y));
	d_run.pMtrWHX->WaitStop();
	d_run.pMtrWHY->WaitStop();
	if (IDOK == g_UserMsgBox.ShowUserMsgBox(MSG_WHChange, OK_CAN_YEW))
	{
		g_AllFlag.m_bBdStripReady_A = TRUE;
		g_AllFlag.CurGroupBonded_A = 1;
		g_AllFlag.CurDieBonded_A = 1;
		g_AllFlag.CurFdBonded_A = 1;
		g_AllFlag.m_bBdOk_A = FALSE;
	}
}

void DlgMainUiBond::OnBnClickedBtnDieBdAuto3()
{
	g_AutoDbWf_A.Reset();
	//g_AutoDbWf.m_MapPosList.RemoveAll();
}

POSITION pos;
void DlgMainUiBond::OnBnClickedBtnDieBdAuto4()
{
	WFMapPos wfPos;
	if (!g_AutoDbWf_A.m_MapPosList.IsEmpty())
	{
		pos = g_AutoDbWf_A.m_MapPosList.GetHeadPosition();
		wfPos = g_AutoDbWf_A.m_MapPosList.GetAt(pos);
		d_run.pMtrWFX->MoveAbs(wfPos.wfx);
		d_run.pMtrWFY->MoveAbs(wfPos.wfy);
		d_run.pMtrWFX->WaitStop();
		d_run.pMtrWFY->WaitStop();
	}
}


void DlgMainUiBond::OnBnClickedBtnDieBdAuto5()
{
	WFMapPos wfPos;
	if (!g_AutoDbWf_A.m_MapPosList.IsEmpty())
	{
		if (!pos)
		{
			return;
		}
		g_AutoDbWf_A.m_MapPosList.GetNext(pos);

		if (pos == 0)
		{
			return;
		}
		wfPos = g_AutoDbWf_A.m_MapPosList.GetAt(pos);
		d_run.pMtrWFX->MoveAbs(wfPos.wfx);
		d_run.pMtrWFY->MoveAbs(wfPos.wfy);
		d_run.pMtrWFX->WaitStop();
		d_run.pMtrWFY->WaitStop();
	}
}

void DlgMainUiBond::BtnSingleDnPk()
{
	g_AllFlag.m_bSingleDnPk = TRUE;
	g_AllFlag.m_bRunFlag = TRUE;
	g_AllFlag.m_bAbort = FALSE;
	g_AllFlag.m_bStop = FALSE;
	EnableAllBtn(FALSE);

	AfxBeginThread(ThreadAutoPkDn,NULL);

	Sleep(100);


	int rt = 1;
	while (rt)
	{	
		rt = 0;
		rt += g_AllFlag.m_bPkDnIsRunning;
		DoEvent();
		Sleep(100);
	}
	EnableAllBtn(TRUE);

	g_AllFlag.m_bRunFlag = FALSE;
	g_AllFlag.m_bSingleDnPk = FALSE;
}

void DlgMainUiBond::OnBnClickedBtnSingleDnPk()
{
	if (!d_run.Get_AllReadOk())	return;

	if (g_AllFlag.m_bDnSjTabReady)
	{
		g_UserMsgBox.ShowUserMsgBox("下片刷胶台有料",OK_YEW);
		return;
	}

	m_iSingleBtn = BtnSingleDnPk_THRID;
	AfxBeginThread(ThreadStartSingle, this);
	
}

void DlgMainUiBond::BtnSingleDnSj()
{
	g_AllFlag.m_bSingleDnSj = TRUE;
	g_AllFlag.m_bRunFlag = TRUE;
	g_AllFlag.m_bAbort = FALSE;
	g_AllFlag.m_bStop = FALSE;
	EnableAllBtn(FALSE);

	AfxBeginThread(ThreadAutoPkDn,NULL);

	Sleep(100);


	int rt = 1;
	while (rt)
	{	
		rt = 0;
		rt += g_AllFlag.m_bPkDnIsRunning;
		DoEvent();
		Sleep(100);
	}
	EnableAllBtn(TRUE);

	g_AllFlag.m_bRunFlag = FALSE;
	g_AllFlag.m_bSingleDnSj = FALSE;
}

void DlgMainUiBond::OnBnClickedBtnSingleDnSj()
{
	if (!d_run.Get_AllReadOk())	return;
	if (!g_AllFlag.m_bDnSjTabReady)
	{
		g_UserMsgBox.ShowUserMsgBox("下片刷胶台没有料",OK_YEW);
		return;
	}
	if (g_AllFlag.m_bDnSjOk)
	{
		g_UserMsgBox.ShowUserMsgBox("下片刷胶已完成",OK_YEW);
		return;
	}

	m_iSingleBtn = BtnSingleDnSj_THRID;
	AfxBeginThread(ThreadStartSingle, this);
}

void DlgMainUiBond::BtnSingleDnSjInspect()
{
	g_AllFlag.m_bSingleDnSjInspect = TRUE;
	g_AllFlag.m_bRunFlag = TRUE;
	g_AllFlag.m_bAbort = FALSE;
	g_AllFlag.m_bStop = FALSE;
	EnableAllBtn(FALSE);

	g_InsData1.m_bInspectOk = FALSE;

	AfxBeginThread(ThreadAutoPkDn, NULL);

	Sleep(100);


	int rt = 1;
	while (rt)
	{
		rt = 0;
		rt += g_AllFlag.m_bPkDnIsRunning;
		DoEvent();
		Sleep(100);
	}
	EnableAllBtn(TRUE);

	g_AllFlag.m_bRunFlag = FALSE;
	g_AllFlag.m_bSingleDnSjInspect = FALSE;
}

void DlgMainUiBond::OnBnClickedBtnSingleDnSjInspect()
{
	if (!d_run.Get_AllReadOk())	return;

	if (!g_AllFlag.m_bDnSjTabReady)
	{
		g_UserMsgBox.ShowUserMsgBox("下片刷胶台没料！", OK_YEW);
		return;
	}
	if (!g_AllFlag.m_bDnSjOk)
	{
		g_UserMsgBox.ShowUserMsgBox("下片刷胶未完成！", OK_YEW);
		return;
	}
	if (!g_MachDat.GetPara(MACH_ENABLE_INSPECT))
	{
		g_UserMsgBox.ShowUserMsgBox("刷胶检测未开启！", OK_YEW);
		return;
	}

	m_iSingleBtn = BtnSingleDnSjInspect_THRID;
	AfxBeginThread(ThreadStartSingle, this);
}

void DlgMainUiBond::BtnSginleSjtabOut()
{
	g_AllFlag.m_bSingleSjTabOut = TRUE;
	g_AllFlag.m_bRunFlag = TRUE;
	g_AllFlag.m_bAbort = FALSE;
	g_AllFlag.m_bStop = FALSE;
	EnableAllBtn(FALSE);

	AfxBeginThread(ThreadAutoPkDn, NULL);

	Sleep(100);


	int rt = 1;
	while (rt)
	{
		rt = 0;
		rt += g_AllFlag.m_bPkDnIsRunning;
		DoEvent();
		Sleep(100);
	}
	EnableAllBtn(TRUE);

	g_AllFlag.m_bRunFlag = FALSE;
	g_AllFlag.m_bSingleSjTabOut = FALSE;
}

void DlgMainUiBond::OnBnClickedBtnSginleSjtabOut()
{
	if (!d_run.Get_AllReadOk())	return;
	if (!g_AllFlag.m_bDnSjTabReady)
	{
		g_UserMsgBox.ShowUserMsgBox("下片刷胶台没有料", OK_YEW);
		return;
	}
	if (g_AllFlag.m_bDnPkClawReady)
	{
		g_UserMsgBox.ShowUserMsgBox("下片取料爪有料", OK_YEW);
		return;
	}
	if (!g_AllFlag.m_bDnSjOk)
	{
		g_UserMsgBox.ShowUserMsgBox("下片刷胶未完成", OK_YEW);
		return;
	}

	m_iSingleBtn = BtnSginleSjtabOut_THRID;
	AfxBeginThread(ThreadStartSingle, this);
}

void DlgMainUiBond::BtnSingleBdtabInput()
{
	g_AllFlag.m_bSingleBdTabIn = TRUE;
	g_AllFlag.m_bRunFlag = TRUE;
	g_AllFlag.m_bAbort = FALSE;
	g_AllFlag.m_bStop = FALSE;
	EnableAllBtn(FALSE);

	AfxBeginThread(ThreadEpTabOut,NULL);
	AfxBeginThread(ThreadAutoBdTab1,NULL);

	Sleep(100);


	int rt = 1;
	while (rt)
	{	
		rt = 0;
		rt += g_AllFlag.m_bEpTabOutIsRuning;
		rt += g_AllFlag.m_bBdTabIsRunning_A;
		DoEvent();
		Sleep(100);
	}
	EnableAllBtn(TRUE);

	g_AllFlag.m_bRunFlag = FALSE;
	g_AllFlag.m_bSingleBdTabIn = FALSE;
}

void DlgMainUiBond::OnBnClickedBtnSingleBdtabInput()
{
	//if (!d_run.Get_AllReadOk())	return;
	if (g_AllFlag.m_bBdStripReady_A)
	{
		g_UserMsgBox.ShowUserMsgBox(" 固晶台有料！",OK_YEW);
		return;
	}

	if (!g_InsData2.m_bInspectOk)
	{
		g_UserMsgBox.ShowUserMsgBox("点胶检测未完成",OK_YEW);
		return;
	}

	if (!g_AllFlag.m_bDnPkClawReady)
	{
		g_UserMsgBox.ShowUserMsgBox("取料爪没料", OK_YEW);
		return;
	}
	
	m_iSingleBtn = BtnSingleBdtabInput_THRID;
	AfxBeginThread(ThreadStartSingle, this);
}

void DlgMainUiBond::BtnSingleBdtabOutput()
{
	g_AllFlag.m_bSingleBdTabOut = TRUE;
	g_AllFlag.m_bRunFlag = TRUE;
	g_AllFlag.m_bAbort = FALSE;
	g_AllFlag.m_bStop = FALSE;
	EnableAllBtn(FALSE);

	AfxBeginThread(ThreadAutoBdTab1Out,NULL);
	AfxBeginThread(ThreadAutoBdTab1,NULL);

	Sleep(100);


	int rt = 1;
	while (rt)
	{	
		rt = 0;
		rt += g_AllFlag.m_bBdTabOutIsRuning_A;
		rt += g_AllFlag.m_bBdTabIsRunning_A;
		DoEvent();
		Sleep(100);
	}
	EnableAllBtn(TRUE);

	g_AllFlag.m_bRunFlag = FALSE;
	g_AllFlag.m_bSingleBdTabOut = FALSE;
}

void DlgMainUiBond::OnBnClickedBtnSingleBdtabOutput()
{
	if (!d_run.Get_AllReadOk())	return;
	
	if (!g_AllFlag.m_bBdStripReady_A)
	{
		g_UserMsgBox.ShowUserMsgBox("A固晶台没有料", OK_YEW);
		return;
	}

	if (g_AllFlag.m_bSendClawReady_A)
	{
		g_UserMsgBox.ShowUserMsgBox("A固晶送料爪有料",OK_YEW);
		return;
	}

	if (!g_AllFlag.m_bBdOk_A)
	{
		g_UserMsgBox.ShowUserMsgBox("A固晶未完成", OK_YEW);
		return;
	}

	// A固晶出料不安全，把B固晶台移动到预进料位置
	if (!d_run.BdTabOutIsSafe())
	{
		g_AutoBdTab2Out.SendClawUpDown(FALSE);
		d_run.pMtrWHX_B->MoveAbs(g_MachDat.GetPageXPara(MACH_BDTAB_PREP_INPUT_X, 1), g_MachDat.GetPageXPara(MACH_BDTAB_INOUT_X_VEL, 1));
		d_run.pMtrWHY_B->MoveAbs(g_MachDat.GetPageXPara(MACH_BDTAB_PREP_INPUT_Y, 1), g_MachDat.GetPageXPara(MACH_BDTAB_INOUT_Y_VEL, 1));
		d_run.pMtrWHX_B->WaitStop();
		d_run.pMtrWHY_B->WaitStop();
	}
	
	m_iSingleBtn = BtnSingleBdtabOutput_THRID;
	AfxBeginThread(ThreadStartSingle, this);
}


void DlgMainUiBond::OnBnClickedBtnBdtadToSafePos()
{
	if (!d_run.Get_AllReadOk())	return;
	d_run.pMtrWHX->MoveAbs(g_MachDat.GetPara(MACH_BDTAB_PREP_OUTPUT_X));
	d_run.pMtrWHY->MoveAbs(g_MachDat.GetPara(MACH_BDTAB_PREP_OUTPUT_Y));
	d_run.pMtrWHX->WaitStop();
	d_run.pMtrWHY->WaitStop();

	//g_MySocket.DoSendMsg(SOCKET_EPTAB_IN_SAFE_POS, 1);
	//DataSwapSys(1,SWAPdATA_BDTAB1_IN_SAFE_POS,1);
}

void DlgMainUiBond::BtnSingleBdtab2Input()
{
	g_AllFlag.m_bSingleBdTabIn_B = TRUE;
	g_AllFlag.m_bAbort = FALSE;
	g_AllFlag.m_bStop = FALSE;
	g_AllFlag.m_bRunFlag = TRUE;
	EnableAllBtn(FALSE);

	AfxBeginThread(ThreadAutoBdTab1Out, NULL);
	Sleep(100);

	while (g_AllFlag.m_bBdTabOutIsRuning_A)
	{
		Sleep(100);
		DoEvent();
	}

	EnableAllBtn(TRUE);
	g_AllFlag.m_bRunFlag = FALSE;
	g_AllFlag.m_bSingleBdTabIn_B = FALSE;
	

	//g_MySocket.DoSendMsg(SOCKET_REQ_BDTAB2_MOVE,2);//请求固晶台2移动到预出料位置
	/*CWnd* hwnd = FindWindow(NULL, "程序2");
	::SendMessage(hwnd->GetSafeHwnd(), WM_USER_BDTAB2_INPUT, 2, 0);*/
}

// 固晶台2进料 [2022-11-16 Pizhufan]
void DlgMainUiBond::OnBnClickedBtnSingleBdtab2Input()
{
	if (!d_run.Get_AllReadOk())	return;

	if (g_AllFlag.m_bBdStripReady_B)
	{
		g_UserMsgBox.ShowUserMsgBox("固晶台2有料", OK_YEW);
		return;
	}

	if (!g_AllFlag.m_bSendClawReady_A)
	{
		g_UserMsgBox.ShowUserMsgBox("1送料爪没料",OK_YEW);
		return;
	}

	// B固晶进料料是否安全，不安全则把A固晶台移动到安全位置 [2022-9-28 Pizhufan]
	if (!g_AutoBdTab2.BdTabInIsSafe())
	{
		g_AutoBdTab1Out.SendClawUpDown(FALSE);
		d_run.pMtrWHX->MoveAbs(g_MachDat.GetPara(MACH_BDTAB_PREP_OUTPUT_X));
		d_run.pMtrWHY->MoveAbs(g_MachDat.GetPara(MACH_BDTAB_PREP_OUTPUT_X));

		d_run.pMtrWHX->WaitStop();
		d_run.pMtrWHY->WaitStop();
	}

	g_AutoBdTab2Out.SendClawUpDown(FALSE);
	d_run.pMtrWHX_B->MoveAbs(g_MachDat.GetPageXPara(MACH_BDTAB_INPUT_X, 1), g_MachDat.GetPageXPara(MACH_BDTAB_INOUT_X_VEL, 1));
	d_run.pMtrWHY_B->MoveAbs(g_MachDat.GetPageXPara(MACH_BDTAB_INPUT_Y, 1), g_MachDat.GetPageXPara(MACH_BDTAB_INOUT_Y_VEL, 1));
	d_run.pMtrWHX_B->WaitStop();
	d_run.pMtrWHY_B->WaitStop();
	g_AllFlag.m_eBdTabPos_B = eInPos;

	m_iSingleBtn = BtnSingleBdtab2Input_THRID;
	AfxBeginThread(ThreadStartSingle, this);
}

// 固晶台2出料
void DlgMainUiBond::OnBnClickedBtnSingleBdtab2Output()
{
	if (!d_run.Get_AllReadOk())	return;

	if (!g_AllFlag.m_bBdStripReady_B)
	{
		g_UserMsgBox.ShowUserMsgBox("B固晶台没有料", OK_YEW);
		return;
	}

	if (g_AllFlag.m_bSendClawReady_B)
	{
		g_UserMsgBox.ShowUserMsgBox("B固晶送料爪有料", OK_YEW);
		return;
	}

	if (!g_AllFlag.m_bBdOk_B)
	{
		g_UserMsgBox.ShowUserMsgBox("B固晶未完成", OK_YEW);
		return;
	}

	/*m_iSingleBtn = BtnSingleBdtabOutput_THRID;
	AfxBeginThread(ThreadStartSingle, this);*/

	g_AllFlag.m_bSingleBdTabOut_B = TRUE;
	g_AllFlag.m_bRunFlag = TRUE;
	g_AllFlag.m_bAbort = FALSE;
	g_AllFlag.m_bStop = FALSE;
	EnableAllBtn(FALSE);

	AfxBeginThread(ThreadAutoBdTab2Out, NULL);
	AfxBeginThread(ThreadAutoBdTab2, NULL);

	Sleep(100);


	int rt = 1;
	while (rt)
	{
		rt = 0;
		rt += g_AllFlag.m_bBdTabOutIsRuning_B;
		rt += g_AllFlag.m_bBdTabIsRunning_B;
		DoEvent();
		Sleep(100);
	}
	EnableAllBtn(TRUE);

	g_AllFlag.m_bRunFlag = FALSE;
	g_AllFlag.m_bSingleBdTabOut_B = FALSE;
}



void DlgMainUiBond::OnBnClickedBtnAngleCal()
{
	//if (!d_run.Get_AllReadOk())	return;

	//int curPosx = d_run.pMtrWFX->GetPos();
	//int curPosy = d_run.pMtrWFY->GetPos();
	//g_Ins.DoSerach(eCCD_WF, ePR_PT);

	//g_Ins.GetResult(eCCD_WF, ePR_PT, &m_Num, m_Score, m_Posx, m_Posy, m_Angle, &m_Time);
	//CString str;
	//if (m_Num >= 1)
	//{
	//	str.Format("识别OK--个数：%d,时间：%.0f ms", m_Num, m_Time);
	//	g_Log.LogShow2(str);
	//}
	//else
	//{
	//	str.Format("识别NG--时间：%.0f ms", m_Time);
	//	g_Log.LogShow2(str);
	//	return;
	//}
	//double posx, posy, angle, OutPosX, OutPosY;
	//GetCenterPos(posx, posy, angle);
	//double ratex = g_Ins.GetParaF(eCCD_WF, eCAL_RESULT_RX);
	//double ratey = g_Ins.GetParaF(eCCD_WF, eCAL_RESULT_RY);
	//double rateXDir = g_Ins.GetParaF(eCCD_WF, eCAL_RX_DIR) > 0 ? 1.0 : -1.0;
	//double rateYDir = g_Ins.GetParaF(eCCD_WF, eCAL_RY_DIR) > 0 ? 1.0 : -1.0;
	//if (ratex < 0.000001 || ratey < 0.000001)
	//{
	//	g_Log.LogShow2("请先做好标定，再定位!");
	//	return;
	//}
	//int  xx = d_run.pMtrWFX->MmToPulse(posx * ratex * rateXDir) + curPosx;
	//int  yy = d_run.pMtrWFY->MmToPulse(posy * ratey * rateYDir) + curPosy;

	//double dist = angle * g_MachDat.GetPara(MACH_WF_R_PULSE_PER_DEG);
	//g_Log.LogShow2("识别角度%.2f", angle);
	//d_run.pMtrWFR->MoveRel((int)dist);

	//g_HomMat2D.GetCalPos(yy, xx, angle, OutPosY, OutPosX);
	//d_run.pMtrWFX->MoveAbs(OutPosX);
	//d_run.pMtrWFY->MoveAbs(OutPosY);

	//d_run.pMtrWFX->WaitStop();
	//d_run.pMtrWFY->WaitStop();
	//d_run.pMtrWFR->WaitStop();
}


void DlgMainUiBond::OnBnClickedBtnAngleP()
{
	// TODO: 在此添加控件通知处理程序代码
}


void DlgMainUiBond::OnBnClickedBtnAngleN()
{
	// TODO: 在此添加控件通知处理程序代码
}


void DlgMainUiBond::OnBnClickedBtnChangeWb()
{
	d_run.pOutBit[OUT_SJ_SYN1]->Off();
	d_run.pOutBit[OUT_SJ_SYN2]->Off();
}


void DlgMainUiBond::BtnEpAuto()
{
	d_run.LED_Green();
	EnableAllBtn(FALSE);

	g_AllFlag.m_bContEp = TRUE;
	g_AllFlag.m_bAbort = FALSE;
	g_AllFlag.m_bStop = FALSE;
	g_AllFlag.m_bRunFlag = TRUE;

	AfxBeginThread(ThreadAutoEp, NULL);

	Sleep(100);

	int rt = 1;
	while (rt)
	{
		rt = 0;
		rt += g_AllFlag.m_bEpIsRuning;
		DoEvent();
		Sleep(100);
	}

	g_AllFlag.m_bRunFlag = FALSE;
	g_AllFlag.m_bContEp = FALSE;

	EnableAllBtn(TRUE);
	d_run.LED_Yellow();
}

void DlgMainUiBond::OnBnClickedBtnEpAuto()
{
	// 点胶连续
	if (!d_run.Get_AllReadOk()) return ;

	if (!g_AllFlag.m_bEpTabReady)
	{
		g_UserMsgBox.ShowUserMsgBox(MSG_EPNoStrip, OK_YEW);
		return;
	}
	if (g_ProgDataEp.GetPosTotal() == 0)
	{
		g_UserMsgBox.ShowUserMsgBox(MSG_NoEPProgData, OK_RED);
		return;
	}
	if (g_AllFlag.m_bEpOk)
	{
		g_UserMsgBox.ShowUserMsgBox(MSG_EPFinished, OK_YEW);
		return;
	}
	if (g_AllFlag.m_iEpCurPt > g_ProgDataEp.GetPosTotal() || g_AllFlag.m_iEpCurGrp > g_ProgDataEp.GetGroupTotal())
	{
		++g_AllFlag.m_iEpCurGrp;
		g_AllFlag.m_iEpCurPt = 1;
		if (g_AllFlag.m_iEpCurGrp > g_ProgDataEp.GetGroupTotal())
		{
			g_UserMsgBox.ShowUserMsgBox(MSG_EPFinished, OK_YEW);
			return;
		}
	}

	m_iSingleBtn = BtnEpAuto_THRID;
	AfxBeginThread(ThreadStartSingle, this);
}

void DlgMainUiBond::MoveToEpPt()
{
	d_run.EpzMvSafePos();
	//d_run.EpxyMoveToBasePos();

	g_AutoEp.EpxyOffset(m_iEpCenterSel);

	if (g_ProgDataEp.GetPosTotal() <= 0)
	{
		g_AllFlag.m_iEpCurGrp = 1;
		g_AllFlag.m_iEpCurPt = 1;
		g_AllFlag.m_iEpCurFd = 1;
		g_UserMsgBox.ShowUserMsgBox(MSG_NoEPProgData);
		return;
	}

	if (g_AllFlag.m_iEpCurFd > g_ProgDataEp.m_iTTFd)
	{
		g_AllFlag.m_iEpCurFd = g_ProgDataEp.m_iTTFd;
	}
	if (g_AllFlag.m_iEpCurFd < 1)
	{
		g_AllFlag.m_iEpCurFd = 1;
	}
	if (g_AllFlag.m_iEpCurPt < 1)
	{
		g_AllFlag.m_iEpCurGrp--;
		if (g_AllFlag.m_iEpCurGrp >= 1)
		{
			g_AllFlag.m_iEpCurPt = g_ProgDataEp.GetPosTotal();
		}
		else
		{
			g_AllFlag.m_iEpCurGrp = 1;
			g_AllFlag.m_iEpCurPt = 1;
		}
	}
	if (g_AllFlag.m_iEpCurPt > g_ProgDataEp.GetPosTotal())
	{
		g_AllFlag.m_iEpCurGrp++;
		g_AllFlag.m_iEpCurPt = 1;
		if (g_AllFlag.m_iEpCurGrp > g_ProgDataEp.GetGroupTotal())
		{
			g_AllFlag.m_iEpCurPt = g_ProgDataEp.GetPosTotal();
		}
	}
	if (g_AllFlag.m_iEpCurGrp < 1)
	{
		g_AllFlag.m_iEpCurGrp = 1;
	}
	if (g_AllFlag.m_iEpCurGrp > g_ProgDataEp.GetGroupTotal())
	{
		g_AllFlag.m_iEpCurGrp = g_ProgDataEp.GetGroupTotal();
	}
	ManualRefresh();

	int x, y;
	g_ProgDataEp.GetPos(g_AllFlag.m_iEpCurGrp, g_AllFlag.m_iEpCurPt, x, y);
	//g_Log.LogShow2("点胶台移动到当前点位：x = %d, y = %d\n",x,y);
	if (1 == m_iEpCenterSel)// 点胶头为中心
	{
		x += d_run.pMtrEpTabX->MmToPulse(g_Ins.GetParaF(eCCD_EP1, eOFFSETX));// 载台点胶补偿
		y += d_run.pMtrEpTabY->MmToPulse(g_Ins.GetParaF(eCCD_EP1, eOFFSETY));
		x += g_ProgDataEp.m_iBdOffX;
		y += g_ProgDataEp.m_iBdOffY;
	}
	
	double mmx, mmy;
	int Fdx = 0, Fdy = 0;
	if (g_ProgDataEp.m_bEnableFd)
	{
		g_ProgDataEp.GetFdPos(g_AllFlag.m_iEpCurFd, mmx, mmy);
		Fdx = d_run.pMtrEpTabX->MmToPulse(mmx);
		Fdy = d_run.pMtrEpTabY->MmToPulse(mmy);
	}

	d_run.pMtrEpTabX->MoveAbs(x + Fdx);
	d_run.pMtrEpTabY->MoveAbs(y + Fdy);

	d_run.pMtrEpTabX->WaitStop();
	d_run.pMtrEpTabY->WaitStop();
}


void DlgMainUiBond::OnBnClickedBtnEpPrpeGrp()
{
	--g_AllFlag.m_iEpCurGrp;
	g_AllFlag.m_iEpCurPt = 1;
	MoveToEpPt();
}


void DlgMainUiBond::OnBnClickedBtnEpNextGrp()
{
	++g_AllFlag.m_iEpCurGrp;
	g_AllFlag.m_iEpCurPt = 1;
	MoveToEpPt();
}


void DlgMainUiBond::OnBnClickedBtnEpPrepPt()
{
	--g_AllFlag.m_iEpCurPt;

	MoveToEpPt();
}


void DlgMainUiBond::OnBnClickedBtnEpNextPt()
{
	++g_AllFlag.m_iEpCurPt;
	MoveToEpPt();
}


void DlgMainUiBond::OnBnClickedBtnEpPrepFd()
{
	if (!g_ProgDataEp.m_bEnableFd)
	{
		return;
	}

	g_AllFlag.m_iEpCurFd -= 1;
	if (g_AllFlag.m_iEpCurFd < 1)
	{
		g_AllFlag.m_iEpCurFd = g_ProgDataEp.m_iTTFd;
		g_AllFlag.m_iEpCurPt -= 1;
		if (g_AllFlag.m_iEpCurPt < 1)
		{
			g_AllFlag.m_iEpCurGrp -= 1;
			if (g_AllFlag.m_iEpCurGrp < 1)
			{
				g_AllFlag.m_iEpCurGrp = 1;
				g_AllFlag.m_iEpCurPt = 1;
				g_AllFlag.m_iEpCurFd = 1;
			}
			else
			{
				g_AllFlag.m_iEpCurPt = g_ProgDataEp.GetPosTotal();
			}
		}
	}
	MoveToEpPt();
}


void DlgMainUiBond::OnBnClickedBtnEpNextFd()
{

	d_run.EpzMvSafePos();
	d_run.EpxyMoveToBasePos();//保证相机在基准位置

	int nX,nY;
	g_ProgDataEp.GetPos(1, 1, nX, nY);

	g_Log.LogShow2("点胶台移动x = %d, y = %d\n",nX,nY);
	d_run.pMtrEpTabX->MoveAbs(nX);
	d_run.pMtrEpTabY->MoveAbs(nY);
	d_run.pMtrEpTabX->WaitStop();
	d_run.pMtrEpTabY->WaitStop();

	Sleep(g_MachDat.GetPara(MACH_WH_CCD_DELAY));

	// for test [2022-12-7 Pizhufan]
	double ratex2 = g_Ins.GetParaF(eCCD_EP1, eCAL_RESULT_RX_EP);
	double ratey2 = g_Ins.GetParaF(eCCD_EP1, eCAL_RESULT_RY_EP);
	double rateXDir2 = g_Ins.GetParaF(eCCD_EP1, eCAL_RX_DIR_EP) > 0 ? 1.0 : -1.0;
	double rateYDir2 = g_Ins.GetParaF(eCCD_EP1, eCAL_RY_DIR_EP) > 0 ? 1.0 : -1.0;

	//g_ProgDataEp.GetAdjPos(g_AllFlag.m_iEpCurGrp, g_AllFlag.m_iEpCurPt, x, y);
	//double xpos = d_run.pMtrEPX2->GetPosMm();
	//double ypos = d_run.pMtrEPY2->GetPosMm();

	Sleep(g_MachDat.GetPara(MACH_WH_CCD_DELAY));
	g_Ins.SoftTrig(eCCD_EP1);

	g_Ins.DoSerach(eCCD_EP1,ePR_PT);

	double xx = 0;
	double yy = 0;
	double score, x, y, angle, time;

	g_Ins.GetResult(eCCD_EP1, ePR_PT, &score, &x, &y, &angle, &time);

	g_Log.LogShow2("识别分数=%.1f,偏移 x = %.2f, y = %.2f\n",score,x,y);
	g_Log.LogShow2("比列 ratex = %.6f, ratey = %.6f\n",ratex2,ratey2);

	
	xx = x * ratex2 * rateXDir2;
	yy = y * ratey2 * rateYDir2;
	g_Log.LogShow2("计算实际偏移位置 xx = %d, yy = %d",d_run.pMtrEPX1->MmToPulse(xx),d_run.pMtrEPY1->MmToPulse(yy));

	//xx += d_run.pMtrEPX2->PulseToMm(g_MachDat.GetPara(MACH_F_EP2_X_READY_POS));
	//yy += d_run.pMtrEPY2->PulseToMm(g_MachDat.GetPara(MACH_F_EP2_Y_READY_POS));
	//d_run.pMtrEPX2->MoveAbs(d_run.pMtrEPX2->MmToPulse(xx));
	//d_run.pMtrEPY2->MoveAbs(d_run.pMtrEPY2->MmToPulse(yy));

	int nPulseX = g_MachDat.GetPara(MACH_F_EP1_X_READY_POS) + d_run.pMtrEPX1->MmToPulse(xx);
	int nPulseY = g_MachDat.GetPara(MACH_F_EP1_Y_READY_POS) + d_run.pMtrEPY1->MmToPulse(yy);
	d_run.pMtrEPX1->MoveAbs(nPulseX);
	d_run.pMtrEPY1->MoveAbs(nPulseY);

	g_Log.LogShow2("计算最终移动位置 xx = %d, yy = %d",nPulseX,nPulseY);

	return;


	if (!g_ProgDataEp.m_bEnableFd)
	{
		return;
	}

	g_AllFlag.m_iEpCurFd += 1;
	if (g_AllFlag.m_iEpCurFd > g_ProgDataEp.m_iTTFd)
	{
		g_AllFlag.m_iEpCurFd = 1;
		g_AllFlag.m_iEpCurPt += 1;
		if (g_AllFlag.m_iEpCurPt > g_ProgDataEp.GetPosTotal())
		{
			g_AllFlag.m_iEpCurGrp += 1;
			if (g_AllFlag.m_iEpCurGrp > g_ProgDataEp.GetGroupTotal())
			{
				g_AllFlag.m_iEpCurGrp = g_ProgDataEp.GetGroupTotal();
				g_AllFlag.m_iEpCurPt = g_ProgDataEp.GetPosTotal();
			}
			else
			{
				g_AllFlag.m_iEpCurPt = 1;
			}
		}
	}

	MoveToEpPt();
}

void DlgMainUiBond::BtnSingleEp()
{
	d_run.LED_Green();
	EnableAllBtn(FALSE);

	g_AllFlag.m_bSingleEp = TRUE;
	g_AllFlag.m_bAbort = FALSE;
	g_AllFlag.m_bStop = FALSE;
	g_AllFlag.m_bRunFlag = TRUE;

	AfxBeginThread(ThreadAutoEp, NULL);

	Sleep(100);

	int rt = 1;
	while (rt)
	{
		rt = 0;
		rt += g_AllFlag.m_bEpIsRuning;
		DoEvent();
		Sleep(50);
	}

	g_AllFlag.m_bRunFlag = FALSE;
	g_AllFlag.m_bSingleEp = FALSE;

	EnableAllBtn(TRUE);
	d_run.LED_Yellow();
}

void DlgMainUiBond::OnBnClickedBtnSingleEp()
{
	if (!d_run.Get_AllReadOk()) return;
	if (!g_AllFlag.m_bEpTabReady)
	{
		g_UserMsgBox.ShowUserMsgBox(MSG_EPNoStripRefuse, OK_YEW);
		return;
	}
	if (g_ProgDataEp.GetPosTotal() == 0)
	{
		g_UserMsgBox.ShowUserMsgBox(MSG_NoEPProgData, OK_RED);
		return;
	}

	if (g_AllFlag.m_bEpOk)
	{
		g_UserMsgBox.ShowUserMsgBox(MSG_EPFinished, OK_YEW);
		return;
	}

	if (g_AllFlag.m_iEpCurPt > g_ProgDataEp.GetPosTotal() || g_AllFlag.m_iEpCurGrp > g_ProgDataEp.GetGroupTotal())
	{
		++g_AllFlag.m_iEpCurGrp;
		g_AllFlag.m_iEpCurPt = 1;
		if (g_AllFlag.m_iEpCurGrp > g_ProgDataEp.GetGroupTotal())
		{
			g_UserMsgBox.ShowUserMsgBox(MSG_EPFinished, OK_YEW);
			return;
		}

	}

	m_iSingleBtn = BtnSingleEp_THRID;
	AfxBeginThread(ThreadStartSingle, this);
}


void DlgMainUiBond::OnBnClickedChkEptabReady()
{
	g_AllFlag.m_bEpTabReady = IsDlgButtonChecked(IDC_CHK_EPTAB_READY);
	g_AutoEp.ResetAdj();
	if (g_AllFlag.m_bEpTabReady)
	{
		d_run.pOutBit[OUT_EPTABLE_VAC]->On();
		g_MySocket.DoSendMsg(SOCKET_BDTAB2_READY, 1);

	}
	else
	{
		g_MySocket.DoSendMsg(SOCKET_BDTAB2_READY, 0);
		d_run.pOutBit[OUT_EPTABLE_VAC]->Off();
	}

}


void DlgMainUiBond::OnBnClickedChkEpOk()
{
	g_AllFlag.m_bEpOk = IsDlgButtonChecked(IDC_CHK_EP_OK);
	if (!g_AllFlag.m_bEpOk)
	{
		g_AllFlag.m_iEpCurGrp = 1;
		g_AllFlag.m_iEpCurPt = 1;
		g_AllFlag.m_iEpCurFd = 1;
		g_AutoEp.ResetAdj();
		ManualRefresh();
	}
}

void DlgMainUiBond::BtnEpTabInput()
{
	d_run.LED_Green();
	EnableAllBtn(FALSE);

	g_AllFlag.m_bEpTabInput = TRUE;
	g_AllFlag.m_bAbort = FALSE;
	g_AllFlag.m_bStop = FALSE;
	g_AllFlag.m_bRunFlag = TRUE;

	AfxBeginThread(ThreadAutoBdTab1Out, NULL);
	AfxBeginThread(ThreadEpTab, NULL);

	Sleep(100);

	int rt = 1;
	while (rt)
	{
		Sleep(100);
		rt = 0;
		rt += g_AllFlag.m_bBdTabOutIsRuning_A;
		rt += g_AllFlag.m_bEpTabIsRuning;
		DoEvent();
	}

	g_AllFlag.m_bRunFlag = FALSE;
	g_AllFlag.m_bEpTabInput = FALSE;

	EnableAllBtn(TRUE);
	d_run.LED_Yellow();
}

void DlgMainUiBond::OnBnClickedBtnEpTabInput()
{
	if (!d_run.Get_AllReadOk()) return;

	d_run.pMtrEpTabX->MoveAbs(g_MachDat.GetPara(MACH_EPTAB_INPUT_X));
	d_run.pMtrEpTabY->MoveAbs(g_MachDat.GetPara(MACH_EPTAB_INPUT_Y));

	d_run.pMtrEpTabX->WaitStop();
	d_run.pMtrEpTabY->WaitStop();

	g_AllFlag.m_eEpTabPos = eInPos;
	g_MySocket.DoSendMsg(SOCKET_EPTAB_IN_SAFE_POS, 1);

	/*if (g_AllFlag.m_bEpTabReady)
	{
		g_UserMsgBox.ShowUserMsgBox(MSG_EPReadyRefuse, OK_YEW);
		return;
	}

	/*if (!g_AllFlag.m_bSendClawReady)
	{
		g_UserMsgBox.ShowUserMsgBox(MSG_SendClawIn1Ready_Refuse, OK_YEW);
		return;
	}

	m_iSingleBtn = BtnEpTabInput_THRID;
	AfxBeginThread(ThreadStartSingle, this);*/
}

void DlgMainUiBond::BtnEpTabOutput()
{
	g_AllFlag.m_bEpTabOutput = TRUE;
	g_AllFlag.m_bAbort = FALSE;
	g_AllFlag.m_bStop = FALSE;
	g_AllFlag.m_bRunFlag = TRUE;

	AfxBeginThread(ThreadEpTabOut, NULL);
	AfxBeginThread(ThreadEpTab, NULL);

	Sleep(100);

	int rt = 1;
	while (rt)
	{
		Sleep(100);
		rt = 0;
		rt += g_AllFlag.m_bEpTabOutIsRuning;
		rt += g_AllFlag.m_bEpTabIsRuning;
		DoEvent();
	}

	g_AllFlag.m_bRunFlag = FALSE;
	g_AllFlag.m_bEpTabOutput = FALSE;

	EnableAllBtn(TRUE);
	d_run.LED_Yellow();
}

void DlgMainUiBond::OnBnClickedBtnEpTabOutput()
{
	//OnBnClickedBtnSginleSjtabOut();
	if (!d_run.Get_AllReadOk()) return;

	if (!g_AllFlag.m_bEpTabReady)
	{
		g_UserMsgBox.ShowUserMsgBox("点胶台没有料", OK_YEW);
		return;
	}

	if (g_AllFlag.m_bSendClawReady_A)
	{
		g_UserMsgBox.ShowUserMsgBox("1送料爪有料", OK_YEW);
		return;
	}
	if (!g_AllFlag.m_bEpOk)
	{
		g_UserMsgBox.ShowUserMsgBox("点胶没有完成", OK_YEW);
		return;
	}

	if (!g_AutoEpTab.EpTabToOutPosIsSafe())
	{
		d_run.pMtrRcTabX->MoveAbs(g_MachDat.GetPara(MACH_RCTAB_PREP_IN_POS_X));
		d_run.pMtrRcTabY->MoveAbs(g_MachDat.GetPara(MACH_RCTAB_PREP_IN_POS_Y));
		d_run.pMtrRcTabX->WaitStop();
		d_run.pMtrRcTabY->WaitStop();
	}

	m_iSingleBtn = BtnEpTabOutput_THRID;
	AfxBeginThread(ThreadStartSingle, this);
}


void DlgMainUiBond::OnBnClickedChkBdtab2Reday()
{
	if (!g_AllFlag.m_bDemoMode) return;
	g_AllFlag.m_bEpTabReady = IsDlgButtonChecked(IDC_CHK_EPTAB_READY);

	g_MySocket.DoSendMsg(SOCKET_DB2_OUT_CLAW, 1);
}


void DlgMainUiBond::OnBnClickedBtnEpTest()
{
	d_run.pMtrEPZ1->MoveAbs(g_MachDat.GetPara(MACH_EP_Z_EP_POS));
	d_run.pMtrEPZ1->WaitStop();
	//...点胶ON
	d_run.pOutBit[OUT_EP1_TRIG]->On();

	Sleep(g_MachDat.GetPara(MACH_EP_EP_DELAY));
	//...OFF
	d_run.pOutBit[OUT_EP1_TRIG]->Off();

	Sleep(g_MachDat.GetPara(MACH_EP_AFTER_EP_DELAY));

	d_run.pMtrEPZ1->MoveAbs(g_MachDat.GetPara(MACH_EP1_Z_READY_POS));
	//d_run.pMtrEPZ2->MoveAbs(g_MachDat.GetPara(MACH_EP2_Z_READY_POS));
	d_run.pMtrEPZ1->WaitStop();
	//d_run.pMtrEPZ2->WaitStop();
}


void DlgMainUiBond::OnBnClickedBtnEpRealg()
{
	if (!d_run.Get_AllReadOk())	return;

	g_AutoEp.GroupAlg();
}

void DlgMainUiBond::OnBnClickedBtnEpTabTrigPos()
{
	if (!d_run.Get_AllReadOk())	return;
	d_run.pMtrEpTabX->MoveAbs(g_MachDat.GetPara(MACH_EPTAB_TRIP_POS_X));
	d_run.pMtrEpTabY->MoveAbs(g_MachDat.GetPara(MACH_EPTAB_TRIP_POS_Y));
	d_run.pMtrEpTabX->WaitStop();
	d_run.pMtrEpTabY->WaitStop();
}

void DlgMainUiBond::BtnSingleDnEpInspect()
{
	EnableAllBtn(FALSE);

	g_AllFlag.m_bSingleEpInspect = TRUE;
	g_AllFlag.m_bAbort = FALSE;
	g_AllFlag.m_bStop = FALSE;
	g_AllFlag.m_bRunFlag = TRUE;
	g_InsData2.m_bInspectOk = FALSE;

	AfxBeginThread(ThreadEpTab, NULL);

	Sleep(100);

	int rt = 1;
	while (rt)
	{
		Sleep(100);
		rt = 0;
		rt += g_AllFlag.m_bEpTabIsRuning;
		DoEvent();
	}

	g_AllFlag.m_bRunFlag = FALSE;
	g_AllFlag.m_bSingleEpInspect = FALSE;

	EnableAllBtn(TRUE);
}

void DlgMainUiBond::OnBnClickedBtnSingleDnEpInspect()
{
	 if (!d_run.Get_AllReadOk()) return;

	 if (!g_AllFlag.m_bEpTabReady)
	 {
		 g_UserMsgBox.ShowUserMsgBox(MSG_EPNoStrip, OK_YEW); 
		 return;
	 }

	 if (!g_AllFlag.m_bEpOk)
	 {
		 g_UserMsgBox.ShowUserMsgBox(MSG_EPNotFinished, OK_YEW);
		 return;
	 }

	 if (!g_MachDat.GetPara(MACH_ENABLE_INSPECT2))
	 {
		 g_UserMsgBox.ShowUserMsgBox(MSG_EPInspectNoOpen, OK_YEW);
		 return;
	 }

	 m_iSingleBtn = BtnSingleDnEpInspect_THRID;
	 AfxBeginThread(ThreadStartSingle, this);
}


void DlgMainUiBond::OnBnClickedChkEpTrig()
{
	d_run.pMtrEpTabX->MoveAbs(g_MachDat.GetPara(MACH_EPTAB_TRIP_POS_X));
	d_run.pMtrEpTabY->MoveAbs(g_MachDat.GetPara(MACH_EPTAB_TRIP_POS_Y));
	d_run.pMtrEpTabX->WaitStop();
	d_run.pMtrEpTabY->WaitStop();

	if (IsDlgButtonChecked(IDC_CHK_EP_TRIG))
	{
		d_run.pOutBit[OUT_EP1_TRIG]->On();
		d_run.pOutBit[OUT_EP2_TRIG]->On();
		d_run.pOutBit[OUT_EP3_TRIG]->On();
	}
	else
	{
		d_run.pOutBit[OUT_EP1_TRIG]->Off();
		d_run.pOutBit[OUT_EP2_TRIG]->Off();
		d_run.pOutBit[OUT_EP3_TRIG]->Off();
	}
}


void DlgMainUiBond::OnBnClickedRadioCamera()
{
	m_iEpCenterSel = 0;
	UpdateEpCenterRadio();
}


void DlgMainUiBond::OnBnClickedRadioEpxy()
{
	m_iEpCenterSel = 1;
	UpdateEpCenterRadio();
}

void DlgMainUiBond::OnCbnSelchangeComboType()
{
	int nLan = m_ComBoxType.GetCurSel();
	if (LANG_CHS != nLan)
	{
		nLan = LANG_ENG;
	}
	g_MachDat.SetPara(MACH_LANID, nLan);
	DataSwapSys(1,SWAPDATA_LAN_ID,nLan);
}


void DlgMainUiBond::OnBnClickedChkBdtabReadyB()
{
	g_AllFlag.m_bBdStripReady_B = IsDlgButtonChecked(IDC_CHK_BDTAB_READY_B);
	if (g_AllFlag.m_bBdStripReady_B)
	{
		d_run.pOutBit[OUT_BDTAB_B_VAC]->On();
	}
	else
	{
		d_run.pOutBit[OUT_BDTAB_B_VAC]->Off();
	}
}

void DlgMainUiBond::OnBnClickedChkBdOkB()
{
	g_AllFlag.m_bBdOk_B = IsDlgButtonChecked(IDC_CHK_BD_OK_B);
}


void DlgMainUiBond::OnBnClickedBtnWfSrchB()
{
	if (!d_run.Get_AllReadOk()) return;

	g_AllFlag.m_bSingleWfSerach_B = TRUE;
	g_AllFlag.m_bRunFlag = TRUE;
	g_AllFlag.m_bAbort = FALSE;
	g_AllFlag.m_bStop = FALSE;
	EnableAllBtn(FALSE);

	g_AutoDbWf_B.Reset();

	AfxBeginThread(ThreadAutoDbWf_B, NULL);

	Sleep(100);


	int rt = 1;
	while (rt)
	{
		rt = 0;
		rt += g_AllFlag.m_bDbWfIsRuning_B;
		DoEvent();
		Sleep(100);
	}
	EnableAllBtn(TRUE);

	g_AllFlag.m_bRunFlag = FALSE;
	g_AllFlag.m_bSingleWfSerach_B = FALSE;
}


void DlgMainUiBond::OnBnClickedBtnWfSrchStartB()
{
	if (!d_run.Get_AllReadOk()) return;

	if (g_MachDat.GetPageXPara(MACH_WF_SRH_MODE,1) == 0)
	{
		g_UserMsgBox.ShowUserMsgBox("开启了晶圆不识别模式！", OK_YEW);
		return;
	}

	g_AllFlag.m_bSingleWfSerachStart_B = TRUE;
	g_AllFlag.m_bRunFlag = TRUE;
	g_AllFlag.m_bAbort = FALSE;
	g_AllFlag.m_bStop = FALSE;
	EnableAllBtn(FALSE);


	AfxBeginThread(ThreadAutoDbWf_B, NULL);

	Sleep(100);


	int rt = 1;
	while (rt)
	{
		rt = 0;
		rt += g_AllFlag.m_bDbWfIsRuning_B;
		DoEvent();
		Sleep(100);
	}
	EnableAllBtn(TRUE);

	g_AllFlag.m_bRunFlag = FALSE;
	g_AllFlag.m_bSingleWfSerachStart_B = FALSE;

	g_AutoDbWf_B.Reset();
}


void DlgMainUiBond::OnBnClickedBtnNextWfB()
{
	if (!d_run.Get_AllReadOk()) return;

	if (g_MachDat.GetPageXPara(MACH_WF_SRH_MODE, 1) == 0)
	{
		g_UserMsgBox.ShowUserMsgBox("开启了晶圆不识别模式！", OK_YEW);
		return;
	}

	g_AllFlag.m_bSingleWfNextDie_B = TRUE;
	g_AllFlag.m_bRunFlag = TRUE;
	g_AllFlag.m_bAbort = FALSE;
	g_AllFlag.m_bStop = FALSE;
	EnableAllBtn(FALSE);


	AfxBeginThread(ThreadAutoDbWf_B, NULL);

	Sleep(100);


	int rt = 1;
	while (rt)
	{
		rt = 0;
		rt += g_AllFlag.m_bDbWfIsRuning_B;
		DoEvent();
		Sleep(100);
	}
	EnableAllBtn(TRUE);

	g_AllFlag.m_bRunFlag = FALSE;
	g_AllFlag.m_bSingleWfNextDie_B = FALSE;
}


void DlgMainUiBond::OnBnClickedBtnClearColletB()
{
	if (!d_run.Get_AllReadOk()) return;

	d_run.pMtrBdZ_B->ConstMove(0, 5);
	d_run.pMtrBdZ_B->WaitStop();

	d_run.pMtrBdR_B->ConstMove(g_MachDat.GetPageXPara(MACH_BA_CLEAR_POS,1), 5);
	while (d_run.pMtrBdR_B->IsMoving());
	Sleep(100);
	g_AllFlag.SetBAPickFlag_B(FALSE);
	d_run.Out_ColletBlow_On_B();
	Sleep(100);
	d_run.Out_ColletBlow_Off_B();
	Sleep(100);
	d_run.Out_ColletBlow_On_B();
	Sleep(100);
	d_run.Out_ColletBlow_Off_B();
	Sleep(100);
	d_run.Out_ColletBlow_On_B();

	int rtn = g_UserMsgBox.ShowUserMsgBox("B#吸嘴吹气中......!");
	d_run.Out_ColletBlow_Off_B();
}

void DlgMainUiBond::BtnDieBdStep_B()
{
	g_AllFlag.m_bSingleStepBd_B = TRUE;
	g_AllFlag.m_bRunFlag = TRUE;
	g_AllFlag.m_bAbort = FALSE;
	g_AllFlag.m_bStop = FALSE;
	g_AllFlag.m_bCanBd_B = TRUE;
	EnableAllBtn(FALSE);

	AfxBeginThread(ThreadAutoDbWh_B, NULL);
	AfxBeginThread(ThreadAutoDbDb_B, NULL);
	AfxBeginThread(ThreadAutoDbWf_B, NULL);

	Sleep(100);


	int rt = 1;
	while (rt)
	{
		Sleep(100);
		rt = 0;
		rt += g_AllFlag.m_bDbWhIsRuning_B;
		rt += g_AllFlag.m_bDbDbIsRuning_B;
		rt += g_AllFlag.m_bDbWfIsRuning_B;
		DoEvent();
	}
	EnableAllBtn(TRUE);

	g_AllFlag.m_bRunFlag = FALSE;
	g_AllFlag.m_bSingleStepBd_B = FALSE;
}


void DlgMainUiBond::OnBnClickedBtnDieBdStepB()
{
	if (!d_run.Get_AllReadOk()) return;
	if (g_ProgDataBd_B.GetPosTotal() == 0)
	{
		g_UserMsgBox.ShowUserMsgBox("B固晶没有编程！", OK_YEW);
		return;
	}
	if (!g_AllFlag.m_bBdStripReady_B)
	{
		g_UserMsgBox.ShowUserMsgBox("B固晶没有料片！", OK_YEW);
		return;
	}
	if (g_AllFlag.m_bBdOk_B)
	{
		g_UserMsgBox.ShowUserMsgBox(" B固晶已完成！");
		return;
	}

	m_iSingleBtn = BtnDieBdStep_THRID_B;
	AfxBeginThread(ThreadStartSingle, this);
}


void DlgMainUiBond::OnBnClickedBtnDieBdSigB()
{
	if (!d_run.Get_AllReadOk()) return;
	if (g_ProgDataBd_B.GetPosTotal() == 0)
	{
		g_UserMsgBox.ShowUserMsgBox("B固晶没有编程！", OK_YEW);
		return;
	}
	if (!g_AllFlag.m_bBdStripReady_B)
	{
		g_UserMsgBox.ShowUserMsgBox("B固晶没有料片！", OK_YEW);
		return;
	}
	if (g_AllFlag.m_bBdOk_B)
	{
		g_UserMsgBox.ShowUserMsgBox(" B固晶已完成！");
		return;
	}

	g_AllFlag.m_bSingleBd_B = TRUE;
	g_AllFlag.m_bRunFlag = TRUE;
	g_AllFlag.m_bAbort = FALSE;
	g_AllFlag.m_bStop = FALSE;
	g_AllFlag.m_bCanBd_B = TRUE;
	EnableAllBtn(FALSE);

	AfxBeginThread(ThreadAutoDbWh_B, NULL);
	AfxBeginThread(ThreadAutoDbDb_B, NULL);
	AfxBeginThread(ThreadAutoDbWf_B, NULL);

	Sleep(100);

	int rt = 1;
	while (rt)
	{
		Sleep(300);
		rt = 0;
		rt += g_AllFlag.m_bDbWhIsRuning_B;
		rt += g_AllFlag.m_bDbDbIsRuning_B;
		rt += g_AllFlag.m_bDbWfIsRuning_B;
		DoEvent();
	}
	EnableAllBtn(TRUE);

	g_AllFlag.m_bRunFlag = FALSE;
	g_AllFlag.m_bSingleBd_B = FALSE;
}

void DlgMainUiBond::BtnDieBdAuto_B()
{
	d_run.LED_Green();
	g_AllFlag.m_bSingleAutoBd_B = TRUE;
	g_AllFlag.m_bRunFlag = TRUE;
	g_AllFlag.m_bAbort = FALSE;
	g_AllFlag.m_bStop = FALSE;
	g_AllFlag.m_bCanBd_B = TRUE;
	EnableAllBtn(FALSE);

	AfxBeginThread(ThreadAutoDbWh_B, NULL);
	AfxBeginThread(ThreadAutoDbDb_B, NULL);
	AfxBeginThread(ThreadAutoDbWf_B, NULL);

	Sleep(100);


	int rt = 1;
	while (rt)
	{
		Sleep(100);
		rt = 0;
		rt += g_AllFlag.m_bDbWhIsRuning_B;
		rt += g_AllFlag.m_bDbDbIsRuning_B;
		rt += g_AllFlag.m_bDbWfIsRuning_B;
		DoEvent();
	}
	EnableAllBtn(TRUE);

	d_run.LED_Yellow();

	g_AllFlag.m_bRunFlag = FALSE;
	g_AllFlag.m_bSingleAutoBd_B = FALSE;
}

void DlgMainUiBond::OnBnClickedBtnDieBdAutoB()
{
	if (!d_run.Get_AllReadOk()) return;
	if (g_ProgDataBd_B.GetPosTotal() == 0)
	{
		g_UserMsgBox.ShowUserMsgBox("B固晶没有编程！", OK_YEW);
		return;
	}
	if (!g_AllFlag.m_bBdStripReady_B)
	{
		g_UserMsgBox.ShowUserMsgBox("B固晶没有料片！", OK_YEW);
		return;
	}
	if (g_AllFlag.m_bBdOk_B)
	{
		g_UserMsgBox.ShowUserMsgBox(" B固晶已完成！");
		return;
	}

	m_iSingleBtn = BtnDieBdAuto_THRID_B;
	AfxBeginThread(ThreadStartSingle, this);
}


void DlgMainUiBond::OnBnClickedButton19()
{
	if (g_AllFlag.m_bRunFlag)
	{
		g_AllFlag.m_bRunFlag = FALSE;
	}
	else
	{
		g_AllFlag.m_bRunFlag = TRUE;
	}
}

void DlgMainUiBond::BtnSignleStepBdRc()
{
	g_AllFlag.m_bSingleStepRc = TRUE;
	g_AllFlag.m_bRunFlag = TRUE;
	g_AllFlag.m_bAbort = FALSE;
	g_AllFlag.m_bStop = FALSE;
	EnableAllBtn(FALSE);

	SleepExms(100);

	if (!g_AllFlag.m_bPkRcReady)
	{
		AfxBeginThread(ThreadAutoCutRc, NULL);
	}

	AfxBeginThread(ThreadAutoBdRc, NULL);

	SleepExms(100);


	int rt = 1;
	while (rt)
	{
		rt = 0;
		rt += g_AllFlag.m_bCutRcIsRuning;
		rt += g_AllFlag.m_bBdRcIsRuning;
		DoEvent();
	}
	g_AllFlag.m_bSingleStepRc = FALSE;
	g_AllFlag.m_bRunFlag = FALSE;
	EnableAllBtn(TRUE);
}

void DlgMainUiBond::OnBnClickedBtnSignleStepBdRc()
{
	if (!d_run.Get_AllReadOk())	return;

	if (g_AllFlag.m_bFirstRcTabOk == FALSE && g_MachDat.GetPara(MACH_JUMP_RC) == FALSE)
	{
		g_UserMsgBox.ShowUserMsgBox("第一次送跳线，请使用《手动放跳线》功能放好料带！");
		return;
	}

	if (g_AllFlag.m_iCurBdRcPt > g_ProgBdRc.GetPosTotal() || g_AllFlag.m_iCurBdRcGrp > g_ProgBdRc.GetGroupTotal())
	{
		g_AllFlag.m_iCurBdRcGrp++;
		g_AllFlag.m_iCurBdRcPt = 1;
		if (g_AllFlag.m_iCurBdRcGrp > g_ProgBdRc.GetGroupTotal())
		{
			g_AllFlag.m_bBdRcOk = TRUE;
		}
	}

	if (g_AllFlag.m_bBdRcOk)
	{
		g_UserMsgBox.ShowUserMsgBox("贴跳线已完成！", OK_YEW);
		return;
	}

	if (g_ProgBdRc.GetPosTotal() <= 0)
	{
		g_UserMsgBox.ShowUserMsgBox("跳线没有编程");
		return;
	}

	if (!g_AllFlag.m_bRcTabReady)
	{
		g_UserMsgBox.ShowUserMsgBox("跳线台没料");
		return;
	}

	m_iSingleBtn = BtnSignleStepBdRc_THRID;
	AfxBeginThread(ThreadStartSingle, this);
}


void DlgMainUiBond::OnBnClickedChkBdRcOk()
{
	g_AllFlag.m_bBdRcOk = IsDlgButtonChecked(IDC_CHK_BD_RC_OK);
	if (!g_AllFlag.m_bBdRcOk)
	{
		g_AllFlag.m_iCurBdRcGrp = 1;
		g_AllFlag.m_iCurBdRcPt = 1;
		g_AutoEp.ResetAdj();
		ManualRefresh();
	}
}


void DlgMainUiBond::OnBnClickedChkPkRcReady()
{
	g_AllFlag.m_bPkRcReady = IsDlgButtonChecked(IDC_CHK_PK_RC_READY);
}


void DlgMainUiBond::OnBnClickedChkRctabReady()
{
	g_AllFlag.m_bRcTabReady = IsDlgButtonChecked(IDC_CHK_RCTAB_READY);
}


void DlgMainUiBond::OnBnClickedBtnManualPutRc()
{
	if (!d_run.Get_AllReadOk())	return;
	if (d_run.pOutBit[OUT_CLIP_CLAW_SYN]->Get())
	{
		d_run.pOutBit[OUT_CLIP_CLAW_SYN]->Off();
		SleepExms(g_MachDat.GetPara(MACH_PK_SYN_DELAY));
	}

	d_run.pMtrPkRcZ->MoveAbs(g_MachDat.GetPara(MACH_PK_RC_READY_Z_POS));
	d_run.pMtrCutRcZ->MoveAbs(g_MachDat.GetPara(MACH_CUT_RC_READY_Z_POS));
	d_run.pMtrPkRcZ->WaitStop();
	d_run.pMtrCutRcZ->WaitStop();

	d_run.pMtrCutRcY->MoveAbs(g_MachDat.GetPara(MACH_SEND_RC_START_X_POS));
	d_run.pMtrCutRcY->WaitStop();

	d_run.pMtrPkRcY->MoveAbs(g_MachDat.GetPara(MACH_RC_CLEAR_Y_POS));
	d_run.pMtrPkRcY->WaitStop();

	if (IDOK == g_UserMsgBox.ShowUserMsgBox("请放好跳线料片", OK_CAN_YEW) )
	{
		d_run.pOutBit[OUT_CLIP_CLAW_SYN]->On();
		SleepExms(200);

		CString str;
		str.Format(_T("跳线带检测信号=%d,  跳线带定位信号=%d"), d_run.pInBit[IN_CLIP_TRIP_READY]->Get(), d_run.pInBit[IN_CLIP_POS_READY]->Get());
		g_Log.LogShow(str);

		if (d_run.pInBit[IN_CLIP_TRIP_READY]->Get() && !d_run.pInBit[IN_CLIP_POS_READY]->Get())
		{
			//OK
		}
		else
		{
			SleepExms(200);
			if (d_run.pInBit[IN_CLIP_TRIP_READY]->Get() && !d_run.pInBit[IN_CLIP_POS_READY]->Get())
			{
				//OK
			}
			else
			{
				if (!g_bOffLineWork)
				{
					g_UserMsgBox.ShowUserMsgBox("跳线料带未放好！", OK_RED);
					return;
				}
			}
		}

		/*if (!d_run.pInBit[IN_CLIP_TRIP_READY]->Get() || d_run.pInBit[IN_CLIP_POS_READY]->Get())
		{
			SleepExms(200);
			if (!d_run.pInBit[IN_CLIP_TRIP_READY]->Get() || d_run.pInBit[IN_CLIP_POS_READY]->Get())
			{
				g_UserMsgBox.ShowUserMsgBox("跳线料带未放好", OK_RED);
				return;
			}
		}*/
		g_AllFlag.m_bCutRcTabOk = TRUE;// 切跳线台已准备好，可以切料
		g_AllFlag.m_bFirstRcTabOk = TRUE;
		g_AllFlag.m_iCutRcTabNum = 0;
	}
	ManualRefresh();
}


void DlgMainUiBond::OnBnClickedBtnSingleRctabIn()
{
	if (!d_run.Get_AllReadOk())	return;
	if (g_AllFlag.m_bRcTabReady)
	{
		g_UserMsgBox.ShowUserMsgBox("跳线台有料！", OK_YEW);
		return;
	}
	if (!g_AllFlag.m_bSendClawReady_A)
	{
		g_UserMsgBox.ShowUserMsgBox("1送料爪没料！", OK_YEW);
		return;
	}

	g_AllFlag.m_bSingleRcTabIn = TRUE;
	g_AllFlag.m_bRunFlag = TRUE;
	g_AllFlag.m_bAbort = FALSE;
	g_AllFlag.m_bStop = FALSE;
	EnableAllBtn(FALSE);

	SleepExms(100);

	AfxBeginThread(ThreadEpTabOut, NULL);
	AfxBeginThread(ThreadAutoRcTab, NULL);

	SleepExms(100);


	int rt = 1;
	while (rt)
	{
		rt = 0;
		rt += g_AllFlag.m_bEpTabOutIsRuning;
		rt += g_AllFlag.m_bRcTabIsRuning;
		DoEvent();
	}
	g_AllFlag.m_bSingleRcTabIn = FALSE;
	g_AllFlag.m_bRunFlag = FALSE;
	EnableAllBtn(TRUE);
}


void DlgMainUiBond::OnBnClickedBtnSingleSendRc()
{
	if (!d_run.Get_AllReadOk())	return;
	if (g_AllFlag.m_bFirstRcTabOk == FALSE && g_MachDat.GetPara(MACH_JUMP_RC) == FALSE)
	{
		g_UserMsgBox.ShowUserMsgBox("第一次送跳线，请使用《手动放跳线》功能放好料带！");
		return;
	}

	g_AllFlag.m_bSingleSendRc = TRUE;
	g_AllFlag.m_bRunFlag = TRUE;
	g_AllFlag.m_bAbort = FALSE;
	g_AllFlag.m_bStop = FALSE;
	EnableAllBtn(FALSE);

	SleepExms(100);

	AfxBeginThread(ThreadAutoCutRc, NULL);

	SleepExms(100);


	int rt = 1;
	while (rt)
	{
		rt = 0;
		rt += g_AllFlag.m_bCutRcIsRuning;
		DoEvent();
	}
	g_AllFlag.m_bSingleSendRc = FALSE;
	g_AllFlag.m_bRunFlag = FALSE;
	EnableAllBtn(TRUE);
}

void DlgMainUiBond::BtnContBdRc()
{
	g_AllFlag.m_bContRc = TRUE;
	g_AllFlag.m_bRunFlag = TRUE;
	g_AllFlag.m_bAbort = FALSE;
	g_AllFlag.m_bStop = FALSE;
	EnableAllBtn(FALSE);

	SleepExms(100);

	AfxBeginThread(ThreadAutoCutRc, NULL);
	AfxBeginThread(ThreadAutoBdRc, NULL);

	SleepExms(100);


	int rt = 1;
	while (rt)
	{
		rt = 0;
		rt += g_AllFlag.m_bCutRcIsRuning;
		rt += g_AllFlag.m_bBdRcIsRuning;
		DoEvent();
	}
	g_AllFlag.m_bContRc = FALSE;
	g_AllFlag.m_bRunFlag = FALSE;
	EnableAllBtn(TRUE);
}

void DlgMainUiBond::OnBnClickedBtnContBdRc()
{
	if (!d_run.Get_AllReadOk())	return;
	if (g_AllFlag.m_iCurBdRcPt > g_ProgBdRc.GetPosTotal() || g_AllFlag.m_iCurBdRcGrp > g_ProgBdRc.GetGroupTotal())
	{
		g_AllFlag.m_iCurBdRcGrp++;
		g_AllFlag.m_iCurBdRcPt = 1;
		if (g_AllFlag.m_iCurBdRcGrp > g_ProgBdRc.GetGroupTotal())
		{
			g_AllFlag.m_bBdRcOk = TRUE;
		}
	}
	
	if (!g_AllFlag.m_bRcTabReady)
	{
		g_UserMsgBox.ShowUserMsgBox("跳线台没料");
		return;
	}
	if (g_AllFlag.m_bBdRcOk)
	{
		g_UserMsgBox.ShowUserMsgBox("贴跳线已完成！", OK_YEW);
		return;
	}
	if (g_ProgBdRc.GetPosTotal() <= 0)
	{
		g_UserMsgBox.ShowUserMsgBox("跳线没有编程");
		return;
	}
	if (g_AllFlag.m_bFirstRcTabOk == FALSE && g_MachDat.GetPara(MACH_JUMP_RC) == FALSE)
	{
		g_UserMsgBox.ShowUserMsgBox("第一次送跳线，请使用《手动放跳线》功能放好料带！");
		return;
	}

	m_iSingleBtn = BtnContBdRc_THRID;
	AfxBeginThread(ThreadStartSingle, this);
}


void DlgMainUiBond::OnBnClickedChkSmclawReady()
{
	if (!g_AllFlag.m_bDemoMode) return;
	g_AllFlag.m_bSmClawReady = IsDlgButtonChecked(IDC_CHK_SMCLAW_READY);
}


void DlgMainUiBond::OnBnClickedBtnSignleBdRc()
{
	if (!d_run.Get_AllReadOk())	return;

	if (g_AllFlag.m_iCurBdRcPt > g_ProgBdRc.GetPosTotal() || g_AllFlag.m_iCurBdRcGrp > g_ProgBdRc.GetGroupTotal())
	{
		g_AllFlag.m_iCurBdRcGrp++;
		g_AllFlag.m_iCurBdRcPt = 1;
		if (g_AllFlag.m_iCurBdRcGrp > g_ProgBdRc.GetGroupTotal())
		{
			g_AllFlag.m_bBdRcOk = TRUE;
		}
	}

	if (g_MachDat.GetPara(MACH_JUMP_RC))
	{
		g_UserMsgBox.ShowUserMsgBox("请先关闭跳过“跳线站”，再运行“单次贴跳线”！", OK_YEW);
		return;
	}
	if (g_AllFlag.m_bBdRcOk)
	{
		g_UserMsgBox.ShowUserMsgBox("贴跳线已完成！", OK_YEW);
		return;
	}
	if (g_ProgBdRc.GetPosTotal() <= 0)
	{
		g_UserMsgBox.ShowUserMsgBox("跳线没有编程");
		return;
	}
	if (!g_AllFlag.m_bRcTabReady)
	{
		g_UserMsgBox.ShowUserMsgBox("跳线台没料");
		return;
	}

	if (g_AllFlag.m_bFirstRcTabOk == FALSE)
	{
		g_UserMsgBox.ShowUserMsgBox("第一次送跳线，请使用《手动放跳线》功能放好料带！");
		return;
	}

	g_AllFlag.m_bSingleRc = TRUE;
	g_AllFlag.m_bRunFlag = TRUE;
	g_AllFlag.m_bAbort = FALSE;
	g_AllFlag.m_bStop = FALSE;
	EnableAllBtn(FALSE);

	SleepExms(100);

	
	AfxBeginThread(ThreadAutoCutRc, NULL);
	AfxBeginThread(ThreadAutoBdRc, NULL);

	SleepExms(100);

	int rt = 1;
	while (rt)
	{
		rt = 0;
		rt += g_AllFlag.m_bCutRcIsRuning;
		rt += g_AllFlag.m_bBdRcIsRuning;
		DoEvent();
	}
	g_AllFlag.m_bSingleRc = FALSE;
	g_AllFlag.m_bRunFlag = FALSE;
	EnableAllBtn(TRUE);
}


void DlgMainUiBond::OnBnClickedBtnSingleRctabOut()
{
	if (!d_run.Get_AllReadOk())	return;
	if (!g_AllFlag.m_bRcTabReady)
	{
		g_UserMsgBox.ShowUserMsgBox("跳线台没料！", OK_YEW);
		return;
	}
	if (!g_AllFlag.m_bBdRcOk)
	{
		g_UserMsgBox.ShowUserMsgBox("跳线未完成！", OK_YEW);
		return;
	}
	if (g_AllFlag.m_bSendClawReady_B )
	{
		g_UserMsgBox.ShowUserMsgBox("料爪有料！", OK_YEW);
		return;
	}

	g_AllFlag.m_bSingleRcTabOut = TRUE;
	g_AllFlag.m_bRunFlag = TRUE;
	g_AllFlag.m_bAbort = FALSE;
	g_AllFlag.m_bStop = FALSE;
	EnableAllBtn(FALSE);

	SleepExms(100);

	AfxBeginThread(ThreadAutoRcTab, NULL);
	AfxBeginThread(ThreadRcTabOut, NULL);

	SleepExms(100);
	int rt = 1;
	while (rt)
	{
		rt = 0;
		rt += g_AllFlag.m_bRcTabIsRuning;
		rt += g_AllFlag.m_bRcTabOutIsRuning;
		DoEvent();
	}

	g_AllFlag.m_bSingleRcTabOut = FALSE;
	g_AllFlag.m_bRunFlag = FALSE;
	EnableAllBtn(TRUE);
}


void DlgMainUiBond::OnBnClickedChkSmtabReady2()
{
	g_AllFlag.m_bSmTabTripReady = IsDlgButtonChecked(IDC_CHK_SMTAB_READY2);
}


void DlgMainUiBond::OnBnClickedChkSmtabReady()
{
	g_AllFlag.m_bSmTabSmReady = IsDlgButtonChecked(IDC_CHK_SMTAB_READY);
	if (!g_AllFlag.m_bSmTabSmReady)
	{
		g_AllFlag.m_bSmTabTripReady = g_AllFlag.m_bSmTabSmReady;
		CheckDlgButton(IDC_CHK_SMTAB_READY2, g_AllFlag.m_bSmTabTripReady);// 结合轨道有料片
	}
}


void DlgMainUiBond::OnBnClickedBtnSingleSend2Putout()
{
	if (!d_run.Get_AllReadOk())	return;
	if (!g_AllFlag.m_bSendClawReady_B)
	{
		g_UserMsgBox.ShowUserMsgBox("2送料爪没料！", OK_YEW);
		return;
	}
	if (!g_AllFlag.m_bSmTabSmReady)
	{
		g_UserMsgBox.ShowUserMsgBox("结合轨道没有石墨！", OK_YEW);
		return;
	}
	if (g_AllFlag.m_bSmTabTripReady)
	{
		g_UserMsgBox.ShowUserMsgBox("结合轨道有料片！", OK_YEW);
		return;
	}

	if (!g_AutoRcTabOut.RcTabOutIsSafe())
	{
		g_UserMsgBox.ShowUserMsgBox("进炉X轴不在安全位置", OK_YEW);
		return;
	}



	g_AllFlag.m_bSingleSend2PutOut = TRUE;
	g_AllFlag.m_bRunFlag = TRUE;
	g_AllFlag.m_bAbort = FALSE;
	g_AllFlag.m_bStop = FALSE;
	EnableAllBtn(FALSE);

	SleepExms(100);

	AfxBeginThread(ThreadRcTabOut, NULL);

	SleepExms(100);
	int rt = 1;
	while (rt)
	{
		rt = 0;
		rt += g_AllFlag.m_bRcTabOutIsRuning;
		DoEvent();
	}

	g_AllFlag.m_bSingleSend2PutOut = FALSE;
	g_AllFlag.m_bRunFlag = FALSE;
	EnableAllBtn(TRUE);
}


void DlgMainUiBond::OnBnClickedBtnSingleSmPk()
{
	if (!d_run.Get_AllReadOk())	return;

	if (g_AllFlag.m_bSmClawReady)
	{
		g_UserMsgBox.ShowUserMsgBox("石墨爪有石墨！", OK_YEW);
		return;
	}

	g_AllFlag.m_bSingleSmClawPk = TRUE;
	g_AllFlag.m_bRunFlag = TRUE;
	g_AllFlag.m_bAbort = FALSE;
	g_AllFlag.m_bStop = FALSE;
	EnableAllBtn(FALSE);

	SleepExms(100);

	AfxBeginThread(ThreadAutoPkSm, NULL);

	SleepExms(100);
	int rt = 1;
	while (rt)
	{
		rt = 0;
		rt += g_AllFlag.m_bPkSmIsRuning;
		DoEvent();
	}

	g_AllFlag.m_bSingleSmClawPk = FALSE;
	g_AllFlag.m_bRunFlag = FALSE;
	EnableAllBtn(TRUE);
}


void DlgMainUiBond::OnBnClickedBtnSingleSmOut()
{
	if (!d_run.Get_AllReadOk())	return;

	if (!g_AllFlag.m_bSmClawReady)
	{
		g_UserMsgBox.ShowUserMsgBox("石墨爪没有石墨！", OK_YEW);
		return;
	}

	if (g_AllFlag.m_bSmTabSmReady)
	{
		g_UserMsgBox.ShowUserMsgBox("结合轨道有石墨！", OK_YEW);
		return;
	}

	g_AllFlag.m_bSingleSmClawOut = TRUE;
	g_AllFlag.m_bRunFlag = TRUE;
	g_AllFlag.m_bAbort = FALSE;
	g_AllFlag.m_bStop = FALSE;
	EnableAllBtn(FALSE);

	SleepExms(100);

	AfxBeginThread(ThreadAutoPkSm, NULL);

	SleepExms(100);
	int rt = 1;
	while (rt)
	{
		rt = 0;
		rt += g_AllFlag.m_bPkSmIsRuning;
		DoEvent();
	}

	g_AllFlag.m_bSingleSmClawOut = FALSE;
	g_AllFlag.m_bRunFlag = FALSE;
	EnableAllBtn(TRUE);
}


void DlgMainUiBond::OnBnClickedBtnSingleOvenInXPush()
{
	if (!d_run.Get_AllReadOk())	return;

	if (!g_AllFlag.m_bSmTabTripReady || !g_AllFlag.m_bSmTabSmReady)
	{
		g_UserMsgBox.ShowUserMsgBox("结合轨道没料！", OK_YEW);
		return;
	}

	if (g_AllFlag.m_bOvenInReady)
	{
		g_UserMsgBox.ShowUserMsgBox("进炉口有料！", OK_YEW);
		return;
	}

	g_AutoOvenLoop.OvenUpDown(TRUE);// 烤炉Z下去，确保可以推料

	g_AllFlag.m_bSingleOvenInXPush = TRUE;
	g_AllFlag.m_bRunFlag = TRUE;
	g_AllFlag.m_bAbort = FALSE;
	g_AllFlag.m_bStop = FALSE;
	EnableAllBtn(FALSE);

	SleepExms(100);

	AfxBeginThread(ThreadAutoPkSm, NULL);

	SleepExms(100);
	int rt = 1;
	while (rt)
	{
		rt = 0;
		rt += g_AllFlag.m_bPkSmIsRuning;
		DoEvent();
	}

	g_AllFlag.m_bSingleOvenInXPush = FALSE;
	g_AllFlag.m_bRunFlag = FALSE;
	EnableAllBtn(TRUE);
}


void DlgMainUiBond::OnBnClickedChkOvenEntranceReady()
{
	g_AllFlag.m_bOvenInReady = IsDlgButtonChecked(IDC_CHK_OVEN_ENTRANCE_READY);
}


void DlgMainUiBond::OnBnClickedChkOvenExitReady()
{
	g_AllFlag.m_bOvenOutReady = IsDlgButtonChecked(IDC_CHK_OVEN_EXIT_READY);
}


void DlgMainUiBond::OnBnClickedBtnSingleOvenOutXPush()
{
	if (!d_run.Get_AllReadOk())	return;

	if (!g_AllFlag.m_bOvenOutReady ) // 
	{
		g_UserMsgBox.ShowUserMsgBox("进炉口没料！", OK_YEW);
		return;
	}

	if (g_AllFlag.m_bSeparateTabSmReady) // 
	{
		g_UserMsgBox.ShowUserMsgBox("分离点有石墨！", OK_YEW);
		return;
	}

	//if (!g_AutoOvenLoop.ExternalPermit()) // 出料时间不足
	//{
	//	g_UserMsgBox.ShowUserMsgBox("出料时间不足！", OK_YEW);
	//	return;
	//}

	g_AllFlag.m_bSingleOvenOutXPush = TRUE;
	g_AllFlag.m_bRunFlag = TRUE;
	g_AllFlag.m_bAbort = FALSE;
	g_AllFlag.m_bOvenStop = FALSE;
	EnableAllBtn(FALSE);

	SleepExms(100);

	AfxBeginThread(ThreadAutoOvenOut, NULL);

	SleepExms(100);
	int rt = 1;
	while (rt)
	{
		rt = 0;
		rt += g_AllFlag.m_bOvenOutIsRuning;
		DoEvent();
	}

	g_AllFlag.m_bSingleOvenOutXPush = FALSE;
	g_AllFlag.m_bRunFlag = FALSE;
	EnableAllBtn(TRUE);
}



void DlgMainUiBond::OnBnClickedBtnSingleOvenLoop()
{
	if (!d_run.Get_AllReadOk())	return;

	g_AllFlag.m_bOvenSmLoopTest = TRUE;
	g_AllFlag.m_bRunFlag = TRUE;
	g_AllFlag.m_bAbort = FALSE;
	g_AllFlag.m_bStop = FALSE;
	g_AllFlag.m_bOvenStop = FALSE;
	EnableAllBtn(FALSE);

	SleepExms(100);

	if (!g_AllFlag.m_bOvenLoopIsRuning)
		AfxBeginThread(ThreadAutoOvenLoop, NULL);
	if (!g_AllFlag.m_bPkSmIsRuning)
		AfxBeginThread(ThreadAutoPkSm, NULL);
	if (!g_AllFlag.m_bOvenOutIsRuning)
		AfxBeginThread(ThreadAutoOvenOut, NULL);
	//AfxBeginThread(ThreadAutoMagOut, NULL);

	SleepExms(100);
	int rt = 1;
	while (rt)
	{
		rt = 0;
		rt += g_AllFlag.m_bPkSmIsRuning;
		rt += g_AllFlag.m_bOvenLoopIsRuning;
		rt += g_AllFlag.m_bOvenOutIsRuning;
		//rt += g_AllFlag.m_bMagOutIsRuning;
		Sleep(200);
		DoEvent();
	}

	//g_AllFlag.m_bOvenSmLoopTest = FALSE;
	g_AllFlag.m_bRunFlag = FALSE;
	EnableAllBtn(TRUE);
}


void DlgMainUiBond::OnBnClickedBtnSingleSeparatePkStrip()
{
	if (!d_run.Get_AllReadOk())	return;

	if (g_AllFlag.m_bSeparateClawTripReady) // 
	{
		g_UserMsgBox.ShowUserMsgBox("分离爪有料！", OK_YEW);
		return;
	}

	if (!g_AllFlag.m_bSeparateTabTripReady) // 
	{
		g_UserMsgBox.ShowUserMsgBox("分离点没有料片！", OK_YEW);
		return;
	}

	g_AllFlag.m_bSingleSeparateClawPkStrip = TRUE;
	g_AllFlag.m_bRunFlag = TRUE;
	g_AllFlag.m_bAbort = FALSE;
	g_AllFlag.m_bOvenStop = FALSE;
	EnableAllBtn(FALSE);

	SleepExms(100);

	AfxBeginThread(ThreadAutoOvenOut, NULL);

	SleepExms(100);
	int rt = 1;
	while (rt)
	{
		rt = 0;
		rt += g_AllFlag.m_bOvenOutIsRuning;
		DoEvent();
	}

	g_AllFlag.m_bSingleSeparateClawPkStrip = FALSE;
	g_AllFlag.m_bRunFlag = FALSE;
	EnableAllBtn(TRUE);
}


void DlgMainUiBond::OnBnClickedBtnSingleSeparateOutStrip()
{
	if (!d_run.Get_AllReadOk())	return;

	if (!g_AllFlag.m_bSeparateClawTripReady) // 
	{
		g_UserMsgBox.ShowUserMsgBox("分离爪没有料！", OK_YEW);
		return;
	}

	if (g_AllFlag.m_bTripExitReady) // 
	{
		g_UserMsgBox.ShowUserMsgBox("出料口有料片！", OK_YEW);
		return;
	}

	g_AllFlag.m_bSingleSeparateClawOutStrip = TRUE;
	g_AllFlag.m_bRunFlag = TRUE;
	g_AllFlag.m_bAbort = FALSE;
	g_AllFlag.m_bOvenStop = FALSE;
	EnableAllBtn(FALSE);

	SleepExms(100);

	AfxBeginThread(ThreadAutoOvenOut, NULL);

	SleepExms(100);
	int rt = 1;
	while (rt)
	{
		rt = 0;
		rt += g_AllFlag.m_bOvenOutIsRuning;
		DoEvent();
	}

	g_AllFlag.m_bSingleSeparateClawOutStrip = FALSE;
	g_AllFlag.m_bRunFlag = FALSE;
	EnableAllBtn(TRUE);
}


void DlgMainUiBond::OnBnClickedBtnSingleSeparatePkSm()
{
	if (!d_run.Get_AllReadOk())	return;

	if (g_AllFlag.m_bSeparateClawSmReady) // 
	{
		g_UserMsgBox.ShowUserMsgBox("分离爪有石墨！", OK_YEW);
		return;
	}

	if (!g_AllFlag.m_bSeparateTabSmReady) // 
	{
		g_UserMsgBox.ShowUserMsgBox("分离点没有石墨！", OK_YEW);
		return;
	}

	g_AllFlag.m_bSingleSeparateClawPkSm = TRUE;
	g_AllFlag.m_bRunFlag = TRUE;
	g_AllFlag.m_bAbort = FALSE;
	g_AllFlag.m_bOvenStop = FALSE;
	EnableAllBtn(FALSE);

	SleepExms(100);

	AfxBeginThread(ThreadAutoOvenOut, NULL);

	SleepExms(100);
	int rt = 1;
	while (rt)
	{
		rt = 0;
		rt += g_AllFlag.m_bOvenOutIsRuning;
		DoEvent();
	}

	g_AllFlag.m_bSingleSeparateClawPkSm = FALSE;
	g_AllFlag.m_bRunFlag = FALSE;
	EnableAllBtn(TRUE);
}


void DlgMainUiBond::OnBnClickedBtnSingleSeparateOutSm()
{
	if (!d_run.Get_AllReadOk())	return;

	if (!g_AllFlag.m_bSeparateClawSmReady) // 
	{
		g_UserMsgBox.ShowUserMsgBox("分离爪没有料！", OK_YEW);
		return;
	}

	//if (g_AllFlag.m_bTripExitReady) // 
	//{
	//	g_UserMsgBox.ShowUserMsgBox("出料口有料片！", OK_YEW);
	//	return;
	//}

	g_AllFlag.m_bSingleSeparateClawOutSm = TRUE;
	g_AllFlag.m_bRunFlag = TRUE;
	g_AllFlag.m_bAbort = FALSE;
	g_AllFlag.m_bOvenStop = FALSE;
	EnableAllBtn(FALSE);

	SleepExms(100);

	AfxBeginThread(ThreadAutoOvenOut, NULL);

	SleepExms(100);
	int rt = 1;
	while (rt)
	{
		rt = 0;
		rt += g_AllFlag.m_bOvenOutIsRuning;
		DoEvent();
	}

	g_AllFlag.m_bSingleSeparateClawOutSm = FALSE;
	g_AllFlag.m_bRunFlag = FALSE;
	EnableAllBtn(TRUE);
}


void DlgMainUiBond::OnBnClickedChkSeparateTabStripReady()
{
	g_AllFlag.m_bSeparateTabTripReady = IsDlgButtonChecked(IDC_CHK_SEPARATE_TAB_STRIP_READY);
}


void DlgMainUiBond::OnBnClickedChkSeparateTabSmReady()
{
	g_AllFlag.m_bSeparateTabSmReady = IsDlgButtonChecked(IDC_CHK_SEPARATE_TAB_SM_READY);
	if (!g_AllFlag.m_bSeparateTabSmReady)
	{
		g_AllFlag.m_bSeparateTabTripReady = FALSE;
		CheckDlgButton(IDC_CHK_SEPARATE_TAB_STRIP_READY, g_AllFlag.m_bSeparateTabTripReady);// 分离点有料片
	}
}


void DlgMainUiBond::OnBnClickedChkSeparateClawStripReady()
{
	g_AllFlag.m_bSeparateClawTripReady = IsDlgButtonChecked(IDC_CHK_SEPARATE_CLAW_STRIP_READY);
}


void DlgMainUiBond::OnBnClickedChkSeparateClawSmReady()
{
	g_AllFlag.m_bSeparateClawSmReady = IsDlgButtonChecked(IDC_CHK_SEPARATE_CLAW_SM_READY);
}


void DlgMainUiBond::OnBnClickedChkStripExitReady()
{
	g_AllFlag.m_bTripExitReady = IsDlgButtonChecked(IDC_CHK_STRIP_EXIT_READY);
}


void DlgMainUiBond::OnBnClickedBtnSingleRmagOut()
{
	if (!d_run.Get_AllReadOk())	return;

	if (!g_AllFlag.m_bTripExitReady) // 
	{
		g_UserMsgBox.ShowUserMsgBox("推料轨道没有料！", OK_YEW);
		return;
	}

	g_AllFlag.m_bSingleMagOut = TRUE;
	g_AllFlag.m_bRunFlag = TRUE;
	g_AllFlag.m_bAbort = FALSE;
	g_AllFlag.m_bOvenStop = FALSE;
	EnableAllBtn(FALSE);

	SleepExms(100);

	AfxBeginThread(ThreadAutoMagOut, NULL);

	SleepExms(100);
	int rt = 1;
	while (rt)
	{
		rt = 0;
		rt += g_AllFlag.m_bMagOutIsRuning;
		DoEvent();
	}

	g_AllFlag.m_bSingleMagOut = FALSE;
	g_AllFlag.m_bRunFlag = FALSE;
	EnableAllBtn(TRUE);
}


void DlgMainUiBond::OnBnClickedBtnRmagLoad()
{
	g_AutoMagOut.LoadMagR();
}


void DlgMainUiBond::OnBnClickedBtnRmagUnload()
{
	g_AutoMagOut.UnLoadMagR();
}


void DlgMainUiBond::OnBnClickedBtnSlotPreR()
{
	//if (!d_run.Get_AllReadOk()) return;
	g_AutoMagOut.JustSlotR(--g_AllFlag.m_iCurMagSlotR);
	m_EditCurSlotR.InitVal(g_AllFlag.m_iCurMagSlotR);
}


void DlgMainUiBond::OnBnClickedBtnSlotNextR()
{
	//if (!d_run.Get_AllReadOk()) return;
	g_AutoMagOut.JustSlotR(++g_AllFlag.m_iCurMagSlotR);
	m_EditCurSlotR.InitVal(g_AllFlag.m_iCurMagSlotR);
}


void DlgMainUiBond::OnBnClickedBtnOvenStop()
{
	g_Log.LogArray("手动停炉------------------------------\r\n\r\n");
	g_Log.LogShow("手动停炉-------------------------------\r\n\r\n");
	g_AllFlag.m_bOvenStop = TRUE;
	g_AllFlag.m_bStop = TRUE;
}


// 将跳线检测换成吸嘴清洗
void DlgMainUiBond::OnBnClickedBtnSingleInspect3()
{
	if (!d_run.Get_AllReadOk()) return;

	d_run.pMtrPkRcZ->MoveAbs(g_MachDat.GetPara(MACH_PK_RC_READY_Z_POS));
	d_run.pMtrPkRcZ->WaitStop();

	d_run.pMtrPkRcY->MoveAbs(g_MachDat.GetPara(MACH_RC_CLEAR_Y_POS));
	d_run.pMtrPkRcY->WaitStop();

	Sleep(100);
	d_run.pOutBit[OUT_PK_RC_VAC1]->Off();
	d_run.pOutBit[OUT_PK_RC_VAC2]->Off();

	int rtn = g_UserMsgBox.ShowUserMsgBox("跳线头吸嘴吹气中......!", OK_YEW);

	return;// 返回
//-----------------------------------------------------------------------------------------------------------

	if (!g_AllFlag.m_bRcTabReady)
	{
		g_UserMsgBox.ShowUserMsgBox("跳线台没料", OK_YEW);
		return;
	}

	if (!g_AllFlag.m_bBdRcOk)
	{
		g_UserMsgBox.ShowUserMsgBox("贴跳线未完成", OK_YEW);
		return;
	}

	//if (!g_MachDat.GetPara(MACH_ENABLE_INSPECT3))
	//{
	//	g_UserMsgBox.ShowUserMsgBox("跳线检测功能没有打开", OK_YEW);
	//	return;
	//}

	EnableAllBtn(FALSE);

	g_AllFlag.m_bSingleRcInspect = TRUE;
	g_AllFlag.m_bAbort = FALSE;
	g_AllFlag.m_bStop = FALSE;
	g_AllFlag.m_bRunFlag = TRUE;
	g_InsData3.m_bInspectOk = FALSE;

	AfxBeginThread(ThreadAutoRcTab, NULL);

	Sleep(100);

	int rt = 1;
	while (rt)
	{
		Sleep(100);
		rt = 0;
		rt += g_AllFlag.m_bRcTabIsRuning;
		DoEvent();
	}

	g_AllFlag.m_bRunFlag = FALSE;
	g_AllFlag.m_bSingleRcInspect = FALSE;

	EnableAllBtn(TRUE);
}


void DlgMainUiBond::OnBnClickedChkIns3Ok()
{
	g_InsData3.m_bInspectOk = IsDlgButtonChecked(IDC_CHK_INS3_OK);
}

// 日志保存
void DlgMainUiBond::OnBnClickedBtnSave()
{
	g_Log.SaveShow();
	g_Log.SaveArray();
	g_Log.SaveArrayBd();

	HWND Handle = NULL;
	Handle = gDlgMainBondWnd->m_hWnd;
	CRect   rect;
	//::GetClientRect(Handle, &rect);
	//ClientToScreen(rect);
	::GetWindowRect(Handle, &rect);
	CRect   rc;
	CString lpFileName;
	CTime   curTime = CTime::GetCurrentTime();
	CString	strTime = curTime.Format("%Y%m%d-%H%M%S");
	//
	CString strDir;
	strDir.Format("%sLog", GetAppFolder());
	//CreateDirectory(strDir, NULL);
	lpFileName.Format("%s\\%s.bmp", strDir, strTime);
	::GetScreenAndSave(Handle, rect, lpFileName);
}

void DlgMainUiBond::OnStcLogClr()
{
	m_listboxLog.ResetContent();
	g_Log.clearShow();
	g_Log.clearArray();
	g_Log.clearArrayBd();
}


void DlgMainUiBond::LogText(CString st)
{
	if (1) //stOld!=st)
	{
		id += 1;
		//CTime tm = CTime::GetCurrentTime();
		//stOld = st;
		//	CString date = tm.Format("%Y-%m-%d-%H:%M:%S");
		//	int yy = tm.GetYear()%100;
		//	CString date = tm.Format("%m-%d-%H:%M");
		//	stccur.Format("[ID%d-%s]:%s",id,date,st.GetBuffer(st.GetLength()));
		SYSTEMTIME tm;
		GetLocalTime(&tm);
		stccur.Format("[ID%05d-%02d-%02d-%02d-%03d]:%s", id, tm.wHour, tm.wMinute, tm.wSecond, tm.wMilliseconds, st);

		m_listboxLog.InsertString(0, stccur);//AddString(stccur);

		int nCount;

		nCount = m_listboxLog.GetCount();
		{
			if (nCount > 50000)
			{
				m_listboxLog.ResetContent();
			}
		}
		if (nCount > 0) {
			//m_listboxLog.SetCurSel(nCount-1);
		}

	}
}

void DlgMainUiBond::LogText2(CString st)
{
	id2 += 1;
	SYSTEMTIME tm;
	GetLocalTime(&tm);
	CString str;
	str.Format("[ID%05d-%02d-%02d-%02d-%03d]:%s", id, tm.wHour, tm.wMinute, tm.wSecond, tm.wMilliseconds, st);

	m_StrArray.Add(str);//AddString(stccur);

	int nCount;

	nCount = m_StrArray.GetCount();
	{
		if (nCount > 50000)
		{
			m_StrArray.RemoveAll();
		}
	}

}

HBRUSH DlgMainUiBond::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialogBasEx::OnCtlColor(pDC, pWnd, nCtlColor);
	if (nCtlColor == CTLCOLOR_STATIC)
	{
		if (pWnd == GetDlgItem(IDC_STATICPC))
		{
			pDC->SetTextColor(RGB(0, 0, 255));
			pDC->SetBkMode(TRANSPARENT);
		}
	}
	return hbr;
}


LRESULT DlgMainUiBond::OnLogToList(WPARAM wparam, LPARAM lParam)
{
	CString str = *(CString*)lParam;
	if (str.GetLength() > MAX_PATH)
	{
		return 0;
	}

	m_listboxLog.InsertString(0, str);
	int nCount = m_listboxLog.GetCount();
	if (nCount > 20)
	{
		m_listboxLog.DeleteString(nCount - 1);
		//m_listboxLog.ResetContent();
	}
	return 0;
}


// 炉膛循环
void DlgMainUiBond::OnBnClickedButOvenCycle(){}

// 前段有料
void DlgMainUiBond::OnBnClickedChkRxPart2Putout()
{
	if (!g_AllFlag.m_bDemoMode) return;
	g_AllFlag.m_bPart1ClawReady = IsDlgButtonChecked(IDC_CHK_RX_PART2_PUTOUT);
	g_MySocket.DoSendMsg(SOCKET_DB2_OUT_CLAW, g_AllFlag.m_bPart1ClawReady);
}
