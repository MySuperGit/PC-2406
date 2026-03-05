// DlgUiSysInspect.cpp : 实现文件
//

#include "stdafx.h"
#include "IC_Bond.h"
#include "DlgUiSysInspect.h"
#include "afxdialogex.h"
#include "kernel/globalobj.h"
#include "sdata.h"


// DlgUiSysInspect 对话框

IMPLEMENT_DYNAMIC(DlgUiSysInspect, CDialogBasEx)

	DlgUiSysInspect::DlgUiSysInspect(CWnd* pParent /*=NULL*/)
	: CDialogBasEx(DlgUiSysInspect::IDD, pParent)
{

	pMtrX = NULL;
	pMtrY = NULL;

	pData = NULL;

	m_iTestNum = 0;
	m_iCurPos = 0;
	m_iTotalPos = 0;

	this->pwm_InspectLight = NULL;
}

DlgUiSysInspect::~DlgUiSysInspect()
{
}

void DlgUiSysInspect::DoDataExchange(CDataExchange* pDX)
{
	CDialogBasEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(DlgUiSysInspect, CDialogBasEx)
	ON_BN_CLICKED(IDC_BTN_ADD_POS, &DlgUiSysInspect::OnBnClickedBtnAddPos)
	ON_BN_CLICKED(IDC_BTN_DEL_POS, &DlgUiSysInspect::OnBnClickedBtnDelPos)
	ON_BN_CLICKED(IDC_BTN_PREP_POS, &DlgUiSysInspect::OnBnClickedBtnPrepPos)
	ON_BN_CLICKED(IDC_BTN_NEXT_POS, &DlgUiSysInspect::OnBnClickedBtnNextPos)
	ON_BN_CLICKED(IDC_BTN_CHANGE_POS, &DlgUiSysInspect::OnBnClickedBtnChangePos)
	ON_WM_SHOWWINDOW()
	ON_BN_CLICKED(IDC_BTN_INSPECT_TEST, &DlgUiSysInspect::OnBnClickedBtnInspectTest)
	ON_BN_CLICKED(IDC_BTN_INSPECT_SINGLE, &DlgUiSysInspect::OnBnClickedBtnInspectSingle)
	ON_BN_CLICKED(IDC_CHECK_ENABLE, &DlgUiSysInspect::OnBnClickedCheckEnable)
	ON_BN_CLICKED(IDC_BTN_LIGHT_INC, &DlgUiSysInspect::OnBnClickedBtnLightInc)
	ON_BN_CLICKED(IDC_BTN_LIGHT_DEC, &DlgUiSysInspect::OnBnClickedBtnLightDec)
	ON_BN_CLICKED(IDC_CHECK_SAMPLING, &DlgUiSysInspect::OnBnClickedCheckSampling)
	ON_BN_CLICKED(IDC_BTN_LIGHT_INC, &DlgUiSysInspect::OnBnClickedBtnLightInc)
	ON_BN_CLICKED(IDC_BTN_LIGHT_DEC, &DlgUiSysInspect::OnBnClickedBtnLightDec)
	ON_MESSAGE(WM_USER_END_EDIT,&DlgUiSysInspect::OnEndEdit)
END_MESSAGE_MAP()



LRESULT DlgUiSysInspect::OnEndEdit( WPARAM wp,LPARAM lp )
{
	UINT iID = wp;
	switch (iID)
	{
	case IDC_EDIT_LIGHT:
		{	
			PWM_Light_Out(this->mEdit_LIGHT.GetNval());			
		}
		break;

	case IDC_EDIT_CCD_DELAY:
		{	
			Get_CcdDelayFromUI();
		}
		break;

	}
	return 0;
}
// DlgUiSysInspect 消息处理程序
void DlgUiSysInspect::SetCurNum(int num)
{
	m_iTestNum = num;
	switch (m_iTestNum)
	{
	case 1:
		{
			pMtrX = d_run.pMtrDnSjTabX;
			pMtrY = d_run.pMtrDnSjTabY;
			pwm_InspectLight = d_run.pwm_SjLight; //刷胶检测光源// 下片刷胶检测 [2022-10-12 Pizhufan]
			pData = &g_InsData1;
		}
		break;
	case 2:
		{
			pMtrX = d_run.pMtrEpTabX;
			pMtrY = d_run.pMtrEpTabY;
			pData = &g_InsData2;
			pwm_InspectLight = d_run.pwm_EpCalLight; //点胶检测光源
		}
		break;
	case 3:
		{
			pMtrX = d_run.pMtrRcTabX;
			pMtrY = d_run.pMtrRcTabY;
			pData = &g_InsData3;
			pwm_InspectLight = d_run.pwm_RcLight; //跳线检测光源
		}
		break;
	}
}

void DlgUiSysInspect::OnBnClickedBtnAddPos()
{
	if (pData )
	{
		
		pData->AddPos(GetPos_X(),GetPos_Y());
		++m_iCurPos;

		if (m_iCurPos > pData->GetPosTotal())
		{
			m_iCurPos = pData->GetPosTotal();
		}
		RefreshEdit();
	}
}

void DlgUiSysInspect::OnBnClickedBtnChangePos()
{
	if (pData )
	{
		if (pData->GetPosTotal()<=0)
		{
			return;
		}
		if (m_iCurPos>pData->GetPosTotal()|| m_iCurPos<0)
		{
			return;
		}

		WaitStop_X();
		WaitStop_Y();

		int posx = GetPos_X();
		int posy = GetPos_Y();
		if (m_iCurPos == 0)
		{
			return;
		}
		pData->ChangePos(m_iCurPos,posx,posy);
		RefreshEdit();
	}
}


void DlgUiSysInspect::OnBnClickedBtnDelPos()
{
	if (pData )
	{
		if(pData->GetPosTotal()<=0)
		{
			return;
		}

		if (m_iCurPos>pData->GetPosTotal())
		{
			return;
		}
		if ( m_iCurPos<1)
		{
			m_iCurPos = 1;
		}
		pData->DelPos(m_iCurPos);
		--m_iCurPos;
		if ( m_iCurPos<1)
		{
			m_iCurPos = 1;
		}
		RefreshEdit();
	}
}


void DlgUiSysInspect::OnBnClickedBtnPrepPos()
{
	if (!d_run.Get_AllReadOk()) return;

	if (pData )
	{
		if (pData->GetPosTotal()<=0) return;

		--m_iCurPos;
		if (m_iCurPos < 1) m_iCurPos = 1;

		TabMove();
	}
}


void DlgUiSysInspect::OnBnClickedBtnNextPos()
{
	if (!d_run.Get_AllReadOk()) return;
	if (pData )
	{
		if ( pData->GetPosTotal() == 0) return;
		++m_iCurPos;

		if (m_iCurPos > pData->GetPosTotal()) m_iCurPos = pData->GetPosTotal();
		TabMove();
	}
}


void DlgUiSysInspect::RefreshEdit()
{	
	SetDlgItemInt(IDC_EDIT_CUR_POS,m_iCurPos);
	if (pData)m_iTotalPos = pData->GetPosTotal();
	SetDlgItemInt(IDC_EDIT_TOTAL_POS, m_iTotalPos);
}

void DlgUiSysInspect::TabMove()
{
	if (pData)
	{
		if (m_iCurPos>pData->GetPosTotal()) return;
		if (m_iCurPos==0) return;
		int posx,posy;
		pData->GetPos(m_iCurPos,posx,posy);

		MoveAbs_X(posx);
		MoveAbs_Y(posy);
		WaitStop_X();
		WaitStop_Y();
	}
	RefreshEdit();
}


int DlgUiSysInspect::GetPos_X()
{
	int ps=0;
	if (pMtrX)
	{
		ps = pMtrX->GetPos();
	}
	return ps;
}
int DlgUiSysInspect::GetPos_Y()
{
	int ps=0;
	if (pMtrY)
	{
		ps=pMtrY->GetPos();
	}
	return ps;

}

int DlgUiSysInspect::WaitStop_X()
{
	if (pMtrX)
	{
		pMtrX->WaitStop();
	}
	return 0;
}

int DlgUiSysInspect::WaitStop_Y()
{
	if (pMtrY)
	{
		pMtrY->WaitStop();
	}
	return 0;
}

int DlgUiSysInspect::MoveAbs_X(int x)
{
	if (pMtrX)
	{
		pMtrX->MoveAbs(x);
	}
	return 0;
}

int DlgUiSysInspect::MoveAbs_Y(int y)
{
	if (pMtrY)
	{
		pMtrY->MoveAbs(y);
	}
	return 0;
}


int DlgUiSysInspect::PWM_Light_Out(int val)
{
	int rt=0;
	if (pwm_InspectLight)
	{
		rt = pwm_InspectLight->Out(val);
	}
	return rt;
}
int DlgUiSysInspect::PWM_Light_Get()
{
	int rt=0;
	if (pwm_InspectLight)
	{
		rt = pwm_InspectLight->GetValue();
	}
	return rt;
}

int DlgUiSysInspect::Get_CcdDelayFromUI()
{
	int val =0;
	val = mEdit_CCD_DELAY.GetNval();
	if (1==m_iTestNum)
	{
		g_MachDat.SetPara(MACH_INSPECT1_CCD_VAL,val);
	}
	else if (2==m_iTestNum)
	{
		g_MachDat.SetPara(MACH_INSPECT2_CCD_VAL,val);
	}
	else if (3==m_iTestNum)
	{
		g_MachDat.SetPara(MACH_INSPECT3_CCD_VAL,val);
	}
	else
	{

	}
	return 0;

}

BOOL DlgUiSysInspect::OnInitDialog()
{
	CDialogBasEx::OnInitDialog();


	m_btnAddPos.SubclassDlgItem(IDC_BTN_ADD_POS,this);
	m_btnPrepPos.SubclassDlgItem(IDC_BTN_PREP_POS,this);
	m_btnNextPos.SubclassDlgItem(IDC_BTN_NEXT_POS,this);
	m_btnChangepos.SubclassDlgItem(IDC_BTN_CHANGE_POS,this);
	m_btnDelPos.SubclassDlgItem(IDC_BTN_DEL_POS,this);

	m_editTotalPos.SubclassDlgItem(IDC_EDIT_TOTAL_POS,this);
	m_editCurPos.SubclassDlgItem(IDC_EDIT_CUR_POS,this);
	int nMin=0,nVal=0,nMax = 10000;
	m_editTotalPos.InitVal(nVal);
	m_editTotalPos.SetParams(nMax,nMin);
	m_editCurPos.InitVal(nVal);
	m_editCurPos.SetParams(nMax,nMin);

	 mEdit_LIGHT.SubclassDlgItem(IDC_EDIT_LIGHT,this);
	 
	 mEdit_LIGHT.InitVal(0);
	 mEdit_LIGHT.SetParams(nMax,nMin);

	m_Btn_LightInc.SubclassDlgItem(IDC_BTN_LIGHT_INC,this);
	m_Btn_LightDec.SubclassDlgItem(IDC_BTN_LIGHT_DEC,this);

	m_BtnINSPECT_SINGLE.SubclassDlgItem(IDC_BTN_INSPECT_SINGLE,this);


	mEdit_CCD_DELAY.SubclassDlgItem(IDC_EDIT_CCD_DELAY,this);
	mEdit_CCD_DELAY.InitVal(50);
	mEdit_CCD_DELAY.SetParams(0,5000);
	if (pData)
	{
		m_iTotalPos = pData->GetPosTotal();
		SetDlgItemInt(IDC_EDIT_TOTAL_POS,m_iTotalPos);
		m_iCurPos = 0;
		SetDlgItemInt(IDC_EDIT_CUR_POS,m_iCurPos);
	}

	return TRUE;  // return TRUE unless you set the focus to a control
	// 异常: OCX 属性页应返回 FALSE
}




void DlgUiSysInspect::OnShowWindow(BOOL bShow, UINT nStatus)
{
	CDialogBasEx::OnShowWindow(bShow, nStatus);

	if (bShow)
	{
		m_iCurPos = 1;
		m_iTotalPos =pData->GetPosTotal();
		SetDlgItemInt(IDC_EDIT_CUR_POS,m_iCurPos);	 
		SetDlgItemInt(IDC_EDIT_TOTAL_POS,m_iTotalPos);
		BOOL bEnable = FALSE;


		int val=0;
		if (m_iTestNum==1)
		{
			bEnable = g_MachDat.GetPara(MACH_ENABLE_INSPECT);
			CheckDlgButton(IDC_CHECK_ENABLE,bEnable);

			bEnable = g_MachDat.GetPara(MACH_INPECT1_SAMPLING);
			CheckDlgButton(IDC_CHECK_SAMPLING,bEnable);

			/*val = g_MachDat.GetPara(MACH_INSPECT1_LIGHT_VAL);
			mEdit_LIGHT.InitVal(val);
			PWM_Light_Out(val);*/

			val = g_MachDat.GetPara(MACH_INSPECT1_CCD_VAL);
			mEdit_CCD_DELAY.InitVal(val);


		}
		else if (m_iTestNum==2)
		{
			bEnable = g_MachDat.GetPara(MACH_ENABLE_INSPECT2);
			CheckDlgButton(IDC_CHECK_ENABLE,bEnable);

			bEnable = g_MachDat.GetPara(MACH_INPECT2_SAMPLING);
			CheckDlgButton(IDC_CHECK_SAMPLING,bEnable);

			/*val = g_MachDat.GetPara(MACH_INSPECT2_LIGHT_VAL);
			mEdit_LIGHT.InitVal(val);
			PWM_Light_Out(val);*/

			val = g_MachDat.GetPara(MACH_INSPECT2_CCD_VAL);
			mEdit_CCD_DELAY.InitVal(val);

		}
		else if (m_iTestNum==3)
		{
			bEnable = g_MachDat.GetPara(MACH_ENABLE_INSPECT3);
			CheckDlgButton(IDC_CHECK_ENABLE,bEnable);

			bEnable = g_MachDat.GetPara(MACH_INPECT3_SAMPLING);
			CheckDlgButton(IDC_CHECK_SAMPLING,bEnable);

			/*val = g_MachDat.GetPara(MACH_INSPECT3_LIGHT_VAL);
			mEdit_LIGHT.InitVal(val);
			PWM_Light_Out(val);*/

			val = g_MachDat.GetPara(MACH_INSPECT3_CCD_VAL);
			mEdit_CCD_DELAY.InitVal(val);

		}


		/*
		if (m_iNum == 1)
		{
			bEnable = g_MachDat.GetPara(MACH_ENABLE_INSPECT);
		}
		else if (m_iNum == 2)
		{
			bEnable = g_MachDat.GetPara(MACH_ENABLE_INSPECT2);
		}
		else if (m_iNum == 3)
		{
			bEnable = g_MachDat.GetPara(MACH_ENABLE_INSPECT3);
		}	
		CheckDlgButton(IDC_CHECK_ENABLE,bEnable);

		if (m_iNum == 1)
		{
			bEnable = g_MachDat.GetPara(MACH_INPECT1_SAMPLING);
		}
		else if (m_iNum == 2)
		{
			bEnable = g_MachDat.GetPara(MACH_INPECT2_SAMPLING);
		}
		else if (m_iNum == 3)
		{
			bEnable = g_MachDat.GetPara(MACH_INPECT3_SAMPLING);
		}

		CheckDlgButton(IDC_CHECK_SAMPLING,bEnable);*/

	}
	else
	{
		BOOL bEnable = FALSE;
		BOOL bSamplingEnable = IsDlgButtonChecked(IDC_CHECK_SAMPLING);
		if (m_iTestNum == 1)
		{
			bEnable = IsDlgButtonChecked(IDC_CHECK_ENABLE);
			g_MachDat.SetPara(MACH_ENABLE_INSPECT,bEnable);
			g_MachDat.SetPara(MACH_INPECT1_SAMPLING,bSamplingEnable);

			g_MachDat.SetPara(MACH_INSPECT1_LIGHT_VAL,mEdit_LIGHT.GetNval());
			g_MachDat.SetPara(MACH_INSPECT1_CCD_VAL,mEdit_CCD_DELAY.GetNval());

		}
		else if (m_iTestNum == 2)
		{
			bEnable = IsDlgButtonChecked(IDC_CHECK_ENABLE);
			g_MachDat.SetPara(MACH_ENABLE_INSPECT2,bEnable);
			g_MachDat.SetPara(MACH_INPECT2_SAMPLING,bSamplingEnable);

			g_MachDat.SetPara(MACH_INSPECT2_LIGHT_VAL,mEdit_LIGHT.GetNval());
			g_MachDat.SetPara(MACH_INSPECT2_CCD_VAL,mEdit_CCD_DELAY.GetNval());


		}
		else if (m_iTestNum == 3)
		{
			bEnable = IsDlgButtonChecked(IDC_CHECK_ENABLE);
			g_MachDat.SetPara(MACH_ENABLE_INSPECT3,bEnable);
			g_MachDat.SetPara(MACH_INPECT3_SAMPLING,bSamplingEnable);

			g_MachDat.SetPara(MACH_INSPECT3_LIGHT_VAL,mEdit_LIGHT.GetNval());
			g_MachDat.SetPara(MACH_INSPECT3_CCD_VAL,mEdit_CCD_DELAY.GetNval());

		}		
	
		g_MachDat.Save();
		pData->Save();
	}

}


void DlgUiSysInspect::OnBnClickedBtnInspectTest()
{
	//EnableALlBtn(FALSE);
	//if (m_iNum == 1){

	//	g_AllFlag.m_icurInsNum1  = 1;
	//	g_InsData1.m_bInspectOk = FALSE;
	//	g_AllFlag.m_bSingleSJInspect = TRUE;
	//	g_AllFlag.m_bAbort = FALSE;
	//	g_AllFlag.m_bStop = FALSE;

	//	int SjMoveZ = g_MachDat.GetPara(ID_MACH_SJ_RDY_Z);	//到刷胶Z到准备位
	//	d_run.pOutBit_32[4]->Off();
	//	d_run.pMtrSjZ->MoveAbs(SjMoveZ);
	//	d_run.pMtrSjZ->WaitStop();

	//	AfxBeginThread(ThreadAutoWorkTab,NULL);

	//	Sleep(100);

	//	int rt = 1;
	//	while (rt)
	//	{	
	//		rt = 0;
	//		rt += g_AllFlag.m_bWorkTabIsRuning;
	//		DoEvent();

	//	}

	//	g_AllFlag.m_bRunFlag = 0;
	//	g_AllFlag.m_bSingleSJInspect = FALSE;
	//}
	//EnableALlBtn(TRUE);
}

void DlgUiSysInspect::EnableALlBtn(BOOL bEnable)
{
	m_btnAddPos.EnableWindow(bEnable);
	m_btnPrepPos.EnableWindow(bEnable);
	m_btnNextPos.EnableWindow(bEnable);
	m_btnChangepos.EnableWindow(bEnable);
	m_btnDelPos.EnableWindow(bEnable);

}

CString GetIP()    //获取本地IP
{
	WORD wVersionRequested;
	WSADATA wsaData;
	char name[255];    // 本地主机名字符数组变量
	CString m_ip;      // IP地址字符串变量
	PHOSTENT hostinfo;  // hostent结构指针
	wVersionRequested = MAKEWORD(2, 0);   //连接应用程序与winsock Dll
	if (WSAStartup(wVersionRequested, &wsaData) == 0)
	{
		if (gethostname(name, sizeof(name)) == 0)  //得到本地主机名

		{
			if ((hostinfo = gethostbyname(name)) != NULL) //得到主机信息
			{
				m_ip = inet_ntoa(*(struct in_addr *)*hostinfo->h_addr_list); //转换得到IP地址
			}
			else m_ip = "IP检测失败";
		}
		WSACleanup();   // 中止winsock DLL的使用
	}
	return m_ip;  //返回IP地址字符串
}


void DlgUiSysInspect::NetInspect()
{
	int rts = Insp_Init(NULL);
	if (rts <= 0)
	{
		CString str;
		str.Format("%s", "检测软件连接失败");
		g_Log.LogShow(str);
		Insp_Close();
		return;
	}
	Sleep(30);
	int cam1 = 0, cam2 = 0, cam3 = 0, cam4 = 0, runSts = 0;
	switch (m_iTestNum)
	{
	case 2:
	{
		int rt1 = Insp_SetStart(1, 1, 1, 1);
		int rt2 = Insp_WaitRlt(1, 1, 1, 1);
		Sleep(30);
		int rt = Insp_GetRlt(cam1, cam2, cam3, cam4, runSts);
		Insp_Close();
		if (rt)
		{
			CString str;
			str.Format("相机1结果：%d, 相机2结果:%d, 相机3结果：%d, 相机4结果:%d ", cam1, cam2, cam3, cam4);
			theApp.LogText(str);
		}
	}
	break;
	case 3:
	{
		int rt1 = Insp_SetStart(0, 1, 0, 0);
		int rt2 = Insp_WaitRlt(0, 1, 0, 0);
		Sleep(30);
		int rt = Insp_GetRlt(cam1, cam2, cam3, cam4, runSts);
		Insp_Close();
		if (rt)
		{
			CString str;
			str.Format("相机5结果：%d", cam2);
			theApp.LogText(str);
		}
	}
	break;
	case 1:
	{
		int rt1 = Insp_SetStart(0, 0, 1, 1);
		int rt2 = Insp_WaitRlt(0, 0, 1, 1);
		Sleep(30);
		int rt = Insp_GetRlt(cam1, cam2, cam3, cam4, runSts);
		Insp_Close();
		if (rt)
		{
			CString str;
			str.Format("相机3结果：%d，相机4结果:%d ", cam3, cam4);
			theApp.LogText(str);
		}
	}
	break;
	default:
		break;
	}
}

void DlgUiSysInspect::LocInspect()
{
	if (DataSwapSys(2, SWAPdATA_PROC_START, 0) == 0)
	{
		g_UserMsgBox.ShowUserMsgBox("检测软件运行失败", OK_RED);
		return;
	}

	Sleep(30);
	switch (m_iTestNum)
	{
	case 2:
	{
		DataSwapSys(1, SWAPdATA_CCD1_STS, 0);
		DataSwapSys(1, SWAPdATA_CCD1_FRST, 1);
		DataSwapSys(1, SWAPdATA_CCD1_LAST, 1);
		DataSwapSys(1, SWAPdATA_CCD1_START, 1);
		//DataSwapSys(1, SWAPdATA_CCD2_STS, 0);
		//DataSwapSys(1, SWAPdATA_CCD2_FRST, 1);
		//DataSwapSys(1, SWAPdATA_CCD2_LAST, 1);
		//DataSwapSys(1, SWAPdATA_CCD2_START, 1);
	}
	break;
	case 3:
	{
		DataSwapSys(1, SWAPdATA_CCD2_STS, 0);
		DataSwapSys(1, SWAPdATA_CCD2_FRST, 1);
		DataSwapSys(1, SWAPdATA_CCD2_LAST, 1);
		DataSwapSys(1, SWAPdATA_CCD2_START, 1);
	}
	break;
	case 1:
	{
		DataSwapSys(1, SWAPdATA_CCD4_STS, 0);
		DataSwapSys(1, SWAPdATA_CCD4_FRST, 1);
		DataSwapSys(1, SWAPdATA_CCD4_LAST, 1);
		DataSwapSys(1, SWAPdATA_CCD4_START, 1);
	}
	break;
	default:
		break;
	}
}


void DlgUiSysInspect::OnBnClickedBtnInspectSingle()
{
	if (g_Net_Insp_Mode)
	{
		NetInspect();
	}
	else
	{
		LocInspect();
	}
}


void DlgUiSysInspect::OnBnClickedCheckEnable()
{
	int rt = ((CButton*)(GetDlgItem(IDC_CHECK_ENABLE)))->GetCheck();
	if (m_iTestNum==1)
	{
		g_MachDat.SetPara(MACH_ENABLE_INSPECT,rt);
	}
	else if (m_iTestNum == 2)
	{
		g_MachDat.SetPara(MACH_ENABLE_INSPECT2,rt);
	}
	else if (m_iTestNum == 3)
	{
		g_MachDat.SetPara(MACH_ENABLE_INSPECT3,rt);
	}

}


void DlgUiSysInspect::OnBnClickedCheckSampling()
{
	int rt = ((CButton*)(GetDlgItem(IDC_CHECK_SAMPLING)))->GetCheck();
	if (m_iTestNum==1)
	{
		g_MachDat.SetPara(MACH_INPECT1_SAMPLING,rt);
	}
	else if (m_iTestNum == 2)
	{
		g_MachDat.SetPara(MACH_INPECT2_SAMPLING,rt);
	}
	else if (m_iTestNum == 3)
	{
		g_MachDat.SetPara(MACH_INPECT3_SAMPLING,rt);
	}
}


void DlgUiSysInspect::OnBnClickedBtnLightInc()
{
	int value = mEdit_LIGHT.GetNval();
	++value;
	if (value >= 4000)
	{
		value =4000;
	}
	
	PWM_Light_Out(value);

	mEdit_LIGHT.InitVal(value);
}


void DlgUiSysInspect::OnBnClickedBtnLightDec()
{
	int value = mEdit_LIGHT.GetNval();
	--value;
	if (value <0)
	{
		value =0;
	}

	PWM_Light_Out(value);

	mEdit_LIGHT.InitVal(value);
}


void DlgUiSysInspect::Update_UI()
{
	BOOL bEnable = FALSE;

	if (g_LogIn.GetCurLogLevel() > 0)
	{
		bEnable = TRUE;
	}

	GetDlgItem(IDC_EDIT_CCD_DELAY)->EnableWindow(bEnable);
	GetDlgItem(IDC_BTN_ADD_POS)->EnableWindow(bEnable);
	GetDlgItem(IDC_BTN_CHANGE_POS)->EnableWindow(bEnable);
	GetDlgItem(IDC_BTN_DEL_POS)->EnableWindow(bEnable);
	GetDlgItem(IDC_CHECK_ENABLE)->EnableWindow(bEnable);
	GetDlgItem(IDC_CHECK_SAMPLING)->EnableWindow(bEnable);
}